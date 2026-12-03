/*********************************************************************************************************//**
 * @file    ht32f6xxxx_ihtm.c
 * @version $Rev:: 10251        $
 * @date    $Date:: 2026-11-26 #$
 * @brief   The source file of the IHTM library.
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
#include "ht32f6xxxx_ihtm.h"

/** @addtogroup HT32F5xxxx_Peripheral_Driver HT32F5xxxx Peripheral Driver
  * @{
  */

/** @addtogroup IHTM IHTM
  * @brief IHTM driver modules
  * @{
  */

/* Private constants ---------------------------------------------------------------------------------------*/

/* MTM MCNTCFR0 Register Field Definitions                                                                  */
#define MCNTCFR0_MMD_SHIFT        (30)
#define MCNTCFR0_MMD_MASK         (0x3UL << MCNTCFR0_MMD_SHIFT)
#define MCNTCFR0_DIR              (1UL << 29)
#define MCNTCFR0_OMD_SHIFT        (28)
#define MCNTCFR0_OMD_MASK         (0x1UL << MCNTCFR0_OMD_SHIFT)
#define MCNTCFR0_ATMPSF           (1UL << 25)
#define MCNTCFR0_FPWMCLSF         (1UL << 24)
#define MCNTCFR0_MCRRMXE          (1UL << 23)
#define MCNTCFR0_MCH1MXE          (1UL << 22)
#define MCNTCFR0_MCH0MXE          (1UL << 21)
#define MCNTCFR0_CH1RLBF_SHIFT    (17)
#define MCNTCFR0_CH1RLBF          (1UL << 17)
#define MCNTCFR0_CH0RLBF_SHIFT    (16)
#define MCNTCFR0_CH0RLBF          (1UL << 16)
#define MCNTCFR0_MTME             (1UL << 15)
#define MCNTCFR0_CH1NO            (1UL << 11)
#define MCNTCFR0_CH1O             (1UL << 10)
#define MCNTCFR0_CH0NO            (1UL << 9)
#define MCNTCFR0_CH0O             (1UL << 8)
#define MCNTCFR0_MPSCV_MASK       (0xFUL)
#define MCNTCFR0_MPSCV_SHIFT      (0)

/* MTM MCNTCFR1 Register Field Definitions                                                                  */
#define MCNTCFR1_MCH1TDE          (1UL << 15)
#define MCNTCFR1_MCH1TDS          (1UL << 8)
#define MCNTCFR1_MCH1TDA_MASK     (0xFFUL)
#define MCNTCFR1_MCH1TDA_SHIFT    (0)

/* MTM MCNTCFR2 Register Field Definitions                                                                  */
#define MCNTCFR2_CHDTG_MASK       (0xFFFF0000UL)
#define MCNTCFR2_CHDTG_SHIFT      (16)
#define MCNTCFR2_DTE              (1UL << 15)

/* MTM MCNTCFR3 Register Field Definitions                                                                  */
#define MCNTCFR3_POLS_SHIFT       (31)
#define MCNTCFR3_POLS             (1UL << MCNTCFR3_POLS_SHIFT)
#define MCNTCFR3_MSS1             (1UL << 29)
#define MCNTCFR3_MSS0             (1UL << 28)
#define MCNTCFR3_MSD1             (1UL << 25)
#define MCNTCFR3_MSD0             (1UL << 24)
#define MCNTCFR3_LPSG_SHIFT       (18)
#define MCNTCFR3_LPSG_MASK        (0x3UL << MCNTCFR3_LPSG_SHIFT)
#define MCNTCFR3_LPSGEG           (1UL << 17)
#define MCNTCFR3_LPE              (1UL << 16)
#define MCNTCFR3_CH1NE            (1UL << 15)
#define MCNTCFR3_CH1E             (1UL << 14)
#define MCNTCFR3_MCH1OM_SHIFT     (8)
#define MCNTCFR3_MCH1OM_MASK      (0xFUL << MCNTCFR3_MCH1OM_SHIFT)
#define MCNTCFR3_CH0NE            (1UL << 7)
#define MCNTCFR3_CH0E             (1UL << 6)
#define MCNTCFR3_MCH0OM_SHIFT     (0)
#define MCNTCFR3_MCH0OM_MASK      (0xFUL << MCNTCFR3_MCH0OM_SHIFT)

/* MTM MCNTCFR4 Register Field Definitions                                                                  */
#define MCNTCFR4_MCH0CUE          (1UL << 31)
#define MCNTCFR4_MCH0TDA_MASK     (0x1FFFFUL)

/* MTM MCNTCFR5 Register Field Definitions                                                                  */
#define MCNTCFR5_MCH1DETE         (1UL << 31)
#define MCNTCFR5_MDETLME          (1UL << 30)
#define MCNTCFR5_MCH1DETD_MASK    (0x7FFFUL)

/* NTM NCNTCFR Register Field Definitions                                                                   */
#define NCNTCFR_CHDTG_MASK        (0xFFFF0000UL)
#define NCNTCFR_CHDTG_SHIFT       (16)
#define NCNTCFR_NTME              (1UL << 15)
#define NCNTCFR_NSPMD             (1UL << 14)
#define NCNTCFR_NCH0OM_SHIFT      (12)
#define NCNTCFR_NCH0OM_MASK       (0x3UL << NCNTCFR_NCH0OM_SHIFT)
#define NCNTCFR_CH0NE             (1UL << 11)
#define NCNTCFR_CH0E              (1UL << 10)
#define NCNTCFR_CH0NO             (1UL << 9)
#define NCNTCFR_CH0O              (1UL << 8)
#define NCNTCFR_PST               (1UL << 7)
#define NCNTCFR_NMD               (1UL << 6)
#define NCNTCFR_DIR               (1UL << 5)
#define NCNTCFR_OMD               (1UL << 4)
#define NCNTCFR_NPSCV_MASK        (0xFUL)
#define NCNTCFR_NPSCV_SHIFT       (0)

/* ERSGCS Register Field Definitions                                                                        */
#define ERSGCS_DVSDA_SHIFT        (24)
#define ERSGCS_DVSDA_MASK         (0xFFUL << ERSGCS_DVSDA_SHIFT)
#define ERSGCS_DECDA_SHIFT        (16)
#define ERSGCS_DECDA_MASK         (0xFFUL << ERSGCS_DECDA_SHIFT)
#define ERSGCS_DVSCT_SHIFT        (8)
#define ERSGCS_DVSCT_MASK         (0xFFUL << ERSGCS_DVSCT_SHIFT)
#define ERSGCS_DVSPSCV_SHIFT      (0)
#define ERSGCS_DVSPSCV_MASK       (0xFUL << ERSGCS_DVSPSCV_SHIFT)

/* ERSGCx Register Field Definitions (per signal)                                                           */
#define ERSGC_EN                  (1UL << 7)
#define ERSGC_F                   (1UL << 6)
#define ERSGC_OSS_SHIFT           (4)
#define ERSGC_OSS_MASK            (0x3UL << ERSGC_OSS_SHIFT)
#define ERSGC_ISS                 (1UL << 3)
#define ERSGC_RLEN                (1UL << 2)
#define ERSGC_MDS_SHIFT           (0)
#define ERSGC_MDS_MASK            (0x3UL << ERSGC_MDS_SHIFT)

/* 8-bit per ERSG signal spacing within ERSGCx registers                                                    */
#define ERSGC_SIGNAL_SHIFT(sig)   ((sig) * 8)

/* STC0 Register Field Definitions                                                                          */
#define STC0_PSTMD                (1UL << 31)
#define STC0_PSTSYN               (1UL << 30)
#define STC0_STDLYF               (1UL << 28)
#define STC0_ST2TGEGS             (1UL << 27)
#define STC0_ST2IS_SHIFT          (24)
#define STC0_ST2IS_MASK           (0x3UL << STC0_ST2IS_SHIFT)
#define STC0_STCKS                (1UL << 20)
#define STC0_STPSCV_SHIFT         (16)
#define STC0_STPSCV_MASK          (0xFUL << STC0_STPSCV_SHIFT)
#define STC0_TTGE                 (1UL << 15)
#define STC0_TTGF                 (1UL << 14)
#define STC0_PTGE                 (1UL << 11)
#define STC0_PTGF                 (1UL << 10)
#define STC0_INHE                 (1UL << 7)
#define STC0_INHF                 (1UL << 6)
#define STC0_PST1                 (1UL << 1)
#define STC0_PST0                 (1UL << 0)

/* ST0C Register Field Definitions                                                                          */
#define ST0C_ST0EN                (1UL << 31)
#define ST0C_ST0F                 (1UL << 30)
#define ST0C_ST0TGS_SHIFT         (28)
#define ST0C_ST0TGS_MASK          (0x3UL << ST0C_ST0TGS_SHIFT)
#define ST0C_ST0TGDLS             (1UL << 23)
#define ST0C_ST0DLY_MASK          (0xFFFUL)
#define ST0C_ST0DLY_SHIFT         (0)

/* ST1C Register Field Definitions                                                                          */
#define ST1C_ST1EN                (1UL << 31)
#define ST1C_ST1F                 (1UL << 30)
#define ST1C_ST1TGS_SHIFT         (28)
#define ST1C_ST1TGS_MASK          (0x3UL << ST1C_ST1TGS_SHIFT)
#define ST1C_ST1TGEGS             (1UL << 27)
#define ST1C_ST1IS_SHIFT          (24)
#define ST1C_ST1IS_MASK           (0x3UL << ST1C_ST1IS_SHIFT)
#define ST1C_ST1DLY_MASK          (0xFFFUL)
#define ST1C_ST1DLY_SHIFT         (0)

/* STC2 Register Field Definitions                                                                          */
#define STC2_ST0DLJDD             (1UL << 31)
#define STC2_ST0DLJD_SHIFT        (16)
#define STC2_ST0DLJD_MASK         (0xFFUL << STC2_ST0DLJD_SHIFT)
#define STC2_ST0DLYJ_SHIFT        (0)
#define STC2_ST0DLYJ_MASK         (0xFFFUL << STC2_ST0DLYJ_SHIFT)

/* FJCFR0 Register Field Definitions                                                                        */
#define FJCFR0_FJCMD              (1UL << 31)
#define FJCFR0_FJE                (1UL << 30)
#define FJCFR0_FJADJSF            (1UL << 29)
#define FJCFR0_SWUD               (1UL << 28)
#define FJCFR0_FJWMD_MASK         (0x7UL << 24)
#define FJCFR0_SWTGTS_SHIFT       (16)
#define FJCFR0_SWTGTS_MASK        (0xFUL << FJCFR0_SWTGTS_SHIFT)
#define FJCFR0_SWTGDA_SHIFT       (8)
#define FJCFR0_SWTGDA_MASK        (0xFFUL << FJCFR0_SWTGDA_SHIFT)
#define FJCFR0_FJTIMES_SHIFT      (4)
#define FJCFR0_FJTIMES_MASK       (0xFUL << FJCFR0_FJTIMES_SHIFT)
#define FJCFR0_FJATGTS_SHIFT      (2)
#define FJCFR0_FJATGTS_MASK       (0x3UL << FJCFR0_FJATGTS_SHIFT)
#define FJCFR0_FJATGDA_SHIFT      (0)
#define FJCFR0_FJATGDA_MASK       (0x3UL << FJCFR0_FJATGDA_SHIFT)

/* FJCFR1 Register Field Definitions                                                                        */
#define FJCFR1_FJTTSGE            (1UL << 31)
#define FJCFR1_FJTDAGE            (1UL << 30)
#define FJCFR1_TTGTS_SHIFT        (16)
#define FJCFR1_TTGTS_MASK         (0xFUL << FJCFR1_TTGTS_SHIFT)
#define FJCFR1_TTGDA_SHIFT        (0)
#define FJCFR1_TTGDA_MASK         (0xFFUL << FJCFR1_TTGDA_SHIFT)

/* FJ0C Register Field Definitions                                                                          */
#define FJ0C_FJ0MD_SHIFT          (30)
#define FJ0C_FJ0MD_MASK           (0x3UL << FJ0C_FJ0MD_SHIFT)
#define FJ0C_FJ0MDDS              (1UL << 28)
#define FJ0C_FJ0TGTS_SHIFT        (24)
#define FJ0C_FJ0TGTS_MASK         (0xFUL << FJ0C_FJ0TGTS_SHIFT)
#define FJ0C_FJ0TGDA_SHIFT        (16)
#define FJ0C_FJ0TGDA_MASK         (0xFFUL << FJ0C_FJ0TGDA_SHIFT)
#define FJ0C_FJ0ITDA_MASK         (0xFFFFUL)

/* FJ1C Register Field Definitions                                                                          */
#define FJ1C_FJ1TGTS_SHIFT        (24)
#define FJ1C_FJ1TGTS_MASK         (0xFUL << FJ1C_FJ1TGTS_SHIFT)
#define FJ1C_FJ1TGDA_SHIFT        (16)
#define FJ1C_FJ1TGDA_MASK         (0xFFUL << FJ1C_FJ1TGDA_SHIFT)
#define FJ1C_FJ1ITDA_MASK         (0xFFFFUL)

/* FJ2C Register Field Definitions                                                                          */
#define FJ2C_FJ2TGTS_SHIFT        (24)
#define FJ2C_FJ2TGTS_MASK         (0xFUL << FJ2C_FJ2TGTS_SHIFT)
#define FJ2C_FJ2TGDA_SHIFT        (16)
#define FJ2C_FJ2TGDA_MASK         (0xFFUL << FJ2C_FJ2TGDA_SHIFT)
#define FJ2C_FJ2ITDA_MASK         (0xFFFFUL)

/* FJ3C Register Field Definitions                                                                          */
#define FJ3C_FJ3MD_SHIFT          (30)
#define FJ3C_FJ3MD_MASK           (0x3UL << FJ3C_FJ3MD_SHIFT)
#define FJ3C_FJ3MDDS              (1UL << 28)
#define FJ3C_FJ3TGTS_SHIFT        (24)
#define FJ3C_FJ3TGTS_MASK         (0xFUL << FJ3C_FJ3TGTS_SHIFT)
#define FJ3C_FJ3TGDA_SHIFT        (16)
#define FJ3C_FJ3TGDA_MASK         (0xFFUL << FJ3C_FJ3TGDA_SHIFT)
#define FJ3C_FJ3ITDA_MASK         (0xFFFFUL)

/* PPDC0 Register Field Definitions                                                                         */
#define PPDC0_PHAEIC_SHIFT        (24)
#define PPDC0_PHAEIC_MASK         (0x7UL << PPDC0_PHAEIC_SHIFT)
#define PPDC0_PD1NPFGF            (1UL << 21)
#define PPDC0_PD0NPFGF            (1UL << 20)
#define PPDC0_PD1SPFGF            (1UL << 17)
#define PPDC0_PD0SPFGF            (1UL << 16)
#define PPDC0_PPD2EN              (1UL << 14)
#define PPDC0_PPD1EN              (1UL << 13)
#define PPDC0_PPD0EN              (1UL << 12)
#define PPDC0_PPD1TMS             (1UL << 10)
#define PPDC0_PPD0TMS             (1UL << 8)
#define PPDC0_PPDTCS_SHIFT        (0)
#define PPDC0_PPDTCS_MASK         (0x3UL << PPDC0_PPDTCS_SHIFT)

/* ACNTCFR Register Field Definitions                                                                       */
#define ACNTCFR_AMD_SHIFT         (30)
#define ACNTCFR_AMD_MASK          (0x3UL << ACNTCFR_AMD_SHIFT)
#define ACNTCFR_CPTE              (1UL << 24)
#define ACNTCFR_A2CPTSEGS_SHIFT   (22)
#define ACNTCFR_A2CPTSEGS_MASK    (0x3UL << ACNTCFR_A2CPTSEGS_SHIFT)
#define ACNTCFR_A1CPTSEGS         (1UL << 20)
#define ACNTCFR_ACPTSS_SHIFT      (16)
#define ACNTCFR_ACPTSS_MASK       ~(0x7UL << ACNTCFR_ACPTSS_SHIFT)
#define ACNTCFR_ATME              (1UL << 15)
#define ACNTCFR_A2PSCV_SHIFT      (4)
#define ACNTCFR_A2PSCV_MASK       (0xFUL << ACNTCFR_A2PSCV_SHIFT)
#define ACNTCFR_A0PSCV_SHIFT      (0)
#define ACNTCFR_A0PSCV_MASK       (0xFUL)

/* BCNTCFR Register Field Definitions                                                                       */
#define BCNTCFR_BCH3E             (1UL << 23)
#define BCNTCFR_BCH2E             (1UL << 22)
#define BCNTCFR_BCH1E             (1UL << 21)
#define BCNTCFR_BCH0E             (1UL << 20)
#define BCNTCFR_BCH3SPS           (1UL << 19)
#define BCNTCFR_BCH2SPS           (1UL << 18)
#define BCNTCFR_BCH1SPS           (1UL << 17)
#define BCNTCFR_BCH0SPS           (1UL << 16)
#define BCNTCFR_BTME              (1UL << 15)
#define BCNTCFR_BTGS_SHIFT        (12)
#define BCNTCFR_BTGS_MASK         (0x3UL << BCNTCFR_BTGS_SHIFT)
#define BCNTCFR_BTGEG             (1UL << 10)
#define BCNTCFR_BCKS              (1UL << 8)
#define BCNTCFR_BPSCV_SHIFT       (0)
#define BCNTCFR_BPSCV_MASK        (0xFUL)

/* CCNTCFR Register Field Definitions                                                                       */
#define CCNTCFR_COSTOTE           (1UL << 23)
#define CCNTCFR_C1CH0O            (1UL << 16)
#define CCNTCFR_CTME              (1UL << 15)
#define CCNTCFR_CTGEG             (1UL << 12)
#define CCNTCFR_CTGS              (1UL << 10)
#define CCNTCFR_CCKS              (1UL << 8)
#define CCNTCFR_CPSCV_SHIFT       (0)
#define CCNTCFR_CPSCV_MASK        (0xFUL)

/* DCNTCFR Register Field Definitions                                                                       */
#define DCNTCFR_ADCTGE            (1UL << 31)
#define DCNTCFR_ADCTSS            (1UL << 30)
#define DCNTCFR_ADTGS_SHIFT       (28)
#define DCNTCFR_ADTGS_MASK        (0x3UL << DCNTCFR_ADTGS_SHIFT)
#define DCNTCFR_ADTGEG            (1UL << 27)
#define DCNTCFR_ADPST             (1UL << 24)
#define DCNTCFR_DTME              (1UL << 15)
#define DCNTCFR_DCKS              (1UL << 8)
#define DCNTCFR_DPSCV_SHIFT       (0)
#define DCNTCFR_DPSCV_MASK        (0xFUL)

/* GCNTCFR Register Field Definitions                                                                       */
#define GCNTCFR_GTME              (1UL << 15)
#define GCNTCFR_GTGS_SHIFT        (12)
#define GCNTCFR_GTGS_MASK         (0x3UL << GCNTCFR_GTGS_SHIFT)
#define GCNTCFR_GTGEG             (1UL << 10)
#define GCNTCFR_GPSCV_SHIFT       (0)
#define GCNTCFR_GPSCV_MASK        (0xFUL)

/* EITISR Register Field Definitions                                                                        */
#define EITISR_ITI3S_SHIFT        (12)
#define EITISR_ITI3S_MASK         (0x3UL << EITISR_ITI3S_SHIFT)
#define EITISR_ITI2S_SHIFT        (8)
#define EITISR_ITI2S_MASK         (0x3UL << EITISR_ITI2S_SHIFT)
#define EITISR_ITI1S_SHIFT        (4)
#define EITISR_ITI1S_MASK         (0x3UL << EITISR_ITI1S_SHIFT)
#define EITISR_ITI0S_SHIFT        (0)
#define EITISR_ITI0S_MASK         (0x3UL << EITISR_ITI0S_SHIFT)

/* DICTR0 Register - PDMA / Interrupt control                                                               */
#define DICTR0_NCH0CDIE           (1UL << 30)
#define DICTR0_MCH1CDIE           (1UL << 29)
#define DICTR0_MCH0CDIE           (1UL << 28)
#define DICTR0_DCH0CCDE           (1UL << 26)
#define DICTR0_B0CH0CCDE          (1UL << 25)
#define DICTR0_A0CH0CCDE          (1UL << 24)
#define DICTR0_NCH0CCDE           (1UL << 22)
#define DICTR0_MCH1CCDE           (1UL << 21)
#define DICTR0_MCH0CCDE           (1UL << 20)
#define DICTR0_FJADJE             (1UL << 8)
#define DICTR0_SPFGE              (1UL << 5)
#define DICTR0_NPFGE              (1UL << 4)
#define DICTR0_ATMPE              (1UL << 2)
#define DICTR0_FPWMCLE            (1UL << 1)
#define DICTR0_ERSGE              (1UL << 0)

/* DICTR1 Register - Overflow / underflow interrupt control                                                 */
#define DICTR1_NUNDERIE           (1UL << 31)
#define DICTR1_MUNDERIE           (1UL << 30)
#define DICTR1_MOVERIE            (1UL << 28)
#define DICTR1_NOVERIE            (1UL << 26)
#define DICTR1_GOVERIE            (1UL << 24)
#define DICTR1_DOVERIE            (1UL << 20)
#define DICTR1_C1OVERIE           (1UL << 18)
#define DICTR1_C0OVERIE           (1UL << 16)
#define DICTR1_B2OVERIE           (1UL << 14)
#define DICTR1_B1OVERIE           (1UL << 12)
#define DICTR1_B0OVERIE           (1UL << 8)
#define DICTR1_A2OVERIE           (1UL << 6)
#define DICTR1_A1OVERIE           (1UL << 4)
#define DICTR1_A0OVERIE           (1UL << 0)

/* DICTR2 Register - Capture / compare interrupt control                                                    */
#define DICTR2_MCH1CCIE           (1UL << 29)
#define DICTR2_MCH0CCIE           (1UL << 28)
#define DICTR2_NCH0CCIE           (1UL << 26)
#define DICTR2_DCH1CCIE           (1UL << 21)
#define DICTR2_DCH0CCIE           (1UL << 20)
#define DICTR2_C1CH0CCIE          (1UL << 18)
#define DICTR2_B2CH0CCIE          (1UL << 14)
#define DICTR2_B1CH0CCIE          (1UL << 12)
#define DICTR2_B0CH3CCIE          (1UL << 11)
#define DICTR2_B0CH2CCIE          (1UL << 10)
#define DICTR2_B0CH1CCIE          (1UL << 9)
#define DICTR2_B0CH0CCIE          (1UL << 8)
#define DICTR2_A2CH0CCIE          (1UL << 6)
#define DICTR2_A1CH0CCIE          (1UL << 4)
#define DICTR2_A0CH1CCIE          (1UL << 1)
#define DICTR2_A0CH0CCIE          (1UL << 0)

