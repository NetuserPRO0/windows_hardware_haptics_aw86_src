/*++
	Copyright (c) NetuserPRO. All Rights Reserved.

	Module Name:

		AW86.h

	Abstract:

		The core haptics driver, responsible for
		communicating with the haptics controller.

	Environment:

		Kernel Mode

--*/

#pragma once

#include "AW8697.h"

#define AW86_HAPTIC_F0_COEFF 260 

typedef enum _AW86_WORK_MODE
{
	AW86_STANDBY_MODE = 0,
	AW86_ACTIVE_MODE = 1,
} AW86_WORK_MODE, * PAW86_WORK_MODE;

typedef enum _AW86_PLAY_MODE
{
	AW86_CONT_MODE = 0,
} AW86_PLAY_MODE, * PAW86_PLAY_MODE;

// Registers
#define AW86_REG_ID           0x00
#define AW86_REG_SYSST        0x01
#define AW86_REG_SYSINT       0x02
#define AW86_REG_SYSINTM      0x03
#define AW86_REG_SYSCTRL      0x04
#define AW86_REG_GO           0x05
#define AW86_REG_TRG1_WAV_P   0x14
#define AW86_REG_TRG2_WAV_P   0x15
#define AW86_REG_TRG3_WAV_P   0x16
#define AW86_REG_TRG1_WAV_N   0x17
#define AW86_REG_TRG2_WAV_N   0x18
#define AW86_REG_TRG3_WAV_N   0x19
#define AW86_REG_TRG_PRIO     0x1a
#define AW86_REG_TRG_CFG1     0x1b
#define AW86_REG_TRG_CFG2     0x1c
#define AW86_REG_DBGCTRL      0x20
#define AW86_REG_DATCTRL      0x2b
#define AW86_REG_PWMDEL       0x2c
#define AW86_REG_PWMPRC       0x2d
#define AW86_REG_PWMDBG       0x2e
#define AW86_REG_PRLVL        0x3e
#define AW86_REG_PRTIME       0x3f
#define AW86_REG_RAMADDRH     0x40
#define AW86_REG_RAMADDRL     0x41
#define AW86_REG_RAMDATA      0x42
#define AW86_REG_CONT_CTRL    0x48
#define AW86_REG_F_PRE_H      0x49
#define AW86_REG_F_PRE_L      0x4a
#define AW86_REG_TD_H         0x4b
#define AW86_REG_TD_L         0x4c
#define AW86_REG_TSET         0x4d
#define AW86_REG_TRIM_LRA     0x5b
#define AW86_REG_TRIM_OSC     0x5c
#define AW86_REG_R_SPARE      0x5d
#define AW86_REG_D2SCFG       0x5e
#define AW86_REG_DETCTRL      0x5f
#define AW86_REG_RLDET        0x60
#define AW86_REG_OSDET        0x61
#define AW86_REG_VBATDET      0x62
#define AW86_REG_TESTDET      0x63
#define AW86_REG_DETLO        0x64
#define AW86_REG_BEMFDBG      0x65
#define AW86_REG_ADCTEST      0x66
#define AW86_REG_BEMFTEST     0x67
#define AW86_REG_F_LRA_F0_H   0x68
#define AW86_REG_F_LRA_F0_L   0x69
#define AW86_REG_F_LRA_CONT_H 0x6a
#define AW86_REG_F_LRA_CONT_L 0x6b
#define AW86_REG_WAIT_VOL_MP  0x6d
#define AW86_REG_WAIT_VOL_MN  0x6f
#define AW86_REG_BEMF_VOL_H   0x70
#define AW86_REG_BEMF_VOL_L   0x71
#define AW86_REG_ZC_THRSH_H   0x72
#define AW86_REG_ZC_THRSH_L   0x73
#define AW86_REG_BEMF_VTHH_H  0x74
#define AW86_REG_BEMF_VTHH_L  0x75
#define AW86_REG_BEMF_VTHL_H  0x76
#define AW86_REG_BEMF_VTHL_L  0x77
#define AW86_REG_BEMF_NUM     0x78
#define AW86_REG_DRV_TIME     0x79
#define AW86_REG_TIME_NZC     0x7a
#define AW86_REG_DRV_LVL      0x7b
#define AW86_REG_DRV_LVL_OV   0x7c
#define AW86_REG_NUM_F0_1     0x7d
#define AW86_REG_NUM_F0_2     0x7e
#define AW86_REG_NUM_F0_3     0x7f


/* SYSST */
#define AW86_BIT_SYSST_OVS    (1 << 6)
#define AW86_BIT_SYSST_UVLS   (1 << 5)
#define AW86_BIT_SYSST_FF_AES (1 << 4)
#define AW86_BIT_SYSST_FF_AFS (1 << 3)
#define AW86_BIT_SYSST_OCDS   (1 << 2)
#define AW86_BIT_SYSST_OTS    (1 << 1)
#define AW86_BIT_SYSST_DONES  (1 << 0)

