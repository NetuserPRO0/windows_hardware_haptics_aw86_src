/*++
	Copyright (c) Microsoft Corporation. All Rights Reserved.
	Copyright (c) Bingxing Wang. All Rights Reserved.
	Copyright (c) LumiaWoA authors. All Rights Reserved.
	Copyright (c) DuoWoA authors. All Rights Reserved.
	Copyright (c) NetuserPRO. All Rights Reserved.

	SPDX-License-Identifier: BSD-3-Clause

	Module Name:

		registry.c

	Abstract:

		This module retrieves platform-specific controller
		configuration from the registry, or assigns default
		values if no registry configuration is present.

	Environment:

		Kernel mode

	Revision History:

--*/

#include "driver.h"
#include "registry.h"
#include <registry.tmh>

static AW86_HAPTICS_CONFIG gDefaultConfiguration =
{
	0x30, // Bstdbg1
	0xeb, // Bstdbg2
	0xd4, // Bstdbg3
	0x12, // Tset
	0, // Bemf0Config
	8, // Bemf1Config
	3, // Bemf2Config
	0xf8, // Bemf3Config
	1700, // F0Pre
	0x009a, // ContTd
	0x0ff1, // ContZcThr
	3, // ContNumBrk
	97, // ContDrvLvlOv
};

RTL_QUERY_REGISTRY_TABLE gRegistryTable[] =
{
	{
		NULL, RTL_QUERY_REGISTRY_DIRECT,
		L"Bstdbg1",
		(PVOID)(FIELD_OFFSET(AW86_HAPTICS_CONFIG, Bstdbg1)),
		REG_DWORD,
		&gDefaultConfiguration.Bstdbg1,
		sizeof(UINT32)
	},
	{
		NULL, RTL_QUERY_REGISTRY_DIRECT,
		L"Bstdbg2",
		(PVOID)(FIELD_OFFSET(AW86_HAPTICS_CONFIG, Bstdbg2)),
		REG_DWORD,
		&gDefaultConfiguration.Bstdbg2,
		sizeof(UINT32)
	},
	{
		NULL, RTL_QUERY_REGISTRY_DIRECT,
		L"Bstdbg3",
		(PVOID)(FIELD_OFFSET(AW86_HAPTICS_CONFIG, Bstdbg3)),
		REG_DWORD,
		&gDefaultConfiguration.Bstdbg3,
		sizeof(UINT32)
	},
	{
		NULL, RTL_QUERY_REGISTRY_DIRECT,
		L"Tset",
		(PVOID)(FIELD_OFFSET(AW86_HAPTICS_CONFIG, Tset)),
		REG_DWORD,
		&gDefaultConfiguration.Tset,
		sizeof(UINT32)
	},
	{
		NULL, RTL_QUERY_REGISTRY_DIRECT,
		L"Bemf0Config",
		(PVOID)(FIELD_OFFSET(AW86_HAPTICS_CONFIG, Bemf0Config)),
		REG_DWORD,
		&gDefaultConfiguration.Bemf0Config,
		sizeof(UINT32)
	},
	{
		NULL, RTL_QUERY_REGISTRY_DIRECT,
		L"Bemf1Config",
		(PVOID)(FIELD_OFFSET(AW86_HAPTICS_CONFIG, Bemf1Config)),
		REG_DWORD,
		&gDefaultConfiguration.Bemf1Config,
		sizeof(UINT32)
	},
	{
		NULL, RTL_QUERY_REGISTRY_DIRECT,
		L"Bemf2Config",
		(PVOID)(FIELD_OFFSET(AW86_HAPTICS_CONFIG, Bemf2Config)),
		REG_DWORD,
		&gDefaultConfiguration.Bemf2Config,
		sizeof(UINT32)
	},
	{
		NULL, RTL_QUERY_REGISTRY_DIRECT,
		L"Bemf3Config",
		(PVOID)(FIELD_OFFSET(AW86_HAPTICS_CONFIG, Bemf3Config)),
		REG_DWORD,
		&gDefaultConfiguration.Bemf3Config,
		sizeof(UINT32)
	},
	{
		NULL, RTL_QUERY_REGISTRY_DIRECT,
		L"F0Pre",
		(PVOID)(FIELD_OFFSET(AW86_HAPTICS_CONFIG, F0Pre)),
		REG_DWORD,
		&gDefaultConfiguration.F0Pre,
		sizeof(UINT32)
	},
	{
		NULL, RTL_QUERY_REGISTRY_DIRECT,
		L"ContTd",
		(PVOID)(FIELD_OFFSET(AW86_HAPTICS_CONFIG, ContTd)),
		REG_DWORD,
		&gDefaultConfiguration.ContTd,
		sizeof(UINT32)
	},
	{
		NULL, RTL_QUERY_REGISTRY_DIRECT,
		L"ContZcThr",
		(PVOID)(FIELD_OFFSET(AW86_HAPTICS_CONFIG, ContZcThr)),
		REG_DWORD,
		&gDefaultConfiguration.ContZcThr,
		sizeof(UINT32)
	},
	{
		NULL, RTL_QUERY_REGISTRY_DIRECT,
		L"ContNumBrk",
		(PVOID)(FIELD_OFFSET(AW86_HAPTICS_CONFIG, ContNumBrk)),
		REG_DWORD,
		&gDefaultConfiguration.ContNumBrk,
		sizeof(UINT32)
	},
	{
		NULL, RTL_QUERY_REGISTRY_DIRECT,
		L"ContDrvLvlOv",
		(PVOID)(FIELD_OFFSET(AW86_HAPTICS_CONFIG, ContDrvLvlOv)),
		REG_DWORD,
		&gDefaultConfiguration.ContDrvLvlOv,
		sizeof(UINT32)
	},
	//
	// List Terminator
	//
	{
		NULL, 0,
		NULL,
		0,
		REG_DWORD,
		NULL,
		0
	}
};

