/*********************************************************************************************************//**
 * @file    ht32f6xxxx_ihtm.h
 * @version $Rev:: 10310        $
 * @date    $Date:: 2026-12-03 #$
 * @brief   The header file of the IHTM library.
 *************************************************************************************************************
 * @attention
 *
 * Firmware Disclaimer Information
 *
 * 1. The customer hereby acknowledges and agrees that the program technical documentation, including the
 *    code, which is supplied by Holtek Semiconductor Inc., (hereinafter referred to as "HOLTEK") is the
 *    proprietary and confidential intellectual property of HOLTEK, and is protected by copyright law and
 *    other intellectual property laws.
 *
 * 2. The customer hereby acknowledges and agrees that the program technical documentation, including the
 *    code, is confidential information belonging to HOLTEK, and must not be disclosed to any third parties
 *    other than HOLTEK and the customer.
 *
 * 3. The program technical documentation, including the code, is provided "as is" and for customer reference
 *    only. After delivery by HOLTEK, the customer shall use the program technical documentation, including
 *    the code, at their own risk. HOLTEK disclaims any expressed, implied or statutory warranties, including
 *    the warranties of merchantability, satisfactory quality and fitness for a particular purpose.
 *
 * <h2><center>Copyright (C) Holtek Semiconductor Inc. All rights reserved</center></h2>
 ************************************************************************************************************/

/* Define to prevent recursive inclusion -------------------------------------------------------------------*/
#ifndef __HT32F6XXXX_IHTM_H
#define __HT32F6XXXX_IHTM_H

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------------------------------------*/
#include "ht32.h"

/** @addtogroup HT32F5xxxx_Peripheral_Driver HT32F5xxxx Peripheral Driver
  * @{
  */

/** @addtogroup IHTM
  * @{
  */

/* Exported types ------------------------------------------------------------------------------------------*/
/** @defgroup IHTM_Exported_Types IHTM exported types
  * @{
  */

/**
 * @brief Enumeration of output status.
 */
typedef enum
{
  LOW  = 0,   /*!< Logic low                                                                                */
  HIGH = !LOW /*!< Logic high                                                                               */
} OutputStatus, OutputData;

/**
 * @brief Enumeration of IHTM module selection.
 */
typedef enum
{
  IHTM_MODULE_A   = 0, /*!< IHTM module A                                                                   */
  IHTM_MODULE_B   = 1  /*!< IHTM module B                                                                   */
} IHTM_MODULE_Enum;

/**
 * @brief Enumeration of IHTM M timer count mode (MMD).
 */
typedef enum
{
  IHTM_MTM_MODE_SINGLE_UP = 0x0, /*!< Single-tube mode, up-counting                                  */
  IHTM_MTM_MODE_BRIDGE_UP = 0x2, /*!< Half-bridge/Full-bridge mode, up-counting                      */
  IHTM_MTM_MODE_BRIDGE_CA = 0x3  /*!< Half-bridge/Full-bridge mode, center-aligned                   */
} IHTM_MTM_MODE_Enum;

/**
 * @brief Enumeration of IHTM M timer operation mode (OMD).
 */
typedef enum
{
  IHTM_MTM_OMD_POT_DETECT      = 0x00000000, /*!< Pot detection mode (single start)                         */
  IHTM_MTM_OMD_HEATING         = 0x10000000  /*!< Heating mode (continuous start)                           */
} IHTM_MTM_OMD_Enum;

/**
 * @brief Enumeration of IHTM M timer channel reload/compare register latch before flag (CHRLBF).
 */
typedef enum
{
  IHTM_MTM_CHRLBF_CCR  = 0, /*!< MTM channel compare register is taken from the MCHnCCR                     */
  IHTM_MTM_CHRLBF_MNCV = 1  /*!< MTM channel compare register is taken from the MCH0MNCV                    */
} IHTM_MTM_CHRLBF_Enum;

/**
 * @brief Enumeration of IHTM M timer channel output mode (MCHnOM).
 */
typedef enum
{
  IHTM_MTM_CH_OM_LOW_FLOAT       = 0x0, /*!< Low when CNT < CCR, else float                                 */
  IHTM_MTM_CH_OM_HIGH_FLOAT      = 0x1, /*!< High when CNT < CCR, else float                                */
  IHTM_MTM_CH_OM_HIGH_LOW        = 0x2, /*!< High when CNT < CCR, else low                                  */
  IHTM_MTM_CH_OM_FORCE_INACTIVE  = 0x6, /*!< Force inactive (0)                                             */
  IHTM_MTM_CH_OM_FORCE_ACTIVE    = 0x7, /*!< Force active (1)                                               */
  IHTM_MTM_CH_OM_PWM1            = 0x8, /*!< PWM mode 1                                                     */
  IHTM_MTM_CH_OM_PWM2            = 0x9, /*!< PWM mode 2                                                     */
  IHTM_MTM_CH_OM_ASYM_PWM1       = 0xC, /*!< Asymmetric PWM mode 1                                          */
  IHTM_MTM_CH_OM_ASYM_PWM2       = 0xD  /*!< Asymmetric PWM mode 2                                          */
} IHTM_MTM_CH_OM_Enum;

/**
 * @brief Enumeration of IHTM M timer PWM protect output level select (POLS).
 */
typedef enum
{
  IHTM_MTM_POLS_FLOAT = 0x0, /*!< PWM protect output level float                                            */
  IHTM_MTM_POLS_MSS   = 0x1  /*!< PWM protect output level according to MSS                                 */
} IHTM_MTM_POLS_Enum;

/**
 * @brief Enumeration of IHTM M timer output signal select (MSS).
 */
typedef enum
{
  IHTM_MTM_MSS_PWM = 0, /*!< PWM signal output                                                              */
  IHTM_MTM_MSS_SW  = 1  /*!< S/W signal output                                                              */
} IHTM_MTM_MSS_Enum;

/**
 * @brief Enumeration of IHTM M timer low-power signal output select (LPSG).
 */
typedef enum
{
  IHTM_MTM_LPSG_CP1O_CP5O   = 0x00000000, /*!< CP1O(IHTM_A) / CP5O(IHTM_B)                                  */
  IHTM_MTM_LPSG_CP2O_CP6O   = 0x00040000, /*!< CP2O(IHTM_A) / CP6O(IHTM_B)                                  */
  IHTM_MTM_LPSG_CP3O_CP7O   = 0x00080000, /*!< CP3O(IHTM_A) / CP7O(IHTM_B)                                  */
  IHTM_MTM_LPSG_CP10O_CP11O = 0x000C0000, /*!< CP10O(IHTM_A) / CP11O(IHTM_B)                                */
} IHTM_MTM_LPSG_Enum;

/**
 * @brief Enumeration of IHTM N timer mode (NSPMD).
 */
typedef enum
{
  IHTM_NTM_MODE_SINGLE_TUBE    = 0x00000000, /*!< Single-tube mode                                          */
  IHTM_NTM_MODE_HALF_BRIDGE    = 0x00004000  /*!< Half-bridge mode                                          */
} IHTM_NTM_MODE_Enum;

/**
 * @brief Enumeration of IHTM N timer count mode (NMD).
 */
typedef enum
{
  IHTM_NTM_CNT_MODE_UP           = 0x00000000, /*!< Up-counting mode                                        */
  IHTM_NTM_CNT_MODE_CENTER       = 0x00000040  /*!< Center-aligned mode                                     */
} IHTM_NTM_CNT_MODE_Enum;

/**
 * @brief Enumeration of IHTM N timer operation mode (OMD).
 */
typedef enum
{
  IHTM_NTM_OMD_SINGLE            = 0x00000000, /*!< Single start                                            */
  IHTM_NTM_OMD_CONTINUOUS        = 0x00000010  /*!< Continuous start                                        */
} IHTM_NTM_OMD_Enum;

/**
 * @brief Enumeration of IHTM N timer channel output mode (NCH0OM).
 */
typedef enum
{
  IHTM_NTM_CH_OM_LOW_FLOAT       = 0x0, /*!< Low when CNT < CCR, else float  (pulse mode)                   */
  IHTM_NTM_CH_OM_HIGH_FLOAT      = 0x1, /*!< High when CNT < CCR, else float (pulse mode)                   */
  IHTM_NTM_CH_OM_PWM1            = 0x2, /*!< PWM mode 1                                                     */
  IHTM_NTM_CH_OM_PWM2            = 0x3  /*!< PWM mode 2                                                     */
} IHTM_NTM_CH_OM_Enum;

/**
 * @brief Enumeration of IHTM ERSG protection mode (ERSGmMDS).
 */
typedef enum
{
  IHTM_ERSG_MODE_IMMEDIATE       = 0x0, /*!< Immediately stop Timer M                                       */
  IHTM_ERSG_MODE_PERIOD_END      = 0x1, /*!< Stop Timer M after current period                              */
  IHTM_ERSG_MODE_PER_PERIOD      = 0x2, /*!< Modulate each period, stop when MCRR < MCRVMN                  */
  IHTM_ERSG_MODE_TIMED_MOD       = 0x3  /*!< Modulate on signal and every DVS time interval                 */
} IHTM_ERSG_MODE_Enum;

/**
 * @brief Enumeration of IHTM ERSG output module select (ERSGmOSS).
 */
typedef enum
{
  IHTM_ERSG_OSS_MODULE_A         = 0x0, /*!< IHTM module A only                                             */
  IHTM_ERSG_OSS_MODULE_B         = 0x1, /*!< IHTM module B only                                             */
  IHTM_ERSG_OSS_BOTH             = 0x2  /*!< Both IHTM module A and B                                       */
} IHTM_ERSG_OSS_Enum;

/**
 * @brief Enumeration of IHTM ERSG signal index.
 */
typedef enum
{
  IHTM_ERSG_SIGNAL_0   = 0,  /*!< ERSG protection signal 0                                                  */
  IHTM_ERSG_SIGNAL_1   = 1,  /*!< ERSG protection signal 1                                                  */
  IHTM_ERSG_SIGNAL_2   = 2,  /*!< ERSG protection signal 2                                                  */
  IHTM_ERSG_SIGNAL_3   = 3,  /*!< ERSG protection signal 3                                                  */
  IHTM_ERSG_SIGNAL_4   = 4,  /*!< ERSG protection signal 4                                                  */
  IHTM_ERSG_SIGNAL_5   = 5,  /*!< ERSG protection signal 5                                                  */
  IHTM_ERSG_SIGNAL_6   = 6,  /*!< ERSG protection signal 6                                                  */
  IHTM_ERSG_SIGNAL_7   = 7,  /*!< ERSG protection signal 7                                                  */
  IHTM_ERSG_SIGNAL_8   = 8,  /*!< ERSG protection signal 8                                                  */
  IHTM_ERSG_SIGNAL_9   = 9,  /*!< ERSG protection signal 9                                                  */
  IHTM_ERSG_SIGNAL_10  = 10, /*!< ERSG protection signal 10                                                 */
  IHTM_ERSG_SIGNAL_11  = 11  /*!< ERSG protection signal 11                                                 */
} IHTM_ERSG_SIGNAL_Enum;

