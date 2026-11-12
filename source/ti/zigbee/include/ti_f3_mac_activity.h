/******************************************************************************
 Group: CMCU LPRF
 $Target Device: DEVICES $

 ******************************************************************************
 $License: BSD3 2024 $
 ******************************************************************************
 $Release Name: PACKAGE NAME $
 $Release Date: PACKAGE RELEASE DATE $
 *****************************************************************************/

 #ifndef MAC_ACTIVITY_H
 #define MAC_ACTIVITY_H
 
 /*******************************************************************************
  * INCLUDES
  */
 #include <stdint.h>
 #include <stdbool.h>
 /*******************************************************************************
  * CONSTANTS
  */
 /* MAC Activity priorities */
 typedef enum {
     MAC_ACTIVITY_PRI_NORMAL_INDEX = 0,
     MAC_ACTIVITY_PRI_HIGH_INDEX,
     MAC_ACTIVITY_PRI_URGENT_INDEX,
     NUM_MAC_ACTIVITY_PRI
 } macActivityPriority_t;
 
 #define MAC_ACTIVITY_THRESHOLD_PRI_NORMAL (1)
 #define MAC_ACTIVITY_THRESHOLD_PRI_HIGH   (2)
 #define MAC_ACTIVITY_THRESHOLD_PRI_URGENT (3)
 
 /* Priority threshold for RX BEACON Activity */
 #define MAC_ACTIVITY_THRESHOLD_REM_BEACON_NORMAL_PRI (3)
 #define MAC_ACTIVITY_THRESHOLD_REM_BEACON_HIGH_PRI (2)
 
 /* Default increment for preemption tracking */
 #define MAC_ACTIVITY_DEFAULT_INC (1)
 #define MAC_ACTIVITY_INCREMENT_FAILURE_COUNT false
 #define MAC_ACTIVITY_RESET_FAILURE_COUNT true
 
 /* MAC Activity types */
 typedef enum {
     MAC_ACTIVITY_TX_LINK_EST = 0x0001, /* Link establishment transmit activity */
     MAC_ACTIVITY_TX_BEACON,  /* Transmit beacon activity */
     MAC_ACTIVITY_TX_DATA,    /* Transmit data activity */
     MAC_ACTIVITY_RX_SCAN,    /* Receive scan activity */
     MAC_ACTIVITY_RX_POLLING, /* Polling activity */
     MAC_ACTIVITY_RX_IDLE,    /* Idle receive activity */
     NUM_MAC_ACTIVITY         /* Total number of activities */
 } macActivity_t;
 
 
 typedef struct {
     uint8_t numMissedLinkEstTxFrames; /* Number of missed link establishment packets. */
     uint8_t numMissedBeaconTxFrames; /* Number of missed beacon transmissions. */
     uint8_t numMissedDataTxFrames; /* Number of missed data transmissions. */
     uint8_t numRxScanAbort; /* Number of aborted scans. */
     uint8_t numRxPollAbort; /* Number of poll aborts. */
     uint8_t numRxIdleAbort; /* Number of idle aborts */
     macActivity_t txActivity; /* Current activity associated with the Transmitter */
     macActivity_t rxActivity; /* Current activity associated with the Receiver */
 } macActivityData_t;
 
 /* Activity tracking module function pointer typedef's. */
 typedef void (*setActivityTrackingTx_t)(bool resetCount);
 typedef void (*setActivityTrackingRx_t)(bool resetCount);
 typedef uint32_t (*getActivityPriorityTx_t)(void);
 typedef uint32_t (*getActivityPriorityRx_t)(void);
 typedef void (*setActivityTx_t)(uint8_t commandId);
 typedef void (*setActivityRx_t)(bool isPolling, bool isScanning);
 typedef macActivity_t (*getActivityTx_t)(void);
 typedef macActivity_t (*getActivityRx_t)(void);
 typedef bool (*getCoexActivityTx_t)(void);
 typedef bool (*getCoexActivityRx_t)(void);
 
 /* Activity tracking object type definition */
 typedef const struct _activityObject
 {
     setActivityTrackingTx_t pSetActivityTrackingTxFn;
     setActivityTrackingRx_t pSetActivityTrackingRxFn;
     getActivityPriorityTx_t pGetActivityPriorityTxFn;
     getActivityPriorityRx_t pGetActivityPriorityRxFn;
     setActivityTx_t pSetActivityTxFn;
     setActivityRx_t pSetActivityRxFn;
     getActivityTx_t pGetActivityTxFn;
     getActivityRx_t pGetActivityRxFn;
 } activityObject_t;
 
 
 /* ------------------------------------------------------------------------------------------------
  *                                          Macros
  * ------------------------------------------------------------------------------------------------
  */
 /* MAC Activity table priority MACRO */
 #define CALC_ACTIVITY_PRIORITY(ACTIVITY, PRIORITY) ((ACTIVITY << 16) | PRIORITY)
 
 /*******************************************************************************
  * LOCAL VARIABLES
  */
 
 /*******************************************************************************
  * GLOBAL VARIABLES
  */
 extern activityObject_t activityObject;
 
 /*******************************************************************************
  * APIs
  */
 
 /*******************************************************************************
  */
 
 #endif /* MAC_ACTIVITY_H */

