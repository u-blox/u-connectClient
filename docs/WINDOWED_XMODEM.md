# Windowed XMODEM

Bootloaders that support it have a `w` command in their command line interface (CLI), entered
with AT+USYBL. It starts a windowed XMODEM-1K transfer, which can make a firmware update
considerably faster than plain XMODEM: in our measurements at 921600 baud, a 634 KB image took
8.3 s instead of 18.0 s.

Plain XMODEM (`x`) waits for the ACK of each frame before it sends the next one, so each frame
also costs the round trip through the host's USB UART. With `w`, the host may have several
frames unacknowledged.

It is a custom protocol: it borrows the window and the numbered replies from WXMODEM
([P. Boswell, 1986](https://wiki.synchro.net/ref:xmodem#windowed_xmodem_wxmodem)), but is not
compatible with it.

## Using it

Build with `U_CX_XMODEM_WINDOW_SUPPORT=1` and call `uCxXmodemSendCli()` after AT+USYBL, see
`examples/fw_upgrade_example.c`. It uses `w` with the window the bootloader reports, and falls
back to `x` when the bootloader replies `ERROR` to `w`. Then it restarts the module with `q`.

Frames are resent from the data callback, so the callback must be able to return data from an
earlier offset again, e.g. with `fseek()`.

## Window

RTS/CTS may not be connected, so the window is the only flow control: the frames the host may
have unacknowledged must fit in what the bootloader receives while the CPU is blocked writing
flash. The bootloader chooses the window from its receive buffer:

    window = min((receive size - 256) / 1029, 127)

1029 bytes is one frame on the wire, 256 bytes is a margin for noise. The bootloader refuses
`w` with `ERROR` if the window is smaller than 2.

## Start

    host:        w<CR>
    bootloader:  w<CR><LF>W<window><CR><LF>C

`W<window>` is the window in decimal, e.g. `W15`. The bootloader then sends `C` every 0.5 s
until the first frame arrives, as for `x`.

## Frames

Frames are the XMODEM-1K frames of `x`, nothing is escaped:

    STX <n> <0xFF - n> <1024 data bytes> <CRC-16 high> <CRC-16 low>

`n` starts at 1 and wraps from 255 to 0. The CRC is the XMODEM CRC-16 (polynomial 0x1021,
initial value 0) of the data. The last frame is padded.

## Replies

ACK and NAK are followed by a frame number and its complement. CAN is a single byte.

| Reply | Meaning |
|---|---|
| `ACK <n> <0xFF - n>` | All frames up to `n` are received. |
| `NAK <n> <0xFF - n>` | Frame `n` is expected. The host resends from frame `n`. |
| `ACK <last + 1> <0xFF - (last + 1)>` | Reply to EOT. No frame is acknowledged with this number. |
| `CAN` | The bootloader gives up. |

The bootloader acknowledges each frame. A frame is acknowledged once it is removed from the
receive buffer, before it is written to flash, except the last frame, which is written first.

## Receiver rules

- **Expected frame, valid:** acknowledged with `ACK n`.
- **Older frame, valid:** the host resent a frame whose ACK it missed. Dropped, and answered
  with the ACK of the last received frame. A frame is older if it is up to 127 frames behind.
- **Other frames, a bad CRC or garbage between frames:** `NAK` with the expected frame. Only one
  NAK is sent: the frames already on their way are dropped silently, until the expected frame
  arrives. If it arrives bad again, it is NAKed again.
- **Header check:** if the byte after `STX <n>` is not `0xFF - n`, it is not a frame header. The
  bootloader looks for the next `STX` instead of reading 1 KiB.
- **Retries:** after 9 NAKs without a received frame, the 10th error is answered with `CAN`
  instead and the transfer ends.
- **Write error:** a frame is acknowledged before it is written, so a write error is reported
  with `CAN CAN`.
- **EOT:** the remaining data is written and the image size checked, then EOT is acknowledged,
  or answered with `CAN`.
- **CAN from the host:** ends the transfer.
- **EOT or CAN after a NAK:** held, since they may be data of a dropped frame. While the host
  resends, the line stays busy and they are dropped. Once the line has been idle for 20 ms, a
  held EOT is handled as EOT and a held CAN as a cancel: the host sends EOT and CAN only after
  it has waited for replies.
- **Timeout:** 15 s without data ends the transfer.

After the transfer, the bootloader verifies the image and prints `OK` or `ERROR` and the
prompt, as for `x`.

## Sender rules

These are the rules of `uCxXmodemSendCli()` in `src/u_cx_xmodem.c`.

- Send the first frame alone and wait for its ACK. It selects the slot, which may be erased
  first.
- Then keep up to `window` frames unacknowledged. A window above 127 is used as 127.
- The data callback must return the full length asked for; a short read fails the transfer.
- On `ACK n` for an unacknowledged frame: the frames up to `n` are done. Ignore other ACKs, they
  are replies to resent frames.
- On `NAK n`: the frames before `n` are done. Resend from frame `n`.
- On a timeout (3 s; 30 s for the first frame): resend from the oldest unacknowledged frame.
- Give up with `CAN CAN CAN` on the 10th NAK or timeout in a row, after 9 resends. An ACK, or a
  NAK that acknowledges frames, starts the count again.
- Send EOT only when all frames are acknowledged, and wait for `ACK <last + 1>`. Ignore other
  replies.
- A single `CAN` ends the transfer, since the bootloader sends one in some cases. A `CAN` right
  after a broken ACK or NAK is taken as its frame number instead. This makes the sender less
  tolerant of noise on the line than plain XMODEM, which waits for two.

Bytes other than ACK, NAK and CAN, e.g. the `C` sent before the first frame, are skipped.

## Example

Window 3, frame 5 has a bad CRC:

    host                         bootloader
    1 ->
                                 <- ACK 1
    2 -> 3 -> 4 ->
                                 <- ACK 2
    5 (bad CRC) ->
                                 <- ACK 3
    6 ->                         <- ACK 4
                                 <- NAK 5
    7 ->                         (6, 7 dropped)
    5 -> 6 -> 7 ->
                                 <- ACK 5
                                 <- ACK 6
                                 <- ACK 7
    EOT ->
                                 <- ACK 8
                                 OK
