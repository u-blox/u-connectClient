/*
 * Copyright 2025 u-blox
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/** @file
 * @brief uCxXmodemSendCli() against a simulated bootloader on the UART.
 */

#include <string.h>
#include <stdbool.h>

#include "unity.h"
#include "u_cx_xmodem.h"

TEST_SOURCE_FILE("u_cx_log.c")

/* ----------------------------------------------------------------
 * COMPILE-TIME MACROS
 * -------------------------------------------------------------- */

#define FRAME_SIZE       1029
#define DATA_SIZE        1024
#define MAX_FRAME_COUNT  300
#define STX              0x02
#define EOT              0x04
#define ACK              0x06
#define NAK              0x15
#define CAN              0x18

/* ----------------------------------------------------------------
 * STATIC VARIABLES
 * -------------------------------------------------------------- */

static uint8_t gImage[MAX_FRAME_COUNT * DATA_SIZE];
static uint8_t gReceived[MAX_FRAME_COUNT * DATA_SIZE];
static int32_t gFrameCount;
static size_t gImageSize;
static bool gShortRead;

// The simulated bootloader
static bool gHasWindow;
static bool gRejectImage;
static bool gAlwaysNak;
static bool gCancel;
static int32_t gCorruptFrame;   // Frame number, not wrapped, answered as if its CRC was bad, once
static int32_t gLoseAckOfFrame; // Frame number whose ACK is lost, once
static int32_t gExpected;       // Next frame number, 1 based, not wrapped
static bool gNakSent;
static int32_t gFramesWritten;
static int32_t gFramesReceived;
static bool gQuit;
static uint8_t gRx[256];
static size_t gRxHead;
static size_t gRxTail;
static int32_t gTimeMs;

/* ----------------------------------------------------------------
 * STATIC FUNCTIONS
 * -------------------------------------------------------------- */

static void reply(const void *pData, size_t length)
{
    if (gRxTail + length > sizeof(gRx)) {
        memmove(gRx, &gRx[gRxHead], gRxTail - gRxHead);
        gRxTail -= gRxHead;
        gRxHead = 0;
    }
    TEST_ASSERT_TRUE(gRxTail + length <= sizeof(gRx));
    memcpy(&gRx[gRxTail], pData, length);
    gRxTail += length;
}

static void replyString(const char *pString)
{
    reply(pString, strlen(pString));
}

static void replyNumbered(uint8_t code, int32_t frame)
{
    uint8_t bytes[3] = {code, (uint8_t)frame, (uint8_t)~(uint8_t)frame};
    reply(bytes, sizeof(bytes));
}

static uint16_t crc16(const uint8_t *pBuf, size_t len)
{
    uint16_t crc = 0;
    for (size_t i = 0; i < len; i++) {
        crc ^= (uint16_t)pBuf[i] << 8;
        for (int j = 0; j < 8; j++) {
            crc = (crc & 0x8000) ? (uint16_t)((crc << 1) ^ 0x1021) : (uint16_t)(crc << 1);
        }
    }
    return crc;
}

static void receiveFrame(const uint8_t *pFrame)
{
    gFramesWritten++;
    TEST_ASSERT_EQUAL_HEX8(STX, pFrame[0]);
    TEST_ASSERT_EQUAL_HEX8(0xFF, pFrame[1] ^ pFrame[2]);
    uint16_t crc = (uint16_t)((pFrame[3 + DATA_SIZE] << 8) | pFrame[4 + DATA_SIZE]);
    TEST_ASSERT_EQUAL_HEX16(crc16(&pFrame[3], DATA_SIZE), crc);

    if (!gHasWindow) {
        // Plain XMODEM: one ACK byte per frame
        memcpy(&gReceived[gFramesReceived * DATA_SIZE], &pFrame[3], DATA_SIZE);
        gFramesReceived++;
        uint8_t ack = ACK;
        reply(&ack, 1);
        return;
    }
    if (gAlwaysNak) {
        replyNumbered(NAK, gExpected);
        return;
    }
    bool bad = (gCorruptFrame == gExpected && pFrame[1] == (uint8_t)gExpected);
    if (bad) {
        gCorruptFrame = -1;
    }
    if (!bad && pFrame[1] == (uint8_t)gExpected) {
        memcpy(&gReceived[(gExpected - 1) * DATA_SIZE], &pFrame[3], DATA_SIZE);
        gFramesReceived++;
        gNakSent = false;
        if (gExpected == gLoseAckOfFrame) {
            gLoseAckOfFrame = -1;
        } else {
            replyNumbered(ACK, gExpected);
        }
        gExpected++;
    } else if (!bad && (uint8_t)(gExpected - 1 - pFrame[1]) < 128) {
        // Resent because its ACK was lost
        replyNumbered(ACK, gExpected - 1);
    } else if (!gNakSent) {
        replyNumbered(NAK, gExpected);
        gNakSent = true;
    }
}

