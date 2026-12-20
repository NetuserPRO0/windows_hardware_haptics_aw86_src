/*++
	Copyright (c) DuoWoA authors. All Rights Reserved.
	Copyright (c) NetuserPRO. All Rights Reserved.

	SPDX-License-Identifier: BSD-3-Clause

Module Name:

	HwnDefs.c - Translation functions for HwnClx requests

Abstract:

Environment:

	Kernel-mode Driver Framework

--*/

#pragma once

#include "device.h"

NTSTATUS
AW86HapticsSetDevice(
	PDEVICE_CONTEXT devContext,
	PHWN_SETTINGS hwnSettings
);

NTSTATUS
AW86HapticsInitializeDeviceState(
	PDEVICE_CONTEXT devContext
);

NTSTATUS
AW86HapticsGetCurrentDeviceState(
	PDEVICE_CONTEXT devContext,
	PHWN_SETTINGS hwnSettings,
	ULONG hwnSettingsLength
);

NTSTATUS
AW86HapticsSetCurrentDeviceState(
	PDEVICE_CONTEXT devContext,
	PHWN_SETTINGS hwnSettings,
	ULONG hwnSettingsLength
);