/**
 * @brief Enumeration of IHTM Timer A operation mode.
 */
typedef enum
{
  IHTM_ATM_MODE_NON_RETRIG_OR_SYNC_RETRIG  = 0x0, /*!< Non-retriggerable mode or Sync-loss retrigger mode   */
  IHTM_ATM_MODE_TIMED_TRIG                                               = 0x1, /*!< Timed trigger mode     */
  IHTM_ATM_MODE_PHASE_DETECT_OR_POT_DETECT = 0x2  /*!< Pot detection mode                                   */
} IHTM_ATM_MODE_Enum;

/**
 * @brief Enumeration of IHTM Timer A selection.
 */
typedef enum
{
  IHTM_ATM_TIMER_A0   = 0, /*!< A0 timer (A0TM)                                                             */
  IHTM_ATM_TIMER_A1   = 1, /*!< A1 timer (A1TM)                                                             */
  IHTM_ATM_TIMER_A2   = 2  /*!< A2 timer (A2TM)                                                             */
} IHTM_ATM_TIMER_Enum;

/**
 * @brief Enumeration of IHTM A0TM&A2TM detect signal selection.
 */
typedef enum
{
  IHTM_ATM_DETSIGNAL_CP0O_CP4O = 0x00000000, /*!< CP0O(IHTM_A) / CP4O(IHTM_B)                              */
  IHTM_ATM_DETSIGNAL_CP1O_CP5O = 0x00010000, /*!< CP1O(IHTM_A) /CP5O(IHTM_B)                               */
  IHTM_ATM_DETSIGNAL_PDPHASE0  = 0x00040000, /*!< PDPhase0                                                 */
  IHTM_ATM_DETSIGNAL_PDPHASE1  = 0x00050000, /*!< PDPhase1                                                 */
  IHTM_ATM_DETSIGNAL_PDPHASE2  = 0x00060000  /*!< PDPhase2                                                 */
} IHTM_ATM_DETSIGNAL_Enum;

/**
 * @brief Enumeration of IHTM A2TM detect signal selection.
 */
typedef enum
{
  IHTM_ATM_A2DETEDG_RISING_TO_FALLING  = 0x00000000, /*!< Rising edge start; Falling edge stop             */
  IHTM_ATM_A2DETEDG_RISING_TO_RISING   = 0x00400000, /*!< Rising edge start; Rising edge stop              */
  IHTM_ATM_A2DETEDG_FALLING_TO_FALLING = 0x00800000, /*!< Falling edge start; Falling edge stop            */
  IHTM_ATM_A2DETEDG_FALLING_TO_RISING  = 0x00C00000, /*!< Falling edge start; Rising edge stop             */
} IHTM_ATM_A2DETEDG_Enum;

/**
 * @brief Enumeration of IHTM Timer C operation mode.
 */
typedef enum
{
  IHTM_CTM_MODE_DISABLE         = 0x0, /*!< Disabled                                                        */
  IHTM_CTM_MODE_WAVE_DROP       = 0x1  /*!< Wave-drop signal control mode                                   */
} IHTM_CTM_MODE_Enum;

/**
 * @brief Enumeration of IHTM Timer C trigger source.
 */
typedef enum
{
  IHTM_CTM_TRIGS_CP9O = 0x00000000, /*!< Trigger source slection CP9O                                       */
  IHTM_CTM_TRIGS_ITI3 = 0x00000400  /*!< Trigger source slection ITI3                                       */
} IHTM_CTM_TRIGS_Enum;

/**
 * @brief Enumeration of IHTM start trigger mode.
 */
typedef enum
{
  IHTM_START_TRIG_1_EDGE   = 0x0, /*!< Wait for 1 edge to trigger                                           */
  IHTM_START_TRIG_2_EDGE   = 0x1, /*!< Wait for 2 edges to trigger                                          */
  IHTM_START_TRIG_3_EDGE   = 0x2, /*!< Wait for 3 edges to trigger                                          */
  IHTM_START_TRIG_4_EDGE   = 0x3  /*!< Wait for 4 edges to trigger                                          */
} IHTM_START_TRIG_Enum;

/**
 * @brief Enumeration of IHTM start circuit clock source (STCKS).
 */
typedef enum
{
  IHTM_START_CLOCK_FST    = 0x0, /*!< fST clock: fCLKIN/(STPSCV+1)                                          */
  IHTM_START_CLOCK_FMCK   = 0x1  /*!< fMCK clock                                                            */
} IHTM_START_CLOCK_Enum;

/**
 * @brief Enumeration of IHTM circuit clock source.
 */
typedef enum
{
  IHTM_CLOCK_FSELF = 0x0, /*!< fSELF clock: fCLKIN/(PSCV+1)                                                 */
  IHTM_CLOCK_FMCK  = 0x1  /*!< fMCK clock                                                                   */
} IHTM_CLOCK_Enum;

/**
 * @brief Enumeration of IHTM timer channel.
 */
typedef enum
{
  IHTM_CH_0 = 0, /*!< Channel 0                                                                             */
  IHTM_CH_1 = 1  /*!< Channel 1                                                                             */
} IHTM_CH_Enum;

/**
 * @brief Enumeration of IHTM trigger edge selection.
 */
typedef enum
{
  IHTM_EDGE_RISING   = 0, /*!< Rising edge                                                                  */
  IHTM_EDGE_FALLING  = 1  /*!< Falling edge                                                                 */
} IHTM_EDGE_Enum;

/**
 * @brief Enumeration of IHTM adjust direction selection.
 */
typedef enum
{
  IHTM_DIRECTION_INCREASE  = 0, /*!< Increase direction                                                     */
  IHTM_DIRECTION_DECREASE  = 1  /*!< Decrease direction                                                     */
} IHTM_DIRECTION_Enum;

/**
 * @brief Enumeration of IHTM B timer trigger source (BTGS).
 */
typedef enum
{
  IHTM_BTM_TRIGGER_MCH0O_LOCAL  = 0, /*!< Own module MCH0O (A_MCH0O for IHTM_A / B_MCH0O for IHTM_B)        */
  IHTM_BTM_TRIGGER_MCH0O_OTHER  = 1, /*!< Other module MCH0O (B_MCH0O for IHTM_A / A_MCH0O for IHTM_B)      */
  IHTM_BTM_TRIGGER_ITI0         = 2, /*!< ITI0 input                                                        */
  IHTM_BTM_TRIGGER_ITI1         = 3  /*!< ITI1 input                                                        */
} IHTM_BTM_TRIGGER_Enum;

/**
 * @brief Enumeration of IHTM B timer selection.
 */
typedef enum
{
  IHTM_BTM_TIMER_B0  = 0, /*!< B0 timer (B0TM)                                                              */
  IHTM_BTM_TIMER_B1  = 1, /*!< B1 timer (B1TM)                                                              */
  IHTM_BTM_TIMER_B2  = 2  /*!< B2 timer (B2TM)                                                              */
} IHTM_BTM_TIMER_Enum;

/**
 * @brief Enumeration of IHTM B timer capture channel (B0TM: CH0 ~ CH3).
 */
typedef enum
{
  IHTM_BTM_CH_0  = 0, /*!< Capture channel 0 (B0TM only)                                                    */
  IHTM_BTM_CH_1  = 1, /*!< Capture channel 1 (B0TM only)                                                    */
  IHTM_BTM_CH_2  = 2, /*!< Capture channel 2 (B0TM only)                                                    */
  IHTM_BTM_CH_3  = 3  /*!< Capture channel 3 (B0TM only)                                                    */
} IHTM_BTM_CH_Enum;

/**
 * @brief Enumeration of IHTM D timer ADC trigger source (ADTGS).
 */
typedef enum
{
  IHTM_DTM_ADCTRIG_CP9O   = 0, /*!< Comparator 9 output (CP9O)                                              */
  IHTM_DTM_ADCTRIG_ITI2   = 1, /*!< ITI2 input                                                              */
  IHTM_DTM_ADCTRIG_ITI3   = 2, /*!< ITI3 input                                                              */
  IHTM_DTM_ADCTRIG_ADPST  = 3  /*!< ADC pre-trigger (ADPST)                                                 */
} IHTM_DTM_ADCTRIG_Enum;

/**
 * @brief Enumeration of IHTM G timer trigger source (GTGS).
 */
typedef enum
{
  IHTM_GTM_TRIGGER_CP9O  = 0, /*!< Comparator 9 output (CP9O)                                               */
  IHTM_GTM_TRIGGER_ITI2  = 1, /*!< ITI2 input                                                               */
  IHTM_GTM_TRIGGER_ITI3  = 2, /*!< ITI3 input                                                               */
  IHTM_GTM_TRIGGER_GTME  = 3  /*!< G timer enable timing mode (GTME)                                        */
} IHTM_GTM_TRIGGER_Enum;

/**
 * @brief Enumeration of IHTM jitter circuit operation mode (FJCMD).
 */
typedef enum
{
  IHTM_JITTER_MODE_MANUAL  = 0, /*!< Manual mode (FJE starts jitter)                                        */
  IHTM_JITTER_MODE_GTIMER  = 1  /*!< G timer triggered mode                                                 */
} IHTM_JITTER_MODE_Enum;

/**
 * @brief Enumeration of IHTM jitter region selection.
 */
typedef enum
{
  IHTM_JITTER_REGION_T1     = 0, /*!< Region T1 (FJ0C)                                                      */
  IHTM_JITTER_REGION_T2_T4  = 1, /*!< Region T2 ~ T4 (FJ1C)                                                 */
  IHTM_JITTER_REGION_T5_T7  = 2, /*!< Region T5 ~ T7 (FJ2C)                                                 */
  IHTM_JITTER_REGION_T8     = 3  /*!< Region T8 (FJ3C)                                                      */
} IHTM_JITTER_REGION_Enum;

/**
 * @brief Enumeration of IHTM jitter region modulation mode (FJnMD).
 */
typedef enum
{
  IHTM_JITTER_MODMODE_NONE        = 0, /*!< Modulation disabled                                             */
  IHTM_JITTER_MODMODE_APPROACH    = 1, /*!< Approach mode                                                   */
  IHTM_JITTER_MODMODE_UP_OR_DOWN  = 2, /*!< Up/down modulation                                              */
  IHTM_JITTER_MODMODE_UP_AND_DOWN = 3  /*!< Up & down modulation                                            */
} IHTM_JITTER_MODMODE_Enum;