static int32_t imageCallback(uint8_t *pBuffer, size_t offset, size_t maxLen, void *pUserData)
{
    (void)pUserData;
    TEST_ASSERT_TRUE(offset < gImageSize);
    size_t length = (gImageSize - offset < maxLen) ? gImageSize - offset : maxLen;
    memcpy(pBuffer, &gImage[offset], length);
    if (gShortRead && offset > 0) {
        length--;
    }
    return (int32_t)length;
}

static int32_t send(void)
{
    uCxXmodemConfig_t config;
    uCxXmodemInit("test", &config);
    TEST_ASSERT_EQUAL(0, uCxXmodemOpen(&config, 115200, false));
    int32_t result = uCxXmodemSendCli(&config, gImageSize, imageCallback, NULL, NULL);
    uCxXmodemClose(&config);
    return result;
}

static void assertImageReceived(void)
{
    TEST_ASSERT_EQUAL(gFrameCount, gFramesReceived);
    TEST_ASSERT_EQUAL_MEMORY(gImage, gReceived, gImageSize);
    for (size_t i = gImageSize; i < (size_t)gFrameCount * DATA_SIZE; i++) {
        TEST_ASSERT_EQUAL_HEX8(0x1A, gReceived[i]);
    }
    TEST_ASSERT_TRUE(gQuit);
}

/* ----------------------------------------------------------------
 * FAKE PORT
 * -------------------------------------------------------------- */

int32_t uPortGetTickTimeMs(void)
{
    return gTimeMs++;
}

uPortUartHandle_t uPortUartOpen(const char *pDevName, int32_t baudRate, bool useFlowControl)
{
    (void)pDevName;
    (void)baudRate;
    (void)useFlowControl;
    return (uPortUartHandle_t)gRx;
}

void uPortUartClose(uPortUartHandle_t handle)
{
    (void)handle;
}

int32_t uPortUartWrite(uPortUartHandle_t handle, const void *pData, size_t length)
{
    const uint8_t *pBytes = (const uint8_t *)pData;
    (void)handle;

    if (length == FRAME_SIZE) {
        receiveFrame(pBytes);
    } else if (length == 1 && pBytes[0] == EOT) {
        if (gHasWindow) {
            replyNumbered(ACK, gFrameCount + 1);
        } else {
            uint8_t ack = ACK;
            reply(&ack, 1);
        }
        replyString(gRejectImage ? "\r\nERROR\r\n> " : "\r\nOK\r\n> ");
    } else if (length == 3 && pBytes[0] == CAN) {
        replyString("\r\nERROR\r\n> ");
    } else if (length == 1 && pBytes[0] == '\r') {
        replyString("\r\n> ");
    } else if (length == 2 && memcmp(pBytes, "w\r", 2) == 0) {
        if (gHasWindow) {
            replyString("w\r\nW4\r\nC");
        } else {
            replyString("w\r\n\r\nERROR\r\n> ");
        }
    } else if (length == 2 && memcmp(pBytes, "x\r", 2) == 0) {
        replyString("x\r\nC");
    } else if (length == 2 && memcmp(pBytes, "q\r", 2) == 0) {
        gQuit = true;
    } else {
        TEST_FAIL_MESSAGE("Unexpected write");
    }
    if (gCancel && gFramesReceived >= 3) {
        uint8_t can = CAN;
        reply(&can, 1);
        gCancel = false;
    }
    return (int32_t)length;
}