/* INTSR0 Register                                                                                          */
#define IHTM_INTSR0_W1C_MASK  		(0x00007037UL)
#define IHTM_INTSR0_W0C_MASK  		(~IHTM_INTSR0_W1C_MASK)

/* Private variables ----------------------------------------------------------------------------------------*/

/* Private function prototypes ------------------------------------------------------------------------------*/


/** @defgroup IHTM_Module_TypeDef IHTM Module Register Structure
  * @brief  Per-module (A/B) register layout matching hardware offsets
  * @{
  */
typedef struct
{
  /* --- MTM registers: offset 0x000 ~ 0x054 ---                                                            */
  __IO u32 MCNTCFR0;          /*!< 0x000  Counter Configuration Register          													*/
  __IO u32 MCNTCFR1;          /*!< 0x004  Mode Configuration Register             													*/
  __IO u32 MCNTCFR2;          /*!< 0x008  Trigger Configuration Register          													*/
  __IO u32 MCNTCFR3;          /*!< 0x00C  Output Configuration Register           													*/
  __IO u32 MCNTCFR4;          /*!< 0x010  Channel Modulation Register             													*/
  __IO u32 MCNTCFR5;          /*!< 0x014  Channel Delay Register                  													*/
       u32 RESERVED0[2];      /*!< 0x018  Reserved                                													*/
  __IO u32 MCRRMXMN;          /*!< 0x020  Period Max/Min Register                 													*/
  __IO u32 MCH0MXMNCR;        /*!< 0x024  Channel-0 Compare Max/Min Register      													*/
  __IO u32 MCH1MXMNCR;        /*!< 0x028  Channel-1 Compare Max/Min Register      													*/
       u32 RESERVED1;         /*!< 0x02C  Reserved                                													*/
  __IO u32 MCNTR;             /*!< 0x030  Counter Register                        													*/
  __IO u32 MCRR;              /*!< 0x034  Period Register                         													*/
       u32 RESERVED2[2];      /*!< 0x038  Reserved                                													*/
  __IO u32 MCH0CCR;           /*!< 0x040  Channel-0 Compare Register              													*/
  __IO u32 MCH1CCR;           /*!< 0x044  Channel-1 Compare Register              													*/
       u32 RESERVED3[2];      /*!< 0x048  Reserved                                													*/
  __IO u32 MCH0ACR;           /*!< 0x050  Channel-0 Asymmetric Compare Register   													*/
  __IO u32 MCH1ACR;           /*!< 0x054  Channel-1 Asymmetric Compare Register   													*/
       u32 RESERVED4[2];      /*!< 0x058  Reserved                                													*/

  /* --- Phase detection: offset 0x060 ---                                                                  */
  __IO u32 PPDC0;             /*!< 0x060  Phase Detection Control Register 0      													*/
  __IO u32 PPDC1;             /*!< 0x064  Phase Detection Control Register 1      													*/
       u32 RESERVED5[2];      /*!< 0x068  Reserved                                													*/

  /* --- Start circuit: offset 0x070 ---                                                                    */
  __IO u32 STC0;              /*!< 0x070  Start Control Register 0                													*/
  __IO u32 STC1;              /*!< 0x074  Start Control Register 1                													*/
  __IO u32 STC2;              /*!< 0x078  Start Control Register 2                													*/
       u32 RESERVED6[1];      /*!< 0x07C  Reserved                                													*/
  __IO u32 ST0C;              /*!< 0x080  Start Trigger 0 Control Register        													*/
  __IO u32 ST1C;              /*!< 0x084  Start Trigger 1 Control Register        													*/
       u32 RESERVED7[1];      /*!< 0x088  Reserved                                													*/

  /* NB: offset 0x08C = EITISR (shared, NOT per-module, access via HT_IHTM_TypeDef)                         */
       u32 RESERVED8;         /*!< 0x08C  Reserved (EITISR at top level)          													*/

  /* --- ERSG: offset 0x090 ---                                                                             */
  __IO u32 ERSGCS;            /*!< 0x090  ERSG Control Status Register            													*/

  /* NB: offset 0x094~0x09C = ERSGC0/1/2 (shared, NOT per-module)                                           */
       u32 RESERVED_ERSGC[3]; /*!< 0x094  Reserved (ERSGC0-2 at top level)        													*/
       u32 RESERVED9[2];      /*!< 0x0A0  Reserved                                													*/

  /* --- Jitter: offset 0x0A8 ---                                                                           */
  __IO u32 FJCFR0;            /*!< 0x0A8  Jitter Control Register 0               													*/
  __IO u32 FJCFR1;            /*!< 0x0AC  Jitter Control Register 1               													*/
  __IO u32 FJ0C;              /*!< 0x0B0  Jitter Time Region 0 Control            													*/
  __IO u32 FJ1C;              /*!< 0x0B4  Jitter Time Region 1 Control            													*/
  __IO u32 FJ2C;              /*!< 0x0B8  Jitter Time Region 2 Control            													*/
  __IO u32 FJ3C;              /*!< 0x0BC  Jitter Time Region 3 Control            													*/

  /* --- NTM: offset 0x0C0 ---                                                                              */
  __IO u32 NCNTCFR;           /*!< 0x0C0  N-Timer Configuration Register          													*/
  __IO u32 NCNTR;             /*!< 0x0C4  N-Timer Counter Register                													*/
  __IO u32 NCRR;              /*!< 0x0C8  N-Timer Period Register                 													*/
  __IO u32 NCH0CCR;           /*!< 0x0CC  N-Timer Channel-0 Compare Register      													*/

  /* --- Interrupt status: offset 0x0D0 ---                                                                 */
  __IO u32 INTSR0;            /*!< 0x0D0  Interrupt Status Register 0             													*/
  __IO u32 INTSR1;            /*!< 0x0D4  Interrupt Status Register 1             													*/
  __IO u32 INTSR2;            /*!< 0x0D8  Interrupt Status Register 2             													*/
  __IO u32 INTSR3;            /*!< 0x0DC  Interrupt Status Register 3             													*/
       u32 RESERVED10[4];     /*!< 0x0E0  Reserved                                													*/

  /* --- PDMA: offset 0x0F0 ---                                                                             */
  __IO u32 DICTR0;            /*!< 0x0F0  PDMA Interrupt Control Register 0       													*/
  __IO u32 DICTR1;            /*!< 0x0F4  PDMA Interrupt Control Register 1       													*/
  __IO u32 DICTR2;            /*!< 0x0F8  PDMA Interrupt Control Register 2       													*/
  __IO u32 DICTR3;            /*!< 0x0FC  PDMA Interrupt Control Register 3       													*/

  /* --- ATM: offset 0x100 ---                                                                              */
  __IO u32 ACNTCFR;           /*!< 0x100  A-Timer Configuration Register          													*/
       u32 RESERVED11[1];     /*!< 0x104  Reserved                                													*/
  __IO u32 A0CNTR;            /*!< 0x108  A0-Timer Counter Register               													*/
  __IO u32 A1CNTR;            /*!< 0x10C  A1-Timer Counter Register               													*/
  __IO u32 A2CNTR;            /*!< 0x110  A2-Timer Counter Register               													*/
       u32 RESERVED12[1];     /*!< 0x114  Reserved                                													*/
  __IO u32 A0CH0CCR;          /*!< 0x118  A0-Timer Channel-0 Compare Register     													*/
  __IO u32 A0CH1CCR;          /*!< 0x11C  A0-Timer Channel-1 Compare Register     													*/
       u32 RESERVED13[2];     /*!< 0x120  Reserved                                													*/
  __IO u32 A1CH0CCR;          /*!< 0x128  A1-Timer Channel-0 Compare Register     													*/
       u32 RESERVED14[1];     /*!< 0x12C  Reserved                                													*/
  __IO u32 A2CH0CCR;          /*!< 0x130  A2-Timer Channel-0 Compare Register     													*/
       u32 RESERVED15[3];     /*!< 0x134  Reserved                                													*/

  /* --- BTM: offset 0x140 ---                                                                              */
  __IO u32 BCNTCFR;           /*!< 0x140  B-Timer Configuration Register          													*/
       u32 RESERVED16[1];     /*!< 0x144  Reserved                                													*/
  __IO u32 B0CNTR;            /*!< 0x148  B0-Timer Counter Register               													*/
  __IO u32 B1CNTR;            /*!< 0x14C  B1-Timer Counter Register               													*/
  __IO u32 B2CNTR;            /*!< 0x150  B2-Timer Counter Register               													*/
       u32 RESERVED17[3];     /*!< 0x154  Reserved                                													*/
  __IO u32 B0CH0CCR;          /*!< 0x160  B0-Timer Channel-0 Compare Register     													*/
  __IO u32 B0CH1CCR;          /*!< 0x164  B0-Timer Channel-1 Compare Register     													*/
  __IO u32 B0CH2CCR;          /*!< 0x168  B0-Timer Channel-2 Compare Register     													*/
  __IO u32 B0CH3CCR;          /*!< 0x16C  B0-Timer Channel-3 Compare Register     													*/
  __IO u32 B1CH0CCR;          /*!< 0x170  B1-Timer Channel-0 Compare Register     													*/
       u32 RESERVED18[1];     /*!< 0x174  Reserved                                													*/
  __IO u32 B2CH0CCR;          /*!< 0x178  B2-Timer Channel-0 Compare Register     													*/
       u32 RESERVED19[1];     /*!< 0x17C  Reserved                                													*/

  /* --- CTM: offset 0x180 ---                                                                              */
  __IO u32 CCNTCFR;           /*!< 0x180  C-Timer Configuration Register          													*/
       u32 RESERVED20[1];     /*!< 0x184  Reserved                                													*/
  __IO u32 C0CNTR;            /*!< 0x188  C0-Timer Counter Register               													*/
  __IO u32 C1CNTR;            /*!< 0x18C  C1-Timer Counter Register               													*/
       u32 RESERVED21[2];     /*!< 0x190  Reserved                                													*/
  __IO u32 C0CRR;             /*!< 0x198  C0-Timer Period Register                													*/
  __IO u32 C1CRR;             /*!< 0x19C  C1-Timer Period Register                													*/
       u32 RESERVED22[2];     /*!< 0x1A0  Reserved                                													*/
  __IO u32 C1CH0CCR;          /*!< 0x1A8  C1-Timer Channel-0 Compare Register     													*/
       u32 RESERVED23[1];     /*!< 0x1AC  Reserved                                													*/

  /* --- DTM: offset 0x1B0 ---                                                                              */
  __IO u32 DCNTCFR;           /*!< 0x1B0  D-Timer Configuration Register          													*/
       u32 RESERVED25[1];     /*!< 0x1B4  Reserved                                													*/
  __IO u32 DCNTR;             /*!< 0x1B8  D-Timer Counter Register                													*/
  __IO u32 DCRR;              /*!< 0x1BC  D-Timer Period Register                 													*/
  __IO u32 DCH0CCR;           /*!< 0x1C0  D-Timer Channel-0 Compare Register      													*/
  __IO u32 DCH1CCR;           /*!< 0x1C4  D-Timer Channel-1 Compare Register      													*/
       u32 RESERVED26[2];     /*!< 0x1C8  Reserved                                													*/

  /* --- GTM: offset 0x1D0 ---                                                                              */
  __IO u32 GCNTCFR;           /*!< 0x1D0  G-Timer Configuration Register          													*/
       u32 RESERVED27[1];     /*!< 0x1D4  Reserved                                													*/
  __IO u32 GCNTR;             /*!< 0x1D8  G-Timer Counter Register                													*/
       u32 RESERVED28[1];     /*!< 0x1DC  Reserved                                													*/
  __IO u32 GCRR;              /*!< 0x1E0  G-Timer Period Register                 													*/
       u32 RESERVED29[1];     /*!< 0x1E4  Reserved                                													*/
  __IO u32 GPR0;              /*!< 0x1E8  G-Timer Preload Register 0              													*/
  __IO u32 GPR1;              /*!< 0x1EC  G-Timer Preload Register 1              													*/
  __IO u32 GPR2;              /*!< 0x1F0  G-Timer Preload Register 2              													*/
  __IO u32 GPR3;              /*!< 0x1F4  G-Timer Preload Register 3              													*/
       u32 RESERVED30[2];     /*!< 0x1F8  Reserved (size pad to 0x200)            													*/
} IHTM_Module_TypeDef;
/**
  * @}
  */

/*********************************************************************************************************//**
 * @brief Get the pointer to the A-module register set or B-module register set.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @retval Pointer to the start of the selected module's register group
 ************************************************************************************************************/
static IHTM_Module_TypeDef* _IHTM_GetModuleReg(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module)
{
  if (Module == IHTM_MODULE_A)
  {
    return (IHTM_Module_TypeDef*)&IHTMx->A_MCNTCFR0;
  }
  else
  {
    return (IHTM_Module_TypeDef*)&IHTMx->B_MCNTCFR0;
  }
}

/*********************************************************************************************************//**
 * @brief Configure the clock source and prescaler of a timer module clock.
 * @param pu32Reg: Pointer to the clock configuration register (BCNTCFR / CCNTCFR / DCNTCFR / STC0)
 * @param ClockSource: Specify the clock source.
 *        This parameter can be one of the following values:
 *        @arg IHTM_CLOCK_FSELF : F_self clock
 *        @arg IHTM_CLOCK_FMCK   : F_mck clock
 * @param Prescaler: clock prescaler value (4-bit)
 * @param CksBit: clock source select bit mask
 * @param PscMask: prescaler field mask
 * @param PscShift: prescaler field bit shift
 * @retval None
 ************************************************************************************************************/
//static void _IHTM_ClockConfig(vu32* pu32Reg, IHTM_CLOCK_Enum ClockSource, u16 Prescaler,
//                              u32 CksBit, u32 PscMask, u32 PscShift)
static void _IHTM_ClockConfig(volatile u32* pu32Reg, IHTM_CLOCK_Enum ClockSource, u16 Prescaler,
                              u32 CksBit, u32 PscMask, u32 PscShift)
{
  u32 wTmpReg;

  wTmpReg = *pu32Reg;

  if (ClockSource == IHTM_CLOCK_FMCK)
  {
    wTmpReg |= CksBit;
  }
  else
  {
    wTmpReg &= ~CksBit;
  }

  wTmpReg = (wTmpReg & ~PscMask) | (((u32)Prescaler << PscShift) & PscMask);

  *pu32Reg = wTmpReg;
}

/*********************************************************************************************************//**
 * @brief Decode the register selector field of an IHTM_FLAG_xxx constant and return the
 *        pointer to the matching INTSR register.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Selector: register selector field extracted from the flag constant
 *        This parameter can be one of the following values:
 *        @arg IHTM_SR_COMMON   : Common flags
 *        @arg IHTM_SR_OVERFLOW : Timer overflow / underflow flags
 *        @arg IHTM_SR_CAPCMP   : Capture / compare match flags
 *        @arg IHTM_SR_OVERCAP  : Over-capture flags
 * @retval Pointer to the selected INTSR register
 ************************************************************************************************************/
static vu32* _IHTM_GetFlagRegister(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u32 Selector)
{
  vu32* pIntsrBase;

  if (Module == IHTM_MODULE_A)
  {
    pIntsrBase = (vu32*)&IHTMx->A_INTSR0;
  }
  else
  {
    pIntsrBase = (vu32*)&IHTMx->B_INTSR0;
  }

  switch (Selector)
  {
    /* INTSR1: timer overflow / underflow flags                                                             */
    case IHTM_SR_OVERFLOW:  return pIntsrBase + 1;
    /* INTSR2: capture / compare match flags                                                                */
    case IHTM_SR_CAPCMP:    return pIntsrBase + 2;
    /* INTSR3: over-capture flags (status only)                                                             */
    case IHTM_SR_OVERCAP:   return pIntsrBase + 3;
    /* INTSR0: common flags                                                                                 */
    case IHTM_SR_COMMON:
    default:                return pIntsrBase;
  }
}

/*********************************************************************************************************//**
 * @brief Decode the register selector field of an IHTM_INT_xxx constant and return the
 *        pointer to the matching DICTR register.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Selector: register selector field extracted from the interrupt constant
 *        This parameter can be one of the following values:
 *        @arg IHTM_SR_COMMON   : Common interrupts
 *        @arg IHTM_SR_OVERFLOW : Timer overflow / underflow interrupts
 *        @arg IHTM_SR_CAPCMP   : Capture / compare match interrupts
 *        @arg IHTM_SR_OVERCAP  : Over-capture interrupts
 * @retval Pointer to the selected DICTR register
 ************************************************************************************************************/
static vu32* _IHTM_GetIntRegister(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u32 Selector)
{
  vu32* pDicBase;

  if (Module == IHTM_MODULE_A)
  {
    pDicBase = (vu32*)&IHTMx->A_DICTR0;
  }
  else
  {
    pDicBase = (vu32*)&IHTMx->B_DICTR0;
  }

  switch (Selector)
  {
    /* DICTR1: overflow / underflow interrupts                                                              */
    case IHTM_SR_OVERFLOW:  return pDicBase + 1;
    /* DICTR2: capture / compare interrupts                                                                 */
    case IHTM_SR_CAPCMP:    return pDicBase + 2;
    /* DICTR0: common interrupts                                                                            */
    case IHTM_SR_COMMON:
    default:                return pDicBase;
  }
}

/*********************************************************************************************************//**
 * @addtogroup IHTM_MTM_Functions
 * @{
 ************************************************************************************************************/

/*********************************************************************************************************//**
 * @brief De-initialize the IHTM MTM (Timer M) registers to their default reset values.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @retval None
 ************************************************************************************************************/
void IHTM_MTM_DeInit(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));

  /* Reset the MTM registers to their default reset values.                                                */
  /* MCNTCFR0 reset: MCH0MXE | MCH1MXE | MCRRMXE = 1 (max limit enable)                                     */
  mod->MCNTCFR0   = 0x00E00000;
  mod->MCNTCFR1   = 0x00000000;
  mod->MCNTCFR2   = 0x00000000;
  mod->MCNTCFR3   = 0x00000000;
  mod->MCNTCFR4   = 0x00000000;
  mod->MCNTCFR5   = 0x00000000;
  /* MCRRMXMN reset: MCRRMX = 0xFFFF, MCRVMN = 0x0000                                                       */
  mod->MCRRMXMN   = 0xFFFF0000;
  mod->MCH0MXMNCR = 0xFFFF0000;
  mod->MCH1MXMNCR = 0xFFFF0000;
  mod->MCNTR      = 0x00000000;
  mod->MCRR       = 0x0000FFFF;
  mod->MCH0CCR    = 0x00000000;
  mod->MCH1CCR    = 0x00000000;
  mod->MCH0ACR    = 0x00000000;
  mod->MCH1ACR    = 0x00000000;
}

/*********************************************************************************************************//**
 * @brief Enable or disable the IHTM MTM (Timer M).
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param NewState: ENABLE or DISABLE
 * @retval None
 ************************************************************************************************************/
void IHTM_MTM_Cmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, ControlStatus NewState)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_CONTROL_STATUS(NewState));

  if (NewState != DISABLE)
  {
    mod->MCNTCFR0 |= MCNTCFR0_MTME;
  }
  else
  {
    mod->MCNTCFR0 &= ~MCNTCFR0_MTME;
  }
}

/*********************************************************************************************************//**
 * @brief Initialize the IHTM MTM time base according to the specified parameters.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param MTM_Init: Point to a \ref IHTM_MTM_TimeBaseInitTypeDef structure that contains the configuration
 *                information.
 * @retval None
 ************************************************************************************************************/
void IHTM_MTM_TimeBaseInit(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_MTM_TimeBaseInitTypeDef* MTM_Init)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);
  u32 wMcncfr0;

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_MTM_MODE(MTM_Init->MTM_Mode));
  Assert_Param(IS_IHTM_MTM_OMD(MTM_Init->MTM_OperationMode));
  Assert_Param(IS_IHTM_PSC(MTM_Init->MTM_Prescaler));

  /* Set the MTM mode, operation mode, and prescaler                                                        */
  wMcncfr0 = mod->MCNTCFR0;
  wMcncfr0 &= ~(MCNTCFR0_MMD_MASK | MCNTCFR0_OMD_MASK | MCNTCFR0_MPSCV_MASK);
  wMcncfr0 |= (u32)(MTM_Init->MTM_Mode << MCNTCFR0_MMD_SHIFT) | MTM_Init->MTM_OperationMode | (MTM_Init->MTM_Prescaler & MCNTCFR0_MPSCV_MASK);
  mod->MCNTCFR0 = wMcncfr0;

  /* Set the MTM period (MCRR)                                                                              */
  mod->MCRR = (u32)MTM_Init->MTM_Period;

  /* Set MTM period max/min limits                                                                          */
  mod->MCRRMXMN = ((u32)MTM_Init->MTM_Period_Max << 16) | (u32)MTM_Init->MTM_Period_Min;

  /* Set period max limit enable                                                                            */
  if (MTM_Init->MTM_PeriodMaxEn != DISABLE)
  {
    mod->MCNTCFR0 |= MCNTCFR0_MCRRMXE;
  }
  else
  {
    mod->MCNTCFR0 &= ~MCNTCFR0_MCRRMXE;
  }
}

/*********************************************************************************************************//**
 * @brief Fill each IHTM_MTM_TimeBaseInitTypeDef member with its default value.
 * @param MTM_Init: Point to a \ref IHTM_MTM_TimeBaseInitTypeDef structure.
 * @retval None
 ************************************************************************************************************/
void IHTM_MTM_TimeBaseStructInit(IHTM_MTM_TimeBaseInitTypeDef* MTM_Init)
{
  /* Reset the init structure values                                                                        */
  MTM_Init->MTM_Mode           = IHTM_MTM_MODE_SINGLE_UP;
  MTM_Init->MTM_OperationMode  = IHTM_MTM_OMD_POT_DETECT;
  MTM_Init->MTM_Prescaler      = 0;
  MTM_Init->MTM_Period         = 0xFFFF;
  MTM_Init->MTM_Period_Max     = 0xFFFF;
  MTM_Init->MTM_Period_Min     = 0x0000;
  MTM_Init->MTM_PeriodMaxEn    = DISABLE;
}