/**
 * @brief Enumeration of IHTM jitter timer work region (FJWMD).
 */
typedef enum
{
  IHTM_JITTER_TIMER_REGION_T1 = 0x0, /*!< Timer works in region t0~t1                                       */
  IHTM_JITTER_TIMER_REGION_T2 = 0x1, /*!< Timer works in region t1~t2                                       */
  IHTM_JITTER_TIMER_REGION_T3 = 0x2, /*!< Timer works in region t2~t3                                       */
  IHTM_JITTER_TIMER_REGION_T4 = 0x3, /*!< Timer works in region t3~t4                                       */
  IHTM_JITTER_TIMER_REGION_T5 = 0x4, /*!< Timer works in region t4~t5                                       */
  IHTM_JITTER_TIMER_REGION_T6 = 0x5, /*!< Timer works in region t5~t6                                       */
  IHTM_JITTER_TIMER_REGION_T7 = 0x6, /*!< Timer works in region t6~t7                                       */
  IHTM_JITTER_TIMER_REGION_T8 = 0x7  /*!< Timer works in region t7~t0                                       */
} IHTM_JITTER_TIMER_REGION_Enum;

/**
 * @brief Enumeration of IHTM phase detection width mode (PPDnTMS).
 */
typedef enum
{
  IHTM_PHASE_WIDTH_HALF_BRIDGE  = 0, /*!< Half-bridge width mode                                            */
  IHTM_PHASE_WIDTH_FULL_BRIDGE  = 1  /*!< Full-bridge width mode                                            */
} IHTM_PHASE_WIDTH_Enum;

/**
 * @brief Enumeration of IHTM phase detection input selection (PPDTCS).
 */
typedef enum
{
  IHTM_PHASE_INPUT_ITI0_ITI1  = 0, /*!< PDIN0A = PDITI0 / PDIN1A = PDITI1                                   */
  IHTM_PHASE_INPUT_ITI2_ITI3  = 1, /*!< PDIN0A = PDITI2 / PDIN1A = PDITI3                                   */
  IHTM_PHASE_INPUT_ITI1_ITI0  = 2, /*!< PDIN0A = PDITI1 / PDIN1A = PDITI0                                   */
  IHTM_PHASE_INPUT_ITI3_ITI2  = 3  /*!< PDIN0A = PDITI3 / PDIN1A = PDITI2                                   */
} IHTM_PHASE_INPUT_Enum;

/**
 * @brief Enumeration of IHTM dual-burner synchronous mode (PSTSYN).
 */
typedef enum
{
  IHTM_START_SYNC_ASYNCHRONOUS  = 0, /*!< Asynchronous mode                                                 */
  IHTM_START_SYNC_SYNCHRONOUS   = 1  /*!< Synchronous mode                                                  */
} IHTM_START_SYNC_Enum;

/**
 * @brief Enumeration of IHTM dual-burner input selection (ST2IS).
 */
typedef enum
{
  IHTM_START_ST2_INPUT_STSG  = 0, /*!< B_STSG (IHTM_A) / A_STSG (IHTM_B)                                    */
  IHTM_START_ST2_INPUT_ITI0  = 1, /*!< ITI0 input                                                           */
  IHTM_START_ST2_INPUT_ITI1  = 2, /*!< ITI1 input                                                           */
  IHTM_START_ST2_INPUT_ITI2  = 3  /*!< ITI2 input                                                           */
} IHTM_START_ST2_INPUT_Enum;

/**
 * @brief Enumeration of IHTM start signal 1 input selection (ST1IS).
 */
typedef enum
{
  IHTM_START_ST1_INPUT_ITI0  = 0, /*!< ITI0 input                                                           */
  IHTM_START_ST1_INPUT_ITI1  = 1, /*!< ITI1 input                                                           */
  IHTM_START_ST1_INPUT_CPO   = 2, /*!< CP4O / CP0O comparator output                                        */
  IHTM_START_ST1_INPUT_STSG  = 3  /*!< B_STSG / A_STSG start signal                                         */
} IHTM_START_ST1_INPUT_Enum;

/**
 * @brief Enumeration of IHTM start signal 0 delay source selection (ST0TGDLS).
 */
typedef enum
{
  IHTM_START_DELAY_ST0DLY   = 0, /*!< Delay from ST0DLY                                                     */
  IHTM_START_DELAY_ST0DLYJ  = 1  /*!< Delay from ST0DLYJ                                                    */
} IHTM_START_DELAY_Enum;

/**
 * @brief Enumeration of IHTM start signal 0 delay source selection (ST0TGDLS).
 */
typedef enum
{
  IHTM_START_SGL_ST0F = 0, /*!< Start signal 0 (STSGIN0)                                                    */
  IHTM_START_SGL_ST1F = 1  /*!< Start signal 1 (STSGIN1)                                                    */
} IHTM_START_SGL_Enum;

/**
 * @brief Enumeration of IHTM external interrupt trigger input (EITI).
 */
typedef enum
{
  IHTM_EITI_0  = 0, /*!< External interrupt trigger input 0 (ITI0)                                          */
  IHTM_EITI_1  = 1, /*!< External interrupt trigger input 1 (ITI1)                                          */
  IHTM_EITI_2  = 2, /*!< External interrupt trigger input 2 (ITI2)                                          */
  IHTM_EITI_3  = 3  /*!< External interrupt trigger input 3 (ITI3)                                          */
} IHTM_EITI_Enum;

/**
 * @brief Enumeration of IHTM external interrupt trigger input source (ITInS).
 */
typedef enum
{
  IHTM_EITI_INPUT_INT3_INT6     = 0, /*!< INT3(ITI2S) / INT5(ITI0S/ITI3S) / INT6(ITI1S) input               */
  IHTM_EITI_INPUT_INT7_INT9     = 1, /*!< INT7(ITI2S) / INT8(ITI0S/ITI3S) / INT9(ITI1S) input               */
  IHTM_EITI_INPUT_INT8_INT11    = 2, /*!< INT8(ITI2S) / INT10(ITI0S/ITI1S) / INT11(ITI3S) input             */
  IHTM_EITI_INPUT_INT11_INT13   = 3  /*!< INT11(ITI0S/ITI1S) / INT12(ITI2S) / INT13(ITI3S) input            */
} IHTM_EITI_INPUT_Enum;

/**
 * @brief Enumeration of IHTM ADC trigger source selection (ADCTSS).
 */
typedef enum
{
  IHTM_ADC_SOURCE_DCNTOV  = 0, /*!< D timer counter overflow (DCNTOV)                                       */
  IHTM_ADC_SOURCE_NCNTOV  = 1  /*!< N timer counter overflow (NCNTOV)                                       */
} IHTM_ADC_SOURCE_Enum;

/**
 * @brief Definition of IHTM MTM time base init structure.
 */
typedef struct
{
  IHTM_MTM_MODE_Enum MTM_Mode;         /*!< MTM mode: \ref IHTM_MTM_MODE_Enum                               */
  IHTM_MTM_OMD_Enum MTM_OperationMode; /*!< MTM operation mode: \ref IHTM_MTM_OMD_Enum                      */
  u16 MTM_Prescaler;                   /*!< MTM prescaler value (0 ~ 15)                                    */
  u16 MTM_Period;                      /*!< MTM period value (MCRR)                                         */
  u16 MTM_Period_Max;                  /*!< MTM period max limit (MCRVMX)                                   */
  u16 MTM_Period_Min;                  /*!< MTM period min limit (MCRVMN)                                   */
  ControlStatus MTM_PeriodMaxEn;       /*!< MTM period max limit enable: ENABLE / DISABLE                   */
} IHTM_MTM_TimeBaseInitTypeDef;

/**
 * @brief Definition of IHTM MTM channel output init structure.
 */
typedef struct
{
  IHTM_CH_Enum Channel;           /*!< MTM channel: IHTM_CH_0 or IHTM_CH_1                                  */
  IHTM_MTM_CH_OM_Enum OutputMode; /*!< Output mode: \ref IHTM_MTM_CH_OM_Enum                                */
  IHTM_MTM_CHRLBF_Enum CapRegSel; /*!< Channel compare register selection: \ref IHTM_MTM_CHRLBF_Enum        */
  ControlStatus ChannelState;     /*!< Channel enable: ENABLE / DISABLE                                     */
  ControlStatus ChannelNState;    /*!< Complementary channel: ENABLE / DISABLE                              */
  u16 CompareValue;               /*!< MTM channel compare value                                            */
  u16 AsymmetricValue;            /*!< MTM channel asymmetric compare value                                 */
  u16 CompareMax;                 /*!< MTM channel compare max limit                                        */
  u16 CompareMin;                 /*!< MTM channel compare min limit                                        */
  ControlStatus CompareMaxEn;     /*!< Compare max limit enable: ENABLE / DISABLE                           */
} IHTM_MTM_OutputInitTypeDef;

/**
 * @brief Definition of IHTM NTM time base init structure.
 */
typedef struct
{
  IHTM_NTM_MODE_Enum NTM_Mode;         /*!< NTM mode: \ref IHTM_NTM_MODE_Enum                               */
  IHTM_NTM_CNT_MODE_Enum NTM_CntMode;  /*!< NTM count mode: \ref IHTM_NTM_CNT_MODE_Enum                     */
  IHTM_NTM_OMD_Enum NTM_OperationMode; /*!< NTM operation mode: \ref IHTM_NTM_OMD_Enum                      */
  u16 NTM_Prescaler;                   /*!< NTM prescaler value (0 ~ 15)                                    */
  u16 NTM_Period;                      /*!< NTM period value (NCRR)                                         */
  u16 NTM_DeadTime;                    /*!< NTM dead time value                                             */
} IHTM_NTM_TimeBaseInitTypeDef;

/**
 * @brief Definition of IHTM NTM channel output init structure.
 */
typedef struct
{
  IHTM_NTM_CH_OM_Enum OutputMode; /*!< NTM channel 0 output mode: \ref IHTM_NTM_CH_OM_Enum                  */
  ControlStatus ChannelState;     /*!< NTM channel enable: ENABLE / DISABLE                                 */
  ControlStatus ChannelNState;    /*!< NTM complementary channel: ENABLE / DISABLE                          */
  u16 CompareValue;               /*!< NTM channel 0 compare value                                          */
} IHTM_NTM_OutputInitTypeDef;

/**
 * @brief Definition of IHTM ERSG init structure.
 */
