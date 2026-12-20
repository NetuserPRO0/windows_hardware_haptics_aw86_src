/*++
	Copyright (c) DuoWoA authors. All Rights Reserved.

	SPDX-License-Identifier: BSD-3-Clause

Module Name:

	driver.h

Abstract:

	This file contains the driver definitions.

Environment:

	Kernel-mode Driver Framework

--*/

#pragma once

#include <wdm.h>
#include <wdf.h>
#include <initguid.h>
#include <hwnclx.h>
#include <hwn.h>
#define RESHUB_USE_HELPER_ROUTINES
#include <reshub.h>
#include "device.h"
#include "trace.h"
#include "spb.h"

EXTERN_C_START

//
// WDFDRIVER Events
//

DRIVER_INITIALIZE DriverEntry;
EVT_WDF_DRIVER_DEVICE_ADD AW86HapticsEvtDeviceAdd;
EVT_WDF_DRIVER_UNLOAD AW86HapticsEvtDriverUnload;
EVT_WDF_OBJECT_CONTEXT_CLEANUP AW86HapticsEvtDriverContextCleanup;
HWN_CLIENT_INITIALIZE_DEVICE AW86HapticsInitializeDevice;
HWN_CLIENT_UNINITIALIZE_DEVICE AW86HapticsUnInitializeDevice;
HWN_CLIENT_QUERY_DEVICE_INFORMATION AW86HapticsQueryDeviceInformation;
HWN_CLIENT_START_DEVICE AW86HapticsStartDevice;
HWN_CLIENT_STOP_DEVICE AW86HapticsStopDevice;
HWN_CLIENT_SET_STATE AW86HapticsSetState;
HWN_CLIENT_GET_STATE AW86HapticsGetState;

EVT_WDF_INTERRUPT_ISR AW86HapticsEvtInterruptIsr;
EVT_WDF_INTERRUPT_DPC AW86HapticsEvtInterruptDpc;

EXTERN_C_END