/*********************************************************************************************************//**
 * @brief Initialize the IHTM MTM channel output according to the specified parameters.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param MTM_OutputInit: Point to a \ref IHTM_MTM_OutputInitTypeDef structure that contains the configuration
 *                information.
 * @retval None
 ************************************************************************************************************/
void IHTM_MTM_OutputInit(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_MTM_OutputInitTypeDef* MTM_OutputInit)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);
  u32 wMcncfr3;

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_CH(MTM_OutputInit->Channel));

  if (MTM_OutputInit->Channel == IHTM_CH_0)
  {
    /* Channel 0 output mode                                                                                */
    wMcncfr3 = mod->MCNTCFR3;
    wMcncfr3 &= ~(MCNTCFR3_MCH0OM_MASK | MCNTCFR3_CH0E | MCNTCFR3_CH0NE);
    wMcncfr3 |= (MTM_OutputInit->OutputMode << MCNTCFR3_MCH0OM_SHIFT);
    if (MTM_OutputInit->ChannelState != DISABLE)
    {
      wMcncfr3 |= MCNTCFR3_CH0E;
    }
    if (MTM_OutputInit->ChannelNState != DISABLE)
    {
      wMcncfr3 |= MCNTCFR3_CH0NE;
    }
    mod->MCNTCFR3 = wMcncfr3;

    /* Set the channel 0 compare values (MCH0CCR, MCH0ACR)                                                  */
    mod->MCH0CCR = (u32)MTM_OutputInit->CompareValue;
    mod->MCH0ACR = (u32)MTM_OutputInit->AsymmetricValue;

    /* Set the channel 0 compare max/min limits (MCH0MXMNCR)                                                */
    mod->MCH0MXMNCR = ((u32)MTM_OutputInit->CompareMax << 16) | (u32)MTM_OutputInit->CompareMin;

    /* Set the channel 0 compare register selection(CH0RLBF)                                                */
    mod->MCNTCFR0 = (mod->MCNTCFR0 & ~MCNTCFR0_CH0RLBF) |  (u32)(MTM_OutputInit->CapRegSel << MCNTCFR0_CH0RLBF_SHIFT);

    /* Channel 0 max limit enable                                                                           */
    if (MTM_OutputInit->CompareMaxEn != DISABLE)
    {
      mod->MCNTCFR0 |= MCNTCFR0_MCH0MXE;
    }
    else
    {
      mod->MCNTCFR0 &= ~MCNTCFR0_MCH0MXE;
    }
  }
  else /* IHTM_CH_1 */
  {
    /* Channel 1 output mode                                                                                */
    wMcncfr3 = mod->MCNTCFR3;
    wMcncfr3 &= ~(MCNTCFR3_MCH1OM_MASK | MCNTCFR3_CH1E | MCNTCFR3_CH1NE);
    wMcncfr3 |= (MTM_OutputInit->OutputMode << MCNTCFR3_MCH1OM_SHIFT);
    if (MTM_OutputInit->ChannelState != DISABLE)
    {
      wMcncfr3 |= MCNTCFR3_CH1E;
    }
    if (MTM_OutputInit->ChannelNState != DISABLE)
    {
      wMcncfr3 |= MCNTCFR3_CH1NE;
    }
    mod->MCNTCFR3 = wMcncfr3;

    /* Set the channel 1 compare values (MCH1CCR, MCH1ACR)                                                  */
    mod->MCH1CCR = (u32)MTM_OutputInit->CompareValue;
    mod->MCH1ACR = (u32)MTM_OutputInit->AsymmetricValue;

    /* Set the channel 1 compare max/min limits (MCH1MXMNCR)                                                */
    mod->MCH1MXMNCR = ((u32)MTM_OutputInit->CompareMax << 16) | (u32)MTM_OutputInit->CompareMin;

    /* Set the channel 1 compare register selection(CH1RLBF)                                                */
    mod->MCNTCFR0 = (mod->MCNTCFR0 & ~MCNTCFR0_CH1RLBF) |  (u32)(MTM_OutputInit->CapRegSel << MCNTCFR0_CH1RLBF_SHIFT);

    /* Channel 1 max limit enable                                                                           */
    if (MTM_OutputInit->CompareMaxEn != DISABLE)
    {
      mod->MCNTCFR0 |= MCNTCFR0_MCH1MXE;
    }
    else
    {
      mod->MCNTCFR0 &= ~MCNTCFR0_MCH1MXE;
    }
  }
}

/*********************************************************************************************************//**
 * @brief Fill each IHTM_MTM_OutputInitTypeDef member with its default value.
 * @param MTM_OutputInit: Point to a \ref IHTM_MTM_OutputInitTypeDef structure.
 * @retval None
 ************************************************************************************************************/
void IHTM_MTM_OutputStructInit(IHTM_MTM_OutputInitTypeDef* MTM_OutputInit)
{
  /* Reset the init structure values                                                                        */
  MTM_OutputInit->Channel         = IHTM_CH_0;
  MTM_OutputInit->OutputMode      = IHTM_MTM_CH_OM_FORCE_INACTIVE;
  MTM_OutputInit->CapRegSel       = IHTM_MTM_CHRLBF_CCR;
  MTM_OutputInit->ChannelState    = DISABLE;
  MTM_OutputInit->ChannelNState         = DISABLE;
  MTM_OutputInit->CompareValue    = 0;
  MTM_OutputInit->AsymmetricValue = 0;
  MTM_OutputInit->CompareMax      = 0xFFFF;
  MTM_OutputInit->CompareMin      = 0x0000;
  MTM_OutputInit->CompareMaxEn    = DISABLE;
}

/*********************************************************************************************************//**
 * @brief Configure the IHTM MTM channel output mode.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Channel: Specify the this MTM channel.
 *        This parameter can be one of the following values:
 *         @arg IHTM_CH_0 : channel 0
 *         @arg IHTM_CH_1 : channel 1
 * @param OutputMode: Specify the MTM output mode.
 *        This parameter can be one of the following values:
 *        @arg IHTM_MTM_CH_OM_LOW_FLOAT      : Low when CNT < CCR, else float
 *        @arg IHTM_MTM_CH_OM_HIGH_FLOAT     : High when CNT < CCR, else float
 *        @arg IHTM_MTM_CH_OM_HIGH_LOW       : High when CNT < CCR, else low
 *        @arg IHTM_MTM_CH_OM_FORCE_INACTIVE : Force inactive (0)
 *        @arg IHTM_MTM_CH_OM_FORCE_ACTIVE   : Force active (1)
 *        @arg IHTM_MTM_CH_OM_PWM1           : PWM mode 1
 *        @arg IHTM_MTM_CH_OM_PWM2           : PWM mode 2
 *        @arg IHTM_MTM_CH_OM_ASYM_PWM1      : Asymmetric PWM mode 1
 *        @arg IHTM_MTM_CH_OM_ASYM_PWM2      : Asymmetric PWM mode 2
 * @retval None
 ************************************************************************************************************/
void IHTM_MTM_OutputModeConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_CH_Enum Channel, IHTM_MTM_CH_OM_Enum OutputMode)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_CH(Channel));
  Assert_Param(IS_IHTM_MTM_CH_OM(OutputMode));

  if (Channel == IHTM_CH_0)
  {
    mod->MCNTCFR3 = (mod->MCNTCFR3 & ~MCNTCFR3_MCH0OM_MASK) | (OutputMode << MCNTCFR3_MCH0OM_SHIFT);
  }
  else
  {
    mod->MCNTCFR3 = (mod->MCNTCFR3 & ~MCNTCFR3_MCH1OM_MASK) | (OutputMode << MCNTCFR3_MCH1OM_SHIFT);
  }
}

/*********************************************************************************************************//**
 * @brief Enable or disable the IHTM MTM channel output.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Channel: Specify the MTC channel.
 *        This parameter can be one of the following values:
 *        @arg IHTM_CH_0 : channel 0
 *        @arg IHTM_CH_1 : channel 1
 * @param NewState: ENABLE or DISABLE
 * @retval None
 ************************************************************************************************************/
void IHTM_MTM_ChannelCmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_CH_Enum Channel, ControlStatus NewState)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_CH(Channel));
  Assert_Param(IS_CONTROL_STATUS(NewState));

  if (Channel == IHTM_CH_0)
  {
    if (NewState != DISABLE)
    {
      mod->MCNTCFR3 |= MCNTCFR3_CH0E;
    }
    else
    {
      mod->MCNTCFR3 &= ~MCNTCFR3_CH0E;
    }
  }
  else
  {
    if (NewState != DISABLE)
    {
      mod->MCNTCFR3 |= MCNTCFR3_CH1E;
    }
    else
    {
      mod->MCNTCFR3 &= ~MCNTCFR3_CH1E;
    }
  }
}

/*********************************************************************************************************//**
 * @brief Enable or disable the IHTM MTM channelN output.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Channel: Specify the MTM channel.
 *        This parameter can be one of the following values:
 *        @arg IHTM_CH_0 : channel 0
 *        @arg IHTM_CH_1 : channel 1
 * @param NewState: ENABLE or DISABLE
 * @retval None
 ************************************************************************************************************/
void IHTM_MTM_ChannelNCmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_CH_Enum Channel, ControlStatus NewState)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_CH(Channel));
  Assert_Param(IS_CONTROL_STATUS(NewState));

  if (Channel == IHTM_CH_0)
  {
    if (NewState != DISABLE)
    {
      mod->MCNTCFR3 |= MCNTCFR3_CH0NE;
    }
    else
    {
      mod->MCNTCFR3 &= ~MCNTCFR3_CH0NE;
    }
  }
  else
  {
    if (NewState != DISABLE)
    {
      mod->MCNTCFR3 |= MCNTCFR3_CH1NE;
    }
    else
    {
      mod->MCNTCFR3 &= ~MCNTCFR3_CH1NE;
    }
  }
}

/*********************************************************************************************************//**
 * @brief Set the IHTM MTM counter reload value.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Period: period value (16-bit)
 * @retval None
 ************************************************************************************************************/
void IHTM_MTM_SetCounterReload(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u16 Period)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));

  /* Set the MTM period register (MCRR)                                                                     */
  mod->MCRR = (u32)Period;
}

/*********************************************************************************************************//**
 * @brief Get the IHTM MTM counter reload value.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @retval Period value (16-bit)
 ************************************************************************************************************/
u16 IHTM_MTM_GetCounterReload(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));

  /* Return the MTM period register value (MCRR)                                                            */
  return (u16)(mod->MCRR);
}

/*********************************************************************************************************//**
 * @brief Set the IHTM MTM channel capture/compare value.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Channel: Specify the MTM channel.
 *        This parameter can be one of the following values:
 *        @arg IHTM_CH_0 : channel 0
 *        @arg IHTM_CH_1 : channel 1
 * @param Compare: compare value (16-bit)
 * @retval None
 ************************************************************************************************************/
void IHTM_MTM_SetCaptureCompare(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_CH_Enum Channel, u16 Compare)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  vu32* pMchccr = (vu32*)&mod->MCH0CCR + Channel;

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_CH(Channel));

  /* Set the channel capture/compare register                                                               */
  *pMchccr = (u32)Compare;
}

/*********************************************************************************************************//**
 * @brief Get the IHTM MTM channel capture/compare value.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Channel: Specify the MTM channel.
 *        This parameter can be one of the following values:
 *        @arg IHTM_CH_0 : channel 0
 *        @arg IHTM_CH_1 : channel 1
 * @retval Compare value (16-bit)
 ************************************************************************************************************/
u16 IHTM_MTM_GetCaptureCompare(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_CH_Enum Channel)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  vu32* pMchccr = (vu32*)&mod->MCH0CCR + Channel;

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_CH(Channel));

  return (u16)(*pMchccr);
}


/*********************************************************************************************************//**
 * @brief Get the IHTM MTM counter value.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @retval Counter value (16-bit)
 ************************************************************************************************************/
u16 IHTM_MTM_GetCounter(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));

  /* Return the MTM counter register value (MCNTR)                                                          */
  return (u16)(mod->MCNTR);
}

/*********************************************************************************************************//**
 * @brief Configure the IHTM MTM prescaler.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Prescaler: prescaler value (0 ~ 15)
 * @retval None
 ************************************************************************************************************/
void IHTM_MTM_PrescalerConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u16 Prescaler)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_PSC(Prescaler));

  mod->MCNTCFR0 = (mod->MCNTCFR0 & ~MCNTCFR0_MPSCV_MASK) | (Prescaler & MCNTCFR0_MPSCV_MASK);
}

/*********************************************************************************************************//**
 * @brief Configure the IHTM MTM dead time.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param DeadTime: dead time value (16-bit)
 * @param NewState: ENABLE or DISABLE
 * @retval None
 ************************************************************************************************************/
void IHTM_MTM_DeadTimeConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u16 DeadTime, ControlStatus NewState)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_CONTROL_STATUS(NewState));

  mod->MCNTCFR2 = (mod->MCNTCFR2 & ~MCNTCFR2_CHDTG_MASK) | ((u32)DeadTime << MCNTCFR2_CHDTG_SHIFT);

  if (NewState != DISABLE)
  {
    mod->MCNTCFR2 |= MCNTCFR2_DTE;
  }
  else
  {
    mod->MCNTCFR2 &= ~MCNTCFR2_DTE;
  }
}

/*********************************************************************************************************//**
 * @brief Configure the IHTM MTM channel output signal.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Pols: Specify the MTM pretect output level selection.
 *        This parameter can be one of the following values:
 *        @arg IHTM_MTM_POLS_FLOAT : PWM protect output level float
 *        @arg IHTM_MTM_POLS_MSS   : PWM protect output level according to MSS
 * @param CHO: Specify the MTM channel output signal selection.
 *        This parameter can be one of the following values:
 *        @arg IHTM_MTM_MSS_PWM : PWM signal output
 *        @arg IHTM_MTM_MSS_SW  : S/W signal output
 * @param CHNO: Specify the MTM channel Complementary output signal selection.
 *        This parameter can be one of the following values:
 *        @arg IHTM_MTM_MSS_PWM : PWM signal output
 *        @arg IHTM_MTM_MSS_SW  : S/W signal output
 * @retval None
 ************************************************************************************************************/
void IHTM_MTM_OutputSignalConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_MTM_POLS_Enum Pols, IHTM_MTM_MSS_Enum CHO, IHTM_MTM_MSS_Enum CHNO)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_MTM_POLS(Pols));
  Assert_Param(IS_IHTM_MTM_MSS(CHO));
  Assert_Param(IS_IHTM_MTM_MSS(CHNO));

  mod->MCNTCFR3 &= ~(MCNTCFR3_POLS | MCNTCFR3_MSS0 | MCNTCFR3_MSS1);

  mod->MCNTCFR3 |= (Pols << MCNTCFR3_POLS_SHIFT);

  if (CHO == IHTM_MTM_MSS_SW)
  {
    mod->MCNTCFR3 |= MCNTCFR3_MSS0;
  }
  if (CHNO == IHTM_MTM_MSS_SW)
  {
    mod->MCNTCFR3 |= MCNTCFR3_MSS1;
  }
}

/*********************************************************************************************************//**
 * @brief Configure the IHTM MTM channel output mask data.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param ChoMask: Specify the MTM channel output mask data(MSD0).
 *        This parameter can be one of the following values:
 *        @arg LOW  : Logic low
 *        @arg HIGH : Logic high
 * @param ChnoMask: Specify the MTM channel Complementary output mask data(MSD1).
 *        This parameter can be one of the following values:
 *        @arg LOW  : Logic low
 *        @arg HIGH : Logic high
 * @retval None
 ************************************************************************************************************/
void IHTM_MTM_OutputSignalMaskConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, OutputData ChoMask, OutputData ChnoMask)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));

  mod->MCNTCFR3 &= ~(MCNTCFR3_MSD0 | MCNTCFR3_MSD1);

  if (ChoMask == HIGH)
  {
    mod->MCNTCFR3 |= MCNTCFR3_MSD0;
  }

  if (ChnoMask == HIGH)
  {
    mod->MCNTCFR3 |= MCNTCFR3_MSD1;
  }
}

/*********************************************************************************************************//**
 * @brief Configure the IHTM MTM max/min limit values.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param PeriodMax: MCRR max limit value
 * @param PeriodMin: MCRR min limit value
 * @param Ch0Max: MCH0CCR max limit value
 * @param Ch0Min: MCH0CCR min limit value
 * @param Ch1Max: MCH1CCR max limit value
 * @param Ch1Min: MCH1CCR min limit value
 * @retval None
 ************************************************************************************************************/
void IHTM_MTM_MaxMinConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module,
                           u16 PeriodMax, u16 PeriodMin,
                           u16 Ch0Max, u16 Ch0Min,
                           u16 Ch1Max, u16 Ch1Min)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM_MODULE(Module));

  /* Set the period max/min limits (MCRRMXMN)                                                               */
  mod->MCRRMXMN = ((u32)PeriodMax << 16) | (u32)PeriodMin;

  /* Set the channel 0 compare max/min limits (MCH0MXMNCR)                                                  */
  mod->MCH0MXMNCR = ((u32)Ch0Max << 16) | (u32)Ch0Min;

  /* Set the channel 1 compare max/min limits (MCH1MXMNCR)                                                  */
  mod->MCH1MXMNCR = ((u32)Ch1Max << 16) | (u32)Ch1Min;
}

/*********************************************************************************************************//**
 * @brief Enable or disable the IHTM MTM max limit function.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param PeriodEn: ENABLE or DISABLE for MCRR max limit
 * @param Ch0En: ENABLE or DISABLE for MCH0CCR max limit
 * @param Ch1En: ENABLE or DISABLE for MCH1CCR max limit
 * @retval None
 ************************************************************************************************************/
void IHTM_MTM_MaxLimitCmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, ControlStatus PeriodEn, ControlStatus Ch0En, ControlStatus Ch1En)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_CONTROL_STATUS(PeriodEn));
  Assert_Param(IS_CONTROL_STATUS(Ch0En));
  Assert_Param(IS_CONTROL_STATUS(Ch1En));

  mod->MCNTCFR0 &= ~(MCNTCFR0_MCRRMXE | MCNTCFR0_MCH0MXE | MCNTCFR0_MCH1MXE);

  if (PeriodEn != DISABLE) { mod->MCNTCFR0 |= MCNTCFR0_MCRRMXE; }
  if (Ch0En != DISABLE)    { mod->MCNTCFR0 |= MCNTCFR0_MCH0MXE; }
  if (Ch1En != DISABLE)    { mod->MCNTCFR0 |= MCNTCFR0_MCH1MXE; }
}

/*********************************************************************************************************//**
 * @brief Enable or disable the IHTM MTM channel time modulation.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param NewState: ENABLE or DISABLE
 * @retval None
 ************************************************************************************************************/
void IHTM_MTM_Ch0ModulationCmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, ControlStatus NewState)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));

  /* Channel 0 modulation via MCNTCFR4                                                                      */
  if (NewState != DISABLE)
  {
    mod->MCNTCFR4 |= MCNTCFR4_MCH0CUE;
  }
  else
  {
    mod->MCNTCFR4 &= ~MCNTCFR4_MCH0CUE;
  }
}

/*********************************************************************************************************//**
 * @brief Get the IHTM MTM channel0 modulation value.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @retval Modulation value (17-bit)
 ************************************************************************************************************/
u32 IHTM_MTM_GetCh0ModulationVal(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));

  /* Return the MTM counter register value (MCNTR)                                                          */
  return (u32)(mod->MCNTCFR4 & MCNTCFR4_MCH0TDA_MASK);
}

/*********************************************************************************************************//**
 * @brief Configure the IHTM MTM channel time modulation.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Modulation: modulation amount (8-bit for CH1, 17-bit for CH0)
 * @param Direction: Specify the MTM channel1 Modulation direction.
 *        This parameter can be one of the following values:
 *        @arg IHTM_DIRECTION_INCREASE : increase the channel time
 *        @arg IHTM_DIRECTION_DECREASE : decrease the channel time
 * @param NewState: ENABLE or DISABLE
 * @retval None
 ************************************************************************************************************/
void IHTM_MTM_Ch1ModulationConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module,
                                 u8 Modulation, IHTM_DIRECTION_Enum Direction, ControlStatus NewState)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_DIRECTION(Direction));

  /* Channel 1 modulation via MCNTCFR1                                                                      */
  mod->MCNTCFR1 = (mod->MCNTCFR1 & ~(MCNTCFR1_MCH1TDA_MASK | MCNTCFR1_MCH1TDS)) |
           ((u32)Modulation & MCNTCFR1_MCH1TDA_MASK);
  if (Direction == IHTM_DIRECTION_DECREASE)
  {
    mod->MCNTCFR1 |= MCNTCFR1_MCH1TDS;
  }
  if (NewState != DISABLE)
  {
    mod->MCNTCFR1 |= MCNTCFR1_MCH1TDE;
  }
  else
  {
    mod->MCNTCFR1 &= ~MCNTCFR1_MCH1TDE;
  }
}

/*********************************************************************************************************//**
 * @brief Configure the IHTM MTM channel 1 delay time.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Delay: delay time value (15-bit)
 * @param HalfMode: ENABLE = half-period limit, DISABLE = direct delay
 * @param NewState: ENABLE or DISABLE
 * @retval None
 ************************************************************************************************************/
void IHTM_MTM_Ch1DelayConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u16 Delay, ControlStatus HalfMode, ControlStatus NewState)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_CONTROL_STATUS(HalfMode));
  Assert_Param(IS_CONTROL_STATUS(NewState));

  mod->MCNTCFR5 = (mod->MCNTCFR5 & ~(MCNTCFR5_MCH1DETD_MASK | MCNTCFR5_MDETLME)) |
           ((Delay << 0) & MCNTCFR5_MCH1DETD_MASK);

  if (HalfMode != DISABLE)
  {
    mod->MCNTCFR5 |= MCNTCFR5_MDETLME;
  }
  if (NewState != DISABLE)
  {
    mod->MCNTCFR5 |= MCNTCFR5_MCH1DETE;
  }
  else
  {
    mod->MCNTCFR5 &= ~MCNTCFR5_MCH1DETE;
  }
}

/*********************************************************************************************************//**
 * @brief Get the IHTM MTM counting direction.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @retval MTM counting direction(SET-UP, RESET-DOWN).
 ************************************************************************************************************/
