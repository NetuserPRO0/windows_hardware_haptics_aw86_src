/*++
	Copyright (c) Microsoft Corporation. All Rights Reserved.
	Copyright (c) DuoWoA authors. All Rights Reserved.
	Copyright (c) Aistop. All Rights Reserved.
	Copyright (c) NetuserPRO. All Rights Reserved.

	SPDX-License-Identifier: BSD-3-Clause

	Module Name:

		AW86.c

	Abstract:

		The core haptics driver, responsible for
		communicating with the haptics controller.

	Environment:

		Kernel mode

--*/

#include "controller.h"
#include "driver.h"
#include "AW86.h"
#include "AW86.tmh"

#define AW86Read(Context, Address, Data, Length)	          \
	Status = AW86SpbRead(Context, Address, Data, Length);   \
	if (!NT_SUCCESS(Status))  	                              \
	{			                                              \
		return Status;										  \
	}

#define AW86Write(Context, Address, Data)		      \
	Status = AW86SpbWrite(Context, Address, Data);  \
	if (!NT_SUCCESS(Status))						  \
	{												  \
		return Status;				          		  \
	}

#define AW86WriteBits(Context, Address, Mask, Value)         \
	Status = AW86UpdateBits(Context, Address, Mask, Value);  \
	if (!NT_SUCCESS(Status))				                   \
	{						     		                       \
		return Status;			    			               \
	}

NTSTATUS
AW86SpbRead(
	PDEVICE_CONTEXT Context,
	UCHAR Address,
	PUCHAR Data,
	ULONG Length
)
{
	NTSTATUS Status = STATUS_SUCCESS;

	Status = SpbReadDataSynchronously(&Context->I2CContext, Address, (PVOID)Data, Length);

	return Status;
}

NTSTATUS
AW86SpbWrite(
	PDEVICE_CONTEXT Context,
	UCHAR Address,
	UCHAR Data
)
{
	NTSTATUS Status = STATUS_SUCCESS;

	Status = SpbWriteDataSynchronously(&Context->I2CContext, Address, (PVOID)&Data, sizeof(Data));

	return Status;
}

NTSTATUS
AW86UpdateBits(
	PDEVICE_CONTEXT Context,
	UCHAR Address,
	INT32 Mask,
	UCHAR Value
)
{
	NTSTATUS Status = STATUS_SUCCESS;

	UCHAR Data = 0;

	AW86Read(Context, Address, &Data, sizeof(Data));

	Data &= Mask;
	Data |= Value;

	AW86Write(Context, Address, Data);

	return Status;
}

NTSTATUS
AW86InterruptSetup(PDEVICE_CONTEXT devContext)
{
	NTSTATUS Status = STATUS_SUCCESS;

	UCHAR Data = 0;

	AW86Read(devContext, AW86_REG_SYSINT, &Data, sizeof(Data));

	// edge int mode
	if (devContext->ChipId == AW8697_CHIPID)
	{
		AW86WriteBits(devContext, AW86_REG_DBGCTRL,
			AW8697_BIT_DBGCTRL_INT_MODE_MASK, AW86_BIT_DBGCTRL_INT_MODE_EDGE);
	}

	if (devContext->ChipId == AW8697_CHIPID)
	{
		AW86WriteBits(devContext, AW86_REG_SYSINTM,
			AW8697_BIT_SYSINTM_BSTERR_MASK, AW8697_BIT_SYSINTM_BSTERR_OFF);
	}

	AW86WriteBits(devContext, AW86_REG_SYSINTM,
		AW86_BIT_SYSINTM_OV_MASK, AW86_BIT_SYSINTM_OV_EN);
	AW86WriteBits(devContext, AW86_REG_SYSINTM,
		AW86_BIT_SYSINTM_UVLO_MASK, AW86_BIT_SYSINTM_UVLO_EN);
	AW86WriteBits(devContext, AW86_REG_SYSINTM,
		AW86_BIT_SYSINTM_OCD_MASK, AW86_BIT_SYSINTM_OCD_EN);
	AW86WriteBits(devContext, AW86_REG_SYSINTM,
		AW86_BIT_SYSINTM_OT_MASK, AW86_BIT_SYSINTM_OT_EN);

	return Status;
}

