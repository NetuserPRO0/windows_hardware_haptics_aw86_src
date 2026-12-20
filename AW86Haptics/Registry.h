/*++
	Copyright (c) Microsoft Corporation. All Rights Reserved.
	Copyright (c) Bingxing Wang. All Rights Reserved.
	Copyright (c) LumiaWoA authors. All Rights Reserved.
	Copyright (c) DuoWoA authors. All Rights Reserved.
	Copyright (c) NetuserPRO. All Rights Reserved.

	SPDX-License-Identifier: BSD-3-Clause

	Module Name:

		registry.h

	Abstract:

		This module retrieves platform-specific controller
		configuration from the registry, or assigns default
		values if no registry configuration is present.

	Environment:

		Kernel mode

	Revision History:

--*/

#pragma once

#include <wdm.h>
#include <wdf.h>

typedef struct _AW86_HAPTICS_CONFIG
{
	UINT32 Bstdbg1;
	UINT32 Bstdbg2;
	UINT32 Bstdbg3;
	UINT32 Tset;
	UINT32 Bemf0Config;
	UINT32 Bemf1Config;
	UINT32 Bemf2Config;
	UINT32 Bemf3Config;
	UINT32 F0Pre;
	UINT32 ContTd;
	UINT32 ContZcThr;
	UINT32 ContNumBrk;
	UINT32 ContDrvLvlOv;
} AW86_HAPTICS_CONFIG, * PAW86_HAPTICS_CONFIG;

NTSTATUS
AW86HapticsGetSettings(
	IN WDFDEVICE Device,
	IN PAW86_HAPTICS_CONFIG HapticsSettings
);