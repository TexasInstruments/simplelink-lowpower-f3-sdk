/******************************************************************************

 @file  ieee_mac_generic.c

 @brief Generic IEEE 802.15.4 MAC task — Dual PAN smoke-test second stack.

        Minimal second IEEE 802.15.4 RCL client for Dual PAN hardware testing.
        Operates on a different channel and PAN ID than the Zigbee ZED stack so
        that the DPRx combined command covers two distinct networks.

        Channel / PAN configuration
        ---------------------------
        GMAC_CHANNEL   = 20  (freq 2450 MHz)   — distinct from Zigbee default ch 11
        GMAC_PAN_ID    = 0xBEEF                — arbitrary test PAN
        GMAC_SHORT_ADDR = 0x0001               — arbitrary device address

 Group: WCS LPC
 $Target Device: CC2755P10 $

 ******************************************************************************
 $License: TI_TEXT 2025 $
 *****************************************************************************/

#ifdef USE_DMM_DUAL_PAN

#include <string.h>
#include <stdint.h>

/* RTOS */
#include <FreeRTOS.h>
#include <task.h>

/* Log */
#include <ti/log/Log.h>

/* RCL */
#include <ti/drivers/RCL.h>
#include <ti/drivers/rcl/RCL_Buffer.h>
#include <ti/drivers/rcl/RCL_Command.h>
#include <ti/drivers/rcl/commands/ieee.h>

/* DMM */
#include <dmm_scheduler.h>
#include <dmm_policy.h>
#include <dual_pan_stub_dmm.h>

#include "ieee_mac_generic.h"

/* --------------------------------------------------------------------------
 * Configuration
 * -------------------------------------------------------------------------- */
#define GMAC_CHANNEL         20U
#define GMAC_PAN_ID          0xBEEFU
#define GMAC_SHORT_ADDR      0x0001U
#define GMAC_CHANNEL_FREQ    RCL_CMD_IEEE_CHANNEL_FREQUENCY(GMAC_CHANNEL)

#define GMAC_TASK_STACK_SIZE 1024U
#define GMAC_TASK_PRIORITY   1U

/* RX ring buffer — one packet deep is sufficient for smoke testing */
#define GMAC_RX_PKT_LEN    125U
#define GMAC_RX_PAD_BYTES    9U
#define GMAC_RX_BUF_WORDS  (((GMAC_RX_PKT_LEN + GMAC_RX_PAD_BYTES + 3U) & ~3U) / 4U)

/* --------------------------------------------------------------------------
 * Static state
 * -------------------------------------------------------------------------- */
static RCL_Client             gmacRCL_client;
static RCL_Handle             gmacHandle;

static RCL_CmdIeeeRxTx        gmacCmd;
static RCL_CmdIeee_RxAction   gmacRxAction;
static uint32_t               gmacRxBuffer[GMAC_RX_BUF_WORDS];

static StackType_t            gmacTaskStack[GMAC_TASK_STACK_SIZE];
static StaticTask_t           gmacTaskTCB;

/* LRF config provided by SysConfig (ti_radio_config.c). The Generic MAC
 * shares the same 2.4 GHz PHY as the Zigbee ZED on CC2755. */
extern const LRF_Config LRF_config;

/* --------------------------------------------------------------------------
 * Rx callback
 * -------------------------------------------------------------------------- */
static void gmacRxCallback(RCL_Command *cmd, LRF_Events lrfEvents,
                            RCL_Events rclEvents)
{
    (void)lrfEvents;

    if (rclEvents.value & RCL_EventRxEntryAvail.value)
    {
        /* Drain the Rx buffer and log each received frame length. */
        RCL_CmdIeeeRxTx *ieeeCmd = (RCL_CmdIeeeRxTx *)cmd;
        if (ieeeCmd->rxAction == NULL)
        {
            return;
        }

        List_List doneList;
        List_clearList(&doneList);

        RCL_Buffer_DataEntry *entry;
        while ((entry = RCL_MultiBuffer_RxEntry_get(
                    &ieeeCmd->rxAction->rxBuffers, &doneList)) != NULL)
        {
            Log_printf(LogModule_App, Log_INFO,
                       "GMAC Rx: %u bytes on PAN 0x%04X",
                       (unsigned)entry->length, (unsigned)GMAC_PAN_ID);
        }

        RCL_MultiBuffer *done;
        while ((done = RCL_MultiBuffer_get(&doneList)) != NULL)
        {
            RCL_MultiBuffer_put(&ieeeCmd->rxAction->rxBuffers, done);
        }
    }
}