NTSTATUS
AW86InterruptHandler(
	PDEVICE_CONTEXT Context
)
{
	NTSTATUS Status = STATUS_SUCCESS;
	UCHAR Data = 0;

	AW86Read(Context, AW86_REG_SYSINT, &Data, sizeof(Data));

	if (Data & AW86_BIT_SYSINT_OVI)
	{
		Trace(TRACE_LEVEL_ERROR, TRACE_HAPTICS,
				"%s: Over Voltage Protection Interrupt\n",
				__func__);
    }
    if (Data & AW86_BIT_SYSINT_UVLI)
	{
		Trace(TRACE_LEVEL_ERROR, TRACE_HAPTICS,
				"%s: Under Voltage Lock Out Interrupt\n",
				__func__);
    }
    if (Data & AW86_BIT_SYSINT_OCDI)
	{
		Trace(TRACE_LEVEL_ERROR, TRACE_HAPTICS,
				"%s: Over Current Interrupt\n",
				__func__);
    }
    if (Data & AW86_BIT_SYSINT_OTI)
	{
		Trace(TRACE_LEVEL_ERROR, TRACE_HAPTICS,
				"%s: Over Temperature Interrupt\n",
				__func__);
    }
    if (Data & AW86_BIT_SYSINT_DONEI)
	{
		Trace(TRACE_LEVEL_INFORMATION, TRACE_HAPTICS,
				"Playback done!\n");
    }

	return Status;
}

NTSTATUS
AW86SetWorkMode(
	PDEVICE_CONTEXT devContext,
	IN UCHAR WorkMode
)
{
	NTSTATUS Status = STATUS_SUCCESS;

	switch (WorkMode)
	{
		case AW86_STANDBY_MODE:
				AW86WriteBits(devContext, AW86_REG_SYSINTM,
					AW86_BIT_SYSINTM_UVLO_MASK, AW86_BIT_SYSINTM_UVLO_OFF);
				AW86WriteBits(devContext, AW86_REG_SYSCTRL,
					AW86_BIT_SYSCTRL_WORK_MODE_MASK, AW86_BIT_SYSCTRL_STANDBY);
				break;

		case AW86_ACTIVE_MODE:
				AW86WriteBits(devContext, AW86_REG_SYSCTRL,
					AW86_BIT_SYSCTRL_WORK_MODE_MASK, AW86_BIT_SYSCTRL_ACTIVE);
				AW86WriteBits(devContext, AW86_REG_SYSINTM,
					AW86_BIT_SYSINTM_UVLO_MASK, AW86_BIT_SYSINTM_UVLO_EN);
				break;
	}

	return Status;
}

NTSTATUS
AW86SetPlayMode(
	PDEVICE_CONTEXT devContext,
	IN UCHAR PlayMode
)
{
	NTSTATUS Status = STATUS_SUCCESS;

	switch (PlayMode) {
		case AW86_CONT_MODE:
			AW86WriteBits(devContext, AW86_REG_SYSCTRL, AW86_BIT_SYSCTRL_PLAY_MODE_MASK, AW86_BIT_SYSCTRL_PLAY_MODE_CONT);
			if (devContext->ChipId == AW8697_CHIPID)
			{
				AW86WriteBits(devContext, AW86_REG_SYSCTRL, AW8697_BIT_SYSCTRL_BST_MODE_MASK, AW8697_BIT_SYSCTRL_BST_MODE_BYPASS);
			}
			break;
	}

	Status = AW86SetWorkMode(devContext, AW86_ACTIVE_MODE);
	if (!NT_SUCCESS(Status))
	{
		return Status;
	}

	return Status;
}

