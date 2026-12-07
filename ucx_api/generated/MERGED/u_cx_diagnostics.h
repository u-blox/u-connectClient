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
#ifndef _U_CX_DIAGNOSTICS_H_
#define _U_CX_DIAGNOSTICS_H_

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "u_cx_types.h"
#include "u_cx.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* ------------------------------------------------------------
 * RESPONSES
 * ---------------------------------------------------------- */


/* ------------------------------------------------------------
 * PUBLIC FUNCTIONS
 * ---------------------------------------------------------- */

/**
 * Sends a ping command to a destination address every second, repeating it (count) times.
 * 
 * Output AT command:
 * > AT+UDGP=<destination>
 *
 * @param[in]  puCxHandle:  uCX API handle
 * @param      destination: Destination host to send a ping call to in the form of an IPv4 address (i.e. 192.168.1.10)
 *                          or hostname (i.e. www.u-blox.com).
 * @return                  0 on success, negative value on error.
 */
int32_t uCxDiagnosticsPing1(uCxHandle_t * puCxHandle, const char * destination);

/**
 * Sends a ping command to a destination address every second, repeating it (count) times.
 * 
 * Output AT command:
 * > AT+UDGP=<destination>,<count>
 *
 * @param[in]  puCxHandle:  uCX API handle
 * @param      destination: Destination host to send a ping call to in the form of an IPv4 address (i.e. 192.168.1.10)
 *                          or hostname (i.e. www.u-blox.com).
 * @param      count:       The number of pings (or packets) that will be transmitted. 0 means ping continuously.
 * @return                  0 on success, negative value on error.
 */
int32_t uCxDiagnosticsPing2(uCxHandle_t * puCxHandle, const char * destination, int32_t count);

/**
 * This command will stop any ping in progress.
 * 
 * 
 * Notes:
 * The command is asynchronous, and the ping will not be interrupted immediately, but right after the next ping packet has
 * a response, which might take a few seconds if the packet response times out. This command always returns OK and does
 * nothing if there is no ping in progress.
 * 
 * Output AT command:
 * > AT+UDGSP
 *
 * @param[in]  puCxHandle: uCX API handle
 * @return                 0 on success, negative value on error.
 */
int32_t uCxDiagnosticsPingStop(uCxHandle_t * puCxHandle);

/**
 * Start/stop IPERF 2 server/client
 * 
 * Notes:
 * - The peer must run iperf 2; iperf 3 is not compatible.
 * - Supported: TCP client, TCP server and UDP server. Up to 4 streams can run at the same time.
 * - Not supported: UDP client and bidirectional tests. Starting them returns ERROR. Peer options that need a connection
 * back from the module, such as -d and -r, are not supported either.
 * - Servers listen on IPv4 only. A server handles one client connection or one UDP stream, then stops.
 * - The UDP server does not measure lost datagrams, out-of-order datagrams or jitter, and reports them as zero.
 * - +UEDGIC is sent when each stream ends. KBytes are 1024 bytes and Kbits/s are 1000 bits/s. There are no interval
 * reports.
 * - Stop ends all running streams.
 * 
 * Output AT command:
 * > AT+UDGI=<iperf_action>,<protocol_type>
 *
 * @param[in]  puCxHandle:    uCX API handle
 * @param      iperf_action:  Action
 * @param      protocol_type: IP protocol
 * @return                    0 on success, negative value on error.
 */
int32_t uCxDiagnosticsIperf2(uCxHandle_t * puCxHandle, uDiagIperfAction_t iperf_action, uDiagProtocolType_t protocol_type);

/**
 * Start/stop IPERF 2 server/client
 * 
 * Notes:
 * - The peer must run iperf 2; iperf 3 is not compatible.
 * - Supported: TCP client, TCP server and UDP server. Up to 4 streams can run at the same time.
 * - Not supported: UDP client and bidirectional tests. Starting them returns ERROR. Peer options that need a connection
 * back from the module, such as -d and -r, are not supported either.
 * - Servers listen on IPv4 only. A server handles one client connection or one UDP stream, then stops.
 * - The UDP server does not measure lost datagrams, out-of-order datagrams or jitter, and reports them as zero.
 * - +UEDGIC is sent when each stream ends. KBytes are 1024 bytes and Kbits/s are 1000 bits/s. There are no interval
 * reports.
 * - Stop ends all running streams.
 * 
 * Output AT command:
 * > AT+UDGI=<iperf_action>,<protocol_type>,<role>,<port>,<report_interval>
 *
 * @param[in]  puCxHandle:      uCX API handle
 * @param      iperf_action:    Action
 * @param      protocol_type:   IP protocol
 * @param      role:            Role
 * @param      port:            Port. 0 selects 5001.
 * @param      report_interval: Interval reports are not supported, ignored.
 * @return                      0 on success, negative value on error.
 */
