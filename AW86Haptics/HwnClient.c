/*++
	Copyright (c) Microsoft Corporation. All Rights Reserved.
    Copyright (c) Bingxing Wang. All Rights Reserved.
    Copyright (c) LumiaWoA authors. All Rights Reserved.
	Copyright (c) DuoWoA authors. All Rights Reserved.
	Copyright (c) NetuserPRO. All Rights Reserved.

	SPDX-License-Identifier: BSD-3-Clause

Module Name:

	HwnClient.c - Handling HwnClx Requests

Abstract:

Environment:

	Kernel-mode Driver Framework

--*/

#include "driver.h"
#include "spb.h"
#include <gpio.h>
#include "controller.h"
#include "registry.h"
#include "hwndefs.h"
#include "hwnclient.tmh"

#ifdef ALLOC_PRAGMA
#pragma alloc_text (PAGE, AW86HapticsInitializeDevice)
#pragma alloc_text (PAGE, AW86HapticsUnInitializeDevice)
#pragma alloc_text (PAGE, AW86HapticsQueryDeviceInformation)
#pragma alloc_text (PAGE, AW86HapticsStartDevice)
#pragma alloc_text (PAGE, AW86HapticsStopDevice)
#pragma alloc_text (PAGE, AW86HapticsSetState)
#pragma alloc_text (PAGE, AW86HapticsGetState)
#endif

PDEVICE_CONTEXT globalContext = NULL;

BOOLEAN
AW86HapticsEvtInterruptIsr(
	WDFINTERRUPT Interrupt,
	ULONG MessageID
)
{
	NTSTATUS status;
	PDEVICE_CONTEXT devContext = DeviceGetContext(WdfInterruptGetDevice(Interrupt));

	UNREFERENCED_PARAMETER(MessageID);

	Trace(
		TRACE_LEVEL_INFORMATION,
		TRACE_INIT,
		"%!FUNC! Entry");

	if (devContext == NULL) {
		Trace(
			TRACE_LEVEL_INFORMATION,
			TRACE_INIT,
			"%!FUNC! devContext is NULL!");
		devContext = globalContext;
	}

	status = AW86InterruptHandler(devContext);
	if (!NT_SUCCESS(status))
	{
		Trace(
			TRACE_LEVEL_ERROR,
			TRACE_INIT,
			"AW86InterruptHandler failed %!STATUS!",
			status);
	}

	Trace(
		TRACE_LEVEL_INFORMATION,
		TRACE_INIT,
		"%!FUNC! Exit");

	return TRUE;
}

NTSTATUS GetGPIO(WDFIOTARGET gpio, unsigned char* value)
{
    NTSTATUS status = STATUS_SUCCESS;
    WDF_MEMORY_DESCRIPTOR outputDescriptor;

    WDF_MEMORY_DESCRIPTOR_INIT_BUFFER(&outputDescriptor, value, 1);

    status = WdfIoTargetSendIoctlSynchronously(gpio, NULL, IOCTL_GPIO_READ_PINS, NULL, &outputDescriptor, NULL, NULL);

    return status;
}

NTSTATUS SetGPIO(WDFIOTARGET gpio, unsigned char* value)
{
    NTSTATUS status = STATUS_SUCCESS;
    WDF_MEMORY_DESCRIPTOR inputDescriptor, outputDescriptor;

    WDF_MEMORY_DESCRIPTOR_INIT_BUFFER(&inputDescriptor, value, 1);
    WDF_MEMORY_DESCRIPTOR_INIT_BUFFER(&outputDescriptor, value, 1);

    status = WdfIoTargetSendIoctlSynchronously(gpio, NULL, IOCTL_GPIO_WRITE_PINS, &inputDescriptor, &outputDescriptor, NULL, NULL);

    return status;
}