NTSTATUS
AW86Vibrate(PDEVICE_CONTEXT devContext, ULONG level)
{
	PAW86_HAPTICS_CONFIG RegistryHapticsConfiguration = &devContext->Config;
	NTSTATUS Status = STATUS_SUCCESS;

	Status = AW86SetPlayMode(devContext, AW86_CONT_MODE);
	if (!NT_SUCCESS(Status))
	{
		return Status;
	}

	AW86Write(devContext, AW86_REG_F_PRE_H, (UCHAR)(((1000000000 / (RegistryHapticsConfiguration->F0Pre * AW86_HAPTIC_F0_COEFF)) >> 8) & 0xFF));
	AW86Write(devContext, AW86_REG_F_PRE_L, (UCHAR)((1000000000 / (RegistryHapticsConfiguration->F0Pre * AW86_HAPTIC_F0_COEFF)) & 0xFF));

	AW86WriteBits(devContext, AW86_REG_DATCTRL, AW86_BIT_DATCTRL_FC_MASK, AW86_BIT_DATCTRL_FC_1000HZ);
	AW86WriteBits(devContext, AW86_REG_DATCTRL, AW86_BIT_DATCTRL_LPF_ENABLE_MASK, AW86_BIT_DATCTRL_LPF_ENABLE);

	AW86WriteBits(devContext, AW86_REG_CONT_CTRL, AW86_BIT_CONT_CTRL_ZC_DETEC_MASK, AW86_BIT_CONT_CTRL_ZC_DETEC_ENABLE);
	AW86WriteBits(devContext, AW86_REG_CONT_CTRL, AW86_BIT_CONT_CTRL_WAIT_PERIOD_MASK, AW86_BIT_CONT_CTRL_WAIT_1PERIOD);
	AW86WriteBits(devContext, AW86_REG_CONT_CTRL, AW86_BIT_CONT_CTRL_MODE_MASK, AW86_BIT_CONT_CTRL_BY_GO_SIGNAL);
	AW86WriteBits(devContext, AW86_REG_CONT_CTRL, AW86_BIT_CONT_CTRL_EN_CLOSE_MASK, AW86_BIT_CONT_CTRL_CLOSE_PLAYBACK);
	AW86WriteBits(devContext, AW86_REG_CONT_CTRL, AW86_BIT_CONT_CTRL_F0_DETECT_MASK, AW86_BIT_CONT_CTRL_F0_DETECT_DISABLE);
	AW86WriteBits(devContext, AW86_REG_CONT_CTRL, AW86_BIT_CONT_CTRL_O2C_MASK, AW86_BIT_CONT_CTRL_O2C_DISABLE);
	AW86WriteBits(devContext, AW86_REG_CONT_CTRL, AW86_BIT_CONT_CTRL_AUTO_BRK_MASK, AW86_BIT_CONT_CTRL_AUTO_BRK_ENABLE);

	AW86Write(devContext, AW86_REG_TD_H, (UCHAR)(RegistryHapticsConfiguration->ContTd >> 8));
	AW86Write(devContext, AW86_REG_TD_L, (UCHAR)(RegistryHapticsConfiguration->ContTd & 0xFF));

	AW86Write(devContext, AW86_REG_TSET, (UCHAR)RegistryHapticsConfiguration->Tset);

	AW86Write(devContext, AW86_REG_ZC_THRSH_H, (UCHAR)(RegistryHapticsConfiguration->ContZcThr >> 8));
	AW86Write(devContext, AW86_REG_ZC_THRSH_L, (UCHAR)(RegistryHapticsConfiguration->ContZcThr & 0xFF));

	AW86Write(devContext, AW86_REG_BEMF_VTHH_H, (UCHAR)RegistryHapticsConfiguration->Bemf0Config);
	AW86Write(devContext, AW86_REG_BEMF_VTHH_L, (UCHAR)RegistryHapticsConfiguration->Bemf1Config);
	AW86Write(devContext, AW86_REG_BEMF_VTHL_H, (UCHAR)RegistryHapticsConfiguration->Bemf2Config);
	AW86Write(devContext, AW86_REG_BEMF_VTHL_L, (UCHAR)RegistryHapticsConfiguration->Bemf3Config);
	AW86WriteBits(devContext, AW86_REG_BEMF_NUM, AW86_BIT_BEMF_NUM_BRK_MASK, (UCHAR)RegistryHapticsConfiguration->ContNumBrk);

	AW86Write(devContext, AW86_REG_TIME_NZC, 0x23);

	level = level * RegistryHapticsConfiguration->ContDrvLvlOv / 100;
	if (level > RegistryHapticsConfiguration->ContDrvLvlOv)
		level = RegistryHapticsConfiguration->ContDrvLvlOv;

	AW86Write(devContext, AW86_REG_DRV_LVL, (UCHAR)level);
	AW86Write(devContext, AW86_REG_DRV_LVL_OV, (UCHAR)RegistryHapticsConfiguration->ContDrvLvlOv);

	AW86WriteBits(devContext, AW86_REG_GO, AW86_BIT_GO_MASK, AW86_BIT_GO_ENABLE);

	return Status;
}