int32_t uCxDiagnosticsIperf5(uCxHandle_t * puCxHandle, uDiagIperfAction_t iperf_action, uDiagProtocolType_t protocol_type, uDiagRole_t role, int32_t port, int32_t report_interval);

/**
 * Start/stop IPERF 2 server/client
 * 
 * Notes:
 * - The peer must run iperf 2; iperf 3 is not compatible.
 * - Supported: TCP client, TCP server and UDP server. Up to 4 streams can run at the same time.
 * - Not supported: UDP client and bidirectional tests. Starting them returns ERROR. Peer options that need a connection
 * back from the module, such as -d and -r, are not supported either.
 * - Servers listen on IPv4 only. A server handles one client connection or one UDP stream, then stops.
 * - The UDP server does not measure lost datagrams, out-of-order datagrams or jitter, and reports them as zero.
 * - +UEDGIC is sent when each stream ends. KBytes are 1024 bytes and Kbits/s are 1000 bits/s. There are no interval
 * reports.
 * - Stop ends all running streams.
 * 
 * Output AT command:
 * > AT+UDGI=<iperf_action>,<protocol_type>,<role>,<port>,<report_interval>,<time_boundary>,<ip_addr>
 *
 * @param[in]  puCxHandle:      uCX API handle
 * @param      iperf_action:    Action
 * @param      protocol_type:   IP protocol
 * @param      role:            Role
 * @param      port:            Port. 0 selects 5001.
 * @param      report_interval: Interval reports are not supported, ignored.
 * @param      time_boundary:   Test time in seconds, 0 for 10 seconds. Client only. Ignored if role is server
 * @param      ip_addr:         IP address to connect to. Client only. Ignored if role is server
 * @return                      0 on success, negative value on error.
 */
int32_t uCxDiagnosticsIperf7(uCxHandle_t * puCxHandle, uDiagIperfAction_t iperf_action, uDiagProtocolType_t protocol_type, uDiagRole_t role, int32_t port, int32_t report_interval, int32_t time_boundary, uSockIpAddress_t * ip_addr);

/**
 * Start/stop IPERF 2 server/client
 * 
 * Notes:
 * - The peer must run iperf 2; iperf 3 is not compatible.
 * - Supported: TCP client, TCP server and UDP server. Up to 4 streams can run at the same time.
 * - Not supported: UDP client and bidirectional tests. Starting them returns ERROR. Peer options that need a connection
 * back from the module, such as -d and -r, are not supported either.
 * - Servers listen on IPv4 only. A server handles one client connection or one UDP stream, then stops.
 * - The UDP server does not measure lost datagrams, out-of-order datagrams or jitter, and reports them as zero.
 * - +UEDGIC is sent when each stream ends. KBytes are 1024 bytes and Kbits/s are 1000 bits/s. There are no interval
 * reports.
 * - Stop ends all running streams.
 * 
 * Output AT command:
 * > AT+UDGI=<iperf_action>,<protocol_type>,<role>,<port>,<report_interval>,<time_boundary>,<ip_addr>,<length>
 *
 * @param[in]  puCxHandle:      uCX API handle
 * @param      iperf_action:    Action
 * @param      protocol_type:   IP protocol
 * @param      role:            Role
 * @param      port:            Port. 0 selects 5001.
 * @param      report_interval: Interval reports are not supported, ignored.
 * @param      time_boundary:   Test time in seconds, 0 for 10 seconds. Client only. Ignored if role is server
 * @param      ip_addr:         IP address to connect to. Client only. Ignored if role is server
 * @param      length:          Size of packets.
 * @return                      0 on success, negative value on error.
 */
int32_t uCxDiagnosticsIperf8(uCxHandle_t * puCxHandle, uDiagIperfAction_t iperf_action, uDiagProtocolType_t protocol_type, uDiagRole_t role, int32_t port, int32_t report_interval, int32_t time_boundary, uSockIpAddress_t * ip_addr, int32_t length);

/**
 * Start/stop IPERF 2 server/client
 * 
 * Notes:
 * - The peer must run iperf 2; iperf 3 is not compatible.
 * - Supported: TCP client, TCP server and UDP server. Up to 4 streams can run at the same time.
 * - Not supported: UDP client and bidirectional tests. Starting them returns ERROR. Peer options that need a connection
 * back from the module, such as -d and -r, are not supported either.
 * - Servers listen on IPv4 only. A server handles one client connection or one UDP stream, then stops.
 * - The UDP server does not measure lost datagrams, out-of-order datagrams or jitter, and reports them as zero.
 * - +UEDGIC is sent when each stream ends. KBytes are 1024 bytes and Kbits/s are 1000 bits/s. There are no interval
 * reports.
 * - Stop ends all running streams.
 * 
 * Output AT command:
 * > AT+UDGI=<iperf_action>,<protocol_type>,<role>,<port>,<report_interval>,<time_boundary>,<ip_addr>,<length>,<bandwidth>
 *
 * @param[in]  puCxHandle:      uCX API handle
 * @param      iperf_action:    Action
 * @param      protocol_type:   IP protocol
 * @param      role:            Role
 * @param      port:            Port. 0 selects 5001.
 * @param      report_interval: Interval reports are not supported, ignored.
 * @param      time_boundary:   Test time in seconds, 0 for 10 seconds. Client only. Ignored if role is server
 * @param      ip_addr:         IP address to connect to. Client only. Ignored if role is server
 * @param      length:          Size of packets.
 * @param      bandwidth:       Bandwidth to be used for UDP. Not supported, ignored.
 * @return                      0 on success, negative value on error.
 */
