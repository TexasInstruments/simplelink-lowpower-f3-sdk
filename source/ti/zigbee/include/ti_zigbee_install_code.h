#ifndef TI_ZIGBEE_INSTALL_CODE_H
#define TI_ZIGBEE_INSTALL_CODE_H

#include "zboss_api.h"
#include <ti/log/Log.h>

#if TI_ZIGBEE_ENABLE_INSTALL_CODE

/* Default install code for development/testing.
 * Format: "[ic_hex_lowercase] [4-char-crc]" (space separator before CRC).
 * ZB_IC_TYPE_64 = 8 bytes IC + 2 bytes CRC.
 * Change this single define to update all examples at once. */
#define TI_ZIGBEE_DEFAULT_INSTALL_CODE  "966b9f3ef98ae605 9708"

/* Default IEEE address of the ZED that will join using the install code.
 * Read the actual address from ZED startup logs:
 *   [SWITCH] IEEE: XX:XX:XX:XX:XX:XX:XX:XX  (printed big-endian)
 * Store here in little-endian (byte[0] = LSB, reverse of log output).
 * Update this before building the TC app for your specific ZED. */
#define TI_ZIGBEE_DEFAULT_IC_ED_ADDR  {0x08, 0xc3, 0x71, 0x36, 0x00, 0x4b, 0x12, 0x00}

#ifdef ZB_COORDINATOR_ROLE

static inline void ti_zigbee_ic_add_cb(zb_ret_t status)
{
  if (status == RET_OK)
  {
    Log_printf(LogModule_Zigbee_App, Log_INFO, "[IC] registered for ZED: OK");
  }
  else
  {
    Log_printf(LogModule_Zigbee_App, Log_WARNING,
               "[IC] registration FAILED: status=%d", (int)status);
  }
}

static inline void ti_zigbee_ic_register_ed(void)
{
  static char installcode[] = TI_ZIGBEE_DEFAULT_INSTALL_CODE;
  static zb_ieee_addr_t ed_addr = TI_ZIGBEE_DEFAULT_IC_ED_ADDR;
  zb_secur_ic_str_add(ed_addr, installcode, ti_zigbee_ic_add_cb);
}

#else /* ZED / ZR (non-coordinator) */

static inline void ti_zigbee_ic_set_own(void)
{
  static char ic_str[] = TI_ZIGBEE_DEFAULT_INSTALL_CODE;
  zb_ret_t ret = zb_secur_ic_str_set(ic_str);
  if (ret == RET_OK)
  {
    Log_printf(LogModule_Zigbee_App, Log_INFO, "[IC] set: OK");
  }
  else
  {
    Log_printf(LogModule_Zigbee_App, Log_WARNING,
               "[IC] set FAILED: ret=0x%x", (unsigned)ret);
  }
}

#endif /* ZB_COORDINATOR_ROLE */

#endif /* TI_ZIGBEE_ENABLE_INSTALL_CODE */
#endif /* TI_ZIGBEE_INSTALL_CODE_H */
