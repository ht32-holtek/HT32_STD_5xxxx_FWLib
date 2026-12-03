/*********************************************************************************************************//**
 * @file    ht32f5xxxx_cmp.c
 * @version $Rev:: 10310        $
 * @date    $Date:: 2026-12-03 #$
 * @brief   This file provides all the CMP firmware functions.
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

/* Includes ------------------------------------------------------------------------------------------------*/
#include "ht32f5xxxx_cmp.h"

/** @addtogroup HT32F5xxxx_Peripheral_Driver HT32F5xxxx Peripheral Driver
  * @{
  */

/** @defgroup CMP CMP
  * @brief CMP driver modules
  * @{
  */

/* Private function prototypes -----------------------------------------------------------------------------*/
#if (LIBCFG_CMP_INPUT_SIGNAL_MAP)
static ErrStatus _CMP_InputConfig(HT_CMP_TypeDef* HT_CMPn, CMP_InitTypeDef* CMP_InitStruct);
#endif
/* Private constants ---------------------------------------------------------------------------------------*/
/** @defgroup CMP_Private_Define CMP private definitions
  * @{
  */
#if defined(USE_HT32F68040)

#define CMP_POS_INPUT_ROW 12
#define CMP_POS_INPUT_COL 8
#define CMP_NEG_INPUT_ROW 12
#define CMP_NEG_INPUT_COL 4

static const u8 CMP_InvInputSelectionSource[CMP_POS_INPUT_ROW][CMP_POS_INPUT_COL] =
{
  { CMP_SOURCE_CP0P, CMP_SOURCE_CP1P, CMP_SOURCE_UNUSED, CMP_SOURCE_UNUSED, CMP_SOURCE_UNUSED,  CMP_SOURCE_UNUSED,  CMP_SOURCE_UNUSED,  CMP_SOURCE_CVREF0}, // CMP0
  { CMP_SOURCE_CP0P, CMP_SOURCE_CP1P,   CMP_SOURCE_CP2P,   CMP_SOURCE_CP3P,   CMP_SOURCE_CP0N, CMP_SOURCE_PGA0INP, CMP_SOURCE_PGA0OUT,  CMP_SOURCE_CVREF1}, // CMP1
  { CMP_SOURCE_CP0P, CMP_SOURCE_CP1P,   CMP_SOURCE_CP2P,   CMP_SOURCE_CP3P,  CMP_SOURCE_CP10N, CMP_SOURCE_PGA0INP, CMP_SOURCE_PGA0OUT,  CMP_SOURCE_CVREF2}, // CMP2
  { CMP_SOURCE_CP0P, CMP_SOURCE_CP1P,   CMP_SOURCE_CP2P,   CMP_SOURCE_CP3P,   CMP_SOURCE_CP0N, CMP_SOURCE_PGA0INP, CMP_SOURCE_PGA0OUT,  CMP_SOURCE_CVREF3}, // CMP3
  { CMP_SOURCE_CP4P, CMP_SOURCE_CP5P, CMP_SOURCE_UNUSED, CMP_SOURCE_UNUSED, CMP_SOURCE_UNUSED,  CMP_SOURCE_UNUSED,  CMP_SOURCE_UNUSED,  CMP_SOURCE_CVREF4}, // CMP4
  { CMP_SOURCE_CP4P, CMP_SOURCE_CP5P,   CMP_SOURCE_CP6P,   CMP_SOURCE_CP7P,   CMP_SOURCE_CP4N, CMP_SOURCE_PGA1INP, CMP_SOURCE_PGA1OUT,  CMP_SOURCE_CVREF5}, // CMP5
  { CMP_SOURCE_CP4P, CMP_SOURCE_CP5P,   CMP_SOURCE_CP6P,   CMP_SOURCE_CP7P,  CMP_SOURCE_CP11N, CMP_SOURCE_PGA1INP, CMP_SOURCE_PGA1OUT,  CMP_SOURCE_CVREF6}, // CMP6
  { CMP_SOURCE_CP4P, CMP_SOURCE_CP5P,   CMP_SOURCE_CP6P,   CMP_SOURCE_CP7P,   CMP_SOURCE_CP4N, CMP_SOURCE_PGA1INP, CMP_SOURCE_PGA1OUT,  CMP_SOURCE_CVREF7}, // CMP7
  { CMP_SOURCE_CP8P, CMP_SOURCE_CP5P,   CMP_SOURCE_CP6P,   CMP_SOURCE_CP9P,   CMP_SOURCE_CP7P,  CMP_SOURCE_UNUSED,  CMP_SOURCE_UNUSED,  CMP_SOURCE_CVREF8}, // CMP8
  { CMP_SOURCE_CP8P, CMP_SOURCE_CP5P,   CMP_SOURCE_CP6P,   CMP_SOURCE_CP9P,   CMP_SOURCE_CP8N,  CMP_SOURCE_UNUSED,  CMP_SOURCE_UNUSED,  CMP_SOURCE_CVREF9}, // CMP9
  { CMP_SOURCE_CP0P, CMP_SOURCE_CP1P,   CMP_SOURCE_CP2P,   CMP_SOURCE_CP3P,   CMP_SOURCE_CP0N,   CMP_SOURCE_CP10P, CMP_SOURCE_PGA0OUT, CMP_SOURCE_CVREF10}, // CMP10
  { CMP_SOURCE_CP4P, CMP_SOURCE_CP5P,   CMP_SOURCE_CP6P,   CMP_SOURCE_CP7P,   CMP_SOURCE_CP4N,   CMP_SOURCE_CP11P, CMP_SOURCE_PGA1OUT, CMP_SOURCE_CVREF11}, // CMP11
};