typedef struct
{
  IHTM_ERSG_SIGNAL_Enum Signal;    /*!< ERSG signal number                                                  */
  IHTM_ERSG_MODE_Enum Mode;        /*!< ERSG protection mode                                                */
  IHTM_ERSG_OSS_Enum OutputSelect; /*!< ERSG output module select                                           */
  u32 InputSelect;                 /*!< ERSG input signal select                                            */
  ControlStatus ReloadEnable;      /*!< CH0RLBF setting enable: ENABLE / DISABLE                            */
} IHTM_ERSG_InitTypeDef;

/**
  * @}
  */

/* Exported constants --------------------------------------------------------------------------------------*/
/** @defgroup IHTM_Exported_Constants IHTM exported constants
  * @{
  */

/**
 * @brief Check parameter of IHTM peripheral base address.
 */
#define IS_IHTM(x)          (x == HT_IHTM0)

/**
 * @brief Check parameter of IHTM module.
 */
#define IS_IHTM_MODULE(x)   ((x == IHTM_MODULE_A) || (x == IHTM_MODULE_B))

/**
 * @brief Check parameter of IHTM timer clock prescaler (4-bit).
 */
#define IS_IHTM_PSC(x)      (x <= 15)

/**
 * @brief Check parameter of IHTM DTM counter reload value (12-bit).
 */
#define IS_IHTM_DTM_PERIOD(x)    (x <= 0xFFF)

/**
 * @brief Check parameter of IHTM MTM mode.
 */
#define IS_IHTM_MTM_MODE(x) ((x == IHTM_MTM_MODE_SINGLE_UP) || \
                             (x == IHTM_MTM_MODE_BRIDGE_UP) || \
                             (x == IHTM_MTM_MODE_BRIDGE_CA))

/**
 * @brief Check parameter of IHTM MTM operation mode.
 */
#define IS_IHTM_MTM_OMD(x) ((x == IHTM_MTM_OMD_POT_DETECT) || \
                            (x == IHTM_MTM_OMD_HEATING))

/**
 * @brief Check parameter of IHTM MTM channel compare register selection.
 */
#define IS_IHTM_MTM_CHRLBF(x) ((x == IHTM_MTM_CHRLBF_CCR) || \
                               (x == IHTM_MTM_CHRLBF_MNCV))

/**
 * @brief Check parameter of IHTM MTM output signal selection.
 */
#define IS_IHTM_MTM_POLS(x) ((x == IHTM_MTM_POLS_FLOAT) || \
                             (x == IHTM_MTM_POLS_MSS))

/**
 * @brief Check parameter of IHTM MTM output signal selection.
 */
#define IS_IHTM_MTM_MSS(x) ((x == IHTM_MTM_MSS_PWM) || \
                            (x == IHTM_MTM_MSS_SW))

/**
 * @brief Check parameter of IHTM MTM step voltage signal off selection.
 */
#define IS_IHTM_MTM_LPSG(x) ((x == IHTM_MTM_LPSG_CP1O_CP5O)  || \
                              (x == IHTM_MTM_LPSG_CP2O_CP6O) || \
                              (x == IHTM_MTM_LPSG_CP3O_CP7O) || \
                              (x == IHTM_MTM_LPSG_CP10O_CP11O))

/**
 * @brief Check parameter of IHTM NTM mode.
 */
#define IS_IHTM_NTM_MODE(x) ((x == IHTM_NTM_MODE_SINGLE_TUBE) || \
                             (x == IHTM_NTM_MODE_HALF_BRIDGE))

/**
 * @brief Check parameter of IHTM NTM count mode.
 */
#define IS_IHTM_NTM_CNT_MODE(x) ((x == IHTM_NTM_CNT_MODE_UP) || \
                                 (x == IHTM_NTM_CNT_MODE_CENTER))

/**
 * @brief Check parameter of IHTM NTM operation mode.
 */
#define IS_IHTM_NTM_OMD(x) ((x == IHTM_NTM_OMD_SINGLE) || \
                            (x == IHTM_NTM_OMD_CONTINUOUS))

/**
 * @brief Check parameter of IHTM ERSG signal.
 */
#define IS_IHTM_ERSG_SIGNAL(x) ((x >= IHTM_ERSG_SIGNAL_0) && \
                                (x <= IHTM_ERSG_SIGNAL_11))

/**
 * @brief Check parameter of IHTM ERSG mode.
 */
#define IS_IHTM_ERSG_MODE(x) ((x == IHTM_ERSG_MODE_IMMEDIATE)  || \
                              (x == IHTM_ERSG_MODE_PERIOD_END) || \
                              (x == IHTM_ERSG_MODE_PER_PERIOD) || \
                              (x == IHTM_ERSG_MODE_TIMED_MOD))

/**
 * @brief Check parameter of IHTM ERSG output select.
 */
#define IS_IHTM_ERSG_OSS(x) ((x == IHTM_ERSG_OSS_MODULE_A) || \
                             (x == IHTM_ERSG_OSS_MODULE_B) || \
                             (x == IHTM_ERSG_OSS_BOTH))

/**
 * @brief Check parameter of IHTM channel.
 */
#define IS_IHTM_CH(x) ((x == IHTM_CH_0) || (x == IHTM_CH_1))

/**
 * @brief Check parameter of IHTM ATM timer selection.
 */
#define IS_IHTM_ATM_TIMER(x) ((x == IHTM_ATM_TIMER_A0) || \
                              (x == IHTM_ATM_TIMER_A1) || \
                              (x == IHTM_ATM_TIMER_A2))

/**
 * @brief Check parameter of IHTM A0TM&A2TM  detect signal selection.
 */
#define IS_IHTM_ATM_DETSIGNAL(x) ((x == IHTM_ATM_DETSIGNAL_CP0O_CP4O) || \
                                   (x == IHTM_ATM_DETSIGNAL_CP1O_CP5O) || \
                                   (x == IHTM_ATM_DETSIGNAL_PDPHASE0) || \
                                   (x == IHTM_ATM_DETSIGNAL_PDPHASE1) || \
                                   (x == IHTM_ATM_DETSIGNAL_PDPHASE2))

/**
 * @brief Check parameter of IHTM A0TM&A2TM  detect signal selection.
 */
#define IS_IHTM_ATM_A2DETEDG(x) ((x == IHTM_ATM_A2DETEDG_RISING_TO_FALLING)  || \
                                  (x == IHTM_ATM_A2DETEDG_RISING_TO_RISING)   || \
                                  (x == IHTM_ATM_A2DETEDG_FALLING_TO_FALLING) || \
                                  (x == IHTM_ATM_A2DETEDG_FALLING_TO_RISING))

/**
 * @brief Check parameter of IHTM start trigger mode.
 */
#define IS_IHTM_START_TRIG(x) ((x == IHTM_START_TRIG_1_EDGE) || \
                               (x == IHTM_START_TRIG_2_EDGE) || \
                               (x == IHTM_START_TRIG_3_EDGE) || \
                               (x == IHTM_START_TRIG_4_EDGE))

/**
 * @brief Check parameter of IHTM start circuit clock source.
 */
#define IS_IHTM_START_CLOCK(x) (((IHTM_START_CLOCK_Enum)x == IHTM_START_CLOCK_FST) || \
                                ((IHTM_START_CLOCK_Enum)x == IHTM_START_CLOCK_FMCK))

/**
 * @brief Check parameter of IHTM circuit clock source.
 */
#define IS_IHTM_CLOCK(x) ((x == IHTM_CLOCK_FSELF) || \
                          (x == IHTM_CLOCK_FMCK))

/**
 * @brief Check parameter of IHTM MTM channel output mode.
 */
#define IS_IHTM_MTM_CH_OM(x) ((x == IHTM_MTM_CH_OM_LOW_FLOAT)      || \
                              (x == IHTM_MTM_CH_OM_HIGH_FLOAT)     || \
                              (x == IHTM_MTM_CH_OM_HIGH_LOW)       || \
                              (x == IHTM_MTM_CH_OM_FORCE_INACTIVE) || \
                              (x == IHTM_MTM_CH_OM_FORCE_ACTIVE)         || \
                              (x == IHTM_MTM_CH_OM_PWM1)           || \
                              (x == IHTM_MTM_CH_OM_PWM2)           || \
                              (x == IHTM_MTM_CH_OM_ASYM_PWM1)      || \
                              (x == IHTM_MTM_CH_OM_ASYM_PWM2))

/**
 * @brief Check parameter of IHTM trigger edge.
 */
#define IS_IHTM_EDGE(x) ((x == IHTM_EDGE_RISING) || \
                         (x == IHTM_EDGE_FALLING))

/**
 * @brief Check parameter of IHTM adjust direction.
 */
#define IS_IHTM_DIRECTION(x) ((x == IHTM_DIRECTION_INCREASE) || \
                              (x == IHTM_DIRECTION_DECREASE))

/**
 * @brief Check parameter of IHTM BTM trigger source.
 */
#define IS_IHTM_BTM_TRIGGER(x) ((x == IHTM_BTM_TRIGGER_MCH0O_LOCAL) || \
                                (x == IHTM_BTM_TRIGGER_MCH0O_OTHER) || \
                                (x == IHTM_BTM_TRIGGER_ITI0)        || \
                                (x == IHTM_BTM_TRIGGER_ITI1))

/**
 * @brief Check parameter of IHTM BTM timer selection.
 */
#define IS_IHTM_BTM_TIMER(x) ((x == IHTM_BTM_TIMER_B0) || \
                              (x == IHTM_BTM_TIMER_B1) || \
                              (x == IHTM_BTM_TIMER_B2))

/**
 * @brief Check parameter of IHTM BTM capture channel.
 */
#define IS_IHTM_BTM_CH(x) ((x == IHTM_BTM_CH_0) || \
                           (x == IHTM_BTM_CH_1) || \
                           (x == IHTM_BTM_CH_2) || \
                           (x == IHTM_BTM_CH_3))

/**
 * @brief Check parameter of IHTM BTM capture channel.
 */
#define IS_IHTM_CTM_TRIGS(x) ((x == IHTM_CTM_TRIGS_CP9O) || \
                              (x == IHTM_CTM_TRIGS_ITI3))

/**
 * @brief Check parameter of IHTM DTM ADC trigger source.
 */
#define IS_IHTM_DTM_ADCTRIG(x) ((x == IHTM_DTM_ADCTRIG_CP9O) || \
                                (x == IHTM_DTM_ADCTRIG_ITI2) || \
                                (x == IHTM_DTM_ADCTRIG_ITI3) || \
                                (x == IHTM_DTM_ADCTRIG_ADPST))

/**
 * @brief Check parameter of IHTM GTM trigger source.
 */
#define IS_IHTM_GTM_TRIGGER(x) ((x == IHTM_GTM_TRIGGER_CP9O) || \
                                (x == IHTM_GTM_TRIGGER_ITI2) || \
                                (x == IHTM_GTM_TRIGGER_ITI3) || \
                                (x == IHTM_GTM_TRIGGER_GTME))