FlagStatus IHTM_MTM_GetCountDirection(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));

  if ((mod->MCNTCFR0 & MCNTCFR0_DIR) != 0)
  {
    return SET;
  }
  else
  {
    return RESET;
  }
}

/*********************************************************************************************************//**
 * @brief Configure the IHTM MTM step voltage signal off.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Signal: Specify the MTM step voltage signal off selection.
 *        This parameter can be one of the following values:
 *        @arg IHTM_MTM_LPSG_CP1O_CP5O   : CP1O(IHTM_A) / CP5O(IHTM_B)
 *        @arg IHTM_MTM_LPSG_CP2O_CP6O   : CP2O(IHTM_A) / CP6O(IHTM_B)
 *        @arg IHTM_MTM_LPSG_CP3O_CP7O   : CP3O(IHTM_A) / CP7O(IHTM_B)
 *        @arg IHTM_MTM_LPSG_CP10O_CP11O : CP10O(IHTM_A) / CP11O(IHTM_B)
 * @param Edge: Specify the signal edge.
 *        This parameter can be one of the following values:
 *        @arg IHTM_EDGE_RISING  : rising edge
 *        @arg IHTM_EDGE_FALLING : falling edge
 * @retval None
 ************************************************************************************************************/
void IHTM_MTM_StepVoltSglOffConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_MTM_LPSG_Enum Signal, IHTM_EDGE_Enum Edge)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_MTM_LPSG(Signal));
  Assert_Param(IS_IHTM_EDGE(Edge));

  mod->MCNTCFR3 = (mod->MCNTCFR3 & ~MCNTCFR3_LPSG_MASK) | Signal;

  mod->MCNTCFR3 = (mod->MCNTCFR3 & ~MCNTCFR3_LPSGEG) | ((Edge == IHTM_EDGE_FALLING) ? MCNTCFR3_LPSGEG : 0);
}

/*********************************************************************************************************//**
 * @brief Get the IHTM MTM counting direction.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param NewState: ENABLE or DISABLE
 * @retval None
 ************************************************************************************************************/
void IHTM_MTM_CH1HardwareStartCmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, ControlStatus NewState)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));

  if (NewState != DISABLE)
  {
    mod->MCNTCFR3 |= MCNTCFR3_LPE;
  }
  else
  {
    mod->MCNTCFR3 &= ~MCNTCFR3_LPE;
  }
}

/**
  * @}
  */

/*********************************************************************************************************//**
 * @addtogroup IHTM_NTM_Functions
 * @{
 ************************************************************************************************************/

/*********************************************************************************************************//**
 * @brief De-initialize the IHTM NTM (Timer N) registers to their default reset values.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @retval None
 ************************************************************************************************************/
void IHTM_NTM_DeInit(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));

  /* Reset the NTM registers to their default reset values.                                                 */
  mod->NCNTCFR = 0x00000000;
  mod->NCNTR   = 0x00000000;
  mod->NCRR    = 0x0000FFFF;
  mod->NCH0CCR = 0x00000000;
}

/*********************************************************************************************************//**
 * @brief Enable or disable the IHTM NTM (Timer N).
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param NewState: ENABLE or DISABLE
 * @retval None
 ************************************************************************************************************/
void IHTM_NTM_Cmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, ControlStatus NewState)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_CONTROL_STATUS(NewState));

  if (NewState != DISABLE)
  {
    mod->NCNTCFR |= NCNTCFR_NTME;
  }
  else
  {
    mod->NCNTCFR &= ~NCNTCFR_NTME;
  }
}

/*********************************************************************************************************//**
 * @brief Initialize the IHTM NTM time base according to the specified parameters.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param NTM_Init: Point to a \ref IHTM_NTM_TimeBaseInitTypeDef structure that contains the configuration
 *                information.
 * @retval None
 ************************************************************************************************************/
void IHTM_NTM_TimeBaseInit(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_NTM_TimeBaseInitTypeDef* NTM_Init)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);
  u32 wNcntcfr;

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_NTM_MODE(NTM_Init->NTM_Mode));
  Assert_Param(IS_IHTM_NTM_CNT_MODE(NTM_Init->NTM_CntMode));
  Assert_Param(IS_IHTM_NTM_OMD(NTM_Init->NTM_OperationMode));
  Assert_Param(IS_IHTM_PSC(NTM_Init->NTM_Prescaler));

  /* Set the NTM mode, count mode, operation mode, and prescaler                                            */
  wNcntcfr = mod->NCNTCFR;
  wNcntcfr &= ~(NCNTCFR_NSPMD | NCNTCFR_NMD | NCNTCFR_OMD | NCNTCFR_NPSCV_MASK | NCNTCFR_CHDTG_MASK);
  wNcntcfr |= NTM_Init->NTM_Mode | NTM_Init->NTM_CntMode | NTM_Init->NTM_OperationMode |
             (NTM_Init->NTM_Prescaler & NCNTCFR_NPSCV_MASK);

  /* Set the dead time                                                                                      */
  wNcntcfr |= ((u32)NTM_Init->NTM_DeadTime << NCNTCFR_CHDTG_SHIFT);

  mod->NCNTCFR = wNcntcfr;
  mod->NCRR    = (u32)NTM_Init->NTM_Period;
}

/*********************************************************************************************************//**
 * @brief Fill each IHTM_NTM_TimeBaseInitTypeDef member with its default value.
 * @param NTM_Init: Point to a \ref IHTM_NTM_TimeBaseInitTypeDef structure.
 * @retval None
 ************************************************************************************************************/
void IHTM_NTM_TimeBaseStructInit(IHTM_NTM_TimeBaseInitTypeDef* NTM_Init)
{
  NTM_Init->NTM_Mode           = IHTM_NTM_MODE_SINGLE_TUBE;
  NTM_Init->NTM_CntMode        = IHTM_NTM_CNT_MODE_UP;
  NTM_Init->NTM_OperationMode  = IHTM_NTM_OMD_SINGLE;
  NTM_Init->NTM_Prescaler      = 0;
  NTM_Init->NTM_Period         = 0xFFFF;
  NTM_Init->NTM_DeadTime       = 0;
}

/*********************************************************************************************************//**
 * @brief Initialize the IHTM NTM channel output according to the specified parameters.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param NTM_OutputInit: Point to a \ref IHTM_NTM_OutputInitTypeDef structure that contains the configuration
 *                information.
 * @retval None
 ************************************************************************************************************/
void IHTM_NTM_OutputInit(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_NTM_OutputInitTypeDef* NTM_OutputInit)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);
  u32 wNcntcfr;

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));

  /* Set the channel 0 output mode and channel states                                                       */
  wNcntcfr = mod->NCNTCFR;
  wNcntcfr &= ~(NCNTCFR_NCH0OM_MASK | NCNTCFR_CH0E | NCNTCFR_CH0NE);
  wNcntcfr |= (NTM_OutputInit->OutputMode << NCNTCFR_NCH0OM_SHIFT);

  if (NTM_OutputInit->ChannelState != DISABLE)
  {
    wNcntcfr |= NCNTCFR_CH0E;
  }
  if (NTM_OutputInit->ChannelNState != DISABLE)
  {
    wNcntcfr |= NCNTCFR_CH0NE;
  }

  mod->NCNTCFR = wNcntcfr;
  mod->NCH0CCR = (u32)NTM_OutputInit->CompareValue;
}

/*********************************************************************************************************//**
 * @brief Fill each IHTM_NTM_OutputInitTypeDef member with its default value.
 * @param NTM_OutputInit: Point to a \ref IHTM_NTM_OutputInitTypeDef structure.
 * @retval None
 ************************************************************************************************************/
void IHTM_NTM_OutputStructInit(IHTM_NTM_OutputInitTypeDef* NTM_OutputInit)
{
  NTM_OutputInit->OutputMode        = IHTM_NTM_CH_OM_LOW_FLOAT;
  NTM_OutputInit->ChannelState      = DISABLE;
  NTM_OutputInit->ChannelNState     = DISABLE;
  NTM_OutputInit->CompareValue      = 0;
}

/*********************************************************************************************************//**
 * @brief Set the IHTM NTM counter reload value.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Period: period value (16-bit)
 * @retval None
 ************************************************************************************************************/
void IHTM_NTM_SetCounterReload(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u16 Period)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));

  mod->NCRR = (u32)Period;
}

/*********************************************************************************************************//**
 * @brief Get the IHTM NTM counter reload value.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @retval Period value (16-bit)
 ************************************************************************************************************/
u16 IHTM_NTM_GetCounterReload(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));

  return (u16)(mod->NCRR);
}

/*********************************************************************************************************//**
 * @brief Set the IHTM NTM channel capture/compare value.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Compare: compare value (16-bit)
 * @retval None
 ************************************************************************************************************/
void IHTM_NTM_SetCaptureCompare(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u16 Compare)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));

  mod->NCH0CCR = (u32)Compare;
}

/*********************************************************************************************************//**
 * @brief Get the IHTM NTM channel capture/compare value.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @retval Compare value (16-bit)
 ************************************************************************************************************/
u16 IHTM_NTM_GetCaptureCompare(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));

  return (u16)(mod->NCH0CCR);
}

/*********************************************************************************************************//**
 * @brief Get the IHTM NTM counter value.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @retval Counter value (16-bit)
 ************************************************************************************************************/
u16 IHTM_NTM_GetCounter(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));

  return (u16)(mod->NCNTR);
}

/*********************************************************************************************************//**
 * @brief Configure the IHTM NTM prescaler.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Prescaler: prescaler value (0 ~ 15)
 * @retval None
 ************************************************************************************************************/
void IHTM_NTM_PrescalerConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u16 Prescaler)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_PSC(Prescaler));

  mod->NCNTCFR = (mod->NCNTCFR & ~NCNTCFR_NPSCV_MASK) | (Prescaler & NCNTCFR_NPSCV_MASK);
}

/*********************************************************************************************************//**
 * @brief Enable or disable the IHTM NTM start count.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param NewState: ENABLE or DISABLE
 * @retval None
 ************************************************************************************************************/
void IHTM_NTM_SWTriggerCmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, ControlStatus NewState)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_CONTROL_STATUS(NewState));

  if (NewState != DISABLE)
  {
    mod->NCNTCFR |= NCNTCFR_PST;
  }
  else
  {
    mod->NCNTCFR &= ~NCNTCFR_PST;
  }
}

/*********************************************************************************************************//**
 * @brief Get the IHTM NTM channel output status.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @retval NTM channel output status.
 ************************************************************************************************************/
OutputStatus IHTM_NTM_GetChannelStatus(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM_MODULE(Module));

  if ((mod->NCNTCFR & NCNTCFR_CH0O) != 0)
  {
    return HIGH;
  }
  else
  {
    return LOW;
  }
}

/*********************************************************************************************************//**
 * @brief Get the IHTM NTM channelN output status.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @retval NTM channelN output status.
 ************************************************************************************************************/
OutputStatus IHTM_NTM_GetChannelNStatus(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM_MODULE(Module));

  if ((mod->NCNTCFR & NCNTCFR_CH0NO) != 0)
  {
    return HIGH;
  }
  else
  {
    return LOW;
  }
}

/*********************************************************************************************************//**
 * @brief Get the IHTM NTM counting direction.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @retval NTM counting direction(SET-UP, RESET-DOWN).
 ************************************************************************************************************/
FlagStatus IHTM_NTM_GetCountDirectionStatus(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));

  if ((mod->NCNTCFR & NCNTCFR_DIR) != 0)
  {
    return SET;
  }
  else
  {
    return RESET;
  }
}

/**
  * @}
  */

/*********************************************************************************************************//**
 * @addtogroup IHTM_ATM_Functions
 * @{
 ************************************************************************************************************/

/*********************************************************************************************************//**
 * @brief De-initialize the IHTM ATM (Timer A) registers to their default reset values.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @retval None
 ************************************************************************************************************/
void IHTM_ATM_DeInit(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));

  /* Reset the ATM registers to their default reset values.                                                 */
  mod->ACNTCFR   = 0x00000000;
  mod->A0CNTR    = 0x00000000;
  mod->A1CNTR    = 0x00000000;
  mod->A2CNTR    = 0x00000000;
  mod->A0CH0CCR  = 0x00000000;
  mod->A0CH1CCR  = 0x00000000;
  mod->A1CH0CCR  = 0x00000000;
  mod->A2CH0CCR  = 0x00000000;
}

/*********************************************************************************************************//**
 * @brief Enable or disable the IHTM ATM (Timer A).
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param NewState: ENABLE or DISABLE
 * @retval None
 ************************************************************************************************************/
void IHTM_ATM_Cmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, ControlStatus NewState)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_CONTROL_STATUS(NewState));

  if (NewState != DISABLE)
  {
    mod->ACNTCFR |= ACNTCFR_ATME;
  }
  else
  {
    mod->ACNTCFR &= ~ACNTCFR_ATME;
  }
}

/*********************************************************************************************************//**
 * @brief Configure the IHTM ATM operation mode.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Mode: Specify the ATM operation mode.
 *        This parameter can be one of the following values:
 *        @arg IHTM_ATM_MODE_NON_RETRIG_OR_SYNC_RETRIG  : Non-retriggerable or sync-loss retrigger mode
 *        @arg IHTM_ATM_MODE_TIMED_TRIG                 : Timed trigger mode
 *        @arg IHTM_ATM_MODE_PHASE_DETECT_OR_POT_DETECT : Phase detect or pot detect mode
 * @retval None
 ************************************************************************************************************/
void IHTM_ATM_ModeConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_ATM_MODE_Enum Mode)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));

  mod->ACNTCFR = (mod->ACNTCFR & ~ACNTCFR_AMD_MASK) | ((Mode << ACNTCFR_AMD_SHIFT) & ACNTCFR_AMD_MASK);
}

/*********************************************************************************************************//**
 * @brief Configure the IHTM ATM prescaler.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Timer: Specify the ATM timer selection.
 *        This parameter can be one of the following values:
 *        @arg IHTM_ATM_TIMER_A0 : A0 timer (A0TM), prescaler field A0PSCV
 *        @arg IHTM_ATM_TIMER_A1 : A1 timer (A1TM), no dedicated prescaler field
 *        @arg IHTM_ATM_TIMER_A2 : A2 timer (A2TM), prescaler field A2PSCV
 * @param Prescaler: prescaler value (0 ~ 15)
 * @retval None
 ************************************************************************************************************/
void IHTM_ATM_PrescalerConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_ATM_TIMER_Enum Timer, u16 Prescaler)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_ATM_TIMER(Timer));
  Assert_Param(IS_IHTM_PSC(Prescaler));

  if (Timer == IHTM_ATM_TIMER_A2)
  {
    /* Set the A2 timer prescaler (A2PSCV, bit[7:4])                                                        */
    mod->ACNTCFR = (mod->ACNTCFR & ~ACNTCFR_A2PSCV_MASK) | ((u32)Prescaler << ACNTCFR_A2PSCV_SHIFT);
  }
  else
  {
    /* Set the A0 timer prescaler (A0PSCV, bit[3:0])                                                        */
    mod->ACNTCFR = (mod->ACNTCFR & ~ACNTCFR_A0PSCV_MASK) | (Prescaler & ACNTCFR_A0PSCV_MASK);
  }
}

/*********************************************************************************************************//**
 * @brief Set the IHTM ATM timer channel capture/compare value.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Timer: Specify the ATM timer selection.
 *        This parameter can be one of the following values:
 *        @arg IHTM_ATM_TIMER_A0 : A0 timer (A0TM), channels CH0 / CH1
 *        @arg IHTM_ATM_TIMER_A1 : A1 timer (A1TM), channel CH0 only
 *        @arg IHTM_ATM_TIMER_A2 : A2 timer (A2TM), channel CH0 only
 * @param Channel: Specify the ATM channel.
 *        This parameter can be one of the following values:
 *        @arg IHTM_CH_0 : channel 0
 *        @arg IHTM_CH_1 : channel 1 (available on A0 timer only)
 * @param Compare: capture/compare value (16-bit)
 * @retval None
 ************************************************************************************************************/
void IHTM_ATM_SetCaptureCompare(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_ATM_TIMER_Enum Timer, IHTM_CH_Enum Channel, u16 Compare)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_ATM_TIMER(Timer));
  Assert_Param(IS_IHTM_CH(Channel));

  switch (Timer)
  {
    case IHTM_ATM_TIMER_A1:
      mod->A1CH0CCR = (u32)Compare;
      break;
    case IHTM_ATM_TIMER_A2:
      mod->A2CH0CCR = (u32)Compare;
      break;
    case IHTM_ATM_TIMER_A0:
    default:
      if (Channel == IHTM_CH_1)
      {
        mod->A0CH1CCR = (u32)Compare;
      }
      else
      {
        mod->A0CH0CCR = (u32)Compare;
      }
      break;
  }
}

/*********************************************************************************************************//**
 * @brief Get the IHTM ATM counter value.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Timer: Specify the ATM timer selection.
 *        This parameter can be one of the following values:
 *        @arg IHTM_ATM_TIMER_A0 : A0 timer (A0TM)
 *        @arg IHTM_ATM_TIMER_A1 : A1 timer (A1TM)
 *        @arg IHTM_ATM_TIMER_A2 : A2 timer (A2TM)
 * @retval Counter value (16-bit)
 ************************************************************************************************************/
u16 IHTM_ATM_GetCounter(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_ATM_TIMER_Enum Timer)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  vu32* pAcntr = (vu32*)&mod->A0CNTR + Timer;

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_ATM_TIMER(Timer));

  return (u16)(*pAcntr);
}

/*********************************************************************************************************//**
 * @brief Get the IHTM ATM timer channel capture/compare value.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Timer: Specify the ATM timer selection.
 *        This parameter can be one of the following values:
 *        @arg IHTM_ATM_TIMER_A0 : A0 timer (A0TM), channels CH0 / CH1
 *        @arg IHTM_ATM_TIMER_A1 : A1 timer (A1TM), channel CH0 only
 *        @arg IHTM_ATM_TIMER_A2 : A2 timer (A2TM), channel CH0 only
 * @param Channel: Specify the ATM channel.
 *        This parameter can be one of the following values:
 *        @arg IHTM_CH_0 : channel 0
 *        @arg IHTM_CH_1 : channel 1 (available on A0 timer only)
 * @retval Capture/compare value (16-bit)
 ************************************************************************************************************/
u16 IHTM_ATM_GetCaptureCompare(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_ATM_TIMER_Enum Timer, IHTM_CH_Enum Channel)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_ATM_TIMER(Timer));
  Assert_Param(IS_IHTM_CH(Channel));

  switch (Timer)
  {
    case IHTM_ATM_TIMER_A1:
      return (u16)(mod->A1CH0CCR);
    case IHTM_ATM_TIMER_A2:
      return (u16)(mod->A2CH0CCR);
    case IHTM_ATM_TIMER_A0:
    default:
      if (Channel == IHTM_CH_1)
      {
        return (u16)(mod->A0CH1CCR);
      }
      else
      {
        return (u16)(mod->A0CH0CCR);
      }
  }
}

/*********************************************************************************************************//**
 * @brief Enable or disable the IHTM ATM capture mode.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param NewState: ENABLE or DISABLE
 * @retval None
 ************************************************************************************************************/
void IHTM_ATM_CaptureCmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, ControlStatus NewState)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_CONTROL_STATUS(NewState));

  if (NewState != DISABLE)
  {
    mod->ACNTCFR |= ACNTCFR_CPTE;
  }
  else
  {
    mod->ACNTCFR &= ~ACNTCFR_CPTE;
  }
}

/*********************************************************************************************************//**
 * @brief Configure A0TM&A2TM detect signal.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Signal: Specify the ATM A0TM&A2TM detect signal.
 *        This parameter can be one of the following values:
 *        @arg IHTM_ATM_DETSIGNAL_CP0O_CP4O : CP0O(IHTM_A) / CP4O(IHTM_B)
 *        @arg IHTM_ATM_DETSIGNAL_CP1O_CP5O : CP1O(IHTM_A) /CP5O(IHTM_B)
 *        @arg IHTM_ATM_DETSIGNAL_PDPHASE0  : PDPhase0
 *        @arg IHTM_ATM_DETSIGNAL_PDPHASE1  : PDPhase1
 *        @arg IHTM_ATM_DETSIGNAL_PDPHASE2  : PDPhase2
 * @retval None
 ************************************************************************************************************/
void IHTM_ATM_A0A2DetectSignalConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_ATM_DETSIGNAL_Enum Signal)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_ATM_DETSIGNAL(Signal));

  mod->ACNTCFR = (mod->ACNTCFR & ACNTCFR_ACPTSS_MASK) | Signal;
}

/*********************************************************************************************************//**
 * @brief Configure A1TM input signal capture edge.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Edge: Specify the A1TM signal capture edge.
 *        This parameter can be one of the following values:
 *        @arg IHTM_EDGE_RISING  : rising edge
 *        @arg IHTM_EDGE_FALLING : falling edge
 * @retval None
 ************************************************************************************************************/
void IHTM_ATM_A1CaptureEdgeConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_EDGE_Enum Edge)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_EDGE(Edge));

  mod->ACNTCFR = (mod->ACNTCFR & ~ACNTCFR_A1CPTSEGS) | ((Edge == IHTM_EDGE_FALLING) ? ACNTCFR_A1CPTSEGS : 0);
}

/*********************************************************************************************************//**
 * @brief Configure A2TM input signal capture edge.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Edge: Specify the A2TM signal capture edge.
 *        This parameter can be one of the following values:
 *        @arg IHTM_ATM_A2DETEDG_RISING_TO_FALLING  : Rising edge start; Falling edge stop
 *        @arg IHTM_ATM_A2DETEDG_RISING_TO_RISING   : Rising edge start; Rising edge stop
 *        @arg IHTM_ATM_A2DETEDG_FALLING_TO_FALLING : Falling edge start; Falling edge stop
 *        @arg IHTM_ATM_A2DETEDG_FALLING_TO_RISING  : Falling edge start; Rising edge stop
 * @retval None
 ************************************************************************************************************/
void IHTM_ATM_A2CaptureEdgeConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_ATM_A2DETEDG_Enum Edge)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_ATM_A2DETEDG(Edge));

  mod->ACNTCFR = (mod->ACNTCFR & ~ACNTCFR_A2CPTSEGS_MASK) | Edge;
}

/**
  * @}
  */

/*********************************************************************************************************//**
 * @addtogroup IHTM_BTM_Functions
 * @{
 ************************************************************************************************************/

