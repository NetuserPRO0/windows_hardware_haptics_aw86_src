#pragma once

#include "device.h"

NTSTATUS
AW86InterruptHandler(
	IN PDEVICE_CONTEXT Context
);

NTSTATUS
AW86Initialize(
	IN PDEVICE_CONTEXT dev
);

NTSTATUS AW86Vibrate(
	IN PDEVICE_CONTEXT devContext,
	ULONG level
);

NTSTATUS AW86Stop(
	IN PDEVICE_CONTEXT devContext
);