/**
 * @brief Check parameter of IHTM jitter mode.
 */
#define IS_IHTM_JITTER_MODE(x) ((x == IHTM_JITTER_MODE_MANUAL) || \
                                (x == IHTM_JITTER_MODE_GTIMER))

/**
 * @brief Check parameter of IHTM jitter region.
 */
#define IS_IHTM_JITTER_REGION(x) ((x == IHTM_JITTER_REGION_T1)          || \
                                  (x == IHTM_JITTER_REGION_T2_T4) || \
                                  (x == IHTM_JITTER_REGION_T5_T7) || \
                                  (x == IHTM_JITTER_REGION_T8))

/**
 * @brief Check parameter of IHTM jitter region modulation mode.
 */
#define IS_IHTM_JITTER_MODMODE(x) ((x == IHTM_JITTER_MODMODE_NONE)       || \
                                   (x == IHTM_JITTER_MODMODE_APPROACH)   || \
                                   (x == IHTM_JITTER_MODMODE_UP_OR_DOWN) || \
                                   (x == IHTM_JITTER_MODMODE_UP_AND_DOWN))

/**
 * @brief Check parameter of IHTM phase detection width mode.
 */
#define IS_IHTM_PHASE_WIDTH(x) ((x == IHTM_PHASE_WIDTH_HALF_BRIDGE) || \
                                (x == IHTM_PHASE_WIDTH_FULL_BRIDGE))

/**
 * @brief Check parameter of IHTM phase detection input.
 */
#define IS_IHTM_PHASE_INPUT(x) ((x == IHTM_PHASE_INPUT_ITI0_ITI1) || \
                                (x == IHTM_PHASE_INPUT_ITI2_ITI3) || \
                                (x == IHTM_PHASE_INPUT_ITI1_ITI0) || \
                                (x == IHTM_PHASE_INPUT_ITI3_ITI2))

/**
 * @brief Check parameter of IHTM dual-burner synchronous mode.
 */
#define IS_IHTM_START_SYNC(x) ((x == IHTM_START_SYNC_ASYNCHRONOUS) || \
                               (x == IHTM_START_SYNC_SYNCHRONOUS))

/**
 * @brief Check parameter of IHTM dual-burner input.
 */
#define IS_IHTM_START_ST2_INPUT(x) ((x == IHTM_START_ST2_INPUT_STSG) || \
                                    (x == IHTM_START_ST2_INPUT_ITI0) || \
                                    (x == IHTM_START_ST2_INPUT_ITI1) || \
                                    (x == IHTM_START_ST2_INPUT_ITI2))

/**
 * @brief Check parameter of IHTM start signal 1 input.
 */
#define IS_IHTM_START_ST1_INPUT(x) ((x == IHTM_START_ST1_INPUT_ITI0) || \
                                    (x == IHTM_START_ST1_INPUT_ITI1) || \
                                    (x == IHTM_START_ST1_INPUT_CPO)  || \
                                    (x == IHTM_START_ST1_INPUT_STSG))

/**
 * @brief Check parameter of IHTM start signal 0 delay source.
 */
#define IS_IHTM_START_DELAY(x) ((x == IHTM_START_DELAY_ST0DLY) || \
                                (x == IHTM_START_DELAY_ST0DLYJ))

/**
 * @brief Check parameter of IHTM external interrupt trigger input.
 */
#define IS_IHTM_EITI(x) ((x == IHTM_EITI_0) || \
                         (x == IHTM_EITI_1) || \
                         (x == IHTM_EITI_2) || \
                         (x == IHTM_EITI_3))

/**
 * @brief Check parameter of IHTM external interrupt trigger input source.
 */
#define IS_IHTM_EITI_INPUT(x) ((x == IHTM_EITI_INPUT_INT3_INT6)  || \
                               (x == IHTM_EITI_INPUT_INT7_INT9)  || \
                               (x == IHTM_EITI_INPUT_INT8_INT11) || \
                               (x == IHTM_EITI_INPUT_INT11_INT13))

/**
 * @brief Check parameter of IHTM ADC trigger source.
 */
#define IS_IHTM_ADC_SOURCE(x) ((x == IHTM_ADC_SOURCE_DCNTOV) || \
                               (x == IHTM_ADC_SOURCE_NCNTOV))

/**
 * @brief Check parameter of IHTM phase detect status.
 */
#define IS_IHTM_PD_FLAG(x) ((x == IHTM_PD_PD0SPFGF) || \
                            (x == IHTM_PD_PD1SPFGF) || \
                            (x == IHTM_PD_PD0NPFGF) || \
                            (x == IHTM_PD_PD1NPFGF))

/**
 * @brief Check parameter of IHTM start mode status.
 */
#define IS_IHTM_START_MODE_FLAG(x) ((x == IHTM_START_MODE_STDLYF) || \
                                    (x == IHTM_START_MODE_TTGF)   || \
                                    (x == IHTM_START_MODE_PTGF)   || \
                                    (x == IHTM_START_MODE_INHF)   || \
                                    (x == IHTM_START_MODE_PST1))

/**
 * @brief Check parameter of IHTM start signal status.
 */
#define IS_IHTM_START_SGL(x) ((x == IHTM_START_SGL_ST0F) || \
                              (x == IHTM_START_SGL_ST1F))

/**
 * @brief Used to check parameter of the IHTM PDMA request.
 */
#define IS_IHTM_PDMA(x) (((x & 0xF88FFFFF) == 0x0) && (x != 0))

/**
 * @brief Used to check parameter of the IHTM flag.
 */
#define IS_IHTM_FLAG(x) ((((x & IHTM_SR_SEL_MASK) == IHTM_SR_COMMON) && ((x & 0x8F008EC8) == 0x0) && (x != 0))   || \
                         (((x & IHTM_SR_SEL_MASK) == IHTM_SR_OVERFLOW) && ((x & 0x2AEAAEAE) == 0x0) && (x != 0)) || \
                         (((x & IHTM_SR_SEL_MASK) == IHTM_SR_CAPCMP) && ((x & 0xCBCBA0AC) == 0x0) && (x != 0))   || \
                         (((x & IHTM_SR_SEL_MASK) == IHTM_SR_OVERCAP) && ((x & 0xFFCFE0AF) == 0x0) && (x != 0)))

/**
 * @brief Used to check parameter of the IHTM interrupt.
 */
#define IS_IHTM_INT(x) ((((x & IHTM_SR_SEL_MASK) == IHTM_SR_COMMON) && ((x & 0x8FFFFEC8) == 0x0) && (x != 0))   || \
                        (((x & IHTM_SR_SEL_MASK) == IHTM_SR_OVERFLOW) && ((x & 0x2AEAAEAE) == 0x0) && (x != 0)) || \
                        (((x & IHTM_SR_SEL_MASK) == IHTM_SR_CAPCMP) && ((x & 0xCBCBA0AC) == 0x0) && (x != 0)))

/** @defgroup IHTM_Register_Select IHTM flag / interrupt register selector
  * @{
  *
  * The IHTM interrupt status and control registers are split into four groups:
  *   INTSR0 / DICTR0 : common events and PDMA requests
  *   INTSR1 / DICTR1 : timer overflow / underflow
  *   INTSR2 / DICTR2 : capture and compare
  *   INTSR3          : over-capture (status only, no control register)
  *
  * The same bit position may be used by different events in different registers
  * (e.g. bit 0 is ERSGF in INTSR0, A0OVERIF in INTSR1 and A0CH0CCIF in INTSR2),
  * therefore every IHTM_FLAG_xxx / IHTM_INT_xxx constant is encoded as:
  *   IHTM_SR_xxx | (1UL << bit)
  * where "IHTM_SR_xxx" selects the register group and "bit" is the hardware bit
  * position inside that register. The selector field uses bit 25 and bit 27,
  * which are never used by any IHTM hardware register, so it is transparently
  * stripped before the remaining mask is applied to the register. Constants from
  * the same register group may be OR-ed together.
  */
#define IHTM_SR_COMMON   (0UL)                               /*!< INTSR0 / DICTR0: common flags, PDMA       */
#define IHTM_SR_OVERFLOW (1UL << 25)                         /*!< INTSR1 / DICTR1: overflow / underflow     */
#define IHTM_SR_CAPCMP   (1UL << 27)                         /*!< INTSR2 / DICTR2: capture / compare        */
#define IHTM_SR_OVERCAP  (IHTM_SR_OVERFLOW | IHTM_SR_CAPCMP) /*!< INTSR3: over-capture (status only)        */
#define IHTM_SR_SEL_MASK (IHTM_SR_OVERFLOW | IHTM_SR_CAPCMP) /*!< Register selector field mask              */
/**
  * @}
  */

/** @defgroup IHTM_Common_Ints IHTM common interrupt enables (DICTR0)
  * @{
  */
#define IHTM_INT_ERSG                  (IHTM_SR_COMMON | (1UL << 0))  /*!< ERSG interrupt enable            */
#define IHTM_INT_AUTO_PWM_CLOSE        (IHTM_SR_COMMON | (1UL << 1))  /*!< Auto close interrupt enable      */
#define IHTM_INT_AUTO_TUNE             (IHTM_SR_COMMON | (1UL << 2))  /*!< Auto tune interrupt enable       */
#define IHTM_INT_NO_PHASE              (IHTM_SR_COMMON | (1UL << 4))  /*!< No phase interrupt (NPFGE)       */
#define IHTM_INT_SMALL_PHASE           (IHTM_SR_COMMON | (1UL << 5))  /*!< Small phase interrupt (SPFGE)    */
#define IHTM_INT_JITTER_ADJUST         (IHTM_SR_COMMON | (1UL << 8))  /*!< Jitter adjust interrupt (FJADJE) */
#define IHTM_INT_MTM_CH0_DOWN_MATCH    (IHTM_SR_COMMON | (1UL << 28)) /*!< MTM CH0 down-count match         */
#define IHTM_INT_MTM_CH1_DOWN_MATCH    (IHTM_SR_COMMON | (1UL << 29)) /*!< MTM CH1 down-count match         */
#define IHTM_INT_NTM_CH0_DOWN_MATCH    (IHTM_SR_COMMON | (1UL << 30)) /*!< NTM CH0 down-count match         */
/**
  * @}
  */

/** @defgroup IHTM_Overflow_Ints IHTM timer overflow / underflow interrupt enables (DICTR1)
  * @{
  */