NTSTATUS OpenIOTarget(PDEVICE_CONTEXT ctx, LARGE_INTEGER res, ACCESS_MASK use, WDFIOTARGET* target)
{
    NTSTATUS status = STATUS_SUCCESS;
    WDF_OBJECT_ATTRIBUTES ObjectAttributes;
    WDF_IO_TARGET_OPEN_PARAMS OpenParams;
    UNICODE_STRING ReadString;
    WCHAR ReadStringBuffer[260];

    Trace(TRACE_LEVEL_INFORMATION, TRACE_DRIVER, "OpenIOTarget Entry");

    RtlInitEmptyUnicodeString(&ReadString,
        ReadStringBuffer,
        sizeof(ReadStringBuffer));

    status = RESOURCE_HUB_CREATE_PATH_FROM_ID(&ReadString,
        res.LowPart,
        res.HighPart);
    if (!NT_SUCCESS(status)) {
        Trace(TRACE_LEVEL_INFORMATION, TRACE_DRIVER, "RESOURCE_HUB_CREATE_PATH_FROM_ID failed 0x%x", status);
        goto Exit;
    }

    WDF_OBJECT_ATTRIBUTES_INIT(&ObjectAttributes);
    ObjectAttributes.ParentObject = ctx->Device;

    status = WdfIoTargetCreate(ctx->Device, &ObjectAttributes, target);
    if (!NT_SUCCESS(status)) {
        Trace(TRACE_LEVEL_INFORMATION, TRACE_DRIVER, "WdfIoTargetCreate failed 0x%x", status);
        goto Exit;
    }

    WDF_IO_TARGET_OPEN_PARAMS_INIT_OPEN_BY_NAME(&OpenParams, &ReadString, use);
    status = WdfIoTargetOpen(*target, &OpenParams);
    if (!NT_SUCCESS(status)) {
        Trace(TRACE_LEVEL_INFORMATION, TRACE_DRIVER, "WdfIoTargetOpen failed 0x%x", status);
        goto Exit;
    }

Exit:
    Trace(TRACE_LEVEL_INFORMATION, TRACE_DRIVER, "OpenIOTarget Exit");
    return status;
}