/*********************************************************************************************************//**
 * @brief De-initialize the IHTM BTM (Timer B) registers to their default reset values.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @retval None
 ************************************************************************************************************/
void IHTM_BTM_DeInit(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));

  /* Reset the BTM registers to their default reset values.                                                 */
  mod->BCNTCFR   = 0x00000000;
  mod->B0CNTR    = 0x00000000;
  mod->B1CNTR    = 0x00000000;
  mod->B2CNTR    = 0x00000000;
  mod->B0CH0CCR  = 0x00000000;
  mod->B0CH1CCR  = 0x00000000;
  mod->B0CH2CCR  = 0x00000000;
  mod->B0CH3CCR  = 0x00000000;
  mod->B1CH0CCR  = 0x00000000;
  mod->B2CH0CCR  = 0x00000000;
}

/*********************************************************************************************************//**
 * @brief Enable or disable the IHTM BTM (Timer B).
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param NewState: ENABLE or DISABLE
 * @retval None
 ************************************************************************************************************/
void IHTM_BTM_Cmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, ControlStatus NewState)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_CONTROL_STATUS(NewState));

  if (NewState != DISABLE)
  {
    mod->BCNTCFR |= BCNTCFR_BTME;
  }
  else
  {
    mod->BCNTCFR &= ~BCNTCFR_BTME;
  }
}

/*********************************************************************************************************//**
 * @brief Configure the IHTM BTM trigger source and edge.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Source: Specify the BTM trigger source.
 *        This parameter can be one of the following values:
 *        @arg IHTM_BTM_TRIGGER_MCH0O_LOCAL : own module MCH0O (A_MCH0O for IHTM_A / B_MCH0O for IHTM_B)
 *        @arg IHTM_BTM_TRIGGER_MCH0O_OTHER : other module MCH0O (B_MCH0O for IHTM_A / A_MCH0O for IHTM_B)
 *        @arg IHTM_BTM_TRIGGER_ITI0                            : ITI0 input
 *        @arg IHTM_BTM_TRIGGER_ITI1                            : ITI1 input
 * @param Edge: Specify the BTM trigger edge.
 *        This parameter can be one of the following values:
 *        @arg IHTM_EDGE_RISING  : rising edge
 *        @arg IHTM_EDGE_FALLING : falling edge
 * @retval None
 ************************************************************************************************************/
void IHTM_BTM_TriggerConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_BTM_TRIGGER_Enum Source, IHTM_EDGE_Enum Edge)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_BTM_TRIGGER(Source));
  Assert_Param(IS_IHTM_EDGE(Edge));

  mod->BCNTCFR = (mod->BCNTCFR & ~BCNTCFR_BTGS_MASK) | ((Source << BCNTCFR_BTGS_SHIFT) & BCNTCFR_BTGS_MASK);
  mod->BCNTCFR = (mod->BCNTCFR & ~BCNTCFR_BTGEG) | ((Edge == IHTM_EDGE_FALLING) ? BCNTCFR_BTGEG : 0);
}

/*********************************************************************************************************//**
 * @brief Configure the IHTM BTM clock.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param ClockSource: Specify the fB clock source.
 *        This parameter can be one of the following values:
 *        @arg IHTM_CLOCK_FSELF  : fB clock, fCLKIN/(BPSCV+1)
 *        @arg IHTM_CLOCK_FMCK   : fMCK clock
 * @param Prescaler: prescaler value (0 ~ 15)
 * @retval None
 ************************************************************************************************************/
void IHTM_BTM_ClockConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_CLOCK_Enum ClockSource, u16 Prescaler)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_CLOCK(ClockSource));
  Assert_Param(IS_IHTM_PSC(Prescaler));

  _IHTM_ClockConfig(&mod->BCNTCFR, ClockSource, Prescaler, BCNTCFR_BCKS, BCNTCFR_BPSCV_MASK, BCNTCFR_BPSCV_SHIFT);
}

/*********************************************************************************************************//**
 * @brief Get the IHTM BTM capture value.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param TimerIndex: Specify the BnTM.
 *        This parameter can be one of the following values:
 *        @arg IHTM_BTM_TIMER_B0 : B0 timer (B0TM)
 *        @arg IHTM_BTM_TIMER_B1 : B1 timer (B1TM)
 *        @arg IHTM_BTM_TIMER_B2 : B2 timer (B2TM)
 * @param Channel: Specify the BnTM channel.
 *        This parameter can be one of the following values:
 *        @arg IHTM_BTM_CH_0 : capture channel 0
 *        @arg IHTM_BTM_CH_1 : capture channel 1
 *        @arg IHTM_BTM_CH_2 : capture channel 2
 *        @arg IHTM_BTM_CH_3 : capture channel 3
 * @retval Capture value (16-bit)
 ************************************************************************************************************/
u16 IHTM_BTM_GetCapture(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_BTM_TIMER_Enum TimerIndex, IHTM_BTM_CH_Enum Channel)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_BTM_TIMER(TimerIndex));
  Assert_Param(IS_IHTM_BTM_CH(Channel));

  switch (TimerIndex)
  {
    case IHTM_BTM_TIMER_B0:
      switch (Channel)
      {
        case IHTM_BTM_CH_1:
          return (u16)(mod->B0CH1CCR);
        case IHTM_BTM_CH_2:
          return (u16)(mod->B0CH2CCR);
        case IHTM_BTM_CH_3:
          return (u16)(mod->B0CH3CCR);
        default:
          return (u16)(mod->B0CH0CCR);
      }
    case IHTM_BTM_TIMER_B1:
      return (u16)(mod->B1CH0CCR);
    default:
      return (u16)(mod->B2CH0CCR);
  }
}

/*********************************************************************************************************//**
 * @brief Get the IHTM BTM counter value.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param TimerIndex: Specify the BnTM.
 *        This parameter can be one of the following values:
 *        @arg IHTM_BTM_TIMER_B0 : B0 timer (B0TM)
 *        @arg IHTM_BTM_TIMER_B1 : B1 timer (B1TM)
 *        @arg IHTM_BTM_TIMER_B2 : B2 timer (B2TM)
 * @retval Counter value (16-bit)
 ************************************************************************************************************/
u16 IHTM_BTM_GetCounter(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_BTM_TIMER_Enum TimerIndex)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  vu32* pBcntr = (vu32*)&mod->B0CNTR + TimerIndex;

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_BTM_TIMER(TimerIndex));

  return (u16)(*pBcntr);
}

/*********************************************************************************************************//**
 * @brief Set the IHTM B2 timer capture/compare value.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Compare: compare value (16-bit)
 * @retval None
 ************************************************************************************************************/
void IHTM_BTM_SetB2CaptureCompare(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u16 Compare)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));

  mod->B2CH0CCR = (u32)Compare;
}

/*********************************************************************************************************//**
 * @brief Configure the IHTM B0TM channel capture .
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Channel: Specify the B0TM channel.
 *        This parameter can be one of the following values:
 *        @arg IHTM_BTM_CH_0 : capture channel 0
 *        @arg IHTM_BTM_CH_1 : capture channel 1
 *        @arg IHTM_BTM_CH_2 : capture channel 2
 *        @arg IHTM_BTM_CH_3 : capture channel 3
 * @param Edge: Specify the edge of the B0TM channel finish capture.
 *        This parameter can be one of the following values:
 *        @arg IHTM_EDGE_RISING  : rising edge
 *        @arg IHTM_EDGE_FALLING : falling edge
 * @param NewState: ENABLE or DISABLE
 * @retval None
 ************************************************************************************************************/
void IHTM_BTM_B0ChCaptureConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_BTM_CH_Enum Channel, IHTM_EDGE_Enum Edge, ControlStatus NewState)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_EDGE(Edge));
  Assert_Param(IS_IHTM_BTM_CH(Channel));

  mod->BCNTCFR = (mod->BCNTCFR & ~(BCNTCFR_BCH0SPS << Channel)) | ((Edge == IHTM_EDGE_FALLING) ? (BCNTCFR_BCH0SPS  << Channel ) : 0);

  if (NewState != DISABLE)
  {
    mod->BCNTCFR |= (BCNTCFR_BCH0E << Channel);
  }
  else
  {
    mod->BCNTCFR &= ~(BCNTCFR_BCH0E << Channel);
  }
}

/**
  * @}
  */

/*********************************************************************************************************//**
 * @addtogroup IHTM_CTM_Functions
 * @{
 ************************************************************************************************************/

/*********************************************************************************************************//**
 * @brief De-initialize the IHTM CTM (Timer C) registers to their default reset values.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @retval None
 ************************************************************************************************************/
void IHTM_CTM_DeInit(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));

  /* Reset the CTM registers to their default reset values.                                                 */
  mod->CCNTCFR   = 0x00000000;
  mod->C0CNTR    = 0x00000000;
  mod->C1CNTR    = 0x00000000;
  mod->C0CRR     = 0x0000FFFF;
  mod->C1CRR     = 0x000000FF;
  mod->C1CH0CCR  = 0x00000000;
}

/*********************************************************************************************************//**
 * @brief Enable or disable the IHTM CTM (Timer C).
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param NewState: ENABLE or DISABLE
 * @retval None
 ************************************************************************************************************/
void IHTM_CTM_Cmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, ControlStatus NewState)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_CONTROL_STATUS(NewState));

  if (NewState != DISABLE)
  {
    mod->CCNTCFR |= CCNTCFR_CTME;
  }
  else
  {
    mod->CCNTCFR &= ~CCNTCFR_CTME;
  }
}

/*********************************************************************************************************//**
 * @brief Configure the IHTM CTM trigger source and edge.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param TrigSource: Specify the CTM trigger source.
 *        This parameter can be one of the following values:
 *        @arg IHTM_CTM_TRIGS_CP9O : Trigger source slection CP9O
 *        @arg IHTM_CTM_TRIGS_ITI3 : Trigger source slection ITI3
 * @param Edge: Specify the CTM trigger edge.
 *        This parameter can be one of the following values:
 *        @arg IHTM_EDGE_RISING  : rising edge
 *        @arg IHTM_EDGE_FALLING : falling edge
 * @retval None
 ************************************************************************************************************/
void IHTM_CTM_TriggerConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_CTM_TRIGS_Enum TrigSource, IHTM_EDGE_Enum Edge)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_CTM_TRIGS(TrigSource));
  Assert_Param(IS_IHTM_EDGE(Edge));

  mod->CCNTCFR = (mod->CCNTCFR & ~CCNTCFR_CTGS) | TrigSource;

  mod->CCNTCFR = (mod->CCNTCFR & ~CCNTCFR_CTGEG) | ((Edge == IHTM_EDGE_FALLING) ? CCNTCFR_CTGEG : 0);
}

/*********************************************************************************************************//**
 * @brief Configure the IHTM CTM clock.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param ClockSource: Specify the fC clock source.
 *        This parameter can be one of the following values:
 *        @arg IHTM_CLOCK_FSELF  : fC clock, fCLKIN/(CPSCV+1)
 *        @arg IHTM_CLOCK_FMCK   : fMCK clock
 * @param Prescaler: prescaler value (0 ~ 15)
 * @retval None
 ************************************************************************************************************/
void IHTM_CTM_ClockConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_CLOCK_Enum ClockSource, u16 Prescaler)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_CLOCK(ClockSource));
  Assert_Param(IS_IHTM_PSC(Prescaler));

  _IHTM_ClockConfig(&mod->CCNTCFR, ClockSource, Prescaler, CCNTCFR_CCKS, CCNTCFR_CPSCV_MASK, CCNTCFR_CPSCV_SHIFT);
}


/*********************************************************************************************************//**
 * @brief Set the IHTM C0 timer counter reload value.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Period: period value (16-bit)
 * @retval None
 ************************************************************************************************************/
void IHTM_CTM_SetC0CounterReload(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u16 Period)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));

  mod->C0CRR = (u32)Period;
}

/*********************************************************************************************************//**
 * @brief Set the IHTM C1 timer counter reload value.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Period: period value (8-bit)
 * @retval None
 ************************************************************************************************************/
void IHTM_CTM_SetC1CounterReload(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u8 Period)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));

  mod->C1CRR = (u32)Period;
}

/*********************************************************************************************************//**
 * @brief Set the IHTM C1 timer capture/compare value.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Compare: compare value (8-bit)
 * @retval None
 ************************************************************************************************************/
void IHTM_CTM_SetC1CaptureCompare(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u8 Compare)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));

  mod->C1CH0CCR = (u32)Compare;
}

/*********************************************************************************************************//**
 * @brief Enable or disable the IHTM CTM output signal connection to other timers.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param NewState: ENABLE or DISABLE
 * @retval None
 ************************************************************************************************************/
void IHTM_CTM_OutputConnectTimerCmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, ControlStatus NewState)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_CONTROL_STATUS(NewState));

  if (NewState != DISABLE)
  {
    mod->CCNTCFR |= CCNTCFR_COSTOTE;
  }
  else
  {
    mod->CCNTCFR &= ~CCNTCFR_COSTOTE;
  }
}

/*********************************************************************************************************//**
 * @brief Get the IHTM CTM output status.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @retval CTM output status.
 ************************************************************************************************************/
OutputStatus IHTM_CTM_GetOutputStatus(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM_MODULE(Module));

  if ((mod->CCNTCFR & CCNTCFR_C1CH0O) != 0)
  {
    return HIGH;
  }
  else
  {
    return LOW;
  }
}

/**
  * @}
  */

/*********************************************************************************************************//**
 * @addtogroup IHTM_DTM_Functions
 * @{
 ************************************************************************************************************/

/*********************************************************************************************************//**
 * @brief De-initialize the IHTM DTM (Timer D) registers to their default reset values.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @retval None
 ************************************************************************************************************/
void IHTM_DTM_DeInit(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));

  /* Reset the DTM registers to their default reset values.                                                 */
  mod->DCNTCFR  = 0x00000000;
  mod->DCNTR    = 0x00000000;
  mod->DCRR     = 0x00000FFF;
  mod->DCH0CCR  = 0x00000000;
  mod->DCH1CCR  = 0x00000000;
}

/*********************************************************************************************************//**
 * @brief Enable or disable the IHTM DTM (Timer D).
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param NewState: ENABLE or DISABLE
 * @retval None
 ************************************************************************************************************/
void IHTM_DTM_Cmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, ControlStatus NewState)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_CONTROL_STATUS(NewState));

  if (NewState != DISABLE)
  {
    mod->DCNTCFR |= DCNTCFR_DTME;
  }
  else
  {
    mod->DCNTCFR &= ~DCNTCFR_DTME;
  }
}

/*********************************************************************************************************//**
 * @brief Configure the IHTM DTM clock.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param ClockSource: Specify the fD clock source.
 *        This parameter can be one of the following values:
 *        @arg IHTM_CLOCK_FSELF  : fD clock, fCLKIN/(DPSCV+1)
 *        @arg IHTM_CLOCK_FMCK   : fMCK clock
 * @param Prescaler: prescaler value (0 ~ 15)
 * @retval None
 ************************************************************************************************************/
void IHTM_DTM_ClockConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_CLOCK_Enum ClockSource, u16 Prescaler)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_CLOCK(ClockSource));
  Assert_Param(IS_IHTM_PSC(Prescaler));

  _IHTM_ClockConfig(&mod->DCNTCFR, ClockSource, Prescaler, DCNTCFR_DCKS, DCNTCFR_DPSCV_MASK, DCNTCFR_DPSCV_SHIFT);
}

/*********************************************************************************************************//**
 * @brief Set the IHTM DTM counter reload value.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Period: period value (12-bit)
 * @retval None
 ************************************************************************************************************/
void IHTM_DTM_SetCounterReload(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u16 Period)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_DTM_PERIOD(Period));

  mod->DCRR = (u32)Period;
}

/*********************************************************************************************************//**
 * @brief Get the IHTM DTM capture value.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Channel: Specify the DTM channel.
 *        This parameter can be one of the following values:
 *        @arg IHTM_CH_0 : channel 0
 *        @arg IHTM_CH_1 : channel 1
 * @retval Capture value (12-bit)
 ************************************************************************************************************/
u16 IHTM_DTM_GetCapture(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_CH_Enum Channel)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_CH(Channel));

  if (Channel == IHTM_CH_0)
  {
    return (u16)(mod->DCH0CCR);
  }
  else
  {
    return (u16)(mod->DCH1CCR);
  }
}

/*********************************************************************************************************//**
 * @brief Get the IHTM DTM counter value.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @retval Counter value (12-bit)
 ************************************************************************************************************/
u16 IHTM_DTM_GetCounter(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));

  return (u16)(mod->DCNTR);
}

/**
  * @}
  */

/*********************************************************************************************************//**
 * @addtogroup IHTM_GTM_Functions
 * @{
 ************************************************************************************************************/

/*********************************************************************************************************//**
 * @brief De-initialize the IHTM GTM (Timer G) registers to their default reset values.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @retval None
 ************************************************************************************************************/
void IHTM_GTM_DeInit(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));

  /* Reset the GTM registers to their default reset values.                                                 */
  mod->GCNTCFR = 0x00000000;
  mod->GCNTR   = 0x00000000;
  mod->GCRR    = 0x0000FFFF;
  mod->GPR0    = 0xFFFFFFFF;
  mod->GPR1    = 0xFFFFFFFF;
  mod->GPR2    = 0xFFFFFFFF;
  mod->GPR3    = 0xFFFFFFFF;
}

/*********************************************************************************************************//**
 * @brief Enable or disable the IHTM GTM (Timer G).
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param NewState: ENABLE or DISABLE
 * @retval None
 ************************************************************************************************************/
void IHTM_GTM_Cmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, ControlStatus NewState)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_CONTROL_STATUS(NewState));

  if (NewState != DISABLE)
  {
    mod->GCNTCFR |= GCNTCFR_GTME;
  }
  else
  {
    mod->GCNTCFR &= ~GCNTCFR_GTME;
  }
}

/*********************************************************************************************************//**
 * @brief Configure the IHTM GTM trigger source.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Source: Specify the Trigger source.
 *        This parameter can be one of the following values:
 *        @arg IHTM_GTM_TRIGGER_CP9O : comparator 9 output (CP9O)
 *        @arg IHTM_GTM_TRIGGER_ITI2 : ITI2 input
 *        @arg IHTM_GTM_TRIGGER_ITI3 : ITI3 input
 *        @arg IHTM_GTM_TRIGGER_GTME : G timer enable timing mode (GTME)
 * @retval None
 ************************************************************************************************************/
void IHTM_GTM_TriggerSourceConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_GTM_TRIGGER_Enum Source)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_GTM_TRIGGER(Source));

  mod->GCNTCFR = (mod->GCNTCFR & ~GCNTCFR_GTGS_MASK) | ((Source << GCNTCFR_GTGS_SHIFT) & GCNTCFR_GTGS_MASK);
}

/*********************************************************************************************************//**
 * @brief Configure the IHTM GTM trigger edge.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Edge: Specify the Trigger edge.
 *        This parameter can be one of the following values:
 *        @arg IHTM_EDGE_RISING  : rising edge
 *        @arg IHTM_EDGE_FALLING : falling edge
 * @retval None
 ************************************************************************************************************/
void IHTM_GTM_TriggerEdgeConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_EDGE_Enum Edge)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_EDGE(Edge));

  mod->GCNTCFR = (mod->GCNTCFR & ~GCNTCFR_GTGEG) | ((Edge == IHTM_EDGE_FALLING) ? GCNTCFR_GTGEG : 0);
}

/*********************************************************************************************************//**
 * @brief Configure the IHTM GTM prescaler.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Prescaler: prescaler value (0 ~ 15)
 * @retval None
 ************************************************************************************************************/
void IHTM_GTM_PrescalerConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u16 Prescaler)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_PSC(Prescaler));

  mod->GCNTCFR = (mod->GCNTCFR & ~GCNTCFR_GPSCV_MASK) | (Prescaler & GCNTCFR_GPSCV_MASK);
}

/*********************************************************************************************************//**
 * @brief Set the IHTM GTM preload register value.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Index: preload register index (0 ~ 3)
 * @param Value: preload value (32-bit)
 * @retval None
 ************************************************************************************************************/
void IHTM_GTM_SetPreload(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u8 Index, u32 Value)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  vu32 *pGpr = (vu32*)&mod->GPR0 + Index;

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));

   *pGpr = Value;
}

/**
  * @}
  */

/*********************************************************************************************************//**
 * @addtogroup IHTM_ERSG_Functions
 * @{
 ************************************************************************************************************/

/*********************************************************************************************************//**
 * @brief De-initialize the IHTM ERSG protection registers to their default reset values.
 * @param IHTMx: IHTM peripheral base address
 * @retval None
 ************************************************************************************************************/
void IHTM_ERSG_DeInit(HT_IHTM_TypeDef* IHTMx)
{
  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));

  /* Reset the ERSG registers to their default reset values.                                                */
  IHTMx->A_ERSGCS = 0x00000000;
  IHTMx->B_ERSGCS = 0x00000000;
  IHTMx->ERSGC0   = 0x00000000;
  IHTMx->ERSGC1   = 0x00000000;
  IHTMx->ERSGC2   = 0x00000000;
}

/*********************************************************************************************************//**
 * @brief Fill each IHTM_ERSG_InitTypeDef member with its default value.
 * @param ERSG_Init: Point to a \ref IHTM_ERSG_InitTypeDef structure.
 * @retval None
 ************************************************************************************************************/
void IHTM_ERSG_StructInit(IHTM_ERSG_InitTypeDef* ERSG_Init)
{
  ERSG_Init->Signal        = IHTM_ERSG_SIGNAL_0;
  ERSG_Init->Mode          = IHTM_ERSG_MODE_IMMEDIATE;
  ERSG_Init->OutputSelect  = IHTM_ERSG_OSS_MODULE_A;
  ERSG_Init->InputSelect   = 0;
  ERSG_Init->ReloadEnable  = DISABLE;
}

/*********************************************************************************************************//**
 * @brief Initialize the IHTM ERSG protection signal according to the specified parameters.
 * @param IHTMx: IHTM peripheral base address
 * @param ERSG_Init: Point to a \ref IHTM_ERSG_InitTypeDef structure that contains the configuration
 *                information.
 * @retval None
 ************************************************************************************************************/
