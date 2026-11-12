/******************************************************************************

 @file dmm_priority_ble_zigbee_zed.c

 @brief Dual Mode Manager Global Priority for zigbee Stack and BLE StackI

 Group: WCS LPC
 Target Device: cc13xx_cc26xx

 ******************************************************************************
 
 Copyright (c) 2017-2024, Texas Instruments Incorporated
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

#include "dmm/dmm_policy.h"
#include <dmm_priority_ble_zigbee_zed.h>


/* BLE Activity */
typedef enum
{
    DMM_BLE_CONN_INITIATING = 0x3E8,
    DMM_BLE_ACTIVE_CONNECTION = 0x7D0,
    DMM_BLE_ADVERTISING = 0xBB8,
    DMM_BLE_SCANNING = 0xFA0,
    DMM_BLE_PERIODIC_SCANNING = 0x1388,
    DMM_BLE_PERIODIC_ADVERTISING = 0x1770,
} DMMStackActivityBLE;

/* Zigbee / Generic IEEE MAC Activity (shared enum — both use 802.15.4) */
typedef enum
{
    DMM_ZB_LINK_EST = 0x0001,
    DMM_ZB_TX_BEACON = 0x0002,
    DMM_ZB_DATA = 0x0003,
    DMM_ZB_SCAN = 0x0004,
    DMM_ZB_RXON = 0x0005,
    DMM_ZB_RX_BEACON = 0x0006,
} DMMStackActivityZB;

/* ACTIVITY_NUM for the Generic MAC matches Zigbee (same protocol) */
#define ACTIVITY_NUM_GMAC ACTIVITY_NUM_ZB


/* Global Priority Table: BLE connection is lower than Zigbee data */
StackActivity activityBLE_bleLzigbeeZedH[ACTIVITY_NUM_BLE*PRIORITY_NUM] =
{
    DMM_GLOBAL_PRIORITY(DMM_BLE_ACTIVE_CONNECTION, DMM_StackPNormal, 70),
    DMM_GLOBAL_PRIORITY(DMM_BLE_ACTIVE_CONNECTION, DMM_StackPHigh, 170),
    DMM_GLOBAL_PRIORITY(DMM_BLE_ACTIVE_CONNECTION, DMM_StackPUrgent, 250),

    DMM_GLOBAL_PRIORITY(DMM_BLE_CONN_INITIATING, DMM_StackPNormal, 70),
    DMM_GLOBAL_PRIORITY(DMM_BLE_CONN_INITIATING, DMM_StackPHigh, 195),
    DMM_GLOBAL_PRIORITY(DMM_BLE_CONN_INITIATING, DMM_StackPUrgent, 220),

    DMM_GLOBAL_PRIORITY(DMM_BLE_ADVERTISING, DMM_StackPNormal, 60),
    DMM_GLOBAL_PRIORITY(DMM_BLE_ADVERTISING, DMM_StackPHigh, 160),
    DMM_GLOBAL_PRIORITY(DMM_BLE_ADVERTISING, DMM_StackPUrgent, 210),

    DMM_GLOBAL_PRIORITY(DMM_BLE_SCANNING, DMM_StackPNormal, 60),
    DMM_GLOBAL_PRIORITY(DMM_BLE_SCANNING, DMM_StackPHigh, 160),
    DMM_GLOBAL_PRIORITY(DMM_BLE_SCANNING, DMM_StackPUrgent, 210),

    DMM_GLOBAL_PRIORITY(DMM_BLE_PERIODIC_SCANNING, DMM_StackPNormal, 80),
    DMM_GLOBAL_PRIORITY(DMM_BLE_PERIODIC_SCANNING, DMM_StackPHigh, 180),
    DMM_GLOBAL_PRIORITY(DMM_BLE_PERIODIC_SCANNING, DMM_StackPUrgent, 240),

    DMM_GLOBAL_PRIORITY(DMM_BLE_PERIODIC_ADVERTISING, DMM_StackPNormal, 65),
    DMM_GLOBAL_PRIORITY(DMM_BLE_PERIODIC_ADVERTISING, DMM_StackPHigh, 165),
    DMM_GLOBAL_PRIORITY(DMM_BLE_PERIODIC_ADVERTISING, DMM_StackPUrgent, 215),
};


