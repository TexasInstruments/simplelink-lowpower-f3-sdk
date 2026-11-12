#ifndef ZB_VENDOR_LPF3_NCP_H
#define ZB_VENDOR_LPF3_NCP_H 1

#include "zb_vendor_lpf3_sdk.h"

/* The NCP firmware has no application logic on the buttons: do not use them for the stack. */
#undef ZB_USE_BUTTONS

#define NCP_MODE
#define NCP_STACK_VERSION (ZBOSS_MAJOR << 24u)
#ifndef NCP_FW_VERSION
#define NCP_FW_VERSION 0x1234
#define NCP_PROTOCOL_VERSION 0
#endif

#define ZB_NCP_TRANSPORT_TYPE_SERIAL
#define ZB_NCP_USE_OSIF_RX_BUFFER
#define ZB_HAVE_SERIAL
#define ZB_NVRAM_ENABLE_DIRECT_API
#ifndef ZB_UART_BAUD_RATE
#define ZB_UART_BAUD_RATE 115200
#endif
#endif