void IHTM_ERSG_Init(HT_IHTM_TypeDef* IHTMx, IHTM_ERSG_InitTypeDef* ERSG_Init)
{
  vu32* pErsgc;
  u32 wShift;
  u32 wTmpReg;

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_ERSG_SIGNAL(ERSG_Init->Signal));
  Assert_Param(IS_IHTM_ERSG_MODE(ERSG_Init->Mode));
  Assert_Param(IS_IHTM_ERSG_OSS(ERSG_Init->OutputSelect));

  /* Select the appropriate ERSGC register based on signal number                                           */
  if (ERSG_Init->Signal <= IHTM_ERSG_SIGNAL_3)
  {
    pErsgc = (vu32*)&IHTMx->ERSGC0;
    wShift = ERSGC_SIGNAL_SHIFT(ERSG_Init->Signal);
  }
  else if (ERSG_Init->Signal <= IHTM_ERSG_SIGNAL_7)
  {
    pErsgc = (vu32*)&IHTMx->ERSGC1;
    wShift = ERSGC_SIGNAL_SHIFT(ERSG_Init->Signal - 4);
  }
  else
  {
    pErsgc = (vu32*)&IHTMx->ERSGC2;
    wShift = ERSGC_SIGNAL_SHIFT(ERSG_Init->Signal - 8);
  }

  /* Clear the signal configuration field                                                                   */
  wTmpReg = *pErsgc;
  wTmpReg &= ~(0xFFUL << wShift);

  /* Set mode                                                                                               */
  wTmpReg |= ((ERSG_Init->Mode & 0x3) << (wShift + ERSGC_MDS_SHIFT));

  /* Set output select                                                                                      */
  wTmpReg |= ((ERSG_Init->OutputSelect & 0x3) << (wShift + ERSGC_OSS_SHIFT));

  /* Set input select (only applicable for some signals)                                                    */
  if (ERSG_Init->InputSelect == IHTM_ERSG_INPUT_ALTERNATE)
  {
    wTmpReg |= (1UL << (wShift + 3));
  }

  /* Set reload enable                                                                                      */
  if (ERSG_Init->ReloadEnable != DISABLE)
  {
    wTmpReg |= (1UL << (wShift + 2));
  }

  *pErsgc = wTmpReg;
}

/*********************************************************************************************************//**
 * @brief Enable or disable the specified IHTM ERSG signal.
 * @param IHTMx: IHTM peripheral base address
 * @param Signal: Specify the ERSG signal.
 *        This parameter can be one of the following values:
 *        @arg IHTM_ERSG_SIGNAL_0  : ERSG protection signal 0
 *        @arg IHTM_ERSG_SIGNAL_1  : ERSG protection signal 1
 *        @arg IHTM_ERSG_SIGNAL_2  : ERSG protection signal 2
 *        @arg IHTM_ERSG_SIGNAL_3  : ERSG protection signal 3
 *        @arg IHTM_ERSG_SIGNAL_4  : ERSG protection signal 4
 *        @arg IHTM_ERSG_SIGNAL_5  : ERSG protection signal 5
 *        @arg IHTM_ERSG_SIGNAL_6  : ERSG protection signal 6
 *        @arg IHTM_ERSG_SIGNAL_7  : ERSG protection signal 7
 *        @arg IHTM_ERSG_SIGNAL_8  : ERSG protection signal 8
 *        @arg IHTM_ERSG_SIGNAL_9  : ERSG protection signal 9
 *        @arg IHTM_ERSG_SIGNAL_10 : ERSG protection signal 10
 *        @arg IHTM_ERSG_SIGNAL_11 : ERSG protection signal 11
 * @param NewState: ENABLE or DISABLE
 * @retval None
 ************************************************************************************************************/
void IHTM_ERSG_Cmd(HT_IHTM_TypeDef* IHTMx, IHTM_ERSG_SIGNAL_Enum Signal, ControlStatus NewState)
{
  vu32* pErsgc;
  u32 wShift;

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_ERSG_SIGNAL(Signal));
  Assert_Param(IS_CONTROL_STATUS(NewState));

  /* Select the appropriate ERSGC register                                                                  */
  if (Signal <= IHTM_ERSG_SIGNAL_3)
  {
    pErsgc = (vu32*)&IHTMx->ERSGC0;
    wShift = ERSGC_SIGNAL_SHIFT(Signal);
  }
  else if (Signal <= IHTM_ERSG_SIGNAL_7)
  {
    pErsgc = (vu32*)&IHTMx->ERSGC1;
    wShift = ERSGC_SIGNAL_SHIFT(Signal - 4);
  }
  else
  {
    pErsgc = (vu32*)&IHTMx->ERSGC2;
    wShift = ERSGC_SIGNAL_SHIFT(Signal - 8);
  }

  if (NewState != DISABLE)
  {
    *pErsgc |= (ERSGC_EN << wShift);
  }
  else
  {
    *pErsgc &= ~(ERSGC_EN << wShift);
  }
}

/*********************************************************************************************************//**
 * @brief Get the IHTM ERSG signal protection status flag.
 * @param IHTMx: IHTM peripheral base address
 * @param Signal: Specify the ERSG signal.
 *        This parameter can be one of the following values:
 *        @arg IHTM_ERSG_SIGNAL_0  : ERSG protection signal 0
 *        @arg IHTM_ERSG_SIGNAL_1  : ERSG protection signal 1
 *        @arg IHTM_ERSG_SIGNAL_2  : ERSG protection signal 2
 *        @arg IHTM_ERSG_SIGNAL_3  : ERSG protection signal 3
 *        @arg IHTM_ERSG_SIGNAL_4  : ERSG protection signal 4
 *        @arg IHTM_ERSG_SIGNAL_5  : ERSG protection signal 5
 *        @arg IHTM_ERSG_SIGNAL_6  : ERSG protection signal 6
 *        @arg IHTM_ERSG_SIGNAL_7  : ERSG protection signal 7
 *        @arg IHTM_ERSG_SIGNAL_8  : ERSG protection signal 8
 *        @arg IHTM_ERSG_SIGNAL_9  : ERSG protection signal 9
 *        @arg IHTM_ERSG_SIGNAL_10 : ERSG protection signal 10
 *        @arg IHTM_ERSG_SIGNAL_11 : ERSG protection signal 11
 * @retval FlagStatus: SET or RESET
 ************************************************************************************************************/
FlagStatus IHTM_ERSG_GetFlagStatus(HT_IHTM_TypeDef* IHTMx, IHTM_ERSG_SIGNAL_Enum Signal)
{
  vu32* pErsgc;
  u32 wShift;

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_ERSG_SIGNAL(Signal));

  /* Select the appropriate ERSGC register                                                                  */
  if (Signal <= IHTM_ERSG_SIGNAL_3)
  {
    pErsgc = (vu32*)&IHTMx->ERSGC0;
    wShift = ERSGC_SIGNAL_SHIFT(Signal);
  }
  else if (Signal <= IHTM_ERSG_SIGNAL_7)
  {
    pErsgc = (vu32*)&IHTMx->ERSGC1;
    wShift = ERSGC_SIGNAL_SHIFT(Signal - 4);
  }
  else
  {
    pErsgc = (vu32*)&IHTMx->ERSGC2;
    wShift = ERSGC_SIGNAL_SHIFT(Signal - 8);
  }

  if (*pErsgc & (ERSGC_F << wShift))
  {
    return SET;
  }
  else
  {
    return RESET;
  }
}

/*********************************************************************************************************//**
 * @brief Configure the IHTM ERSG DVS (Dynamic Voltage Scaling) parameters.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Prescaler: DVS clock prescaler (0 ~ 15)
 * @param DvsTime: DVS time count value
 * @param DecVal: DEC mode decrement value
 * @param DvsVal: DVS mode decrement value
 * @retval None
 ************************************************************************************************************/
void IHTM_ERSG_DVSConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module,
                          u8 Prescaler, u8 DvsTime, u8 DecVal, u8 DvsVal)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);
  u32 wErsgcs;

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM_MODULE(Module));

  wErsgcs = ((u32)DvsVal  << ERSGCS_DVSDA_SHIFT) |
            ((u32)DecVal  << ERSGCS_DECDA_SHIFT) |
            ((u32)DvsTime << ERSGCS_DVSCT_SHIFT) |
            (Prescaler & ERSGCS_DVSPSCV_MASK);

  mod->ERSGCS = wErsgcs;
}

/**
  * @}
  */

/*********************************************************************************************************//**
 * @addtogroup IHTM_Jitter_Functions
 * @{
 ************************************************************************************************************/

/*********************************************************************************************************//**
 * @brief De-initialize the IHTM frequency jitter registers to their default reset values.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @retval None
 ************************************************************************************************************/
void IHTM_Jitter_DeInit(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));

  /* Reset the frequency jitter registers to their default reset values.                                    */
  mod->FJCFR0 = 0x00000000;
  /* FJCFR1 reset: TTGTS = 0x7, TTGDA = 0x7F                                                                */
  mod->FJCFR1 = 0x0007007F;
  mod->FJ0C   = 0x00000000;
  mod->FJ1C   = 0x00000000;
  mod->FJ2C   = 0x00000000;
  mod->FJ3C   = 0x00000000;
}

/*********************************************************************************************************//**
 * @brief Enable or disable the IHTM frequency jitter function.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param NewState: ENABLE or DISABLE
 * @retval None
 ************************************************************************************************************/
void IHTM_Jitter_Cmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, ControlStatus NewState)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_CONTROL_STATUS(NewState));

  if (NewState != DISABLE)
  {
    mod->FJCFR0 |= FJCFR0_FJE;
  }
  else
  {
    mod->FJCFR0 &= ~FJCFR0_FJE;
  }
}

/*********************************************************************************************************//**
 * @brief Configure the IHTM frequency jitter mode (manual or G timer triggered).
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Mode: Specify the frequency jitter mode.
 *        This parameter can be one of the following values:
 *        @arg IHTM_JITTER_MODE_MANUAL : manual mode (FJE starts jitter)
 *        @arg IHTM_JITTER_MODE_GTIMER : G timer triggered mode
 * @retval None
 ************************************************************************************************************/
void IHTM_Jitter_ModeConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_JITTER_MODE_Enum Mode)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_JITTER_MODE(Mode));

  if (Mode == IHTM_JITTER_MODE_GTIMER)
  {
    mod->FJCFR0 |= FJCFR0_FJCMD;
  }
  else
  {
    mod->FJCFR0 &= ~FJCFR0_FJCMD;
  }
}

/*********************************************************************************************************//**
 * @brief Configure the IHTM frequency jitter step parameters.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Times: approach times (0 ~ 15)
 * @param TrigStep: trigger count change step (0 ~ 3)
 * @param DataStep: data value change step (0 ~ 3)
 * @retval None
 ************************************************************************************************************/
void IHTM_Jitter_StepConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u8 Times, u32 TrigStep, u32 DataStep)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);
  u32 wTmpReg;

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));

  wTmpReg = ((Times & 0xF) << FJCFR0_FJTIMES_SHIFT) |
            ((TrigStep & 0x3) << FJCFR0_FJATGTS_SHIFT) |
            ((DataStep & 0x3) << FJCFR0_FJATGDA_SHIFT);

  mod->FJCFR0 = (mod->FJCFR0 & ~(FJCFR0_FJTIMES_MASK | FJCFR0_FJATGTS_MASK | FJCFR0_FJATGDA_MASK)) | wTmpReg;
}

/*********************************************************************************************************//**
 * @brief Configure the IHTM jitter target values.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param TrigTarget: trigger count target (0 ~ 15)
 * @param DataTarget: data value target (0 ~ 255)
 * @param TrigTargetEn: ENABLE or DISABLE for trigger target
 * @param DataTargetEn: ENABLE or DISABLE for data target
 * @retval None
 ************************************************************************************************************/
void IHTM_Jitter_TargetConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module,
                               u8 TrigTarget, u8 DataTarget, ControlStatus TrigTargetEn, ControlStatus DataTargetEn)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);
  u32 wFjcfr1 = 0;

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_CONTROL_STATUS(TrigTargetEn));
  Assert_Param(IS_CONTROL_STATUS(DataTargetEn));

  wFjcfr1 = ((TrigTarget & 0xF) << FJCFR1_TTGTS_SHIFT) |
            ((DataTarget & 0xFF) << FJCFR1_TTGDA_SHIFT);

  if (TrigTargetEn != DISABLE)
  {
    wFjcfr1 |= FJCFR1_FJTTSGE;
  }
  if (DataTargetEn != DISABLE)
  {
    wFjcfr1 |= FJCFR1_FJTDAGE;
  }

  mod->FJCFR1 = wFjcfr1;
}

/*********************************************************************************************************//**
 * @brief Configure the IHTM jitter region parameters.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Region: Specify the frequency jitter region.
 *        This parameter can be one of the following values:
 *        @arg IHTM_JITTER_REGION_T1    : region T1 (FJ0C)
 *        @arg IHTM_JITTER_REGION_T2_T4 : region T2 ~ T4 (FJ1C)
 *        @arg IHTM_JITTER_REGION_T5_T7 : region T5 ~ T7 (FJ2C)
 *        @arg IHTM_JITTER_REGION_T8    : region T8 (FJ3C)
 * @param Mode: Specify the frequency jitter modulation mode.
 *        This parameter can be one of the following values:
 *        @arg IHTM_JITTER_MODMODE_NONE        : modulation disabled
 *        @arg IHTM_JITTER_MODMODE_APPROACH    : approach mode
 *        @arg IHTM_JITTER_MODMODE_UP_OR_DOWN  : up/down modulation
 *        @arg IHTM_JITTER_MODMODE_UP_AND_DOWN : up & down modulation
 * @param Direction: Specify the frequency jitter direction.
 *        This parameter can be one of the following values:
 *        @arg IHTM_DIRECTION_INCREASE : up first
 *        @arg IHTM_DIRECTION_DECREASE : down first
 * @param TrigCount: trigger count value(4 bit)
 * @param DataValue: data modulation value(8 bit)
 * @param TargetValue: target modulation value(16 bit)
 * @retval None
 ************************************************************************************************************/
void IHTM_Jitter_RegionConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module,
                               IHTM_JITTER_REGION_Enum Region, IHTM_JITTER_MODMODE_Enum Mode, IHTM_DIRECTION_Enum Direction, u8 TrigCount, u8 DataValue, u16 TargetValue)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  vu32* pFjC = (vu32*)&mod->FJ0C + Region; //(vu32*)&TMx->CH0CCR + OutInit->Channel;
  u32 wTmpReg;

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_JITTER_REGION(Region));
  Assert_Param(IS_IHTM_JITTER_MODMODE(Mode));
  Assert_Param(IS_IHTM_DIRECTION(Direction));

  /* Region T1 (FJ0C) and region T8 (FJ3C) carry the Mode / Direction fields;                               */
  /* regions T2~T4 and T5~T7 (FJ1C / FJ2C) do not. Read-Modify-Write preserves them.                        */
  switch (Region)
  {
    case IHTM_JITTER_REGION_T1:
      wTmpReg = *pFjC & ~(FJ0C_FJ0MD_MASK | FJ0C_FJ0MDDS);
      wTmpReg |= (Mode << FJ0C_FJ0MD_SHIFT);
      if (Direction == IHTM_DIRECTION_DECREASE)
      {
        wTmpReg |= FJ0C_FJ0MDDS;
      }
      break;
    case IHTM_JITTER_REGION_T2_T4:
    case IHTM_JITTER_REGION_T5_T7:
      wTmpReg = 0;
      break;
    case IHTM_JITTER_REGION_T8:
      wTmpReg = *pFjC & ~(FJ3C_FJ3MD_MASK | FJ3C_FJ3MDDS);
      wTmpReg |= (Mode << FJ3C_FJ3MD_SHIFT);
      if (Direction == IHTM_DIRECTION_DECREASE)
      {
        wTmpReg |= FJ3C_FJ3MDDS;
      }
      break;
    default:
      wTmpReg = 0;
      break;
  }

  /* Set the trigger count and data fields with the macros of the selected register                         */
  switch (Region)
  {
    case IHTM_JITTER_REGION_T1:
      wTmpReg |= ((u32)TrigCount << FJ0C_FJ0TGTS_SHIFT) |
                 ((u32)DataValue << FJ0C_FJ0TGDA_SHIFT) |
                 ((u32)TargetValue & FJ0C_FJ0ITDA_MASK);
      break;
    case IHTM_JITTER_REGION_T2_T4:
      wTmpReg |= ((u32)TrigCount << FJ1C_FJ1TGTS_SHIFT) |
                 ((u32)DataValue << FJ1C_FJ1TGDA_SHIFT) |
                 ((u32)TargetValue & FJ1C_FJ1ITDA_MASK);
      break;
    case IHTM_JITTER_REGION_T5_T7:
      wTmpReg |= ((u32)TrigCount << FJ2C_FJ2TGTS_SHIFT) |
                 ((u32)DataValue << FJ2C_FJ2TGDA_SHIFT) |
                 ((u32)TargetValue & FJ2C_FJ2ITDA_MASK);
      break;
    default: /* Region T8 */
      wTmpReg |= ((u32)TrigCount << FJ3C_FJ3TGTS_SHIFT) |
                 ((u32)DataValue << FJ3C_FJ3TGDA_SHIFT) |
                 ((u32)TargetValue & FJ3C_FJ3ITDA_MASK);
      break;
  }

  *pFjC = wTmpReg;
}

/*********************************************************************************************************//**
 * @brief Software update the IHTM jitter region trigger count value(FJnTGTS) and modulate value(FJnTGDA).
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param TrigCount: trigger count value(4 bit)
 * @param ModulateVal: data modulation value(8 bit)
 * @retval None
 ************************************************************************************************************/
void IHTM_Jitter_SetTrigAndModulateValBySW(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u8 TrigCount, u8 ModulateVal)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));

  mod->FJCFR0 &= (FJCFR0_SWTGTS_MASK | FJCFR0_SWTGDA_MASK);
  mod->FJCFR0 |= (u32)(TrigCount << FJCFR0_SWTGTS_SHIFT) | (u32)(ModulateVal << FJCFR0_SWTGDA_SHIFT);

  mod->FJCFR0 &= ~FJCFR0_SWUD;
  mod->FJCFR0 |= FJCFR0_SWUD;
  mod->FJCFR0 &= ~FJCFR0_SWUD;
}

/*********************************************************************************************************//**
 * @brief Check whether the IHTM jitter mode register can adjust the state.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @retval The new state of the can adjust register(SET or RESET)
 ************************************************************************************************************/
FlagStatus IHTM_Jitter_GetRegAdjStatus(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));

  if ((mod->FJCFR0 & FJCFR0_FJADJSF) != 0)
  {
    return SET;
  }
  else
  {
    return RESET;
  }
}

/*********************************************************************************************************//**
 * @brief Check whether the IHTM jitter timer(GTM) work region.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @retval Timer(GTM) work region \ref IHTM_JITTER_TIMER_REGION_Enum(T1~T8)
 ************************************************************************************************************/
u8 IHTM_Jitter_GetTimerWorkRegion(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM_MODULE(Module));

  return (u8)((mod->FJCFR0 & FJCFR0_FJWMD_MASK) >> 24);
}

/**
  * @}
  */

/*********************************************************************************************************//**
 * @addtogroup IHTM_Phase_Functions
 * @{
 ************************************************************************************************************/

/*********************************************************************************************************//**
 * @brief De-initialize the IHTM phase detection registers to their default reset values.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @retval None
 ************************************************************************************************************/
void IHTM_Phase_DeInit(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));

  /* Reset the phase detector registers to their default reset values.                                      */
  mod->PPDC0 = 0x00000000;
  mod->PPDC1 = 0x00000000;
}

/*********************************************************************************************************//**
 * @brief Enable or disable the IHTM phase detector.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Detector: detector number (0 = PD0, 1 = PD1, 2 = PD2)
 * @param NewState: ENABLE or DISABLE
 * @retval None
 ************************************************************************************************************/
void IHTM_Phase_Cmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u8 Detector, ControlStatus NewState)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_CONTROL_STATUS(NewState));

  if (Detector == 0)
  {
    if (NewState != DISABLE)
    {
      mod->PPDC0 |= PPDC0_PPD0EN;
    }
    else
    {
      mod->PPDC0 &= ~PPDC0_PPD0EN;
    }
  }
  else if (Detector == 1)
  {
    if (NewState != DISABLE)
    {
      mod->PPDC0 |= PPDC0_PPD1EN;
    }
    else
    {
      mod->PPDC0 &= ~PPDC0_PPD1EN;
    }
  }
  else /* Detector == 2 */
  {
    if (NewState != DISABLE)
    {
      mod->PPDC0 |= PPDC0_PPD2EN;
    }
    else
    {
      mod->PPDC0 &= ~PPDC0_PPD2EN;
    }
  }
}

/*********************************************************************************************************//**
 * @brief Configure the IHTM phase detection mode.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Detector0_2WidthMode: Specify the phase detector 0/2 width mode.
 *        This parameter can be one of the following values:
 *        @arg IHTM_PHASE_WIDTH_HALF_BRIDGE : half-bridge width mode (PD0 & PD2)
 *        @arg IHTM_PHASE_WIDTH_FULL_BRIDGE : full-bridge width mode (PD0 & PD2)
 * @param Detector1WidthMode: Specify the phase detector 1 width mode.
 *        This parameter can be one of the following values:
 *        @arg IHTM_PHASE_WIDTH_HALF_BRIDGE : half-bridge width mode (PD1)
 *        @arg IHTM_PHASE_WIDTH_FULL_BRIDGE : full-bridge width mode (PD1)
 * @retval None
 ************************************************************************************************************/
void IHTM_Phase_ModeConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_PHASE_WIDTH_Enum Detector0_2WidthMode, IHTM_PHASE_WIDTH_Enum Detector1WidthMode)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_PHASE_WIDTH(Detector0_2WidthMode));
  Assert_Param(IS_IHTM_PHASE_WIDTH(Detector1WidthMode));

  if (Detector0_2WidthMode == IHTM_PHASE_WIDTH_FULL_BRIDGE)
  {
    mod->PPDC0 |= PPDC0_PPD0TMS;
  }
  else
  {
    mod->PPDC0 &= ~PPDC0_PPD0TMS;
  }

  if (Detector1WidthMode == IHTM_PHASE_WIDTH_FULL_BRIDGE)
  {
    mod->PPDC0 |= PPDC0_PPD1TMS;
  }
  else
  {
    mod->PPDC0 &= ~PPDC0_PPD1TMS;
  }
}