static const ULONG gcbRegistryTable = sizeof(gRegistryTable);
static const ULONG gcRegistryTable = sizeof(gRegistryTable) / sizeof(gRegistryTable[0]);

NTSTATUS
AW86HapticsGetSettings(
	IN WDFDEVICE Device,
	IN PAW86_HAPTICS_CONFIG HapticsSettings
)
{
	ULONG i;
	PRTL_QUERY_REGISTRY_TABLE regTable = NULL;
	HANDLE hKey = NULL;
	WDFKEY key = NULL;
	WDFKEY subkey = NULL;
	NTSTATUS status;

	DECLARE_CONST_UNICODE_STRING(subkeyName, L"Configuration");

	//
	// Start with default values
	//
	RtlCopyMemory(
		HapticsSettings,
		&gDefaultConfiguration,
		sizeof(AW86_HAPTICS_CONFIG));

	status = WdfDeviceOpenRegistryKey(Device,
		PLUGPLAY_REGKEY_DEVICE,
		KEY_READ,
		WDF_NO_OBJECT_ATTRIBUTES,
		&key);

	if (!NT_SUCCESS(status))
	{
		Trace(
			TRACE_LEVEL_ERROR,
			TRACE_REGISTRY,
			"WdfDeviceOpenRegistryKey failed %!STATUS!",
			status);
		status = STATUS_SUCCESS;
		goto exit;
	}

	status = WdfRegistryOpenKey(key,
		&subkeyName,
		KEY_READ,
		WDF_NO_OBJECT_ATTRIBUTES,
		&subkey);

	if (!NT_SUCCESS(status))
	{
		Trace(
			TRACE_LEVEL_ERROR,
			TRACE_REGISTRY,
			"WdfRegistryOpenKey failed %!STATUS!",
			status);
		status = STATUS_SUCCESS;
		goto exit;
	}

	hKey = WdfRegistryWdmGetHandle(subkey);

	if (hKey == NULL)
	{
		goto exit;
	}

	//
	// Table passed to RtlQueryRegistryValues must be allocated 
	// from NonPagedPool
	//
	regTable = ExAllocatePoolZero(
		NonPagedPool,
		gcbRegistryTable,
		HAPTICS_POOL_TAG);

	if (regTable == NULL)
	{
		status = STATUS_INSUFFICIENT_RESOURCES;
		goto exit;
	}

	RtlCopyMemory(
		regTable,
		gRegistryTable,
		gcbRegistryTable);

	//
	// Update offset values with base pointer
	// 
	for (i = 0; i < gcRegistryTable - 1; i++)
	{
		regTable[i].EntryContext = (PVOID)(
			((SIZE_T)regTable[i].EntryContext) +
			((ULONG_PTR)HapticsSettings));
	}

	//
	// Populate device context with registry overrides (or defaults)
	//
	status = RtlQueryRegistryValues(
		RTL_REGISTRY_HANDLE,
		hKey,
		regTable,
		NULL,
		NULL);

	if (!NT_SUCCESS(status))
	{
		Trace(
			TRACE_LEVEL_WARNING,
			TRACE_REGISTRY,
			"Error retrieving registry configuration - 0x%08lX",
			status);
		goto exit;
	}

exit:

	if (subkey != NULL)
	{
		WdfRegistryClose(subkey);
	}

	if (key != NULL)
	{
		WdfRegistryClose(key);
	}

	if (regTable != NULL)
	{
		ExFreePoolWithTag(regTable, HAPTICS_POOL_TAG);
	}

	return status;
}