int32_t uCxDiagnosticsIperf9(uCxHandle_t * puCxHandle, uDiagIperfAction_t iperf_action, uDiagProtocolType_t protocol_type, uDiagRole_t role, int32_t port, int32_t report_interval, int32_t time_boundary, uSockIpAddress_t * ip_addr, int32_t length, int32_t bandwidth);

/**
 * Start/stop IPERF 2 server/client
 * 
 * Notes:
 * - The peer must run iperf 2; iperf 3 is not compatible.
 * - Supported: TCP client, TCP server and UDP server. Up to 4 streams can run at the same time.
 * - Not supported: UDP client and bidirectional tests. Starting them returns ERROR. Peer options that need a connection
 * back from the module, such as -d and -r, are not supported either.
 * - Servers listen on IPv4 only. A server handles one client connection or one UDP stream, then stops.
 * - The UDP server does not measure lost datagrams, out-of-order datagrams or jitter, and reports them as zero.
 * - +UEDGIC is sent when each stream ends. KBytes are 1024 bytes and Kbits/s are 1000 bits/s. There are no interval
 * reports.
 * - Stop ends all running streams.
 * 
 * Output AT command:
 * > AT+UDGI=<iperf_action>,<protocol_type>,<role>,<port>,<report_interval>,<time_boundary>,<ip_addr>,<length>,<bandwidth>,
 * <bidirectional>
 *
 * @param[in]  puCxHandle:      uCX API handle
 * @param      iperf_action:    Action
 * @param      protocol_type:   IP protocol
 * @param      role:            Role
 * @param      port:            Port. 0 selects 5001.
 * @param      report_interval: Interval reports are not supported, ignored.
 * @param      time_boundary:   Test time in seconds, 0 for 10 seconds. Client only. Ignored if role is server
 * @param      ip_addr:         IP address to connect to. Client only. Ignored if role is server
 * @param      length:          Size of packets.
 * @param      bandwidth:       Bandwidth to be used for UDP. Not supported, ignored.
 * @param      bidirectional:   Bidirectional flag. Client only. Ignored if role is server
 * @return                      0 on success, negative value on error.
 */
int32_t uCxDiagnosticsIperf10(uCxHandle_t * puCxHandle, uDiagIperfAction_t iperf_action, uDiagProtocolType_t protocol_type, uDiagRole_t role, int32_t port, int32_t report_interval, int32_t time_boundary, uSockIpAddress_t * ip_addr, int32_t length, int32_t bandwidth, uDiagBidirectional_t bidirectional);

/**
 * Register PingComplete event callback
 * 
 * Event is sent out with a summary of the ping results after all packets are transmitted.
 *
 * @param[in]  puCxHandle: uCX API handle
 * @param      callback:   callback to register. Set to NULL to unregister.
 */
void uCxDiagnosticsRegisterPingComplete(uCxHandle_t * puCxHandle, uUEDGPC_t callback);

/**
 * Register PingResponse event callback
 * 
 * Event is sent out when a single ping has a result.
 *
 * @param[in]  puCxHandle: uCX API handle
 * @param      callback:   callback to register. Set to NULL to unregister.
 */
void uCxDiagnosticsRegisterPingResponse(uCxHandle_t * puCxHandle, uUEDGP_t callback);

/**
 * Register IperfOutput event callback
 * 
 * Event is sent out for all output string send by iperf tool
 *
 * @param[in]  puCxHandle: uCX API handle
 * @param      callback:   callback to register. Set to NULL to unregister.
 */
void uCxDiagnosticsRegisterIperfOutput(uCxHandle_t * puCxHandle, uUEDGI_t callback);

/**
 * Register IperfComplete event callback
 * 
 * Event is sent out with a summary of the results when an iperf client or server
 * stream ends.
 *
 * @param[in]  puCxHandle: uCX API handle
 * @param      callback:   callback to register. Set to NULL to unregister.
 */
void uCxDiagnosticsRegisterIperfComplete(uCxHandle_t * puCxHandle, uUEDGIC_t callback);


#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* _U_CX_DIAGNOSTICS_H_ */