#define IHTM_INT_A0_OVERFLOW           (IHTM_SR_OVERFLOW | (1UL << 0))  /*!< A0TM overflow interrupt enable */
#define IHTM_INT_A1_OVERFLOW           (IHTM_SR_OVERFLOW | (1UL << 4))  /*!< A1TM overflow interrupt enable */
#define IHTM_INT_A2_OVERFLOW           (IHTM_SR_OVERFLOW | (1UL << 6))  /*!< A2TM overflow interrupt enable */
#define IHTM_INT_B0_OVERFLOW           (IHTM_SR_OVERFLOW | (1UL << 8))  /*!< B0TM overflow interrupt enable */
#define IHTM_INT_B1_OVERFLOW           (IHTM_SR_OVERFLOW | (1UL << 12)) /*!< B1TM overflow interrupt enable */
#define IHTM_INT_B2_OVERFLOW           (IHTM_SR_OVERFLOW | (1UL << 14)) /*!< B2TM overflow interrupt enable */
#define IHTM_INT_C0_OVERFLOW           (IHTM_SR_OVERFLOW | (1UL << 16)) /*!< C0TM overflow interrupt enable */
#define IHTM_INT_C1_OVERFLOW           (IHTM_SR_OVERFLOW | (1UL << 18)) /*!< C1TM overflow interrupt enable */
#define IHTM_INT_D_OVERFLOW            (IHTM_SR_OVERFLOW | (1UL << 20)) /*!< DTM overflow interrupt enable  */
#define IHTM_INT_G_OVERFLOW            (IHTM_SR_OVERFLOW | (1UL << 24)) /*!< GTM overflow interrupt enable  */
#define IHTM_INT_N_OVERFLOW            (IHTM_SR_OVERFLOW | (1UL << 26)) /*!< NTM overflow interrupt enable  */
#define IHTM_INT_M_OVERFLOW            (IHTM_SR_OVERFLOW | (1UL << 28)) /*!< MTM overflow interrupt enable  */
#define IHTM_INT_M_UNDERFLOW           (IHTM_SR_OVERFLOW | (1UL << 30)) /*!< MTM underflow interrupt enable */
#define IHTM_INT_N_UNDERFLOW           (IHTM_SR_OVERFLOW | (1UL << 31)) /*!< NTM underflow interrupt enable */
/**
  * @}
  */

/** @defgroup IHTM_CapCmp_Ints IHTM capture / compare interrupt enables (DICTR2)
  * @{
  */
#define IHTM_INT_A0_CH0_MATCH          (IHTM_SR_CAPCMP | (1UL << 0))  /*!< A0TM CH0 compare interrupt       */
#define IHTM_INT_A0_CH1_MATCH          (IHTM_SR_CAPCMP | (1UL << 1))  /*!< A0TM CH1 compare interrupt       */
#define IHTM_INT_A1_CH0_CAP            (IHTM_SR_CAPCMP | (1UL << 4))  /*!< A1TM CH0 capture interrupt       */
#define IHTM_INT_A2_CH0_CAP            (IHTM_SR_CAPCMP | (1UL << 6))  /*!< A2TM CH0 cap/compare interrupt   */
#define IHTM_INT_B0_CH0_CAP            (IHTM_SR_CAPCMP | (1UL << 8))  /*!< B0TM CH0 capture interrupt       */
#define IHTM_INT_B0_CH1_CAP            (IHTM_SR_CAPCMP | (1UL << 9))  /*!< B0TM CH1 capture interrupt       */
#define IHTM_INT_B0_CH2_CAP            (IHTM_SR_CAPCMP | (1UL << 10)) /*!< B0TM CH2 capture interrupt       */
#define IHTM_INT_B0_CH3_CAP            (IHTM_SR_CAPCMP | (1UL << 11)) /*!< B0TM CH3 capture interrupt       */
#define IHTM_INT_B1_CH0_CAP            (IHTM_SR_CAPCMP | (1UL << 12)) /*!< B1TM CH0 capture interrupt       */
#define IHTM_INT_B2_CH0_MATCH          (IHTM_SR_CAPCMP | (1UL << 14)) /*!< B2TM CH0 compare interrupt       */
#define IHTM_INT_C1_CH0_MATCH          (IHTM_SR_CAPCMP | (1UL << 18)) /*!< C1TM CH0 compare interrupt       */
#define IHTM_INT_D_CH0_CAP             (IHTM_SR_CAPCMP | (1UL << 20)) /*!< DTM CH0 capture interrupt enable */
#define IHTM_INT_D_CH1_CAP             (IHTM_SR_CAPCMP | (1UL << 21)) /*!< DTM CH1 capture interrupt enable */
#define IHTM_INT_N_CH0_MATCH           (IHTM_SR_CAPCMP | (1UL << 26)) /*!< NTM CH0 compare interrupt enable */
#define IHTM_INT_M_CH0_MATCH           (IHTM_SR_CAPCMP | (1UL << 28)) /*!< MTM CH0 compare interrupt enable */
#define IHTM_INT_M_CH1_MATCH           (IHTM_SR_CAPCMP | (1UL << 29)) /*!< MTM CH1 compare interrupt enable */
/**
  * @}
  */

/** @defgroup IHTM_Common_Flags IHTM common interrupt flags (INTSR0)
  * @{
  */
#define IHTM_FLAG_ERSG_ACTIVE         (IHTM_SR_COMMON | (1UL << 0))  /*!< ERSG protection active flag       */
#define IHTM_FLAG_AUTO_PWM_CLOSE      (IHTM_SR_COMMON | (1UL << 1))  /*!< Auto close circuit active flag    */
#define IHTM_FLAG_AUTO_TUNE           (IHTM_SR_COMMON | (1UL << 2))  /*!< Auto tune circuit active flag     */
#define IHTM_FLAG_NO_PHASE            (IHTM_SR_COMMON | (1UL << 4))  /*!< No phase flag (PD0NPFG & PD1NPFG) */
#define IHTM_FLAG_SMALL_PHASE         (IHTM_SR_COMMON | (1UL << 5))  /*!< Small phase flag (PD0/1SPFG)      */
#define IHTM_FLAG_JITTER_ADJUST       (IHTM_SR_COMMON | (1UL << 8))  /*!< Jitter adjust interrupt flag      */
#define IHTM_FLAG_MCH0_MAX_LIMIT      (IHTM_SR_COMMON | (1UL << 12)) /*!< MCH0CCR > MCH0CCRMX flag          */
#define IHTM_FLAG_MCH1_MAX_LIMIT      (IHTM_SR_COMMON | (1UL << 13)) /*!< MCH1CCR > MCH1CCRMX flag          */
#define IHTM_FLAG_MCRR_MAX_LIMIT      (IHTM_SR_COMMON | (1UL << 14)) /*!< MCRR > MCRRMX flag                */
#define IHTM_FLAG_MCH0CDIF           (IHTM_SR_COMMON | (1UL << 28))  /*!< MTM ch0 counts down to match flag */
#define IHTM_FLAG_MCH1CDIF           (IHTM_SR_COMMON | (1UL << 29))  /*!< MTM ch1 counts down to match flag */
#define IHTM_FLAG_NCH0CDIF           (IHTM_SR_COMMON | (1UL << 30))  /*!< NTM ch0 counts down to match flag */
/**
  * @}
  */

/** @defgroup IHTM_Jitter_Flags IHTM jitter circuit flags (INTSR0)
  * @{
  */
#define IHTM_FLAG_FJ0_FINISH           (IHTM_SR_COMMON | (1UL << 16)) /*!< Jitter T1 approach finished      */
#define IHTM_FLAG_FJ1_FINISH           (IHTM_SR_COMMON | (1UL << 17)) /*!< Jitter T2~T4 approach finished   */
#define IHTM_FLAG_FJ2_FINISH           (IHTM_SR_COMMON | (1UL << 18)) /*!< Jitter T5~T7 approach finished   */
#define IHTM_FLAG_FJ3_FINISH           (IHTM_SR_COMMON | (1UL << 19)) /*!< Jitter T8 approach finished      */
#define IHTM_FLAG_FJ0_OVER             (IHTM_SR_COMMON | (1UL << 20)) /*!< Jitter T1 over limit flag        */
#define IHTM_FLAG_FJ1_OVER             (IHTM_SR_COMMON | (1UL << 21)) /*!< Jitter T2~T4 over limit flag     */
#define IHTM_FLAG_FJ2_OVER             (IHTM_SR_COMMON | (1UL << 22)) /*!< Jitter T5~T7 over limit flag     */
#define IHTM_FLAG_FJ3_OVER             (IHTM_SR_COMMON | (1UL << 23)) /*!< Jitter T8 over limit flag        */
/**
  * @}
  */

/** @defgroup IHTM_Overflow_Flags IHTM timer overflow / underflow flags (INTSR1)
  * @{
  */
#define IHTM_FLAG_A0_OVERFLOW          (IHTM_SR_OVERFLOW | (1UL << 0))  /*!< A0TM overflow flag             */
#define IHTM_FLAG_A1_OVERFLOW          (IHTM_SR_OVERFLOW | (1UL << 4))  /*!< A1TM overflow flag             */
#define IHTM_FLAG_A2_OVERFLOW          (IHTM_SR_OVERFLOW | (1UL << 6))  /*!< A2TM overflow flag             */
#define IHTM_FLAG_B0_OVERFLOW          (IHTM_SR_OVERFLOW | (1UL << 8))  /*!< B0TM overflow flag             */
#define IHTM_FLAG_B1_OVERFLOW          (IHTM_SR_OVERFLOW | (1UL << 12)) /*!< B1TM overflow flag             */
#define IHTM_FLAG_B2_OVERFLOW          (IHTM_SR_OVERFLOW | (1UL << 14)) /*!< B2TM overflow flag             */
#define IHTM_FLAG_C0_OVERFLOW          (IHTM_SR_OVERFLOW | (1UL << 16)) /*!< C0TM overflow flag             */
#define IHTM_FLAG_C1_OVERFLOW          (IHTM_SR_OVERFLOW | (1UL << 18)) /*!< C1TM overflow flag             */
#define IHTM_FLAG_D_OVERFLOW           (IHTM_SR_OVERFLOW | (1UL << 20)) /*!< DTM overflow flag              */
#define IHTM_FLAG_G_OVERFLOW           (IHTM_SR_OVERFLOW | (1UL << 24)) /*!< GTM overflow flag              */
#define IHTM_FLAG_N_OVERFLOW           (IHTM_SR_OVERFLOW | (1UL << 26)) /*!< NTM overflow flag              */
#define IHTM_FLAG_M_OVERFLOW           (IHTM_SR_OVERFLOW | (1UL << 28)) /*!< MTM overflow flag              */
#define IHTM_FLAG_M_UNDERFLOW          (IHTM_SR_OVERFLOW | (1UL << 30)) /*!< MTM underflow flag             */
#define IHTM_FLAG_N_UNDERFLOW          (IHTM_SR_OVERFLOW | (1UL << 31)) /*!< NTM underflow flag             */
/**
  * @}
  */