NTSTATUS
AW86HapticsInitializeDevice(
	__in WDFDEVICE Device,
	__in PVOID Context,
	__in WDFCMRESLIST ResourcesRaw,
	__in WDFCMRESLIST ResourcesTranslated
)
{
	NTSTATUS status = STATUS_INSUFFICIENT_RESOURCES;
	PCM_PARTIAL_RESOURCE_DESCRIPTOR res, resRaw;
	ULONG resourceCount;
	ULONG i;
	LARGE_INTEGER delay;
	unsigned char value;
	BOOLEAN I2CDetected = FALSE;
	BOOLEAN InterruptDetected = FALSE;
	WDF_INTERRUPT_CONFIG interruptConfig;

	PAGED_CODE();

	Trace(TRACE_LEVEL_INFORMATION, TRACE_DRIVER, "%!FUNC! Entry");

	PDEVICE_CONTEXT devContext = (PDEVICE_CONTEXT)Context;
	
	globalContext = devContext;
	
	devContext->Device = Device;

	//
	// Get the resouce hub connection ID for our I2C driver
	//
	resourceCount = WdfCmResourceListGetCount(ResourcesTranslated);

	for (i = 0; i < resourceCount; i++)
	{
		res = WdfCmResourceListGetDescriptor(ResourcesTranslated, i);
		resRaw = WdfCmResourceListGetDescriptor(ResourcesRaw, i);

		if (res->Type == CmResourceTypeConnection &&
			res->u.Connection.Class == CM_RESOURCE_CONNECTION_CLASS_SERIAL &&
			res->u.Connection.Type == CM_RESOURCE_CONNECTION_TYPE_SERIAL_I2C)
		{
			devContext->I2CContext.I2cResHubId.LowPart =
				res->u.Connection.IdLowPart;
			devContext->I2CContext.I2cResHubId.HighPart =
				res->u.Connection.IdHighPart;

			I2CDetected = TRUE;
		}
		else if (res->Type == CmResourceTypeInterrupt)
		{
			WDF_INTERRUPT_CONFIG_INIT(
				&interruptConfig,
				AW86HapticsEvtInterruptIsr,
				NULL
			);

			interruptConfig.InterruptTranslated = res;
			interruptConfig.InterruptRaw = resRaw;
			interruptConfig.PassiveHandling = TRUE;

			status = WdfInterruptCreate(
				Device,
				&interruptConfig,
				WDF_NO_OBJECT_ATTRIBUTES,
				&devContext->InterruptObject
			);

			if (!NT_SUCCESS(status))
			{
				Trace(
					TRACE_LEVEL_ERROR,
					TRACE_INIT,
					"WdfInterruptCreate failed %!STATUS!",
					status
				);

				goto exit;
			}

			InterruptDetected = TRUE;
		}

		if (res->Type == CmResourceTypeConnection &&
            res->u.Connection.Class == CM_RESOURCE_CONNECTION_CLASS_GPIO &&
            res->u.Connection.Type == CM_RESOURCE_CONNECTION_TYPE_GPIO_IO)
        {
            devContext->ResetGpioId.LowPart =
                res->u.Connection.IdLowPart;
            devContext->ResetGpioId.HighPart =
                res->u.Connection.IdHighPart;

            devContext->HasResetGpio = TRUE;
        }
	}

	if (I2CDetected && InterruptDetected)
	{
		status = STATUS_SUCCESS;
	}

	if (!NT_SUCCESS(status))
	{
		Trace(
			TRACE_LEVEL_ERROR,
			TRACE_INIT,
			"Error finding CmResourceTypeConnection resource - %!STATUS!",
			status);

		goto exit;
	}

	if (devContext->HasResetGpio)
    {
		delay.QuadPart = -10000;

        status = OpenIOTarget(devContext, devContext->ResetGpioId, GENERIC_READ | GENERIC_WRITE, &devContext->ResetGpio);
        if (!NT_SUCCESS(status)) {
            Trace(TRACE_LEVEL_ERROR, TRACE_DRIVER, "OpenIOTarget failed for Reset GPIO 0x%x", status);
            goto exit;
        }

        Trace(TRACE_LEVEL_INFORMATION, TRACE_DRIVER, "Starting bring up sequence");

        Trace(TRACE_LEVEL_INFORMATION, TRACE_DRIVER, "Setting reset gpio pin to low");

        value = 0;
        SetGPIO(devContext->ResetGpio, &value);

        Trace(TRACE_LEVEL_INFORMATION, TRACE_DRIVER, "Waiting...");

        KeDelayExecutionThread(KernelMode, TRUE, &delay);

        Trace(TRACE_LEVEL_INFORMATION, TRACE_DRIVER, "Setting reset gpio pin to high");

        value = 1;
        SetGPIO(devContext->ResetGpio, &value);

        Trace(TRACE_LEVEL_INFORMATION, TRACE_DRIVER, "Waiting...");

        KeDelayExecutionThread(KernelMode, TRUE, &delay);

        Trace(TRACE_LEVEL_INFORMATION, TRACE_DRIVER, "Done");
    }

	//
	// Read registry configuration
	//
	status = AW86HapticsGetSettings(Device, &devContext->Config);

	if (!NT_SUCCESS(status))
	{
		Trace(
			TRACE_LEVEL_ERROR,
			TRACE_INIT,
			"Error in registry configuration initialization - %!STATUS!",
			status);

		goto exit;
	}

	//
	// Initialize Spb so the driver can issue reads/writes
	//
	status = SpbTargetInitialize(Device, &devContext->I2CContext);

	if (!NT_SUCCESS(status))
	{
		Trace(
			TRACE_LEVEL_ERROR,
			TRACE_INIT,
			"Error in Spb initialization - %!STATUS!",
			status);

		goto exit;
	}

	status = AW86Initialize(devContext);

	if (!NT_SUCCESS(status))
	{
		Trace(
			TRACE_LEVEL_ERROR,
			TRACE_INIT,
			"Error in AW86 initialization - %!STATUS!",
			status);

		goto exit;
	}

	devContext->NumberOfHapticsDevices = 1;

exit:
	return status;
}

NTSTATUS
AW86HapticsUnInitializeDevice(
	__in WDFDEVICE Device,
	__in PVOID Context
)
{
	NTSTATUS status = STATUS_SUCCESS;

	PAGED_CODE();

	Trace(TRACE_LEVEL_INFORMATION, TRACE_DRIVER, "%!FUNC! Entry");

	PAW86_HAPTICS_CURRENT_STATE currentState = NULL;
	PAW86_HAPTICS_CURRENT_STATE stateToFree = NULL;

	PDEVICE_CONTEXT devContext = (PDEVICE_CONTEXT)Context;

	currentState = devContext->CurrentStates;

	while (currentState != NULL)
	{
		stateToFree = currentState;
		currentState = currentState->NextState;
		ExFreePoolWithTag(stateToFree, HAPTICS_POOL_TAG);
	}

	SpbTargetDeinitialize(Device, &devContext->I2CContext);

	return status;
}