static const u8 CMP_InputSelectionSource[CMP_NEG_INPUT_ROW][CMP_NEG_INPUT_COL] =
{
  {  CMP_SOURCE_CVREF0,  CMP_SOURCE_CP0N, CMP_SOURCE_UNUSED, CMP_SOURCE_UNUSED}, // CMP0
  {  CMP_SOURCE_CVREF1,  CMP_SOURCE_CP1P,   CMP_SOURCE_CP0P,  CMP_SOURCE_CP10N}, // CMP1
  {  CMP_SOURCE_CVREF2,  CMP_SOURCE_CP8P,   CMP_SOURCE_CP2P,  CMP_SOURCE_CP10P}, // CMP2
  {  CMP_SOURCE_CVREF3,  CMP_SOURCE_CP8P,   CMP_SOURCE_CP8N,   CMP_SOURCE_CP3P}, // CMP3
  {  CMP_SOURCE_CVREF4,  CMP_SOURCE_CP4N, CMP_SOURCE_UNUSED, CMP_SOURCE_UNUSED}, // CMP4
  {  CMP_SOURCE_CVREF5,  CMP_SOURCE_CP5P,   CMP_SOURCE_CP4P,  CMP_SOURCE_CP11N}, // CMP5
  {  CMP_SOURCE_CVREF6,  CMP_SOURCE_CP8P,   CMP_SOURCE_CP6P,  CMP_SOURCE_CP11P}, // CMP6
  {  CMP_SOURCE_CVREF7,  CMP_SOURCE_CP8P,   CMP_SOURCE_CP8N,   CMP_SOURCE_CP7P}, // CMP7
  {  CMP_SOURCE_CVREF8,  CMP_SOURCE_CP8N,   CMP_SOURCE_CP9P,   CMP_SOURCE_CP7P}, // CMP8
  {  CMP_SOURCE_CVREF9,  CMP_SOURCE_CP8N,   CMP_SOURCE_CP8P,   CMP_SOURCE_CP7P}, // CMP9
  { CMP_SOURCE_CVREF10, CMP_SOURCE_CP10N, CMP_SOURCE_CVREF0, CMP_SOURCE_UNUSED}, // CMP10
  { CMP_SOURCE_CVREF11, CMP_SOURCE_CP11N, CMP_SOURCE_CVREF4, CMP_SOURCE_UNUSED}, // CMP11
};
#endif