StackActivity activityZB_bleLzigbeeZedH[ACTIVITY_NUM_ZB*PRIORITY_NUM] = /* Zigbee ZED */
{
    DMM_GLOBAL_PRIORITY(DMM_ZB_DATA, DMM_StackPNormal, 80),
    DMM_GLOBAL_PRIORITY(DMM_ZB_DATA, DMM_StackPHigh, 180),
    DMM_GLOBAL_PRIORITY(DMM_ZB_DATA, DMM_StackPUrgent, 240),

    DMM_GLOBAL_PRIORITY(DMM_ZB_LINK_EST, DMM_StackPNormal, 100),
    DMM_GLOBAL_PRIORITY(DMM_ZB_LINK_EST, DMM_StackPHigh, 195),
    DMM_GLOBAL_PRIORITY(DMM_ZB_LINK_EST, DMM_StackPUrgent, 230),

    DMM_GLOBAL_PRIORITY(DMM_ZB_TX_BEACON, DMM_StackPNormal, 90),
    DMM_GLOBAL_PRIORITY(DMM_ZB_TX_BEACON, DMM_StackPHigh, 190),
    DMM_GLOBAL_PRIORITY(DMM_ZB_TX_BEACON, DMM_StackPUrgent, 240),

    DMM_GLOBAL_PRIORITY(DMM_ZB_RX_BEACON, DMM_StackPNormal, 90),
    DMM_GLOBAL_PRIORITY(DMM_ZB_RX_BEACON, DMM_StackPHigh, 190),
    DMM_GLOBAL_PRIORITY(DMM_ZB_RX_BEACON, DMM_StackPUrgent, 240),

    DMM_GLOBAL_PRIORITY(DMM_ZB_SCAN, DMM_StackPNormal, 50),
    DMM_GLOBAL_PRIORITY(DMM_ZB_SCAN, DMM_StackPHigh, 190),
    DMM_GLOBAL_PRIORITY(DMM_ZB_SCAN, DMM_StackPUrgent, 215),

    DMM_GLOBAL_PRIORITY(DMM_ZB_RXON, DMM_StackPNormal, 80),
    DMM_GLOBAL_PRIORITY(DMM_ZB_RXON, DMM_StackPHigh, 80),
    DMM_GLOBAL_PRIORITY(DMM_ZB_RXON, DMM_StackPUrgent, 80),
};

/* Generic IEEE MAC uses the same 802.15.4 activities as Zigbee ZED. */
StackActivity activityGMAC_bleLzigbeeZedH[ACTIVITY_NUM_GMAC*PRIORITY_NUM] =
{
    DMM_GLOBAL_PRIORITY(DMM_ZB_DATA, DMM_StackPNormal, 80),
    DMM_GLOBAL_PRIORITY(DMM_ZB_DATA, DMM_StackPHigh, 180),
    DMM_GLOBAL_PRIORITY(DMM_ZB_DATA, DMM_StackPUrgent, 240),

    DMM_GLOBAL_PRIORITY(DMM_ZB_LINK_EST, DMM_StackPNormal, 100),
    DMM_GLOBAL_PRIORITY(DMM_ZB_LINK_EST, DMM_StackPHigh, 195),
    DMM_GLOBAL_PRIORITY(DMM_ZB_LINK_EST, DMM_StackPUrgent, 230),

    DMM_GLOBAL_PRIORITY(DMM_ZB_TX_BEACON, DMM_StackPNormal, 90),
    DMM_GLOBAL_PRIORITY(DMM_ZB_TX_BEACON, DMM_StackPHigh, 190),
    DMM_GLOBAL_PRIORITY(DMM_ZB_TX_BEACON, DMM_StackPUrgent, 240),

    DMM_GLOBAL_PRIORITY(DMM_ZB_RX_BEACON, DMM_StackPNormal, 90),
    DMM_GLOBAL_PRIORITY(DMM_ZB_RX_BEACON, DMM_StackPHigh, 190),
    DMM_GLOBAL_PRIORITY(DMM_ZB_RX_BEACON, DMM_StackPUrgent, 240),

    DMM_GLOBAL_PRIORITY(DMM_ZB_SCAN, DMM_StackPNormal, 50),
    DMM_GLOBAL_PRIORITY(DMM_ZB_SCAN, DMM_StackPHigh, 190),
    DMM_GLOBAL_PRIORITY(DMM_ZB_SCAN, DMM_StackPUrgent, 215),

    DMM_GLOBAL_PRIORITY(DMM_ZB_RXON, DMM_StackPNormal, 80),
    DMM_GLOBAL_PRIORITY(DMM_ZB_RXON, DMM_StackPHigh, 80),
    DMM_GLOBAL_PRIORITY(DMM_ZB_RXON, DMM_StackPUrgent, 80),
};

/* The order of stacks in the global table must match the policy table. */
GlobalTable globalPriorityTable_bleZigbeeZed[DMMPOLICY_NUM_STACKS] =
{
    {
        .globalTableArray =  activityBLE_bleLzigbeeZedH,
        .tableSize = (uint8_t)(ACTIVITY_NUM_BLE*PRIORITY_NUM),
        .stackRole = DMMPolicy_StackRole_BlePeripheral,
    },
    {
        .globalTableArray =  activityZB_bleLzigbeeZedH,
        .tableSize = (uint8_t)(ACTIVITY_NUM_ZB*PRIORITY_NUM),
        .stackRole = DMMPolicy_StackRole_ZigbeeEndDevice,
    },
    {
        /* Generic IEEE MAC — second 802.15.4 client for Dual PAN */
        .globalTableArray = activityGMAC_bleLzigbeeZedH,
        .tableSize = (uint8_t)(ACTIVITY_NUM_GMAC*PRIORITY_NUM),
        .stackRole = DMMPolicy_StackRole_ZigbeeCoordinator,
    },
};