/* SYSINT */
#define AW86_BIT_SYSINT_OVI    (1 << 6)
#define AW86_BIT_SYSINT_UVLI   (1 << 5)
#define AW86_BIT_SYSINT_FF_AEI (1 << 4)
#define AW86_BIT_SYSINT_FF_AFI (1 << 3)
#define AW86_BIT_SYSINT_OCDI   (1 << 2)
#define AW86_BIT_SYSINT_OTI    (1 << 1)
#define AW86_BIT_SYSINT_DONEI  (1 << 0)

/* SYSINTM */
#define AW86_BIT_SYSINTM_OV_MASK    (~(1 << 6))
#define AW86_BIT_SYSINTM_OV_OFF     (1 << 6)
#define AW86_BIT_SYSINTM_OV_EN      (0 << 6)
#define AW86_BIT_SYSINTM_UVLO_MASK  (~(1 << 5))
#define AW86_BIT_SYSINTM_UVLO_OFF   (1 << 5)
#define AW86_BIT_SYSINTM_UVLO_EN    (0 << 5)
#define AW86_BIT_SYSINTM_FF_AE_MASK (~(1 << 4))
#define AW86_BIT_SYSINTM_FF_AE_OFF  (1 << 4)
#define AW86_BIT_SYSINTM_FF_AE_EN   (0 << 4)
#define AW86_BIT_SYSINTM_FF_AF_MASK (~(1 << 3))
#define AW86_BIT_SYSINTM_FF_AF_OFF  (1 << 3)
#define AW86_BIT_SYSINTM_FF_AF_EN   (0 << 3)
#define AW86_BIT_SYSINTM_OCD_MASK   (~(1 << 2))
#define AW86_BIT_SYSINTM_OCD_OFF    (1 << 2)
#define AW86_BIT_SYSINTM_OCD_EN     (0 << 2)
#define AW86_BIT_SYSINTM_OT_MASK    (~(1 << 1))
#define AW86_BIT_SYSINTM_OT_OFF     (1 << 1)
#define AW86_BIT_SYSINTM_OT_EN      (0 << 1)
#define AW86_BIT_SYSINTM_DONE_MASK  (~(1 << 0))
#define AW86_BIT_SYSINTM_DONE_OFF   (1 << 0)
#define AW86_BIT_SYSINTM_DONE_EN    (0 << 0)

/* SYSCTRL */
#define AW86_BIT_SYSCTRL_RAMINIT_MASK   (~(1 << 5))
#define AW86_BIT_SYSCTRL_RAMINIT_EN	    (1 << 5)
#define AW86_BIT_SYSCTRL_RAMINIT_OFF    (0 << 5)
#define AW86_BIT_SYSCTRL_PLAY_MODE_MASK (~(3 << 2))
#define AW86_BIT_SYSCTRL_PLAY_MODE_CONT (2 << 2)
#define AW86_BIT_SYSCTRL_WORK_MODE_MASK (~(1 << 0))
#define AW86_BIT_SYSCTRL_STANDBY        (1 << 0)
#define AW86_BIT_SYSCTRL_ACTIVE         (0 << 0)

/* GO */
#define AW86_BIT_GO_MASK    (~(1 << 0))
#define AW86_BIT_GO_ENABLE  (1 << 0)
#define AW86_BIT_GO_DISABLE (0 << 0)

/* PLAYPRIO */
#define AW86_BIT_PLAYPRIO_GO_MASK    (~(3 << 6))
#define AW86_BIT_PLAYPRIO_TRIG3_MASK (~(3 << 4))
#define AW86_BIT_PLAYPRIO_TRIG2_MASK (~(3 << 2))
#define AW86_BIT_PLAYPRIO_TRIG1_MASK (~(3 << 0))