NTSTATUS
AW86HapticsQueryDeviceInformation(
	__in PVOID Context,
	__out PCLIENT_DEVICE_INFORMATION Information
)
{
	NTSTATUS status = STATUS_SUCCESS;

	PAGED_CODE();

	PDEVICE_CONTEXT devContext = (PDEVICE_CONTEXT)Context;

	Trace(
		TRACE_LEVEL_INFORMATION,
		TRACE_INIT,
		"%!FUNC! Entry");

	Information->Version = HWN_DEVICE_INFORMATION_VERSION;
	Information->Size = sizeof(CLIENT_DEVICE_INFORMATION);

	Information->TotalHwNs = devContext->NumberOfHapticsDevices;

	Trace(
		TRACE_LEVEL_INFORMATION,
		TRACE_INIT,
		"%!FUNC! Exit");

	return status;
}

NTSTATUS
AW86HapticsStartDevice(
	__in PVOID Context
)
{
	UNREFERENCED_PARAMETER(Context);

	NTSTATUS status = STATUS_SUCCESS;

	PAGED_CODE();

	Trace(TRACE_LEVEL_INFORMATION, TRACE_DRIVER, "%!FUNC! Entry");

	return status;
}

NTSTATUS
AW86HapticsStopDevice(
	__in PVOID Context
)
{
	NTSTATUS status = STATUS_SUCCESS;

	PAGED_CODE();

	Trace(TRACE_LEVEL_INFORMATION, TRACE_DRIVER, "%!FUNC! Entry");

	PDEVICE_CONTEXT devContext = (PDEVICE_CONTEXT)Context;
	status = AW86Stop(devContext);

	return status;
}

#define NUMBER_OF_HWN_DEVICES(x) (x - HWN_HEADER_SIZE) / HWN_SETTINGS_SIZE
#define EXTRA_BYTES_AFTER_HWN_DEVICES(x) ((x - HWN_HEADER_SIZE) % HWN_SETTINGS_SIZE)

NTSTATUS
AW86HapticsSetState(
	__in PVOID Context,
	__in_bcount(BufferLength) PVOID Buffer,
	__in ULONG BufferLength,
	__out PULONG BytesWritten
)
{
	NTSTATUS status = STATUS_SUCCESS;

	PAGED_CODE();

	Trace(
		TRACE_LEVEL_INFORMATION,
		TRACE_INIT,
		"%!FUNC! Entry");

	if (Context == NULL || Buffer == NULL || BytesWritten == NULL)
	{
		Trace(
			TRACE_LEVEL_INFORMATION,
			TRACE_INIT,
			"Invalid buffers");

		status = STATUS_INVALID_PARAMETER;
		goto exit;
	}

	if (BufferLength <= HWN_HEADER_SIZE || EXTRA_BYTES_AFTER_HWN_DEVICES(BufferLength) != 0)
	{
		Trace(
			TRACE_LEVEL_INFORMATION,
			TRACE_INIT,
			"Invalid Output buffer sizes");

		status = STATUS_INVALID_BUFFER_SIZE;
		goto exit;
	}

	PDEVICE_CONTEXT devContext = (PDEVICE_CONTEXT)Context;
	PHWN_HEADER hwnHeader = (PHWN_HEADER)Buffer;
	ULONG NumberOfHwnDevicesInBuffer = 1;
	ULONG i;

	*BytesWritten = 0;

	NumberOfHwnDevicesInBuffer = NUMBER_OF_HWN_DEVICES(BufferLength);

	for (i = 0; i < NumberOfHwnDevicesInBuffer; i++)
	{
		// Set device settings here
		status = AW86HapticsSetDevice(Context, &(hwnHeader->HwNSettingsInfo[i]));
		if (!NT_SUCCESS(status))
		{
			goto exit;
		}

		// Backup device settings somewhere to retrieve them later
		status = AW86HapticsSetCurrentDeviceState(devContext, &(hwnHeader->HwNSettingsInfo[i]), HWN_SETTINGS_SIZE);
		if (!NT_SUCCESS(status))
		{
			goto exit;
		}
	}

	*BytesWritten = BufferLength;

exit:

	Trace(
		TRACE_LEVEL_INFORMATION,
		TRACE_INIT,
		"%!FUNC! Exit");

	return status;
}