/* --------------------------------------------------------------------------
 * Task body
 * -------------------------------------------------------------------------- */
static void gmacTaskFn(void *arg)
{
    (void)arg;

    /* Open the RCL client through the DMM scheduler so it is tracked. */
    gmacHandle = DMMSch_RCL_open(&gmacRCL_client, &LRF_config);
    if (gmacHandle == NULL)
    {
        Log_printf(LogModule_App, Log_ERROR, "GMAC: DMMSch_RCL_open failed");
        vTaskDelete(NULL);
        return;
    }

    /* Register with the DMM scheduler as a second IEEE stack. */
    DMMSch_registerClient(&gmacRCL_client,
                          DMMPolicy_StackRole_ZigbeeCoordinator,
                          DMMPolicy_Id_Custom1);

    /* Enable Dual PAN mode for this client. */
    dualPANStatus dpStatus = DMMSch_setDualPANModeOn(
        DMMPolicy_StackRole_ZigbeeCoordinator, 0);
    if (dpStatus != DUAL_PAN_ENABLED)
    {
        Log_printf(LogModule_App, Log_ERROR,
                   "GMAC: DMMSch_setDualPANModeOn failed (%d)", (int)dpStatus);
        vTaskDelete(NULL);
        return;
    }

    /* Set up the Rx action. */
    memset(&gmacRxAction, 0, sizeof(gmacRxAction));
    gmacRxAction.numPan = 1U;
    gmacRxAction.panConfig[0].localPanId   = GMAC_PAN_ID;
    gmacRxAction.panConfig[0].localShortAddr = GMAC_SHORT_ADDR;
    gmacRxAction.panConfig[0].autoAckMode  = RCL_CmdIeee_AutoAck_Off;

    /* Wire the Rx buffer. */
    memset(gmacRxBuffer, 0, sizeof(gmacRxBuffer));
    RCL_MultiBuffer *mb = (RCL_MultiBuffer *)gmacRxBuffer;
    List_clearList(&gmacRxAction.rxBuffers);
    RCL_MultiBuffer_put(&gmacRxAction.rxBuffers, mb);

    /* Build the combined RxTx command. */
    gmacCmd = RCL_CmdIeeeRxTx_DefaultRuntime();
    gmacCmd.rfFrequency              = GMAC_CHANNEL_FREQ;
    gmacCmd.rxAction                 = &gmacRxAction;
    gmacCmd.common.runtime.client    = gmacHandle;
    gmacCmd.common.runtime.callback  = gmacRxCallback;
    gmacCmd.common.runtime.rclCallbackMask.value =
        RCL_EventRxEntryAvail.value | RCL_EventLastCmdDone.value;

    /* Submit through the DMM scheduler — dpPreSubmit merges this into the
     * shared DPRx command the first time; subsequent calls are no-ops. */
    RCL_CommandStatus status =
        DMMSch_RCL_Command_submit(gmacHandle, (RCL_Command_Handle)&gmacCmd);

    Log_printf(LogModule_App, Log_INFO,
               "GMAC: RxTx submitted on ch %u PAN 0x%04X (status=%d)",
               (unsigned)GMAC_CHANNEL, (unsigned)GMAC_PAN_ID, (int)status);

    /* Idle — frames arrive via gmacRxCallback fired by handleRxPayload. */
    for (;;)
    {
        vTaskDelay(pdMS_TO_TICKS(10000U));
    }
}

/* --------------------------------------------------------------------------
 * Public init
 * -------------------------------------------------------------------------- */
void IEEE_Mac_Generic_init(void)
{
    xTaskCreateStatic(gmacTaskFn, "GMAC",
                      GMAC_TASK_STACK_SIZE, NULL,
                      GMAC_TASK_PRIORITY,
                      gmacTaskStack, &gmacTaskTCB);
}

#endif /* USE_DMM_DUAL_PAN */