/* TRGCFG1 */
#define AW86_BIT_TRGCFG1_TRG3_POLAR_MASK   (~(1 << 5))
#define AW86_BIT_TRGCFG1_TRG3_POLAR_NEG    (1 << 5)
#define AW86_BIT_TRGCFG1_TRG3_POLAR_POS    (0 << 5)
#define AW86_BIT_TRGCFG1_TRG3_EDGE_MASK    (~(1 << 4))
#define AW86_BIT_TRGCFG1_TRG3_EDGE_POS     (1 << 4)
#define AW86_BIT_TRGCFG1_TRG3_EDGE_POS_NEG (0 << 4)
#define AW86_BIT_TRGCFG1_TRG2_POLAR_MASK   (~(1 << 3))
#define AW86_BIT_TRGCFG1_TRG2_POLAR_NEG    (1 << 3)
#define AW86_BIT_TRGCFG1_TRG2_POLAR_POS    (0 << 3)
#define AW86_BIT_TRGCFG1_TRG2_EDGE_MASK    (~(1 << 2))
#define AW86_BIT_TRGCFG1_TRG2_EDGE_POS     (1 << 2)
#define AW86_BIT_TRGCFG1_TRG2_EDGE_POS_NEG (0 << 2)
#define AW86_BIT_TRGCFG1_TRG1_POLAR_MASK   (~(1 << 1))
#define AW86_BIT_TRGCFG1_TRG1_POLAR_NEG    (1 << 1)
#define AW86_BIT_TRGCFG1_TRG1_POLAR_POS    (0 << 1)
#define AW86_BIT_TRGCFG1_TRG1_EDGE_MASK    (~(1 << 0))
#define AW86_BIT_TRGCFG1_TRG1_EDGE_POS     (1 << 0)
#define AW86_BIT_TRGCFG1_TRG1_EDGE_POS_NEG (0 << 0)

/* TRGCFG2 */
#define AW86_BIT_TRGCFG2_TRG3_ENABLE_MASK (~(1 << 2))
#define AW86_BIT_TRGCFG2_TRG3_ENABLE      (1 << 2)
#define AW86_BIT_TRGCFG2_TRG3_DISABLE     (0 << 2)
#define AW86_BIT_TRGCFG2_TRG2_ENABLE_MASK (~(1 << 1))
#define AW86_BIT_TRGCFG2_TRG2_ENABLE      (1 << 1)
#define AW86_BIT_TRGCFG2_TRG2_DISABLE     (0 << 1)
#define AW86_BIT_TRGCFG2_TRG1_ENABLE_MASK (~(1 << 0))
#define AW86_BIT_TRGCFG2_TRG1_ENABLE      (1 << 0)
#define AW86_BIT_TRGCFG2_TRG1_DISABLE     (0 << 0)

/* DBGCTRL */
#define AW86_BIT_DBGCTRL_INT_MODE_EDGE (1 << 2)

/* DATCTRL */
#define AW86_BIT_DATCTRL_FC_MASK         (~(1 << 6))
#define AW86_BIT_DATCTRL_FC_1000HZ       (3 << 6)
#define AW86_BIT_DATCTRL_FC_800HZ        (3 << 6)
#define AW86_BIT_DATCTRL_FC_600HZ        (1 << 6)
#define AW86_BIT_DATCTRL_FC_400HZ        (0 << 6)
#define AW86_BIT_DATCTRL_LPF_ENABLE_MASK (~(1 << 5))
#define AW86_BIT_DATCTRL_LPF_ENABLE      (1 << 5)
#define AW86_BIT_DATCTRL_LPF_DISABLE     (0 << 5)

/* PWMPRC */
#define AW86_BIT_PWMPRC_PRC_MASK     (~(1 << 7))
#define AW86_BIT_PWMPRC_PRC_ENABLE   (1 << 7)
#define AW86_BIT_PWMPRC_PRC_DISABLE  (0 << 7)
#define AW86_BIT_PWMPRC_PRCTIME_MASK (~(0x7f << 0))

/* PWMDBG */
#define AW86_BIT_PWMDBG_PWM_MODE_MASK (~(3 << 5))
#define AW86_BIT_PWMDBG_PWM_12K       (3 << 5)
#define AW86_BIT_PWMDBG_PWM_24K       (2 << 5)
#define AW86_BIT_PWMDBG_PWM_48K       (0 << 5)

/* ANACTRL */
#define AW86_BIT_ANACTRL_LRA_SRC_MASK  (~(1 << 5))
#define AW86_BIT_ANACTRL_LRA_SRC_REG   (1 << 5)
#define AW86_BIT_ANACTRL_LRA_SRC_EFUSE (0 << 5)

/* PRLVL */
#define AW86_BIT_PRLVL_PR_MASK    (~(1 << 7))
#define AW86_BIT_PRLVL_PR_ENABLE  (1 << 7)
#define AW86_BIT_PRLVL_PR_DISABLE (0 << 7)
#define AW86_BIT_PRLVL_PRLVL_MASK (~(0x7f << 0))

/* PRTIME */
#define AW86_BIT_PRTIME_PRTIME_MASK (~(0xff << 0))

/* BST_AUTO */
#define AW86_BIT_BST_AUTO_BST_AUTOSW_MASK     (~(1 << 2))
#define AW86_BIT_BST_AUTO_BST_AUTOMATIC_BOOST (1 << 2)
#define AW86_BIT_BST_AUTO_BST_MANUAL_BOOST    (0 << 2)