/** @defgroup IHTM_Capture_Flags IHTM capture event flags (INTSR2)
  * @{
  */
#define IHTM_FLAG_A1_CH0_CAP           (IHTM_SR_CAPCMP | (1UL << 4))  /*!< A1TM CH0 capture flag            */
#define IHTM_FLAG_A2_CH0_CAP           (IHTM_SR_CAPCMP | (1UL << 6))  /*!< A2TM CH0 capture/compare flag    */
#define IHTM_FLAG_B0_CH0_CAPTURE       (IHTM_SR_CAPCMP | (1UL << 8))  /*!< B0TM CH0 capture flag            */
#define IHTM_FLAG_B0_CH1_CAPTURE       (IHTM_SR_CAPCMP | (1UL << 9))  /*!< B0TM CH1 capture flag            */
#define IHTM_FLAG_B0_CH2_CAPTURE       (IHTM_SR_CAPCMP | (1UL << 10)) /*!< B0TM CH2 capture flag            */
#define IHTM_FLAG_B0_CH3_CAPTURE       (IHTM_SR_CAPCMP | (1UL << 11)) /*!< B0TM CH3 capture flag            */
#define IHTM_FLAG_B1_CH0_CAPTURE       (IHTM_SR_CAPCMP | (1UL << 12)) /*!< B1TM CH0 capture flag            */
#define IHTM_FLAG_D_CH0_CAPTURE        (IHTM_SR_CAPCMP | (1UL << 20)) /*!< DTM CH0 capture flag             */
#define IHTM_FLAG_D_CH1_CAPTURE        (IHTM_SR_CAPCMP | (1UL << 21)) /*!< DTM CH1 capture flag             */
/**
  * @}
  */

/** @defgroup IHTM_Compare_Flags IHTM compare match flags (INTSR2)
  * @{
  */
#define IHTM_FLAG_A0_CH0_MATCH         (IHTM_SR_CAPCMP | (1UL << 0))  /*!< A0TM CH0 compare match flag      */
#define IHTM_FLAG_A0_CH1_MATCH         (IHTM_SR_CAPCMP | (1UL << 1))  /*!< A0TM CH1 compare match flag      */
#define IHTM_FLAG_B2_CH0_MATCH         (IHTM_SR_CAPCMP | (1UL << 14)) /*!< B2TM CH0 compare match flag      */
#define IHTM_FLAG_C1_CH0_MATCH         (IHTM_SR_CAPCMP | (1UL << 18)) /*!< C1TM CH0 compare match flag      */
#define IHTM_FLAG_N_CH0_MATCH          (IHTM_SR_CAPCMP | (1UL << 26)) /*!< NTM CH0 compare match flag       */
#define IHTM_FLAG_M_CH0_MATCH          (IHTM_SR_CAPCMP | (1UL << 28)) /*!< MTM CH0 compare match flag       */
#define IHTM_FLAG_M_CH1_MATCH          (IHTM_SR_CAPCMP | (1UL << 29)) /*!< MTM CH1 compare match flag       */
/**
  * @}
  */

/** @defgroup IHTM_OverCapture_Flags IHTM over-capture flags (INTSR3)
  * @{
  */
#define IHTM_FLAG_A1_CH0_OVERCAP        (IHTM_SR_OVERCAP | (1UL << 4))  /*!< A1TM CH0 over-capture flag     */
#define IHTM_FLAG_A2_CH0_OVERCAP        (IHTM_SR_OVERCAP | (1UL << 6))  /*!< A2TM CH0 over-capture flag     */
#define IHTM_FLAG_B0_CH0_OVERCAP        (IHTM_SR_OVERCAP | (1UL << 8))  /*!< B0TM CH0 over-capture flag     */
#define IHTM_FLAG_B0_CH1_OVERCAP        (IHTM_SR_OVERCAP | (1UL << 9))  /*!< B0TM CH1 over-capture flag     */
#define IHTM_FLAG_B0_CH2_OVERCAP        (IHTM_SR_OVERCAP | (1UL << 10)) /*!< B0TM CH2 over-capture flag     */
#define IHTM_FLAG_B0_CH3_OVERCAP        (IHTM_SR_OVERCAP | (1UL << 11)) /*!< B0TM CH3 over-capture flag     */
#define IHTM_FLAG_B1_CH0_OVERCAP        (IHTM_SR_OVERCAP | (1UL << 12)) /*!< B1TM CH0 over-capture flag     */
#define IHTM_FLAG_D_CH0_OVERCAP         (IHTM_SR_OVERCAP | (1UL << 20)) /*!< DTM CH0 over-capture flag      */
#define IHTM_FLAG_D_CH1_OVERCAP         (IHTM_SR_OVERCAP | (1UL << 21)) /*!< DTM CH1 over-capture flag      */
/**
  * @}
  */

/** @defgroup IHTM_PDMA_Requests IHTM PDMA request enables (DICTR0)
  * @{
  */
#define IHTM_PDMA_MCH0CC                (1UL << 20) /*!< MTM CH0 compare PDMA request (MCH0CCDE)            */
#define IHTM_PDMA_MCH1CC                (1UL << 21) /*!< MTM CH1 compare PDMA request (MCH1CCDE)            */
#define IHTM_PDMA_NCH0CC                (1UL << 22) /*!< NTM CH0 compare PDMA request (NCH0CCDE)            */
#define IHTM_PDMA_A0CH0CC               (1UL << 24) /*!< A0TM CH0 compare PDMA request (A0CH0CCDE)          */
#define IHTM_PDMA_B0CH0CAP              (1UL << 25) /*!< B0TM CH0 capture PDMA request (B0CH0CCDE)          */
#define IHTM_PDMA_DCH0CAP               (1UL << 26) /*!< DTM CH0 capture PDMA request (DCH0CCDE)            */
/**
  * @}
  */

/** @defgroup IHTM_ERSG_Input IHTM ERSG input signal selection
  * @{
  */
#define IHTM_ERSG_INPUT_PRIMARY         0 /*!< Primary input (CPxO or ITI per signal)                       */
#define IHTM_ERSG_INPUT_ALTERNATE       1 /*!< Alternate input                                              */
/**
  * @}
  */

/** @defgroup IHTM_PD_Flag IHTM phase detect status
  * @{
  */
#define IHTM_PD_PD0SPFGF             (1UL << 16)    /*!< PDPhase0 signal is less than the target phase flag */
#define IHTM_PD_PD1SPFGF             (1UL << 17)    /*!< PDPhase1 signal is less than the target phase flag */
#define IHTM_PD_PD0NPFGF             (1UL << 20)    /*!< PDPhase0 signal without phase flag 								*/
#define IHTM_PD_PD1NPFGF             (1UL << 21)    /*!< PDPhase1 signal without phase flag 								*/
/**
  * @}
  */

/** @defgroup IHTM_START_Flag IHTM start mode status flag
  * @{
  */
#define IHTM_START_MODE_STDLYF       (1UL << 28) /*!< Dual-burner status delay flag 												*/
#define IHTM_START_MODE_TTGF         (1UL << 14) /*!< Timed trigger start status 														*/
#define IHTM_START_MODE_PTGF         (1UL << 10) /*!< Synchronization signal loss retrigger start state 		*/
#define IHTM_START_MODE_INHF         (1UL << 6)  /*!< Cannot trigger mode state repeatedly 									*/
#define IHTM_START_MODE_PST1         (1UL << 1)  /*!< Dual-burner mode software trigger status 							*/
/**
  * @}
  */

/**
  * @}
  */

/* Exported functions --------------------------------------------------------------------------------------*/
/** @defgroup IHTM_Exported_Functions IHTM exported functions
  * @{
  */

/* MTM (Timer M) Functions ---------------------------------------------------------------------------------*/
void IHTM_MTM_DeInit(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module);
void IHTM_MTM_Cmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, ControlStatus NewState);
void IHTM_MTM_TimeBaseInit(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_MTM_TimeBaseInitTypeDef* MTM_Init);
void IHTM_MTM_TimeBaseStructInit(IHTM_MTM_TimeBaseInitTypeDef* MTM_Init);
void IHTM_MTM_OutputInit(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_MTM_OutputInitTypeDef* MTM_OutputInit);
void IHTM_MTM_OutputStructInit(IHTM_MTM_OutputInitTypeDef* MTM_OutputInit);
void IHTM_MTM_OutputModeConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_CH_Enum Channel, IHTM_MTM_CH_OM_Enum OutputMode);
void IHTM_MTM_ChannelCmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_CH_Enum Channel, ControlStatus NewState);
void IHTM_MTM_ChannelNCmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_CH_Enum Channel, ControlStatus NewState);
void IHTM_MTM_SetCounterReload(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u16 Period);
u16 IHTM_MTM_GetCounterReload(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module);
void IHTM_MTM_SetCaptureCompare(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_CH_Enum Channel, u16 Compare);
u16 IHTM_MTM_GetCaptureCompare(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_CH_Enum Channel);
u16 IHTM_MTM_GetCounter(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module);
void IHTM_MTM_PrescalerConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u16 Prescaler);
void IHTM_MTM_DeadTimeConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u16 DeadTime, ControlStatus NewState);
void IHTM_MTM_OutputSignalConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_MTM_POLS_Enum Pols, IHTM_MTM_MSS_Enum CHO, IHTM_MTM_MSS_Enum CHNO);
void IHTM_MTM_OutputSignalMaskConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, OutputData ChoMask, OutputData ChnoMask);
void IHTM_MTM_MaxMinConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u16 PeriodMax, u16 PeriodMin, u16 Ch0Max, u16 Ch0Min, u16 Ch1Max, u16 Ch1Min);
void IHTM_MTM_MaxLimitCmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, ControlStatus PeriodEn, ControlStatus Ch0En, ControlStatus Ch1En);
void IHTM_MTM_Ch0ModulationCmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, ControlStatus NewState);
u32 IHTM_MTM_GetCh0ModulationVal(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module);
void IHTM_MTM_Ch1ModulationConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u8 Modulation, IHTM_DIRECTION_Enum Direction, ControlStatus NewState);
void IHTM_MTM_Ch1DelayConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u16 Delay, ControlStatus HalfMode, ControlStatus NewState);
FlagStatus IHTM_MTM_GetCountDirection(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module);
void IHTM_MTM_StepVoltSglOffConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_MTM_LPSG_Enum Signal, IHTM_EDGE_Enum Edge);
void IHTM_MTM_CH1HardwareStartCmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, ControlStatus NewState);