NTSTATUS
AW86HapticsGetState(
	__in PVOID Context,
	__out_bcount(OutputBufferLength) PVOID OutputBuffer,
	__in ULONG OutputBufferLength,
	__in_bcount(InputBufferLength) PVOID InputBuffer,
	__in ULONG InputBufferLength,
	__out PULONG BytesRead
)
{
	NTSTATUS status = STATUS_SUCCESS;

	PAGED_CODE();

	Trace(
		TRACE_LEVEL_INFORMATION,
		TRACE_INIT,
		"%!FUNC! Entry");

	if (Context == NULL || OutputBuffer == NULL || BytesRead == NULL)
	{
		Trace(
			TRACE_LEVEL_INFORMATION,
			TRACE_INIT,
			"Invalid buffers");

		status = STATUS_INVALID_PARAMETER;
		goto exit;
	}

	if (OutputBufferLength <= HWN_HEADER_SIZE || EXTRA_BYTES_AFTER_HWN_DEVICES(OutputBufferLength) != 0)
	{
		Trace(
			TRACE_LEVEL_INFORMATION,
			TRACE_INIT,
			"Invalid Output buffer sizes");

		status = STATUS_INVALID_BUFFER_SIZE;
		goto exit;
	}

	PDEVICE_CONTEXT devContext = (PDEVICE_CONTEXT)Context;
	PHWN_HEADER hwnHeader;
	ULONG NumberOfHwnDevicesInBuffer = 1;
	ULONG i;

	*BytesRead = 0;

	if (InputBuffer == NULL)
	{
		// Send information about all Haptics devices

		hwnHeader = (PHWN_HEADER)OutputBuffer;

		hwnHeader->HwNPayloadSize = HWN_HEADER_SIZE + devContext->NumberOfHapticsDevices * HWN_SETTINGS_SIZE;
		hwnHeader->HwNPayloadVersion = 1;
		hwnHeader->HwNRequests = devContext->NumberOfHapticsDevices;

		NumberOfHwnDevicesInBuffer = NUMBER_OF_HWN_DEVICES(OutputBufferLength);

		for (i = 0; i < NumberOfHwnDevicesInBuffer; i++)
		{
			hwnHeader->HwNSettingsInfo[i].HwNId = i;

			// Set other settings values into the buffer here.
			status = AW86HapticsGetCurrentDeviceState(devContext, &hwnHeader->HwNSettingsInfo[i], HWN_SETTINGS_SIZE);
			if (!NT_SUCCESS(status))
			{
				goto exit;
			}
		}

		*BytesRead = OutputBufferLength;
	}
	else
	{
		// Send information about a specific Haptics device

		if (InputBufferLength <= HWN_HEADER_SIZE || EXTRA_BYTES_AFTER_HWN_DEVICES(InputBufferLength) != 0)
		{
			Trace(
				TRACE_LEVEL_INFORMATION,
				TRACE_INIT,
				"Invalid Input buffer sizes");

			status = STATUS_INVALID_BUFFER_SIZE;
			goto exit;
		}

		hwnHeader = (PHWN_HEADER)InputBuffer;

		NumberOfHwnDevicesInBuffer = NUMBER_OF_HWN_DEVICES(InputBufferLength);

		for (i = 0; i < NumberOfHwnDevicesInBuffer; i++)
		{
			// Set other settings values into the buffer here.
			status = AW86HapticsGetCurrentDeviceState(devContext, &hwnHeader->HwNSettingsInfo[i], HWN_SETTINGS_SIZE);
			if (!NT_SUCCESS(status))
			{
				goto exit;
			}
		}

		*BytesRead = InputBufferLength;
	}

exit:

	Trace(
		TRACE_LEVEL_INFORMATION,
		TRACE_INIT,
		"%!FUNC! Exit");

	return status;
}