/* CONT_CTRL */
#define AW86_BIT_CONT_CTRL_ZC_DETEC_MASK     (~(1 << 7))
#define AW86_BIT_CONT_CTRL_ZC_DETEC_ENABLE   (1 << 7)
#define AW86_BIT_CONT_CTRL_ZC_DETEC_DISABLE  (0 << 7)
#define AW86_BIT_CONT_CTRL_WAIT_PERIOD_MASK  (~(3 << 5))
#define AW86_BIT_CONT_CTRL_WAIT_8PERIOD      (3 << 5)
#define AW86_BIT_CONT_CTRL_WAIT_4PERIOD      (2 << 5)
#define AW86_BIT_CONT_CTRL_WAIT_2PERIOD      (1 << 5)
#define AW86_BIT_CONT_CTRL_WAIT_1PERIOD      (0 << 5)
#define AW86_BIT_CONT_CTRL_MODE_MASK         (~(1 << 4))
#define AW86_BIT_CONT_CTRL_BY_DRV_TIME       (1 << 4)
#define AW86_BIT_CONT_CTRL_BY_GO_SIGNAL      (0 << 4)
#define AW86_BIT_CONT_CTRL_EN_CLOSE_MASK     (~(1 << 3))
#define AW86_BIT_CONT_CTRL_CLOSE_PLAYBACK    (1 << 3)
#define AW86_BIT_CONT_CTRL_OPEN_PLAYBACK     (0 << 3)
#define AW86_BIT_CONT_CTRL_F0_DETECT_MASK    (~(1 << 2))
#define AW86_BIT_CONT_CTRL_F0_DETECT_ENABLE  (1 << 2)
#define AW86_BIT_CONT_CTRL_F0_DETECT_DISABLE (0 << 2)
#define AW86_BIT_CONT_CTRL_O2C_MASK          (~(1 << 1))
#define AW86_BIT_CONT_CTRL_O2C_ENABLE        (1 << 1)
#define AW86_BIT_CONT_CTRL_O2C_DISABLE       (0 << 1)
#define AW86_BIT_CONT_CTRL_AUTO_BRK_MASK     (~(1 << 0))
#define AW86_BIT_CONT_CTRL_AUTO_BRK_ENABLE   (1 << 0)
#define AW86_BIT_CONT_CTRL_AUTO_BRK_DISABLE  (0 << 0)
#define AW86_BIT_BEMF_NUM_BRK_MASK           (~(15 << 0))

/* D2SCFG */
#define AW86_BIT_D2SCFG_CLK_ADC_MASK       (~(7 << 5))
#define AW86_BIT_D2SCFG_CLK_ASC_0P09375MHZ (7 << 5)
#define AW86_BIT_D2SCFG_CLK_ASC_0P1875MHZ  (6 << 5)
#define AW86_BIT_D2SCFG_CLK_ASC_0P375MHZ   (5 << 5)
#define AW86_BIT_D2SCFG_CLK_ASC_0P75MHZ    (4 << 5)
#define AW86_BIT_D2SCFG_CLK_ASC_1P5MHZ     (3 << 5)
#define AW86_BIT_D2SCFG_CLK_ASC_3MHZ       (2 << 5)
#define AW86_BIT_D2SCFG_CLK_ASC_6MHZ       (1 << 5)
#define AW86_BIT_D2SCFG_CLK_ASC_12MHZ      (0 << 5)

/* DETCTRL */
#define AW86_BIT_DETCTRL_RL_OS_MASK        (~(1 << 6))
#define AW86_BIT_DETCTRL_RL_DETECT         (1 << 6)
#define AW86_BIT_DETCTRL_OS_DETECT         (0 << 6)
#define AW86_BIT_DETCTRL_PROTECT_MASK      (~(1 << 5))
#define AW86_BIT_DETCTRL_PROTECT_NO_ACTION (1 << 5)
#define AW86_BIT_DETCTRL_PROTECT_SHUTDOWN  (0 << 5)
#define AW86_BIT_DETCTRL_VBAT_GO_MASK      (~(1 << 1))
#define AW86_BIT_DETCTRL_VABT_GO_ENABLE    (1 << 1)
#define AW86_BIT_DETCTRL_VBAT_GO_DISBALE   (0 << 1)
#define AW86_BIT_DETCTRL_DIAG_GO_MASK      (~(1 << 0))
#define AW86_BIT_DETCTRL_DIAG_GO_ENABLE    (1 << 0)
#define AW86_BIT_DETCTRL_DIAG_GO_DISABLE   (0 << 0)

/* VBAT MODE */
#define AW86_BIT_ADCTEST_VBAT_MODE_MASK (~(1 << 6))
#define AW86_BIT_ADCTEST_VBAT_HW_COMP   (1 << 6)
#define AW86_BIT_ADCTEST_VBAT_SW_COMP   (0 << 6)