#if (LIBCFG_CMP_CALIBRATION)
#define OC_COFM_CALIBRATION_MODE                 (1)
#define OC_COFM_POS                              31

#define OC_RS_POS                                24

#define OC_COF_DEFAULT_VALUE                     (0x20)
#define OC_COF_POS                               0
#define OC_COF_MASK                              (0x3Ful << OC_COF_POS)

#define CR_STS_HIGH                              (1)
#define CR_STS_POS                               15

#define IS_CMP_CALIBRATION_VALUE(x)              ((x) <= 0x3Ful)
#endif
/**
  * @}
  */

/* Global functions ----------------------------------------------------------------------------------------*/
/** @defgroup CMP_Exported_Functions CMP exported functions
  * @{
  */
/*********************************************************************************************************//**
 * @brief Deinitialize the CMP0 and CMP1 peripheral registers to their default reset values.
 * @param HT_CMPn: where HT_CMPn is the selected CMP from the CMP peripherals.
 * @retval None
 ************************************************************************************************************/
void CMP_DeInit(HT_CMP_TypeDef* HT_CMPn)
{
  RSTCU_PeripReset_TypeDef RSTCUReset = {{0}};

  if (HT_CMPn == NULL) // Remove the compiler warning
  {
  }

  RSTCUReset.Bit.CMP = 1;
  RSTCU_PeripReset(RSTCUReset, ENABLE);
}

/*********************************************************************************************************//**
 * @brief Unprotect the selected comparator configuration before setting the Comparator Control Register.
 * @param HT_CMPn: where HT_CMPn is the selected CMP from the CMP peripherals.
 * @retval None
 ************************************************************************************************************/
void CMP_UnprotectConfig(HT_CMP_TypeDef* HT_CMPn)
{
  /* Check the parameters                                                                                   */
  Assert_Param(IS_CMP(HT_CMPn));

  /* Set the unlock code corresponding to selected comparator                                               */
  HT_CMPn->CR = CMP_PROTECT_KEY;
}

/*********************************************************************************************************//**
 * @brief Initialize the CMP peripheral according to the specified parameters in the CMP_InitStruct.
 * @param HT_CMPn: where HT_CMPn is the selected CMP from the CMP peripherals.
 * @param CMP_InitStruct: pointer to a CMP_InitTypeDef structure.
 * @retval None
 ************************************************************************************************************/