/* NTM (Timer N) Functions ---------------------------------------------------------------------------------*/
void IHTM_NTM_DeInit(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module);
void IHTM_NTM_Cmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, ControlStatus NewState);
void IHTM_NTM_TimeBaseInit(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_NTM_TimeBaseInitTypeDef* NTM_Init);
void IHTM_NTM_TimeBaseStructInit(IHTM_NTM_TimeBaseInitTypeDef* NTM_Init);
void IHTM_NTM_OutputInit(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_NTM_OutputInitTypeDef* NTM_OutputInit);
void IHTM_NTM_OutputStructInit(IHTM_NTM_OutputInitTypeDef* NTM_OutputInit);
void IHTM_NTM_SetCounterReload(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u16 Period);
u16 IHTM_NTM_GetCounterReload(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module);
void IHTM_NTM_SetCaptureCompare(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u16 Compare);
u16 IHTM_NTM_GetCaptureCompare(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module);
u16 IHTM_NTM_GetCounter(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module);
void IHTM_NTM_PrescalerConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u16 Prescaler);
void IHTM_NTM_SWTriggerCmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, ControlStatus NewState);
OutputStatus IHTM_NTM_GetChannelStatus(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module);
OutputStatus IHTM_NTM_GetChannelNStatus(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module);
FlagStatus IHTM_NTM_GetCountDirectionStatus(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module);

/* ATM (Timer A) Functions ---------------------------------------------------------------------------------*/
void IHTM_ATM_DeInit(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module);
void IHTM_ATM_Cmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, ControlStatus NewState);
void IHTM_ATM_ModeConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_ATM_MODE_Enum Mode);
void IHTM_ATM_PrescalerConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_ATM_TIMER_Enum Timer, u16 Prescaler);
void IHTM_ATM_SetCaptureCompare(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_ATM_TIMER_Enum Timer, IHTM_CH_Enum Channel, u16 Compare);
u16 IHTM_ATM_GetCounter(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_ATM_TIMER_Enum Timer);
u16 IHTM_ATM_GetCaptureCompare(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_ATM_TIMER_Enum Timer, IHTM_CH_Enum Channel);
void IHTM_ATM_CaptureCmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, ControlStatus NewState);
void IHTM_ATM_A0A2DetectSignalConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_ATM_DETSIGNAL_Enum Signal);
void IHTM_ATM_A1CaptureEdgeConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_EDGE_Enum Edge);
void IHTM_ATM_A2CaptureEdgeConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_ATM_A2DETEDG_Enum Edge);

/* BTM (Timer B) Functions ---------------------------------------------------------------------------------*/
void IHTM_BTM_DeInit(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module);
void IHTM_BTM_Cmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, ControlStatus NewState);
void IHTM_BTM_TriggerConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_BTM_TRIGGER_Enum Source, IHTM_EDGE_Enum Edge);
void IHTM_BTM_ClockConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_CLOCK_Enum ClockSource, u16 Prescaler);
u16 IHTM_BTM_GetCapture(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_BTM_TIMER_Enum TimerIndex, IHTM_BTM_CH_Enum Channel);
u16 IHTM_BTM_GetCounter(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_BTM_TIMER_Enum TimerIndex);
void IHTM_BTM_SetB2CaptureCompare(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u16 Compare);
void IHTM_BTM_B0ChCaptureConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_BTM_CH_Enum Channel, IHTM_EDGE_Enum Edge, ControlStatus NewState);

/* CTM (Timer C) Functions ---------------------------------------------------------------------------------*/
void IHTM_CTM_DeInit(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module);
void IHTM_CTM_Cmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, ControlStatus NewState);
void IHTM_CTM_TriggerConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_CTM_TRIGS_Enum TrigSource, IHTM_EDGE_Enum Edge);
void IHTM_CTM_ClockConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_CLOCK_Enum ClockSource, u16 Prescaler);
void IHTM_CTM_SetC0CounterReload(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u16 Period);
void IHTM_CTM_SetC1CounterReload(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u8 Period);
void IHTM_CTM_SetC1CaptureCompare(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u8 Compare);
void IHTM_CTM_OutputConnectTimerCmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, ControlStatus NewState);
OutputStatus IHTM_CTM_GetOutputStatus(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module);

/* DTM (Timer D) Functions ---------------------------------------------------------------------------------*/
void IHTM_DTM_DeInit(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module);
void IHTM_DTM_Cmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, ControlStatus NewState);
void IHTM_DTM_ClockConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_CLOCK_Enum ClockSource, u16 Prescaler);
void IHTM_DTM_SetCounterReload(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u16 Period);
u16 IHTM_DTM_GetCapture(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_CH_Enum Channel);
u16 IHTM_DTM_GetCounter(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module);

/* GTM (Timer G) Functions ---------------------------------------------------------------------------------*/
void IHTM_GTM_DeInit(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module);
void IHTM_GTM_Cmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, ControlStatus NewState);
void IHTM_GTM_TriggerSourceConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_GTM_TRIGGER_Enum Source);
void IHTM_GTM_TriggerEdgeConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_EDGE_Enum Edge);
void IHTM_GTM_PrescalerConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u16 Prescaler);
void IHTM_GTM_SetPreload(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u8 Index, u32 Value);

/* ERSG Protection Functions -------------------------------------------------------------------------------*/
void IHTM_ERSG_DeInit(HT_IHTM_TypeDef* IHTMx);
void IHTM_ERSG_Init(HT_IHTM_TypeDef* IHTMx, IHTM_ERSG_InitTypeDef* ERSG_Init);
void IHTM_ERSG_StructInit(IHTM_ERSG_InitTypeDef* ERSG_Init);
void IHTM_ERSG_Cmd(HT_IHTM_TypeDef* IHTMx, IHTM_ERSG_SIGNAL_Enum Signal, ControlStatus NewState);
FlagStatus IHTM_ERSG_GetFlagStatus(HT_IHTM_TypeDef* IHTMx, IHTM_ERSG_SIGNAL_Enum Signal);
void IHTM_ERSG_DVSConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u8 Prescaler, u8 DvsTime, u8 DecVal, u8 DvsVal);

/* Jitter (Spread Spectrum) Functions ----------------------------------------------------------------------*/
void IHTM_Jitter_DeInit(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module);
void IHTM_Jitter_Cmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, ControlStatus NewState);
void IHTM_Jitter_ModeConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_JITTER_MODE_Enum Mode);
void IHTM_Jitter_StepConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u8 Times, u32 TrigStep, u32 DataStep);
void IHTM_Jitter_TargetConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u8 TrigTarget, u8 DataTarget, ControlStatus TrigTargetEn, ControlStatus DataTargetEn);
void IHTM_Jitter_RegionConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_JITTER_REGION_Enum Region, IHTM_JITTER_MODMODE_Enum Mode, IHTM_DIRECTION_Enum Direction, u8 TrigCount, u8 DataValue, u16 TargetValue);
void IHTM_Jitter_SetTrigAndModulateValBySW(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u8 TrigCount, u8 ModulateVal);
FlagStatus IHTM_Jitter_GetRegAdjStatus(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module);
u8 IHTM_Jitter_GetTimerWorkRegion(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module);

/* Phase Detection Functions -------------------------------------------------------------------------------*/
void IHTM_Phase_DeInit(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module);
void IHTM_Phase_Cmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u8 Detector, ControlStatus NewState);
void IHTM_Phase_ModeConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_PHASE_WIDTH_Enum Detector0_2WidthMode, IHTM_PHASE_WIDTH_Enum Detector1WidthMode);
void IHTM_Phase_InputConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_PHASE_INPUT_Enum InputSelect);
void IHTM_Phase_EnableConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u8 EnableCount);
void IHTM_Phase_SetSmallTarget(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u16 TargetValue);
FlagStatus IHTM_GetPhaseDetectStatus(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u32 PD_FLAG);

/* Start Circuit Functions ---------------------------------------------------------------------------------*/
void IHTM_Start_DeInit(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module);
void IHTM_Start_SingleModeSWCmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, ControlStatus NewState);
void IHTM_Start_DualModeConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_START_SYNC_Enum SyncMode, ControlStatus NewState);
void IHTM_Start_DualTrigConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_START_ST2_INPUT_Enum InputSelect, IHTM_EDGE_Enum EdgeSelect);
void IHTM_Start_TimedTrigCmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, ControlStatus NewState);
void IHTM_Start_RetrigCmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, ControlStatus NewState);
void IHTM_Start_NonRetrigCmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, ControlStatus NewState);
void IHTM_Start_ClockConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_CLOCK_Enum ClockSource, u16 Prescaler);
void IHTM_Start_SetStateDelay(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u16 Delay);
void IHTM_Start_SetPhaseShift(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u16 PhaseShift);
void IHTM_Start_Signal0Config(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_START_TRIG_Enum TrigMode, u16 Delay, IHTM_START_DELAY_Enum DelaySelect, ControlStatus NewState);
void IHTM_Start_Signal1Config(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_START_TRIG_Enum TrigMode, IHTM_EDGE_Enum EdgeSelect, IHTM_START_ST1_INPUT_Enum InputSelect, u16 Delay, ControlStatus NewState);
void IHTM_Start_DelayCompensateConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u8 CompValue, IHTM_DIRECTION_Enum Direction);
FlagStatus IHTM_GetStartModeStatus(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u32 START_MODE_FLAG);
FlagStatus IHTM_GetStartSignalStatus(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_START_SGL_Enum Signal);

/* External Interrupt Input Functions ----------------------------------------------------------------------*/
void IHTM_EITI_Config(HT_IHTM_TypeDef* IHTMx, IHTM_EITI_Enum ITIn, IHTM_EITI_INPUT_Enum InputSource);

/* Interrupt & Flag Functions ------------------------------------------------------------------------------*/
void IHTM_IntConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u32 IHTM_Int, ControlStatus NewState);
FlagStatus IHTM_GetFlagStatus(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u32 IHTM_Flag);
void IHTM_ClearFlag(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u32 IHTM_Flag);

/* PDMA Functions ------------------------------------------------------------------------------------------*/
void IHTM_PDMAConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u32 IHTM_PDMA, ControlStatus NewState);

/* ADC Trigger Functions -----------------------------------------------------------------------------------*/
void IHTM_ADC_StartTriggerConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_DTM_ADCTRIG_Enum Source, IHTM_EDGE_Enum Edge);
void IHTM_ADC_TriggerCmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_ADC_SOURCE_Enum SourceSelect, ControlStatus NewState);
void IHTM_ADC_TimerSWStartCmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, ControlStatus NewState);

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

#ifdef __cplusplus
}
#endif

#endif
