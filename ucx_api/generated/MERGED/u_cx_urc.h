/* Merged from NORA-W36X, NORA-B26X, NORA-B26X-THREAD by ucx_api/merge_api.py; do not edit. */
/*
* This file was automatically generated using csnake v0.3.5.
*
* This file should not be edited directly, any changes will be
* overwritten next time the script is run.
*
* Source code for csnake is available at:
* https://gitlab.com/andrejr/csnake
*
* csnake is also available on PyPI, at :
* https://pypi.org/project/csnake
*/
#ifndef _U_CX_URC_H_
#define _U_CX_URC_H_

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include "u_cx.h"

/* ------------------------------------------------------------
 * PUBLIC FUNCTIONS
 * ---------------------------------------------------------- */

int32_t uCxUrcParse(uCxHandle_t * puCxHandle, const char * pUrcName, char * pParams, size_t paramsLength, const uint8_t * pBinaryData, size_t binaryDataLen);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* _U_CX_URC_H_ */