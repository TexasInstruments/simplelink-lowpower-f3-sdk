/******************************************************************************

 @file  ieee_mac_generic.h

 @brief Generic IEEE 802.15.4 MAC task — Dual PAN smoke-test client.

        Registers a second IEEE 802.15.4 RCL client with the DMM scheduler,
        enables Dual PAN mode, and submits a continuous Rx/Tx command on a
        second channel / PAN so that the DP path can be exercised on hardware.

        Build this file only when USE_DMM_DUAL_PAN is defined.

 Group: WCS LPC
 $Target Device: CC2755P10 $

 ******************************************************************************
 $License: TI_TEXT 2025 $
 *****************************************************************************/

#ifndef ieee_mac_generic_h__include
#define ieee_mac_generic_h__include

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initialise and start the Generic IEEE MAC Dual PAN task.
 *
 * Creates a FreeRTOS task that:
 *   1. Opens an RCL client via DMMSch_RCL_open.
 *   2. Registers with DMM as ZigbeeCoordinator / Id_Custom1.
 *   3. Calls DMMSch_setDualPANModeOn.
 *   4. Submits a RCL_CmdIeeeRxTx on GMAC_CHANNEL (default ch 20, 0xBEEF PAN).
 *
 * Call once from main(), after DMMSch_init() and before vTaskStartScheduler().
 */
void IEEE_Mac_Generic_init(void);

#ifdef __cplusplus
}
#endif

#endif /* ieee_mac_generic_h__include */