void CMP_Init(HT_CMP_TypeDef* HT_CMPn, CMP_InitTypeDef* CMP_InitStruct)
{
  /* Check the parameters                                                                                   */
  Assert_Param(IS_CMP(HT_CMPn));
  Assert_Param(IS_CMP_Wakeup_Set(CMP_InitStruct->CMP_Wakeup));
  Assert_Param(IS_CMP_OutputSelection(CMP_InitStruct->CMP_OutputSelection));
  Assert_Param(IS_CMP_ScalerSource(CMP_InitStruct->CMP_ScalerSource));
  Assert_Param(IS_CMP_ScalerOutputBuf(CMP_InitStruct->CMP_ScalerOutputBuf));
  Assert_Param(IS_CMP_ScalerEnable(CMP_InitStruct->CMP_ScalerEnable));
  Assert_Param(IS_CMP_CoutSynchronized(CMP_InitStruct->CMP_CoutSync));
  Assert_Param(IS_CMP_OutputPol_Set(CMP_InitStruct->CMP_OutputPol));
  #if (LIBCFG_CMP_65x_66x_VER)|| (LIBCFG_CMP_NEGINPUT)
  Assert_Param(IS_CMP_InputSelection(CMP_InitStruct->CMP_InputSelection));
  #endif
  Assert_Param(IS_CMP_InvInputSelection(CMP_InitStruct->CMP_InvInputSelection));
  Assert_Param(IS_CMP_Hysteresis_Set(CMP_InitStruct->CMP_Hysteresis));
  Assert_Param(IS_CMP_Speed_Set(CMP_InitStruct->CMP_Speed));

  #if (HT32_LIB_LITE == 0)
  #if (LIBCFG_CMP_TRIG_CHECK_CHOOSE)
  if (IS_CMP_TRIG_CHOOSE(HT_CMPn, CMP_InitStruct->CMP_OutputSelection) == FALSE)
  {
    while(1){}; // The Output Selection does not belong to the specified CMPn
  }
  CMP_InitStruct->CMP_OutputSelection = CMP_TRIG_REMOVE_MARK(CMP_InitStruct->CMP_OutputSelection);
  #endif
  #endif

  #if (LIBCFG_CMP_INPUT_SIGNAL_MAP)
  if (_CMP_InputConfig(HT_CMPn, CMP_InitStruct) != SUCCESS)
  {
    while(1){}; 
  }
  #endif

  HT_CMPn->CR |= CMP_InitStruct->CMP_Wakeup | CMP_InitStruct->CMP_OutputSelection | CMP_InitStruct->CMP_ScalerSource | \
                 CMP_InitStruct->CMP_ScalerOutputBuf | CMP_InitStruct->CMP_ScalerEnable | CMP_InitStruct->CMP_CoutSync | \
                 CMP_InitStruct->CMP_OutputPol | CMP_InitStruct->CMP_InvInputSelection | CMP_InitStruct->CMP_Hysteresis | \
                 CMP_InitStruct->CMP_Speed;

  #if (LIBCFG_CMP_65x_66x_VER) || (LIBCFG_CMP_NEGINPUT)
  #if (LIBCFG_CMP_POS_INPUT_SEL_V4)
  if (CMP_InitStruct->CMP_InputSelection == CMP_INPUT_PGA0O)
  {
    if (HT_CMPn == HT_CMP0)
    {
      HT_CMPn->CI = 0x00000001;
    }
    else
    {
      HT_CMPn->CI = 0x00000003;
    }
  }
  else
  {
    HT_CMPn->CI = CMP_InitStruct->CMP_InputSelection;
  }
  #else
  HT_CMPn->CI = CMP_InitStruct->CMP_InputSelection;
  #endif
  #endif
}

/*********************************************************************************************************//**
 * @brief Fill each CMP_InitStruct member with its default value.
 * @param CMP_InitStruct: pointer to an CMP_InitTypeDef structure.
 * @retval None
 ************************************************************************************************************/
void CMP_StructInit(CMP_InitTypeDef* CMP_InitStruct)
{
  /* CMP_InitStruct members default value                                                                   */
  CMP_InitStruct->CMP_Wakeup = CMP_WUP_DISABLE;
  CMP_InitStruct->CMP_OutputSelection = CMP_TRIG_NONE;
  #if (LIBCFG_CMP_NOSCALER_SRC)
  CMP_InitStruct->CMP_ScalerSource = 0;
  #else
  CMP_InitStruct->CMP_ScalerSource = CMP_SCALER_SRC_VDDA;
  #endif
  CMP_InitStruct->CMP_ScalerOutputBuf = CMP_SCALER_OBUF_DISABLE;
  CMP_InitStruct->CMP_ScalerEnable = CMP_SCALER_DISABLE;
  CMP_InitStruct->CMP_CoutSync = CMP_ASYNC_OUTPUT;
  CMP_InitStruct->CMP_OutputPol = CMP_NONINV_OUTPUT;
  CMP_InitStruct->CMP_InvInputSelection = CMP_EXTERNAL_CN_IN;
  CMP_InitStruct->CMP_Hysteresis = CMP_NO_HYSTERESIS;
  CMP_InitStruct->CMP_Speed = CMP_LOW_SPEED;
}

/*********************************************************************************************************//**
 * @brief Enable or Disable the specified CMP peripheral.
 * @param HT_CMPn: where HT_CMPn is the selected CMP from the CMP peripherals.
 * @param NewState: This parameter can be ENABLE or DISABLE.
 * @retval None
 ************************************************************************************************************/
void CMP_Cmd(HT_CMP_TypeDef* HT_CMPn, ControlStatus NewState)
{
  /* Check the parameters                                                                                   */
  Assert_Param(IS_CMP(HT_CMPn));
  Assert_Param(IS_CONTROL_STATUS(NewState));

  if (NewState != DISABLE)
  {
    HT_CMPn->CR |= CMP_ENABLE;
  }
  else
  {
    HT_CMPn->CR &= ~(u32)CMP_ENABLE;
  }
}

/*********************************************************************************************************//**
 * @brief Enable or Disable the specified CMP interrupts.
 * @param HT_CMPn: where HT_CMPn is the selected CMP from the CMP peripherals.
 * @param CMP_INT_x: specify the CMP interrupt sources that is to be enabled or disabled.
 *   This parameter can be any combination of the following values:
 *     @arg CMP_INT_RE : CMP rising edge interrupt
 *     @arg CMP_INT_FE : CMP falling edge interrupt
 * @param  NewState: This parameter can be ENABLE or DISABLE.
 * @retval None
 ************************************************************************************************************/
void CMP_IntConfig(HT_CMP_TypeDef* HT_CMPn, u32 CMP_INT_x, ControlStatus NewState)
{
  /* Check the parameters                                                                                   */
  Assert_Param(IS_CMP(HT_CMPn));
  Assert_Param(IS_CMP_INT(CMP_INT_x));
  Assert_Param(IS_CONTROL_STATUS(NewState));

  if (NewState != DISABLE)
  {
    HT_CMPn->IER |= CMP_INT_x;
  }
  else
  {
    HT_CMPn->IER &= ~CMP_INT_x;
  }
}

/*********************************************************************************************************//**
 * @brief Enable or Disable the specified CMP edge detection.
 * @param HT_CMPn: where HT_CMPn is the selected CMP from the CMP peripherals.
 * @param CMP_xE_Detect: specify the CMP edge detection that is to be enabled or disabled.
 *   This parameter can be any combination of the following values:
 *     @arg CMP_RE_Detect : CMP rising edge detection
 *     @arg CMP_FE_Detect : CMP falling edge detection
 * @param  NewState: This parameter can be ENABLE or DISABLE.
 * @retval None
 ************************************************************************************************************/
void CMP_EdgeDetectConfig(HT_CMP_TypeDef* HT_CMPn, u32 CMP_xE_Detect, ControlStatus NewState)
{
  /* Check the parameters                                                                                   */
  Assert_Param(IS_CMP(HT_CMPn));
  Assert_Param(IS_CMP_EdgeDetect(CMP_xE_Detect));
  Assert_Param(IS_CONTROL_STATUS(NewState));

  if (NewState != DISABLE)
  {
    HT_CMPn->TFR = (HT_CMPn->TFR | CMP_xE_Detect) & 0xfffffffc;
  }
  else
  {
    HT_CMPn->TFR = (HT_CMPn->TFR & (~CMP_xE_Detect)) & 0xfffffffc;
  }
}

/*********************************************************************************************************//**
 * @brief Check whether the specified CM flag has been set.
 * @param HT_CMPn: where HT_CMPn is the selected CMP from the CMP peripherals.
 * @param CMP_FLAG_x: specify the flag to be checked.
 *   This parameter can be any combination of the following values:
 *     @arg CMP_FLAG_RE : CMP rising edge flag
 *     @arg CMP_FLAG_FE : CMP falling edge flag
 * @retval SET or RESET
 ************************************************************************************************************/
FlagStatus CMP_GetFlagStatus(HT_CMP_TypeDef* HT_CMPn, u32 CMP_FLAG_x)
{
  /* Check the parameters                                                                                   */
  Assert_Param(IS_CMP(HT_CMPn));
  Assert_Param(IS_CMP_FLAG(CMP_FLAG_x));

  if ((HT_CMPn->TFR & CMP_FLAG_x) != 0)
  {
    return SET;
  }
  else
  {
    return RESET;
  }
}

/*********************************************************************************************************//**
 * @brief Clear flags of the specified CMP.
 * @param HT_CMPn: where HT_CMPn is the selected CMP from the CMP peripherals.
 * @param CMP_FLAG_x: specify the flag to be checked.
 *   This parameter can be any combination of the following values:
 *     @arg CMP_FLAG_RE : CMP rising edge flag
 *     @arg CMP_FLAG_FE : CMP falling edge flag
 * @retval None
 ************************************************************************************************************/
void CMP_ClearFlag(HT_CMP_TypeDef* HT_CMPn, u32 CMP_FLAG_x)
{
  /* Check the parameters                                                                                   */
  Assert_Param(IS_CMP(HT_CMPn));
  Assert_Param(IS_CMP_FLAG(CMP_FLAG_x));

  /* Clear the flags                                                                                        */
  HT_CMPn->TFR = (HT_CMPn->TFR & 0xfffffffc) | CMP_FLAG_x;

  /*--------------------------------------------------------------------------------------------------------*/
  /* DSB instruction is added in this function to ensure the write operation which is for clearing interrupt*/
  /* flag is actually completed before exiting ISR. It prevents the NVIC from detecting the interrupt again */
  /* since the write register operation may be pended in the internal write buffer of Cortex-Mx when program*/
  /* has exited interrupt routine. This DSB instruction may be masked if this function is called in the     */
  /* beginning of ISR and there are still some instructions before exiting ISR.                             */
  /*--------------------------------------------------------------------------------------------------------*/
  __DSB();
}

/*********************************************************************************************************//**
 * @brief Get the output status of the specified CMP.
 * @param HT_CMPn: where HT_CMPn is the selected CMP from the CMP peripherals.
 * @retval SET or RESET
 ************************************************************************************************************/
FlagStatus CMP_GetOutputStatus(HT_CMP_TypeDef* HT_CMPn)
{
  /* Check the parameters                                                                                   */
  Assert_Param(IS_CMP(HT_CMPn));

  if ((HT_CMPn-> CR & CMP_OUTPUT_HIGH) != 0)
  {
    return SET;
  }
  else
  {
    return RESET;
  }
}

/*********************************************************************************************************//**
 * @brief Set the specified reference value in the data register of the scaler.
 * @param HT_CMPn: where HT_CMPn is the selected CMP from the CMP peripherals.
 * @param Scaler_Value: value to be loaded in the selected data register
 * @retval None
 ************************************************************************************************************/
void CMP_SetScalerValue(HT_CMP_TypeDef* HT_CMPn, CMP_ScalerTypeDef Scaler_Value)
{
  /* Check the parameters                                                                                   */
  Assert_Param(IS_CMP(HT_CMPn));
  Assert_Param(IS_SCALER_VALUE(Scaler_Value));

  /* Set the scaler reference value register                                                                */
  #if (LIBCFG_CMP_SINGLE_VALR)
  /* The VALR register is shared among CMP                                                                  */
  HT_CMPn = HT_CMP0;
  #endif
  HT_CMPn->VALR = (u32)Scaler_Value;
}

#if (LIBCFG_CMP_CO)
/*********************************************************************************************************//**
 * @brief Select the synchronous source with the CMPnO signal.
 * @param HT_CMPn: where HT_CMPn is the selected CMP from the CMP peripherals.
 * @param uCOUTSEL: Comparator Sync Output Select.
 *   This parameter can be one of the following value:
 *     @arg CMP_SYNCOUT_CMPnO      :
 *     @arg CMP_SYNCOUT_MCTM_CH0O  :
 *     @arg CMP_SYNCOUT_MCTM_CH0NO :
 *     @arg CMP_SYNCOUT_MCTM_CH1O  :
 *     @arg CMP_SYNCOUT_MCTM_CH1NO :
 *     @arg CMP_SYNCOUT_MCTM_CH2O  :
 *     @arg CMP_SYNCOUT_MCTM_CH2NO :
 *     @arg CMP_SYNCOUT_MCTM_CH3O  :
 *     @arg CMP_SYNCOUT_MCTM_CH3OB :
 * @retval None
 ************************************************************************************************************/
void CMP_Output_SyncSource_Select(HT_CMP_TypeDef* HT_CMPn, CMP_SYNCOUT_Enum CMP_SYNCOUT_x)
{
  #if (LIBCFG_MCTM1)
  /* !!! NOTICE !!!
     For the CMP0~CMP3 synchronization output configuration to MCTM0/MCTM1,
     please refer to the device User Manual.
  */
  #endif

  /* Check the parameters                                                                                   */
  Assert_Param(IS_CMP(HT_CMPn));
  Assert_Param(IS_CMP_SYNC_SOURCE(CMP_SYNCOUT_x));

  HT_CMPn->CO = (HT_CMPn->CO & 0xFFFFFFF0) | CMP_SYNCOUT_x;
}
#endif

#if (LIBCFG_CMP_INPUT_SIGNAL_MAP)
/*********************************************************************************************************//**
 * @brief Configure both comparator input sources using signal identities.
 * @param HT_CMPn: where HT_CMPn is the selected CMP from the CMP peripherals.
 * @param CMP_InitStruct: pointer to an CMP_InitTypeDef structure.
 * @retval SUCCESS: both input selections have been applied.
 * @retval ERROR: invalid comparator or unsupported source; no registers are written.
 ************************************************************************************************************/
static ErrStatus _CMP_InputConfig(HT_CMP_TypeDef* HT_CMPn, CMP_InitTypeDef* CMP_InitStruct)
{
  u32 uIndex;
  u32 uPositive;
  u32 uNegative;

  if (HT_CMPn == HT_CMP0) { uIndex = 0; }
  else if (HT_CMPn == HT_CMP1) { uIndex = 1; }
  else if (HT_CMPn == HT_CMP2) { uIndex = 2; }
  else if (HT_CMPn == HT_CMP3) { uIndex = 3; }
  else if (HT_CMPn == HT_CMP4) { uIndex = 4; }
  else if (HT_CMPn == HT_CMP5) { uIndex = 5; }
  else if (HT_CMPn == HT_CMP6) { uIndex = 6; }
  else if (HT_CMPn == HT_CMP7) { uIndex = 7; }
  else if (HT_CMPn == HT_CMP8) { uIndex = 8; }
  else if (HT_CMPn == HT_CMP9) { uIndex = 9; }
  else if (HT_CMPn == HT_CMP10) { uIndex = 10; }
  else if (HT_CMPn == HT_CMP11) { uIndex = 11; }
  else { return ERROR; }

  if ((CMP_InitStruct->CMP_InputSelection >= CMP_SOURCE_COUNT) ||
      (CMP_InitStruct->CMP_InvInputSelection >= CMP_SOURCE_COUNT))
  {
    return ERROR;
  }

  for (uPositive = 0; uPositive < CMP_POS_INPUT_COL; uPositive++)
  {
    if (CMP_InvInputSelectionSource[uIndex][uPositive] == CMP_InitStruct->CMP_InputSelection) { break; }
  }
  for (uNegative = 0; uNegative < CMP_NEG_INPUT_COL; uNegative++)
  {
    if (CMP_InputSelectionSource[uIndex][uNegative] == CMP_InitStruct->CMP_InvInputSelection) { break; }
  }
  if ((uPositive == CMP_POS_INPUT_COL) || (uNegative == CMP_NEG_INPUT_COL))
  {
    return ERROR;
  }

  CMP_InitStruct->CMP_InputSelection = (u32)uPositive << 0;
  CMP_InitStruct->CMP_InvInputSelection = (u32)uNegative << 4;
  return SUCCESS;
}
#endif