/*********************************************************************************************************//**
 * @brief Configure the IHTM phase detection input signal selection.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param InputSelect: Specify the phase detection input signal.
 *        This parameter can be one of the following values:
 *        @arg IHTM_PHASE_INPUT_ITI0_ITI1 : PDIN0A = PDITI0 / PDIN1A = PDITI1
 *        @arg IHTM_PHASE_INPUT_ITI2_ITI3 : PDIN0A = PDITI2 / PDIN1A = PDITI3
 *        @arg IHTM_PHASE_INPUT_ITI1_ITI0 : PDIN0A = PDITI1 / PDIN1A = PDITI0
 *        @arg IHTM_PHASE_INPUT_ITI3_ITI2 : PDIN0A = PDITI3 / PDIN1A = PDITI2
 * @retval None
 ************************************************************************************************************/
void IHTM_Phase_InputConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_PHASE_INPUT_Enum InputSelect)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_PHASE_INPUT(InputSelect));

  mod->PPDC0 = (mod->PPDC0 & ~PPDC0_PPDTCS_MASK) | ((InputSelect & 0x3) << PPDC0_PPDTCS_SHIFT);
}

/*********************************************************************************************************//**
 * @brief Configure the IHTM phase detection enable count.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param EnableCount: number of PDIN signals to wait before enabling (0 ~ 7)
 * @retval None
 ************************************************************************************************************/
void IHTM_Phase_EnableConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u8 EnableCount)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));

  mod->PPDC0 = (mod->PPDC0 & ~PPDC0_PHAEIC_MASK) | ((EnableCount & 0x7) << PPDC0_PHAEIC_SHIFT);
}

/*********************************************************************************************************//**
 * @brief Set the IHTM phase detection small phase target value.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param TargetValue: target value (16-bit)
 * @retval None
 ************************************************************************************************************/
void IHTM_Phase_SetSmallTarget(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u16 TargetValue)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));

  mod->PPDC1 = (u32)TargetValue;
}

/*********************************************************************************************************//**
 * @brief Check whether the IHTM phase detect status.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param PD_FLAG: Specify the IHTM phase detect status.
 *        This parameter can be one of the following values:
 *        @arg IHTM_PD_PD0NPFGF : PDPhase0 signal is less than the target phase flag
 *        @arg IHTM_PD_PD1SPFGF : PDPhase1 signal is less than the target phase flag
 *        @arg IHTM_PD_PD0NPFGF : PDPhase0 signal without phase flag
 *        @arg IHTM_PD_PD1NPFGF : PDPhase1 signal without phase flag
 * @retval The new state of the PD_FLAG(SET or RESET)
 ************************************************************************************************************/
FlagStatus IHTM_GetPhaseDetectStatus(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u32 PD_FLAG)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_PD_FLAG(PD_FLAG));

  if ((mod->PPDC0 & PD_FLAG) != 0)
  {
    return SET;
  }
  else
  {
    return RESET;
  }
}

/**
  * @}
  */

/*********************************************************************************************************//**
 * @addtogroup IHTM_Start_Functions
 * @{
 ************************************************************************************************************/

/*********************************************************************************************************//**
 * @brief De-initialize the IHTM start circuit registers to their default reset values.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @retval None
 ************************************************************************************************************/
void IHTM_Start_DeInit(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));

  /* Reset the start circuit registers to their default reset values.                                       */
  mod->STC0 = 0x00000000;
  mod->STC1 = 0x00000000;
  mod->STC2 = 0x00000000;
  mod->ST0C = 0x00000000;
  mod->ST1C = 0x00000000;
}

/*********************************************************************************************************//**
 * @brief Trigger IHTM single-burner mode software start or stop.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param NewState: ENABLE (restart counter) or DISABLE (stop counter)
 * @retval None
 ************************************************************************************************************/
void IHTM_Start_SingleModeSWCmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, ControlStatus NewState)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_CONTROL_STATUS(NewState));

  if (NewState != DISABLE)
  {
    mod->STC0 |= STC0_PST0;
  }
  else
  {
    mod->STC0 &= ~STC0_PST0;
  }
}

/*********************************************************************************************************//**
 * @brief Configure the IHTM dual-burner mode.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param SyncMode: Specify the dual-burner synchronous or asynchronous.
 *        This parameter can be one of the following values:
 *        @arg IHTM_START_SYNC_ASYNCHRONOUS : asynchronous mode
 *        @arg IHTM_START_SYNC_SYNCHRONOUS  : synchronous mode
 * @param NewState: ENABLE or DISABLE
 * @retval None
 ************************************************************************************************************/
void IHTM_Start_DualModeConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_START_SYNC_Enum SyncMode, ControlStatus NewState)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_START_SYNC(SyncMode));
  Assert_Param(IS_CONTROL_STATUS(NewState));

  if (NewState != DISABLE)
  {
    mod->STC0 |= STC0_PSTMD;
  }
  else
  {
    mod->STC0 &= ~STC0_PSTMD;
  }

  if (SyncMode == IHTM_START_SYNC_SYNCHRONOUS)
  {
    mod->STC0 |= STC0_PSTSYN;
  }
  else
  {
    mod->STC0 &= ~STC0_PSTSYN;
  }
}

/*********************************************************************************************************//**
 * @brief Configure the IHTM dual-burner trigger input.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param InputSelect: Specify the dual-burner input signal.
 *        This parameter can be one of the following values:
 *        @arg IHTM_START_ST2_INPUT_STSG : B_STSG (IHTM_A) / A_STSG (IHTM_B)
 *        @arg IHTM_START_ST2_INPUT_ITI0 : ITI0 input
 *        @arg IHTM_START_ST2_INPUT_ITI1 : ITI1 input
 *        @arg IHTM_START_ST2_INPUT_ITI2 : ITI2 input
 * @param EdgeSelect: Specify the dual-burner start signal edge.
 *        This parameter can be one of the following values:
 *        @arg IHTM_EDGE_RISING  : rising edge
 *        @arg IHTM_EDGE_FALLING : falling edge
 * @retval None
 ************************************************************************************************************/
void IHTM_Start_DualTrigConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_START_ST2_INPUT_Enum InputSelect, IHTM_EDGE_Enum EdgeSelect)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_START_ST2_INPUT(InputSelect));
  Assert_Param(IS_IHTM_EDGE(EdgeSelect));

  mod->STC0 = (mod->STC0 & ~STC0_ST2IS_MASK) | ((InputSelect & 0x3) << STC0_ST2IS_SHIFT);

  if (EdgeSelect == IHTM_EDGE_FALLING)
  {
    mod->STC0 |= STC0_ST2TGEGS;
  }
  else
  {
    mod->STC0 &= ~STC0_ST2TGEGS;
  }
}

/*********************************************************************************************************//**
 * @brief Enable or disable the IHTM timed trigger start.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param NewState: ENABLE or DISABLE
 * @retval None
 ************************************************************************************************************/
void IHTM_Start_TimedTrigCmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, ControlStatus NewState)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_CONTROL_STATUS(NewState));

  if (NewState != DISABLE)
  {
    mod->STC0 |= STC0_TTGE;
  }
  else
  {
    mod->STC0 &= ~STC0_TTGE;
  }
}

/*********************************************************************************************************//**
 * @brief Enable or disable the IHTM sync-loss retrigger start.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param NewState: ENABLE or DISABLE
 * @retval None
 ************************************************************************************************************/
void IHTM_Start_RetrigCmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, ControlStatus NewState)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_CONTROL_STATUS(NewState));

  if (NewState != DISABLE)
  {
    mod->STC0 |= STC0_PTGE;
  }
  else
  {
    mod->STC0 &= ~STC0_PTGE;
  }
}

/*********************************************************************************************************//**
 * @brief Enable or disable the IHTM non-retriggerable mode.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param NewState: ENABLE or DISABLE
 * @retval None
 ************************************************************************************************************/
void IHTM_Start_NonRetrigCmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, ControlStatus NewState)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_CONTROL_STATUS(NewState));

  if (NewState != DISABLE)
  {
    mod->STC0 |= STC0_INHE;
  }
  else
  {
    mod->STC0 &= ~STC0_INHE;
  }
}

/*********************************************************************************************************//**
 * @brief Configure the IHTM start circuit clock source and prescaler.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param ClockSource: Specify the fSTCK clock source.
 *        This parameter can be one of the following values:
 *        @arg IHTM_CLOCK_FSELF  : fST clock, fCLKIN/(STPSCV+1)
 *        @arg IHTM_CLOCK_FMCK   : fMCK clock
 * @param Prescaler: prescaler value for fST (0 ~ 15)
 * @retval None
 ************************************************************************************************************/
void IHTM_Start_ClockConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_CLOCK_Enum ClockSource, u16 Prescaler)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_START_CLOCK(ClockSource));
  Assert_Param(IS_IHTM_PSC(Prescaler));

  _IHTM_ClockConfig(&mod->STC0, ClockSource, Prescaler, STC0_STCKS, STC0_STPSCV_MASK, STC0_STPSCV_SHIFT);
}

/*********************************************************************************************************//**
 * @brief Set the IHTM start circuit state delay value.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Delay: delay value (16-bit)
 * @retval None
 ************************************************************************************************************/
void IHTM_Start_SetStateDelay(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u16 Delay)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));

  mod->STC1 = (mod->STC1 & 0xFFFF0000UL) | (u32)Delay;
}

/*********************************************************************************************************//**
 * @brief Set the IHTM start circuit phase shift value.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param PhaseShift: phase shift value (16-bit)
 * @retval None
 ************************************************************************************************************/
void IHTM_Start_SetPhaseShift(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u16 PhaseShift)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));

  mod->STC1 = (mod->STC1 & 0x0000FFFFUL) | ((u32)PhaseShift << 16);
}

/*********************************************************************************************************//**
 * @brief Configure the IHTM start signal 0 (STSGIN0).
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param TrigMode: Specify the STSGIN0 trigger mode.
 *        This parameter can be one of the following values:
 *        @arg IHTM_START_TRIG_1_EDGE : wait for 1 edge to trigger
 *        @arg IHTM_START_TRIG_2_EDGE : wait for 2 edges to trigger
 *        @arg IHTM_START_TRIG_3_EDGE : wait for 3 edges to trigger
 *        @arg IHTM_START_TRIG_4_EDGE : wait for 4 edges to trigger
 * @param Delay: trigger delay value (12-bit)
 * @param DelaySelect: Specify the STSGIN0 trigger delay register.
 *        This parameter can be one of the following values:
 *        @arg IHTM_START_DELAY_ST0DLY  : delay from ST0DLY
 *        @arg IHTM_START_DELAY_ST0DLYJ : delay from ST0DLYJ
 * @param  NewState: ENABLE or DISABLE
 * @retval None
 ************************************************************************************************************/
void IHTM_Start_Signal0Config(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module,
                               IHTM_START_TRIG_Enum TrigMode, u16 Delay, IHTM_START_DELAY_Enum DelaySelect, ControlStatus NewState)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);
  u32 wSt0c;

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_START_TRIG(TrigMode));
  Assert_Param(IS_IHTM_START_DELAY(DelaySelect));
  Assert_Param(IS_CONTROL_STATUS(NewState));

  wSt0c = ((TrigMode & 0x3) << ST0C_ST0TGS_SHIFT) | ((Delay & 0xFFF) << ST0C_ST0DLY_SHIFT);

  if (DelaySelect == IHTM_START_DELAY_ST0DLYJ)
  {
    wSt0c |= ST0C_ST0TGDLS;
  }

  if (NewState != DISABLE)
  {
    wSt0c |= ST0C_ST0EN;
  }

  mod->ST0C = wSt0c;
}

/*********************************************************************************************************//**
 * @brief Configure the IHTM start signal 1 (STSGIN1).
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param TrigMode: Specify the STSGIN1 trigger mode.
 *        This parameter can be one of the following values:
 *        @arg IHTM_START_TRIG_1_EDGE : wait for 1 edge to trigger
 *        @arg IHTM_START_TRIG_2_EDGE : wait for 2 edges to trigger
 *        @arg IHTM_START_TRIG_3_EDGE : wait for 3 edges to trigger
 *        @arg IHTM_START_TRIG_4_EDGE : wait for 4 edges to trigger
 * @param EdgeSelect: Specify the STSGIN1 trigger edge.
 *        This parameter can be one of the following values:
 *        @arg IHTM_EDGE_RISING  : rising edge
 *        @arg IHTM_EDGE_FALLING : falling edge
 * @param InputSelect: Specify the STSGIN1 trigger signal.
 *        This parameter can be one of the following values:
 *        @arg IHTM_START_ST1_INPUT_ITI0 : ITI0 input
 *        @arg IHTM_START_ST1_INPUT_ITI1 : ITI1 input
 *        @arg IHTM_START_ST1_INPUT_CPO  : CP4O / CP0O comparator output
 *        @arg IHTM_START_ST1_INPUT_STSG : B_STSG / A_STSG start signal
 * @param Delay: trigger delay value (12-bit)
 * @param NewState: ENABLE or DISABLE
 * @retval None
 ************************************************************************************************************/
void IHTM_Start_Signal1Config(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module,
                               IHTM_START_TRIG_Enum TrigMode, IHTM_EDGE_Enum EdgeSelect, IHTM_START_ST1_INPUT_Enum InputSelect, u16 Delay, ControlStatus NewState)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);
  u32 wSt1c;

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_START_TRIG(TrigMode));
  Assert_Param(IS_IHTM_EDGE(EdgeSelect));
  Assert_Param(IS_IHTM_START_ST1_INPUT(InputSelect));
  Assert_Param(IS_CONTROL_STATUS(NewState));

  wSt1c = ((TrigMode & 0x3) << ST1C_ST1TGS_SHIFT) |
          ((InputSelect & 0x3) << ST1C_ST1IS_SHIFT) |
          ((Delay & 0xFFF) << ST1C_ST1DLY_SHIFT);

  if (EdgeSelect == IHTM_EDGE_FALLING)
  {
    wSt1c |= ST1C_ST1TGEGS;
  }

  if (NewState != DISABLE)
  {
    wSt1c |= ST1C_ST1EN;
  }

  mod->ST1C = wSt1c;
}

/*********************************************************************************************************//**
 * @brief Configure the IHTM start delay compensation.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param CompValue: compensation value (8-bit)
 * @param Direction: Specify the compensation direction.
 *        This parameter can be one of the following values:
 *        @arg IHTM_DIRECTION_INCREASE : increase the delay
 *        @arg IHTM_DIRECTION_DECREASE : decrease the delay
 * @retval None
 ************************************************************************************************************/
void IHTM_Start_DelayCompensateConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u8 CompValue, IHTM_DIRECTION_Enum Direction)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);
  u32 wStc2;

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_DIRECTION(Direction));

  wStc2 = ((u32)CompValue << STC2_ST0DLJD_SHIFT);

  if (Direction == IHTM_DIRECTION_DECREASE)
  {
    wStc2 |= STC2_ST0DLJDD;
  }

  mod->STC2 &= ~STC2_ST0DLJD_MASK;
  mod->STC2 |= wStc2;
}

/*********************************************************************************************************//**
 * @brief Check whether the IHTM start mode status.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param START_MODE_FLAG: Specify the IHTM phase detect status.
 *        This parameter can be one of the following values:
 *        @arg IHTM_START_MODE_STDLYF : Dual-burner status delay flag
 *        @arg IHTM_START_MODE_TTGF : Timed trigger start status
 *        @arg IHTM_START_MODE_PTGF : Synchronization signal loss retrigger start state
 *        @arg IHTM_START_MODE_INHF : Cannot trigger mode state repeatedly
 *        @arg IHTM_START_MODE_PST1 : Dual-burner mode software trigger status
 * @retval The new state of the START_MODE_FLAG(SET or RESET)
 ************************************************************************************************************/
FlagStatus IHTM_GetStartModeStatus(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u32 START_MODE_FLAG)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_START_MODE_FLAG(START_MODE_FLAG));

  if ((mod->STC0 & START_MODE_FLAG) != 0)
  {
    return SET;
  }
  else
  {
    return RESET;
  }
}

/*********************************************************************************************************//**
 * @brief Check whether the IHTM start signal status.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Signal: Specify the IHTM start signal.
 *        This parameter can be one of the following values:
 *        @arg IHTM_START_SGL_ST0F : Start signal 0 (STSGIN0)
 *        @arg IHTM_START_SGL_ST1F : Start signal 1 (STSGIN1)
 * @retval The new state of the Start signal(SET or RESET)
 ************************************************************************************************************/
FlagStatus IHTM_GetStartSignalStatus(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_START_SGL_Enum Signal)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  vu32* pStc = ((vu32*)&mod->ST0C) + Signal;
  u32 wTmpMask;

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_START_SGL(Signal));

  if(Signal == IHTM_START_SGL_ST0F)
  {
    wTmpMask = ST0C_ST0F;
  }
  else
  {
    wTmpMask = ST1C_ST1F;
  }

  if ((*pStc & wTmpMask) != 0)
  {
    return SET;
  }
  else
  {
    return RESET;
  }
}

/**
  * @}
  */

/*********************************************************************************************************//**
 * @addtogroup IHTM_EITI_Functions
 * @{
 ************************************************************************************************************/

/*********************************************************************************************************//**
 * @brief Configure the IHTM external interrupt trigger input selection.
 * @param IHTMx: IHTM peripheral base address
 * @param ITIn: Specify the external interrupt trigger input.
 *        This parameter can be one of the following values:
 *        @arg IHTM_EITI_0 : external interrupt trigger input 0 (ITI0)
 *        @arg IHTM_EITI_1 : external interrupt trigger input 1 (ITI1)
 *        @arg IHTM_EITI_2 : external interrupt trigger input 2 (ITI2)
 *        @arg IHTM_EITI_3 : external interrupt trigger input 3 (ITI3)
 * @param InputSource: Specify the external interrupt trigger input source.
 *        This parameter can be one of the following values:
 *        @arg IHTM_EITI_INPUT_INT3_INT6   : INT3(ITI2S) / INT5(ITI0S/ITI3S) / INT6(ITI1S) input
 *        @arg IHTM_EITI_INPUT_INT7_INT9   : INT7(ITI2S) / INT8(ITI0S/ITI3S) / INT9(ITI1S) input
 *        @arg IHTM_EITI_INPUT_INT8_INT11  : INT8(ITI2S) / INT10(ITI0S/ITI1S) / INT11(ITI3S) input
 *        @arg IHTM_EITI_INPUT_INT11_INT13 : INT11(ITI0S/ITI1S) / INT12(ITI2S) / INT13(ITI3S) input
 * @retval None
 ************************************************************************************************************/
void IHTM_EITI_Config(HT_IHTM_TypeDef* IHTMx, IHTM_EITI_Enum ITIn, IHTM_EITI_INPUT_Enum InputSource)
{
  u32 wShift;
  u32 wTmpMask;

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_EITI(ITIn));
  Assert_Param(IS_IHTM_EITI_INPUT(InputSource));

  /* Determine the shift and mask based on ITI number                                                       */
  switch (ITIn)
  {
    case IHTM_EITI_0:
      wShift = EITISR_ITI0S_SHIFT;
      wTmpMask = EITISR_ITI0S_MASK;
      break;
    case IHTM_EITI_1:
      wShift = EITISR_ITI1S_SHIFT;
      wTmpMask = EITISR_ITI1S_MASK;
      break;
    case IHTM_EITI_2:
      wShift = EITISR_ITI2S_SHIFT;
      wTmpMask = EITISR_ITI2S_MASK;
      break;
    case IHTM_EITI_3:
    default:
      wShift = EITISR_ITI3S_SHIFT;
      wTmpMask = EITISR_ITI3S_MASK;
      break;
  }

  IHTMx->EITISR = (IHTMx->EITISR & ~wTmpMask) | ((InputSource & 0x3) << wShift);
}

/**
  * @}
  */

/*********************************************************************************************************//**
 * @addtogroup IHTM_Interrupt_Functions
 * @{
 ************************************************************************************************************/