NTSTATUS
AW86Stop(PDEVICE_CONTEXT devContext)
{
	NTSTATUS Status = STATUS_SUCCESS;

	UCHAR Data = 0;
	UINT8 Count = 100;

	LARGE_INTEGER delay;
	delay.QuadPart = -20000;

	AW86WriteBits(devContext, AW86_REG_GO, AW86_BIT_GO_MASK, AW86_BIT_GO_DISABLE);

	do
	{
		if (devContext->ChipId == AW8697_CHIPID)
		{
			AW86Read(devContext, AW8697_REG_GLB_STATE, &Data, sizeof(Data));
		}
		Count--;
		KeDelayExecutionThread(KernelMode, FALSE, &delay);
	} while ((Count != 0) && ((Data & 0x0F) != 0));

	Status = AW86SetWorkMode(devContext, AW86_STANDBY_MODE);
	if (!NT_SUCCESS(Status))
	{
		return Status;
	}

	return Status;
}

NTSTATUS
AW86Initialize(PDEVICE_CONTEXT devContext)
{
	PAW86_HAPTICS_CONFIG RegistryHapticsConfiguration = &devContext->Config;
	NTSTATUS Status = STATUS_SUCCESS;

	UCHAR Data = 0;
	UCHAR ChipId = 0;
	UINT16 Count = 0;

	if (RegistryHapticsConfiguration->F0Pre == 0 || AW86_HAPTIC_F0_COEFF == 0) {
		return STATUS_INVALID_PARAMETER;
	}

	AW86Read(devContext, AW86_REG_ID, &ChipId, 1);

	switch (ChipId)
	{
		case AW8697_CHIPID:
				Trace(TRACE_LEVEL_INFORMATION, TRACE_HAPTICS,
						"AW8697 Detected\n");
				break;
		default:
				Trace(TRACE_LEVEL_ERROR, TRACE_HAPTICS,
						"Unknown CHIPID: 0x%x\n",
						Data);
	}

	devContext->ChipId = ChipId;

	// Soft reset
	AW86Write(devContext, AW86_REG_ID, 0xAA);

	Status = AW86InterruptSetup(devContext);
	if (!NT_SUCCESS(Status))
	{
		return Status;
	}

	Status = AW86SetWorkMode(devContext, AW86_STANDBY_MODE);
	if (!NT_SUCCESS(Status))
	{
		return Status;
	}

	AW86WriteBits(devContext, AW86_REG_PWMDBG,
		AW86_BIT_PWMDBG_PWM_MODE_MASK, AW86_BIT_PWMDBG_PWM_24K);

	// motor protect config
	AW86WriteBits(devContext, AW86_REG_DETCTRL, AW86_BIT_DETCTRL_PROTECT_MASK, AW86_BIT_DETCTRL_PROTECT_NO_ACTION);
	AW86WriteBits(devContext, AW86_REG_PWMPRC, AW86_BIT_PWMPRC_PRC_MASK, AW86_BIT_PWMPRC_PRC_DISABLE);
	AW86WriteBits(devContext, AW86_REG_PRLVL, AW86_BIT_PRLVL_PR_MASK, AW86_BIT_PRLVL_PR_DISABLE);

	if (devContext->ChipId == AW8697_CHIPID)
	{
		AW86Write(devContext, AW8697_REG_BSTDBG1, (UCHAR)RegistryHapticsConfiguration->Bstdbg1);
		AW86Write(devContext, AW8697_REG_BSTDBG2, (UCHAR)RegistryHapticsConfiguration->Bstdbg2);
		AW86Write(devContext, AW8697_REG_BSTDBG3, (UCHAR)RegistryHapticsConfiguration->Bstdbg3);
		AW86Write(devContext, AW86_REG_R_SPARE, 0x68);

		AW86WriteBits(devContext, AW8697_REG_ANADBG,
			AW8697_BIT_ANADBG_IOC_MASK, AW8697_BIT_ANADBG_IOC_4P65A);

		AW86WriteBits(devContext, AW8697_REG_ANADBG,
			AW8697_BIT_ANADBG_IOC_OCDT_MASK, AW8697_BIT_ANADBG_IOC_OCDT_150NS);

		// default peak current
		AW86WriteBits(devContext, AW8697_REG_BSTCFG,
			AW8697_BIT_BSTCFG_PEAKCUR_MASK, AW8697_BIT_BSTCFG_PEAKCUR_3P5A);

		// no auto boost
		AW86WriteBits(devContext, AW8697_REG_BST_AUTO,
			AW86_BIT_BST_AUTO_BST_AUTOSW_MASK, AW86_BIT_BST_AUTO_BST_MANUAL_BOOST);

		// trig config
		AW86WriteBits(devContext, AW86_REG_TRG_CFG1,
			AW86_BIT_TRGCFG1_TRG1_POLAR_MASK, AW86_BIT_TRGCFG1_TRG1_POLAR_NEG);
		AW86WriteBits(devContext, AW86_REG_TRG_CFG1,
			AW86_BIT_TRGCFG1_TRG2_POLAR_MASK, AW86_BIT_TRGCFG1_TRG2_POLAR_NEG);
		AW86WriteBits(devContext, AW86_REG_TRG_CFG1,
			AW86_BIT_TRGCFG1_TRG3_POLAR_MASK, AW86_BIT_TRGCFG1_TRG3_POLAR_NEG);
		AW86WriteBits(devContext, AW86_REG_TRG_CFG1,
			AW86_BIT_TRGCFG1_TRG1_EDGE_MASK, AW86_BIT_TRGCFG1_TRG1_EDGE_POS_NEG);
		AW86WriteBits(devContext, AW86_REG_TRG_CFG1,
			AW86_BIT_TRGCFG1_TRG2_EDGE_MASK, AW86_BIT_TRGCFG1_TRG2_EDGE_POS_NEG);
		AW86WriteBits(devContext, AW86_REG_TRG_CFG1,
			AW86_BIT_TRGCFG1_TRG3_EDGE_MASK, AW86_BIT_TRGCFG1_TRG3_EDGE_POS_NEG);
		AW86Write(devContext, AW86_REG_TRG1_WAV_P, 1);
		AW86Write(devContext, AW86_REG_TRG1_WAV_N, 2);
		AW86Write(devContext, AW86_REG_TRG2_WAV_P, 1);
		AW86Write(devContext, AW86_REG_TRG2_WAV_N, 2);
		AW86Write(devContext, AW86_REG_TRG3_WAV_P, 1);
		AW86Write(devContext, AW86_REG_TRG3_WAV_N, 2);

		// os calibration
		Count = 2000;
		AW86WriteBits(devContext, AW86_REG_SYSCTRL,
			AW86_BIT_SYSCTRL_RAMINIT_MASK, AW86_BIT_SYSCTRL_RAMINIT_EN);
		AW86WriteBits(devContext, AW86_REG_DETCTRL,
			AW86_BIT_DETCTRL_DIAG_GO_MASK, AW86_BIT_DETCTRL_DIAG_GO_ENABLE);
		
		do
		{
			AW86Read(devContext, AW86_REG_DETCTRL, &Data, sizeof(Data));
			Count--;
		} while ((Count != 0) || ((Data & 0x01) != 0));

		AW86WriteBits(devContext, AW86_REG_SYSCTRL,
			AW86_BIT_SYSCTRL_RAMINIT_MASK, AW86_BIT_SYSCTRL_RAMINIT_OFF);
	}

	AW86WriteBits(devContext, AW86_REG_ADCTEST, AW86_BIT_ADCTEST_VBAT_MODE_MASK, AW86_BIT_ADCTEST_VBAT_HW_COMP);

	return Status;
}