/******************************************************************************
 Group: CMCU LPRF
 Target Device: cc23xx

 ******************************************************************************
 
 Copyright (c) 2024-2026, Texas Instruments Incorporated
 All rights reserved.

 Redistribution and use in source and binary forms, with or without
 modification, are permitted provided that the following conditions
 are met:

 *  Redistributions of source code must retain the above copyright
    notice, this list of conditions and the following disclaimer.

 *  Redistributions in binary form must reproduce the above copyright
    notice, this list of conditions and the following disclaimer in the
    documentation and/or other materials provided with the distribution.

 *  Neither the name of Texas Instruments Incorporated nor the names of
    its contributors may be used to endorse or promote products derived
    from this software without specific prior written permission.

 THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

 ******************************************************************************
 
 
 *****************************************************************************/

/* ncp_soc.c - Zigbee NCP example application (TI CC27xx)
 *
 * Adds vendor-specific commands on top of the NCP firmware library. The NCP
 * firmware itself (zb_ncp_fw_main) ships as part of libzb_r23_ncp_soc.
 */
#define ZB_TRACE_FILE_ID 40200

#include <ti/log/Log.h>

#include "ti_zigbee_config.h"
#include "zboss_api.h"
#include "zb_led_button.h"
#include "ncp/ncp_common_api.h"
#include "ncp/ncp_dev_api.h"

/* The host chooses the Zigbee role at run time,
 * so the largest role (coordinator) is used for the pool sizes. */
#ifdef ZB_CONFIGURABLE_MEM
#define ZB_CONFIG_ROLE_ZC
#include "zb_mem_config_lprf3.h"
#endif

/* ---- Vendor-specific command set ---- */
#define NCP_APP_LED                  1U

/* Request payload: 1 byte command */
#define NCP_APP_CMD_LED_OFF          0U
#define NCP_APP_CMD_LED_ON           1U
#define NCP_APP_CMD_LED_TOGGLE       2U
#define NCP_APP_CMD_IND_ENABLE       3U   /* host asks for periodic indications */

#define NCP_APP_REQ_LEN             1U
#define NCP_APP_RSP_LEN             1U
#define NCP_APP_IND_LEN             1U
#define NCP_APP_IND_PERIOD          (ZB_TIME_ONE_SECOND * 3U)

static zb_uint8_t s_led_state;
static zb_bool_t  s_ind_enabled;

extern void zb_ncp_fw_main(void);        /* NCP firmware, from the library */

static void ncp_app_send_indication(zb_uint8_t buf, zb_uint16_t led)
{
  zb_uint8_t *ind = zb_buf_initial_alloc(buf, NCP_APP_IND_LEN);

  *ind = (zb_uint8_t)led;
  zb_ncp_custom_indication(buf);                 /* frees buf */
}

static void ncp_app_indication_alarm(zb_uint8_t led)
{
  (void)zb_buf_get_out_delayed_ext(ncp_app_send_indication, led, 0);
  ZB_SCHEDULE_APP_ALARM(ncp_app_indication_alarm, led, NCP_APP_IND_PERIOD);
}

static void ncp_app_apply_led(void)
{
  if (s_led_state != 0U) { zb_osif_led_on(NCP_APP_LED); }
  else                   { zb_osif_led_off(NCP_APP_LED); }
}

/* Runs in the ZBOSS thread, after the stack has started. */
static zb_uint16_t ncp_app_req_handler(zb_uint8_t buf)
{
  zb_uint8_t tsn = *ZB_BUF_GET_PARAM(buf, zb_uint8_t);
  zb_uint8_t *cmd = (zb_uint8_t *)zb_buf_begin(buf);
  zb_uint8_t rsp_buf = zb_buf_get(ZB_FALSE, NCP_APP_RSP_LEN);
  ncp_hl_custom_resp_t *rsp_args;
  zb_uint8_t *rsp_data;

  if (rsp_buf == ZB_BUF_INVALID)
  {
    return 0;
  }

  rsp_data = zb_buf_initial_alloc(rsp_buf, NCP_APP_RSP_LEN);
  rsp_args = ZB_BUF_GET_PARAM(rsp_buf, ncp_hl_custom_resp_t);
  rsp_args->tsn = tsn;
  rsp_args->status = RET_OK;

  if (zb_buf_len(buf) != NCP_APP_REQ_LEN)
  {
    rsp_args->status = RET_ERROR;
  }
  else
  {
    switch (*cmd)
    {
      case NCP_APP_CMD_LED_OFF:    s_led_state = 0U;  ncp_app_apply_led(); break;
      case NCP_APP_CMD_LED_ON:     s_led_state = 1U;  ncp_app_apply_led(); break;
      case NCP_APP_CMD_LED_TOGGLE: s_led_state ^= 1U; ncp_app_apply_led(); break;
      case NCP_APP_CMD_IND_ENABLE:
        if (!s_ind_enabled)
        {
          s_ind_enabled = ZB_TRUE;
          /* Valid here: the scheduler is running. */
           ZB_SCHEDULE_APP_ALARM(ncp_app_indication_alarm, NCP_APP_LED, NCP_APP_IND_PERIOD);
        }
        break;
      default:
        rsp_args->status = RET_ERROR;
        break;
    }
  }

  *rsp_data = s_led_state;
  (void)zb_ncp_custom_response(rsp_buf);         /* frees rsp_buf */

  return NCP_RET_LATER;                          /* response already sent */
}

/* Application entry point, run by the application thread in ti_f3_main.c. */
NCP_APP_MAIN()
{
  ARGV_UNUSED;

  /* Only state outside the ZBOSS globals may be touched before the stack starts*/
  zb_osif_led_button_init();
  zb_ncp_custom_register_request_cb(ncp_app_req_handler);

  zb_ncp_fw_main();                              /* does not return */

  MAIN_RETURN(0);
}