/*********************************************************************************************************//**
 * @brief Get the IHTM interrupt/event flag status.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param IHTM_Flag: Specify the flag to be checked.
 *        This parameter can be one of the following values:
 *        @arg IHTM_FLAG_ERSG_ACTIVE    : ERSG protection active flag
 *        @arg IHTM_FLAG_AUTO_PWM_CLOSE : Auto close circuit active flag
 *        @arg IHTM_FLAG_AUTO_TUNE      : Auto tune circuit active flag
 *        @arg IHTM_FLAG_NO_PHASE       : No phase flag (PD0NPFG & PD1NPFG)
 *        @arg IHTM_FLAG_SMALL_PHASE    : Small phase flag (PD0/1SPFG)
 *        @arg IHTM_FLAG_JITTER_ADJUST  : Jitter adjust interrupt flag
 *        @arg IHTM_FLAG_MCH0_MAX_LIMIT : MCH0CCR > MCH0CCRMX flag
 *        @arg IHTM_FLAG_MCH1_MAX_LIMIT : MCH1CCR > MCH1CCRMX flag
 *        @arg IHTM_FLAG_MCRR_MAX_LIMIT : MCRR > MCRRMX flag
 *        @arg IHTM_FLAG_MCH0CDIF       : MTM ch0 counts down to match flag
 *        @arg IHTM_FLAG_MCH1CDIF       : MTM ch1 counts down to match flag
 *        @arg IHTM_FLAG_NCH0CDIF       : NTM ch0 counts down to match flag
 *        @arg IHTM_FLAG_FJ0_FINISH     : Jitter T1 approach finished
 *        @arg IHTM_FLAG_FJ1_FINISH     : Jitter T2~T4 approach finished
 *        @arg IHTM_FLAG_FJ2_FINISH     : Jitter T5~T7 approach finished
 *        @arg IHTM_FLAG_FJ3_FINISH     : Jitter T8 approach finished
 *        @arg IHTM_FLAG_FJ0_OVER       : Jitter T1 over limit flag
 *        @arg IHTM_FLAG_FJ1_OVER       : Jitter T2~T4 over limit flag
 *        @arg IHTM_FLAG_FJ2_OVER       : Jitter T5~T7 over limit flag
 *        @arg IHTM_FLAG_FJ3_OVER       : Jitter T8 over limit flag
 *        @arg IHTM_FLAG_A0_OVERFLOW    : A0TM overflow flag
 *        @arg IHTM_FLAG_A1_OVERFLOW    : A1TM overflow flag
 *        @arg IHTM_FLAG_A2_OVERFLOW    : A2TM overflow flag
 *        @arg IHTM_FLAG_B0_OVERFLOW    : B0TM overflow flag
 *        @arg IHTM_FLAG_B1_OVERFLOW    : B1TM overflow flag
 *        @arg IHTM_FLAG_B2_OVERFLOW    : B2TM overflow flag
 *        @arg IHTM_FLAG_C0_OVERFLOW    : C0TM overflow flag
 *        @arg IHTM_FLAG_C1_OVERFLOW    : C1TM overflow flag
 *        @arg IHTM_FLAG_D_OVERFLOW     : DTM overflow flag
 *        @arg IHTM_FLAG_G_OVERFLOW     : GTM overflow flag
 *        @arg IHTM_FLAG_N_OVERFLOW     : NTM overflow flag
 *        @arg IHTM_FLAG_M_OVERFLOW     : MTM overflow flag
 *        @arg IHTM_FLAG_M_UNDERFLOW    : MTM underflow flag
 *        @arg IHTM_FLAG_N_UNDERFLOW    : NTM underflow flag
 *        @arg IHTM_FLAG_A1_CH0_CAP     : A1TM CH0 capture flag
 *        @arg IHTM_FLAG_A2_CH0_CAP     : A2TM CH0 capture/compare flag
 *        @arg IHTM_FLAG_B0_CH0_CAPTURE : B0TM CH0 capture flag
 *        @arg IHTM_FLAG_B0_CH1_CAPTURE : B0TM CH1 capture flag
 *        @arg IHTM_FLAG_B0_CH2_CAPTURE : B0TM CH2 capture flag
 *        @arg IHTM_FLAG_B0_CH3_CAPTURE : B0TM CH3 capture flag
 *        @arg IHTM_FLAG_B1_CH0_CAPTURE : B1TM CH0 capture flag
 *        @arg IHTM_FLAG_D_CH0_CAPTURE  : DTM CH0 capture flag
 *        @arg IHTM_FLAG_D_CH1_CAPTURE  : DTM CH1 capture flag
 *        @arg IHTM_FLAG_A0_CH0_MATCH   : A0TM CH0 compare match flag
 *        @arg IHTM_FLAG_A0_CH1_MATCH   : A0TM CH1 compare match flag
 *        @arg IHTM_FLAG_B2_CH0_MATCH   : B2TM CH0 compare match flag
 *        @arg IHTM_FLAG_C1_CH0_MATCH   : C1TM CH0 compare match flag
 *        @arg IHTM_FLAG_N_CH0_MATCH    : NTM CH0 compare match flag
 *        @arg IHTM_FLAG_M_CH0_MATCH    : MTM CH0 compare match flag
 *        @arg IHTM_FLAG_M_CH1_MATCH    : MTM CH1 compare match flag
 *        @arg IHTM_FLAG_A1_CH0_OVERCAP : A1TM CH0 over-capture flag
 *        @arg IHTM_FLAG_A2_CH0_OVERCAP : A2TM CH0 over-capture flag
 *        @arg IHTM_FLAG_B0_CH0_OVERCAP : B0TM CH0 over-capture flag
 *        @arg IHTM_FLAG_B0_CH1_OVERCAP : B0TM CH1 over-capture flag
 *        @arg IHTM_FLAG_B0_CH2_OVERCAP : B0TM CH2 over-capture flag
 *        @arg IHTM_FLAG_B0_CH3_OVERCAP : B0TM CH3 over-capture flag
 *        @arg IHTM_FLAG_B1_CH0_OVERCAP : B1TM CH0 over-capture flag
 *        @arg IHTM_FLAG_D_CH0_OVERCAP  : DTM CH0 over-capture flag
 *        @arg IHTM_FLAG_D_CH1_OVERCAP  : DTM CH1 over-capture flag
 * @retval FlagStatus: SET or RESET
 ************************************************************************************************************/
FlagStatus IHTM_GetFlagStatus(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u32 IHTM_Flag)
{
  vu32* pIntsr;
  u32 wTmpMask;

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_FLAG(IHTM_Flag));
  Assert_Param(IS_IHTM_MODULE(Module));

  /* Decode the register selector field and strip it to obtain the hardware bit mask                        */
  pIntsr   = _IHTM_GetFlagRegister(IHTMx, Module, IHTM_Flag & IHTM_SR_SEL_MASK);
  wTmpMask = IHTM_Flag & ~IHTM_SR_SEL_MASK;

  if (*pIntsr & wTmpMask)
  {
    return SET;
  }
  else
  {
    return RESET;
  }
}

/*********************************************************************************************************//**
 * @brief Clear the IHTM interrupt/event flag.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param IHTM_Flag: Specify the flag to be cleared.
 *        This parameter can be one of the following values:
 *        @arg IHTM_FLAG_ERSG_ACTIVE    : ERSG protection active flag
 *        @arg IHTM_FLAG_AUTO_PWM_CLOSE : Auto close circuit active flag
 *        @arg IHTM_FLAG_AUTO_TUNE      : Auto tune circuit active flag
 *        @arg IHTM_FLAG_NO_PHASE       : No phase flag (PD0NPFG & PD1NPFG)
 *        @arg IHTM_FLAG_SMALL_PHASE    : Small phase flag (PD0/1SPFG)
 *        @arg IHTM_FLAG_JITTER_ADJUST  : Jitter adjust interrupt flag
 *        @arg IHTM_FLAG_MCH0_MAX_LIMIT : MCH0CCR > MCH0CCRMX flag
 *        @arg IHTM_FLAG_MCH1_MAX_LIMIT : MCH1CCR > MCH1CCRMX flag
 *        @arg IHTM_FLAG_MCRR_MAX_LIMIT : MCRR > MCRRMX flag
 *        @arg IHTM_FLAG_MCH0CDIF       : MTM ch0 counts down to match flag
 *        @arg IHTM_FLAG_MCH1CDIF       : MTM ch1 counts down to match flag
 *        @arg IHTM_FLAG_NCH0CDIF       : NTM ch0 counts down to match flag
 *        @arg IHTM_FLAG_FJ0_FINISH     : Jitter T1 approach finished
 *        @arg IHTM_FLAG_FJ1_FINISH     : Jitter T2~T4 approach finished
 *        @arg IHTM_FLAG_FJ2_FINISH     : Jitter T5~T7 approach finished
 *        @arg IHTM_FLAG_FJ3_FINISH     : Jitter T8 approach finished
 *        @arg IHTM_FLAG_FJ0_OVER       : Jitter T1 over limit flag
 *        @arg IHTM_FLAG_FJ1_OVER       : Jitter T2~T4 over limit flag
 *        @arg IHTM_FLAG_FJ2_OVER       : Jitter T5~T7 over limit flag
 *        @arg IHTM_FLAG_FJ3_OVER       : Jitter T8 over limit flag
 *        @arg IHTM_FLAG_A0_OVERFLOW    : A0TM overflow flag
 *        @arg IHTM_FLAG_A1_OVERFLOW    : A1TM overflow flag
 *        @arg IHTM_FLAG_A2_OVERFLOW    : A2TM overflow flag
 *        @arg IHTM_FLAG_B0_OVERFLOW    : B0TM overflow flag
 *        @arg IHTM_FLAG_B1_OVERFLOW    : B1TM overflow flag
 *        @arg IHTM_FLAG_B2_OVERFLOW    : B2TM overflow flag
 *        @arg IHTM_FLAG_C0_OVERFLOW    : C0TM overflow flag
 *        @arg IHTM_FLAG_C1_OVERFLOW    : C1TM overflow flag
 *        @arg IHTM_FLAG_D_OVERFLOW     : DTM overflow flag
 *        @arg IHTM_FLAG_G_OVERFLOW     : GTM overflow flag
 *        @arg IHTM_FLAG_N_OVERFLOW     : NTM overflow flag
 *        @arg IHTM_FLAG_M_OVERFLOW     : MTM overflow flag
 *        @arg IHTM_FLAG_M_UNDERFLOW    : MTM underflow flag
 *        @arg IHTM_FLAG_N_UNDERFLOW    : NTM underflow flag
 *        @arg IHTM_FLAG_A1_CH0_CAP     : A1TM CH0 capture flag
 *        @arg IHTM_FLAG_A2_CH0_CAP     : A2TM CH0 capture/compare flag
 *        @arg IHTM_FLAG_B0_CH0_CAPTURE : B0TM CH0 capture flag
 *        @arg IHTM_FLAG_B0_CH1_CAPTURE : B0TM CH1 capture flag
 *        @arg IHTM_FLAG_B0_CH2_CAPTURE : B0TM CH2 capture flag
 *        @arg IHTM_FLAG_B0_CH3_CAPTURE : B0TM CH3 capture flag
 *        @arg IHTM_FLAG_B1_CH0_CAPTURE : B1TM CH0 capture flag
 *        @arg IHTM_FLAG_D_CH0_CAPTURE  : DTM CH0 capture flag
 *        @arg IHTM_FLAG_D_CH1_CAPTURE  : DTM CH1 capture flag
 *        @arg IHTM_FLAG_A0_CH0_MATCH   : A0TM CH0 compare match flag
 *        @arg IHTM_FLAG_A0_CH1_MATCH   : A0TM CH1 compare match flag
 *        @arg IHTM_FLAG_B2_CH0_MATCH   : B2TM CH0 compare match flag
 *        @arg IHTM_FLAG_C1_CH0_MATCH   : C1TM CH0 compare match flag
 *        @arg IHTM_FLAG_N_CH0_MATCH    : NTM CH0 compare match flag
 *        @arg IHTM_FLAG_M_CH0_MATCH    : MTM CH0 compare match flag
 *        @arg IHTM_FLAG_M_CH1_MATCH    : MTM CH1 compare match flag
 *        @arg IHTM_FLAG_A1_CH0_OVERCAP : A1TM CH0 over-capture flag
 *        @arg IHTM_FLAG_A2_CH0_OVERCAP : A2TM CH0 over-capture flag
 *        @arg IHTM_FLAG_B0_CH0_OVERCAP : B0TM CH0 over-capture flag
 *        @arg IHTM_FLAG_B0_CH1_OVERCAP : B0TM CH1 over-capture flag
 *        @arg IHTM_FLAG_B0_CH2_OVERCAP : B0TM CH2 over-capture flag
 *        @arg IHTM_FLAG_B0_CH3_OVERCAP : B0TM CH3 over-capture flag
 *        @arg IHTM_FLAG_B1_CH0_OVERCAP : B1TM CH0 over-capture flag
 *        @arg IHTM_FLAG_D_CH0_OVERCAP  : DTM CH0 over-capture flag
 *        @arg IHTM_FLAG_D_CH1_OVERCAP  : DTM CH1 over-capture flag
 * @retval None
 ************************************************************************************************************/
void IHTM_ClearFlag(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u32 IHTM_Flag)
{
  vu32* pIntsr;
  u32 wTmpMask;

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_FLAG(IHTM_Flag));
  Assert_Param(IS_IHTM_MODULE(Module));

  /* Decode the register selector field and strip it to obtain the hardware bit mask                        */
  pIntsr   = _IHTM_GetFlagRegister(IHTMx, Module, IHTM_Flag & IHTM_SR_SEL_MASK);
  wTmpMask = IHTM_Flag & ~IHTM_SR_SEL_MASK;

  if(pIntsr == (vu32*)&IHTMx->A_INTSR0 || pIntsr == (vu32*)&IHTMx->B_INTSR0)
  {
    if(IHTM_Flag & IHTM_INTSR0_W1C_MASK)
    {
      /* Write 1 to clear the flag (W1C)                                                                    */
      *pIntsr = ((~IHTM_INTSR0_W1C_MASK) | wTmpMask);
    }
    else
    {
      /* Write 0 to clear the flag (W0C)                                                                    */
      *pIntsr = (IHTM_INTSR0_W0C_MASK & ~wTmpMask);
    }
  }
  else
  {
    /* Write 0 to clear the flag                                                                            */
    *pIntsr = ~wTmpMask;
  }

  __DSB();
}

/*********************************************************************************************************//**
 * @brief Enable or disable the IHTM interrupt.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param IHTM_Int: Specify the IHTM interrupts sources to be enabled or disabled.
 *        This parameter can be any combination of the following values:
 *        @arg IHTM_INT_ERSG               : ERSG interrupt 
 *        @arg IHTM_INT_AUTO_PWM_CLOSE     : Auto close interrupt 
 *        @arg IHTM_INT_AUTO_TUNE          : Auto tune interrupt 
 *        @arg IHTM_INT_NO_PHASE           : No phase interrupt (NPFGE)
 *        @arg IHTM_INT_SMALL_PHASE        : Small phase interrupt (SPFGE)
 *        @arg IHTM_INT_JITTER_ADJUST      : Jitter adjust interrupt (FJADJE)
 *        @arg IHTM_INT_MTM_CH0_DOWN_MATCH : MTM CH0 down-count match
 *        @arg IHTM_INT_MTM_CH1_DOWN_MATCH : MTM CH1 down-count match
 *        @arg IHTM_INT_NTM_CH0_DOWN_MATCH : NTM CH0 down-count match
 *        @arg IHTM_INT_A0_OVERFLOW        : A0TM overflow interrupt 
 *        @arg IHTM_INT_A1_OVERFLOW        : A1TM overflow interrupt 
 *        @arg IHTM_INT_A2_OVERFLOW        : A2TM overflow interrupt 
 *        @arg IHTM_INT_B0_OVERFLOW        : B0TM overflow interrupt 
 *        @arg IHTM_INT_B1_OVERFLOW        : B1TM overflow interrupt 
 *        @arg IHTM_INT_B2_OVERFLOW        : B2TM overflow interrupt 
 *        @arg IHTM_INT_C0_OVERFLOW        : C0TM overflow interrupt 
 *        @arg IHTM_INT_C1_OVERFLOW        : C1TM overflow interrupt 
 *        @arg IHTM_INT_D_OVERFLOW         : DTM overflow interrupt 
 *        @arg IHTM_INT_G_OVERFLOW         : GTM overflow interrupt 
 *        @arg IHTM_INT_N_OVERFLOW         : NTM overflow interrupt 
 *        @arg IHTM_INT_M_OVERFLOW         : MTM overflow interrupt 
 *        @arg IHTM_INT_M_UNDERFLOW        : MTM underflow interrupt 
 *        @arg IHTM_INT_N_UNDERFLOW        : NTM underflow interrupt 
 *        @arg IHTM_INT_A0_CH0_MATCH       : A0TM CH0 compare interrupt
 *        @arg IHTM_INT_A0_CH1_MATCH       : A0TM CH1 compare interrupt
 *        @arg IHTM_INT_A1_CH0_CAP         : A1TM CH0 capture interrupt
 *        @arg IHTM_INT_A2_CH0_CAP         : A2TM CH0 cap/compare interrupt
 *        @arg IHTM_INT_B0_CH0_CAP         : B0TM CH0 capture interrupt
 *        @arg IHTM_INT_B0_CH1_CAP         : B0TM CH1 capture interrupt
 *        @arg IHTM_INT_B0_CH2_CAP         : B0TM CH2 capture interrupt
 *        @arg IHTM_INT_B0_CH3_CAP         : B0TM CH3 capture interrupt
 *        @arg IHTM_INT_B1_CH0_CAP         : B1TM CH0 capture interrupt
 *        @arg IHTM_INT_B2_CH0_MATCH 	     : B2TM CH0 compare interrupt
 *        @arg IHTM_INT_C1_CH0_MATCH       : C1TM CH0 compare interrupt
 *        @arg IHTM_INT_D_CH0_CAP          : DTM CH0 capture interrupt 
 *        @arg IHTM_INT_D_CH1_CAP          : DTM CH1 capture interrupt 
 *        @arg IHTM_INT_N_CH0_MATCH        : NTM CH0 compare interrupt 
 *        @arg IHTM_INT_M_CH0_MATCH        : MTM CH0 compare interrupt 
 *        @arg IHTM_INT_M_CH1_MATCH        : MTM CH1 compare interrupt 
 * @param NewState: ENABLE or DISABLE
 * @retval None
 ************************************************************************************************************/
void IHTM_IntConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u32 IHTM_Int, ControlStatus NewState)
{
  vu32* pDic;
  u32 wTmpMask;

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_INT(IHTM_Int));
  Assert_Param(IS_CONTROL_STATUS(NewState));

  /* Over-capture flags are status-only (INTSR3) and have no interrupt enable register                      */
  if ((IHTM_Int & IHTM_SR_SEL_MASK) == IHTM_SR_OVERCAP)
  {
    return;
  }

  /* Decode the register selector field and strip it to obtain the hardware bit mask                        */
  pDic     = _IHTM_GetIntRegister(IHTMx, Module, IHTM_Int & IHTM_SR_SEL_MASK);
  wTmpMask = IHTM_Int & ~IHTM_SR_SEL_MASK;

  if (NewState != DISABLE)
  {
    *pDic |= wTmpMask;
  }
  else
  {
    *pDic &= ~wTmpMask;
  }
}

/**
  * @}
  */

/*********************************************************************************************************//**
 * @addtogroup IHTM_PDMA_Functions
 * @{
 ************************************************************************************************************/

/*********************************************************************************************************//**
 * @brief Enable or Disable the specified PDMA requests of the IHTM.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param IHTM_PDMA: Specify the TM PDMA requests to be enabled or disabled.
 *        This parameter can be any combination of the following values:
 *        @arg IHTM_PDMA_MCH0CC   : MTM CH0 compare PDMA request (MCH0CCDE)
 *        @arg IHTM_PDMA_MCH1CC   : MTM CH1 compare PDMA request (MCH1CCDE)
 *        @arg IHTM_PDMA_NCH0CC   : NTM CH0 compare PDMA request (NCH0CCDE)
 *        @arg IHTM_PDMA_A0CH0CC  : A0TM CH0 compare PDMA request (A0CH0CCDE)
 *        @arg IHTM_PDMA_B0CH0CAP : B0TM CH0 capture PDMA request (B0CH0CCDE) 
 *        @arg IHTM_PDMA_DCH0CAP  : DTM CH0 capture PDMA request (DCH0CCDE) 
 * @param NewState: ENABLE or DISABLE
 * @retval None
 ************************************************************************************************************/
void IHTM_PDMAConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, u32 IHTM_PDMA, ControlStatus NewState)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
	Assert_Param(IS_IHTM_PDMA(IHTM_PDMA));
  Assert_Param(IS_CONTROL_STATUS(NewState));

  if (NewState != DISABLE)
  {
    mod->DICTR0 |= IHTM_PDMA;
  }
  else
  {
    mod->DICTR0 &= ~IHTM_PDMA;
  }
}

/**
  * @}
  */

/*********************************************************************************************************//**
 * @addtogroup IHTM_ADC_Functions
 * @{
 ************************************************************************************************************/

/*********************************************************************************************************//**
 * @brief Configure the IHTM ADC start trigger source and edge.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param Source: Specify the DTM ADC trigger source.
 *        This parameter can be one of the following values:
 *        @arg IHTM_DTM_ADCTRIG_CP9O  : comparator 9 output (CP9O)
 *        @arg IHTM_DTM_ADCTRIG_ITI2  : ITI2 input
 *        @arg IHTM_DTM_ADCTRIG_ITI3  : ITI3 input
 *        @arg IHTM_DTM_ADCTRIG_ADPST : ADC pre-trigger (ADPST)
 * @param Edge: Specify the CTM trigger edge.(when ADC trigger source selected ADPST,this parameter is invalid)
 *        This parameter can be one of the following values:
 *        @arg IHTM_EDGE_RISING  : rising edge
 *        @arg IHTM_EDGE_FALLING : falling edge
 * @retval None
 ************************************************************************************************************/
void IHTM_ADC_StartTriggerConfig(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_DTM_ADCTRIG_Enum Source, IHTM_EDGE_Enum Edge)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_DTM_ADCTRIG(Source));
  Assert_Param(IS_IHTM_EDGE(Edge));

  mod->DCNTCFR = (mod->DCNTCFR & ~DCNTCFR_ADTGS_MASK) | ((Source << DCNTCFR_ADTGS_SHIFT) & DCNTCFR_ADTGS_MASK);
  mod->DCNTCFR = (mod->DCNTCFR & ~DCNTCFR_ADTGEG) | ((Edge == IHTM_EDGE_FALLING) ? DCNTCFR_ADTGEG : 0);
}

/*********************************************************************************************************//**
 * @brief Enable or disable the IHTM ADC trigger output.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param SourceSelect: IHTM ADC timer source.
 *        This parameter can be one of the following values:
 *        @arg IHTM_ADC_SOURCE_DCNTOV : D timer counter overflow (DCNTOV)
 *        @arg IHTM_ADC_SOURCE_NCNTOV : N timer counter overflow (NCNTOV)
 * @param NewState: ENABLE or DISABLE
 * @retval None
 ************************************************************************************************************/
void IHTM_ADC_TriggerCmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, IHTM_ADC_SOURCE_Enum SourceSelect, ControlStatus NewState)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_IHTM_ADC_SOURCE(SourceSelect));
  Assert_Param(IS_CONTROL_STATUS(NewState));

  if (SourceSelect == IHTM_ADC_SOURCE_NCNTOV)
  {
    mod->DCNTCFR |= DCNTCFR_ADCTSS;
  }
  else
  {
    mod->DCNTCFR &= ~DCNTCFR_ADCTSS;
  }

  if (NewState != DISABLE)
  {
    mod->DCNTCFR |= DCNTCFR_ADCTGE;
  }
  else
  {
    mod->DCNTCFR &= ~DCNTCFR_ADCTGE;
  }
}

/*********************************************************************************************************//**
 * @brief Enable or disable the IHTM ADC timer SW start.
 * @param IHTMx: IHTM peripheral base address
 * @param Module: IHTM module (IHTM_MODULE_A or IHTM_MODULE_B)
 * @param NewState: ENABLE or DISABLE
 * @retval None
 ************************************************************************************************************/
void IHTM_ADC_TimerSWStartCmd(HT_IHTM_TypeDef* IHTMx, IHTM_MODULE_Enum Module, ControlStatus NewState)
{
  IHTM_Module_TypeDef* mod = _IHTM_GetModuleReg(IHTMx, Module);

  /* Check the parameters                                                                                   */
  Assert_Param(IS_IHTM(IHTMx));
  Assert_Param(IS_IHTM_MODULE(Module));
  Assert_Param(IS_CONTROL_STATUS(NewState));

  if (NewState != DISABLE)
  {
    mod->DCNTCFR |= DCNTCFR_ADPST;
  }
  else
  {
    mod->DCNTCFR &= ~DCNTCFR_ADPST;
  }
}

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */
