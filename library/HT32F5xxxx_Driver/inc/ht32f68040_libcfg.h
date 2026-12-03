/*********************************************************************************************************//**
 * @file    ht32f68040_libcfg.h
 * @version $Rev:: 10246        $
 * @date    $Date:: 2026-11-26 #$
 * @brief   The library configuration file.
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
#ifndef __HT32F68040_LIBCFG_H
#define __HT32F68040_LIBCFG_H

/* Settings ------------------------------------------------------------------------------------------------*/

#if !defined(USE_MEM_HT32F68040)
#define USE_MEM_HT32F68040
#endif

#define LIBCFG_MAX_SPEED                  (64000000)

#define LIBCFG_FLASH_PAGESIZE             (1024)

#ifdef USE_MEM_HT32F68040
  #define LIBCFG_FLASH_SIZE               (LIBCFG_FLASH_PAGESIZE * 63)
  #define LIBCFG_RAM_SIZE                 (1024 * 8)
  #define LIBCFG_CHIPNAME                 (0x68040)
#endif

#define LIBCFG_ADC_CH8_11                          (1)
#define LIBCFG_ADC_CH12_13                         (1)
#define LIBCFG_ADC_TRIG_DELAY                      (1)
#define LIBCFG_ADC_IVREF                           (1)
#define LIBCFG_ADC_VREFBUF                         (1)
#define LIBCFG_ADC_MVDDA                           (1)
#define LIBCFG_ADC_CONFLICT                        (1)
#define LIBCFG_ADC_TRIGGER_CMP_IHTM                (1)
#define LIBCFG_ADC_SUM_MIN_MAX_CNT                 (1)
#define LIBCFG_ADC_FLEXIBLE_VREFVALR               (1)
#define LIBCFG_AFIO_CMP_ADC_CONCURRENCE_MODE13     (1)
#define LIBCFG_AFIO_CMP_PGA_SHARE_MODE3_MODE4      (1)
#define LIBCFG_AFIO_I2C_MODE11                     (1)
#define LIBCFG_AFIO_MCTM_GPTM_MODE8                (1)
#define LIBCFG_AFIO_SCTM_MODE12                    (1)
#define LIBCFG_AFIO_SPI_MODE14                     (1)
#define LIBCFG_AFIO_UART_MODE10                    (1)
#define LIBCFG_AFIO_USART_MODE9                    (1)
#define LIBCFG_BFTM1                               (1)
#define LIBCFG_CMP                                 (1)
#define LIBCFG_CMP_SCALER_10BIT                    (1)
#define LIBCFG_CMP_CALIBRATION                     (1)
#define LIBCFG_CMP_NEGINPUT                        (1)
#define LIBCFG_CMP_INPUT_SIGNAL_MAP                (1)
#define LIBCFG_CMP2                                (1)
#define LIBCFG_CMP3                                (1)
#define LIBCFG_CMP4                                (1)
#define LIBCFG_CMP5                                (1)
#define LIBCFG_CMP6                                (1)
#define LIBCFG_CMP7                                (1)
#define LIBCFG_CMP8                                (1)
#define LIBCFG_CMP9                                (1)
#define LIBCFG_CMP10                               (1)
#define LIBCFG_CMP11                               (1)
#define LIBCFG_CKCU_HSIRDYCR                       (1)
#define LIBCFG_CKCU_LSI_TRIM                       (1)
#define LIBCFG_CKCU_NO_HSE                         (1)
#define LIBCFG_CKCU_NO_LPCR                        (1)
#define LIBCFG_CKCU_NO_INTERRUPT_REG               (1)
#define LIBCFG_CRC                                 (1)
#define LIBCFG_DIV                                 (1)
#define LIBCFG_FMC_BRANCHCACHE                     (1)
#define LIBCFG_FMC_PREFETCH                        (1)
#define LIBCFG_FMC_WAIT_STATE_2                    (1)
#define LIBCFG_FMC_WAIT_STATE_3                    (1)
#define LIBCFG_GPIO_PR_STRONG_UP                   (1)
#define LIBCFG_GPIO_SLEWRATE                       (1)
#define LIBCFG_GPIOC                               (1)
#define LIBCFG_GPIOD                               (1)
#define LIBCFG_GPIOF                               (1)
#define LIBCFG_I2C_NOSTRETCH                       (1)
#define LIBCFG_I2C_SEQ3_7                          (1)
#define LIBCFG_IHTM0                               (1)
#define LIBCFG_PDMA                                (1)
#define LIBCFG_PGA                                 (1)
#define LIBCFG_PGA_PIREF_PREF                      (1)
#define LIBCFG_PGA1                                (1)
#define LIBCFG_PWRCU_VDD_5V                        (1)
#define LIBCFG_PWRCU_NO_PORF                       (1)
#define LIBCFG_PWRCU_NO_PD_MODE                    (1)
#define LIBCFG_PWRCU_NO_PDF                        (1)
#define LIBCFG_PWRCU_NO_DS2_MODE                   (1)
#define LIBCFG_PWRCU_NO_VDDPORF                    (1)
#define LIBCFG_PWRCU_PWRSTF                        (1)
#define LIBCFG_PWRCU_WAKEUP_V01                    (1)
#define LIBCFG_SCTM0                               (1)
#define LIBCFG_SCTM1                               (1)
#define LIBCFG_TM_TIFN_5BIT                        (1)
#define LIBCFG_UART1                               (1)
#define LIBCFG_USART_LIN                           (1)
#define LIBCFG_USART_SINGLE_WIRE                   (1)

#endif