int32_t uPortUartRead(uPortUartHandle_t handle, void *pData, size_t length, int32_t timeoutMs)
{
    (void)handle;
    if (gRxHead == gRxTail) {
        gRxHead = gRxTail = 0;
        gTimeMs += timeoutMs;
        return 0;
    }
    size_t count = gRxTail - gRxHead;
    count = (count < length) ? count : length;
    memcpy(pData, &gRx[gRxHead], count);
    gRxHead += count;
    return (int32_t)count;
}

/* ----------------------------------------------------------------
 * TEST FUNCTIONS
 * -------------------------------------------------------------- */

void setUp(void)
{
    for (size_t i = 0; i < sizeof(gImage); i++) {
        gImage[i] = (uint8_t)(i * 7 + (i >> 8));
    }
    memset(gReceived, 0, sizeof(gReceived));
    gFrameCount = 10;
    gImageSize = 10 * DATA_SIZE - 100;
    gShortRead = false;
    gHasWindow = true;
    gRejectImage = false;
    gAlwaysNak = false;
    gCancel = false;
    gCorruptFrame = -1;
    gLoseAckOfFrame = -1;
    gExpected = 1;
    gNakSent = false;
    gFramesWritten = 0;
    gFramesReceived = 0;
    gQuit = false;
    gRxHead = gRxTail = 0;
    gTimeMs = 0;
}

void tearDown(void)
{
}

void test_uCxXmodemSendCli_WhenTheBootloaderHasAWindow_ThenTheImageIsSentWindowed(void)
{
    TEST_ASSERT_EQUAL(0, send());
    assertImageReceived();
    TEST_ASSERT_EQUAL(gFrameCount, gFramesWritten);
}

void test_uCxXmodemSendCli_WhenAFrameIsBad_ThenItIsResentFromTheNak(void)
{
    gCorruptFrame = 5;
    TEST_ASSERT_EQUAL(0, send());
    assertImageReceived();
    TEST_ASSERT_GREATER_THAN(gFrameCount, gFramesWritten);
}

void test_uCxXmodemSendCli_WhenTheLastAckIsLost_ThenTheLastFrameIsResent(void)
{
    gLoseAckOfFrame = gFrameCount;
    TEST_ASSERT_EQUAL(0, send());
    assertImageReceived();
    TEST_ASSERT_EQUAL(gFrameCount + 1, gFramesWritten);
}

void test_uCxXmodemSendCli_WhenTheBootloaderHasNoWindow_ThenXmodemIsUsed(void)
{
    gHasWindow = false;
    TEST_ASSERT_EQUAL(0, send());
    assertImageReceived();
}

void test_uCxXmodemSendCli_WhenEveryFrameIsNaked_ThenTheTransferIsCancelled(void)
{
    gAlwaysNak = true;
    TEST_ASSERT_LESS_THAN(0, send());
    TEST_ASSERT_FALSE(gQuit);
}

void test_uCxXmodemSendCli_WhenTheBootloaderCancels_ThenTheTransferFails(void)
{
    gCancel = true;
    TEST_ASSERT_LESS_THAN(0, send());
    TEST_ASSERT_FALSE(gQuit);
}

void test_uCxXmodemSendCli_WhenTheImageIsRejected_ThenTheModuleIsNotRestarted(void)
{
    gRejectImage = true;
    TEST_ASSERT_LESS_THAN(0, send());
    TEST_ASSERT_FALSE(gQuit);
}

void test_uCxXmodemSendCli_WhenAFrameAfterTheWrapIsBad_ThenItIsResentFromTheNak(void)
{
    gFrameCount = MAX_FRAME_COUNT;
    gImageSize = MAX_FRAME_COUNT * DATA_SIZE - 100;
    // Frame 256 has number 0, frame 260 the number of frame 4
    gCorruptFrame = 260;
    gLoseAckOfFrame = MAX_FRAME_COUNT;
    TEST_ASSERT_EQUAL(0, send());
    assertImageReceived();
    TEST_ASSERT_GREATER_THAN(MAX_FRAME_COUNT + 1, gFramesWritten);
}

void test_uCxXmodemSendCli_WhenTheDataCallbackReadsShort_ThenTheTransferFails(void)
{
    gShortRead = true;
    TEST_ASSERT_LESS_THAN(0, send());
    TEST_ASSERT_FALSE(gQuit);
}