#if (LIBCFG_CMP_CALIBRATION)
/*********************************************************************************************************//**
 * @brief Enable or Disable the Calibration mode.
 * @param HT_CMPn: where HT_CMPn is the selected CMP from the CMP peripherals.
 * @param NewState: This parameter can be ENABLE or DISABLE.
 * @retval None
*************************************************************************************************************/
void CMP_CalibrationCmd(HT_CMP_TypeDef* HT_CMPn, ControlStatus NewState)
{
  /* Check the parameters                                                                                   */
  Assert_Param(IS_CMP(HT_CMPn));
  Assert_Param(IS_CONTROL_STATUS(NewState));

  if(NewState != DISABLE)
  {
    HT_CMPn->OC |= (u32)OC_COFM_CALIBRATION_MODE << OC_COFM_POS;
  }
  else
  {
    HT_CMPn->OC &= ~((u32)OC_COFM_CALIBRATION_MODE << OC_COFM_POS);
  }
}

/*********************************************************************************************************//**
 * @brief Configure the direction of Calibration reference pins.
 * @param HT_CMPn: where HT_CMPn is the selected CMP from the CMP peripherals.
 * @param CMP_CALIBRATION_INPUT_x: where CMP_INPUT_x is the calibration reference.
 *   This parameter can be one of the following values:
 *     @arg CMP_CALIBRATION_INPUT_NEGATIVE
 *     @arg CMP_CALIBRATION_INPUT_POSITIVE
 * @retval None
*************************************************************************************************************/
void CMP_SetCalibrationInput(HT_CMP_TypeDef* HT_CMPn, CMP_CALIBRATION_INPUT_Enum CMP_CALIBRATION_INPUT_x)
{
  /* Check the parameters                                                                                   */
  Assert_Param(IS_CMP(HT_CMPn));
  Assert_Param(IS_CALIBRATION_CMP_INPUT(CMP_CALIBRATION_INPUT_x));

  if(CMP_CALIBRATION_INPUT_x == CMP_CALIBRATION_INPUT_NEGATIVE)
  {
    HT_CMPn->OC &= ~((u32)ENABLE << OC_RS_POS);
  }
  else
  {
    HT_CMPn->OC |= (u32)ENABLE << OC_RS_POS;
  }
}

/*********************************************************************************************************//**
 * @brief Configure the calibration value.
 * @param HT_CMPn: where HT_CMPn is the selected CMP from the CMP peripherals.
 * @param Value: the calibration value.
 * @retval None
*************************************************************************************************************/
void CMP_SetCalibrationValue(HT_CMP_TypeDef* HT_CMPn, u32 Value)
{
  /* Check the parameters                                                                                   */
  Assert_Param(IS_CMP(HT_CMPn));
  Assert_Param(IS_CMP_CALIBRATION_VALUE(Value));

  HT_CMPn->OC = (HT_CMPn->OC & ~(u32)(OC_COF_MASK)) | Value;
}

/*********************************************************************************************************//**
 * @brief Check whether the specified CMP flag has been set.
 * @param HT_CMPn: where HT_CMPn is the selected CMP from the CMP peripherals.
 * @retval None
*************************************************************************************************************/
FlagStatus CMP_ReadOutputBit(HT_CMP_TypeDef* HT_CMPn)
{
  FlagStatus Status;

  /* Check the parameters                                                                                   */
  Assert_Param(IS_CMP(HT_CMPn));

  if ((HT_CMPn->CR & ((u32)CR_STS_HIGH << CR_STS_POS)) != RESET)
  {
    Status = SET;
  }
  else
  {
    Status = RESET;
  }

  return Status;
}
#endif
/**
  * @}
  */


/**
  * @}
  */

/**
  * @}
  */
