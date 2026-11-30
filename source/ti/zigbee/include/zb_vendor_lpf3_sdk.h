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

#ifndef ZB_VENDOR_LPF3_H
#define ZB_VENDOR_LPF3_H 1

#define DISABLE_AUTO_REBOOT_FOR_NSNG_CI
#define ZB_BDB_MODE
#define ZB_ZCL_ENABLE_DEFAULT_BASIC_PROCESSING
#define ZB_RANDOM_HARDWARE

#define ZB_MAC_INTERFACE_SINGLE
#define ZB_MAC_MONOLITHIC

#define ZB_DISTRIBUTED_SECURITY_ON

#define ZB_USE_SLEEP

#ifndef ZB_NCP_SOC_VENDOR
#define ZB_USE_BUTTONS
#endif // ZB_NCP_SOC_VENDOR

#define ZB_USEALIAS

#define ZB_SECURITY_INSTALLCODES
#define ZB_ALL_DEVICE_SUPPORT

#define ZB_CONFIGURABLE_RETRIES
#define ZB_CONFIGURABLE_MEM
#define ZB_CONFIGURABLE_MAC_PIB

#ifdef ZB_CONFIG_DEFAULT_KERNEL_DEFINITION

/* Default memory storage configuration - to be used if user does not include any of zb_mem_config_xxx.h */

#ifndef ZB_ED_ROLE
#define ZB_CONFIG_ROLE_ZC
#else
#define ZB_CONFIG_ROLE_ZED
#endif

#define ZB_CONFIG_OVERALL_NETWORK_SIZE 128

#define ZB_CONFIG_HIGH_TRAFFIC

#define ZB_CONFIG_APPLICATION_COMPLEX

#endif  /*  ZB_CONFIG_DEFAULT_KERNEL_DEFINITION */

/* ----------------- WWAH ---------------------- */
#define ZB_ZCL_SUPPORT_CLUSTER_WWAH
#define ZB_ZCL_ENABLE_WWAH_CLIENT
#define ZB_ZCL_ENABLE_WWAH_SERVER
#define ZB_APS_ENCRYPTION_PER_CLUSTER
#if (defined ZB_ZCL_SUPPORT_CLUSTER_WWAH && defined ZB_ZCL_ENABLE_WWAH_SERVER)
#define ZB_ENABLE_NWK_RETRANSMIT
#define ZB_BEACON_SURVEY
#define ZB_PARENT_CLASSIFICATION
#endif
/* ----------------- WWAH ---------------------- */

#define ZB_MAC_CONFIGURABLE_TX_POWER
#define ZB_OSIF_CONFIGURABLE_TX_POWER
#define ZB_BDB_ENABLE_FINDING_BINDING

#ifndef ZB_UART_BAUD_RATE
#define ZB_UART_BAUD_RATE 921600
#endif

#define ZB_MAC_DEFAULT_TX_POWER_24_GHZ        0

#define ZB_LITE_NO_ZB_DIRECT
#define ZB_DISABLE_ZBD_SUPPORT_ON_TC

#define TC_SWAPOUT

#define ZB_ENABLE_ZGP
#define ZB_APS_USER_PAYLOAD

#define ZB_ZCL_SUPPORT_CLUSTER_CUSTOM_CLUSTER

/* ZBOSS 5.x compatibility aliases — enum values renamed between ZBOSS 4.x and 5.x.
 * bdb_preinst_nwk.c (TI ZB_BDB_PREINST_NWK_JOINING feature) uses the old names.
 * Not for zboss_stable (R22) or zboss_r23 (ZBOSS_REV23_0): both still have these as
 * real enum values — applying the macro there would cause duplicate enum redefinition errors. */
#if !defined(ZBOSS_REV22) && !defined(ZBOSS_REV23_0)
#define ZB_BDB_INITIALIZATION              ZB_BDB_STEP_INITIALIZATION
#define BDB_COMM_SIGNAL_INIT_SECURE_REJOIN BDB_COMM_SIGNAL_INIT_START
#endif

#ifdef ZBOSS_REV22
/* zboss_stable (ZBOSS 4.x) uses zb_uint8_t for callback parameters.
 * This alias lets all shared source files compile against both stacks
 * without per-file #ifdef guards across 128+ callback signatures. */
typedef unsigned char zb_cb_param_t;
#endif

#ifndef ZBOSS_REV22
/* R22 behavior mode for Zigbee 3.0 certification (zboss_features / ZBOSS 5.x only).
 * Set to 1: zboss_use_r22_behavior() called — required for Zigbee 3.0 certification.
 * Set to 0 or undefined: stack runs in R23.2 native mode.
 * Can be overridden from compiler flags: -DTI_ZIGBEE_USE_R22_BEHAVIOR=1 */
#define TI_ZIGBEE_USE_R22_BEHAVIOR           0

/* Disable the BDB 3.1 24-hour TC connectivity check (§7.3).
 * Set to 1: check disabled — required when network includes sleepy ZEDs.
 * Set to 0: check enabled — only if ALL devices are always-on (RX_ON_WHEN_IDLE=TRUE).
 * Can be overridden from compiler flags: -DTI_ZIGBEE_DISABLE_TC_CONNECTIVITY_CHECK=0 */
#define TI_ZIGBEE_DISABLE_TC_CONNECTIVITY_CHECK  1

/* Enable install code security testing (ZBOSS 5.x BDB 3.1 secure join).
 * Set to 1: ZB_INSTALL_CODE_REQUIRED + auto-switch to high security after 180s.
 *   - ZED (on_off_switch) calls zb_secur_ic_str_set() before joining.
 *   - TC (on_off_light) calls zb_secur_ic_str_add() to register the ZED's IC.
 *   - Update g_ed_addr in on_off_light.c with the ZED's actual IEEE address.
 * Set to 0: development mode — any device joins freely (IC not required).
 * Can be overridden from compiler flags: -DTI_ZIGBEE_ENABLE_INSTALL_CODE=1 */
#define TI_ZIGBEE_ENABLE_INSTALL_CODE  0
#endif /* !ZBOSS_REV22 */

#endif /* ZB_VENDOR_LPF3_H */
