// JungleFlasher's USB device walk (reference: <Module>::smethod_127 to 131), after the DDK's USBView
// sample: each host controller (\\.\HCD0 to 9) until one is walked, its root hub and every hub's ports,
// recursively. A device whose driver key name (SPDRP_DRIVER) is in devinst.cpp's usbDevices gets its hub
// port and its manufacturer, product and serial number strings there.

#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "structs.h"

#using <mscorlib.dll>

// usbioctl.h and usb100.h (DDK): the hub and host controller requests and their buffers (packed), the
// names with a fixed length.
#define IOCTL_USB_GET_NODE_INFORMATION                  0x220408
#define IOCTL_USB_GET_ROOT_HUB_NAME                     0x220408
#define IOCTL_USB_GET_NODE_CONNECTION_INFORMATION       0x22040C
#define IOCTL_USB_GET_DESCRIPTOR_FROM_NODE_CONNECTION   0x220410
#define IOCTL_USB_GET_NODE_CONNECTION_NAME              0x220414
#define IOCTL_USB_GET_NODE_CONNECTION_DRIVERKEY_NAME    0x220420
#define IOCTL_GET_HCD_DRIVERKEY_NAME                    0x220424

#include <pshpack1.h>

typedef struct _USB_DEVICE_DESCRIPTOR {
	UCHAR bLength;
	UCHAR bDescriptorType;
	USHORT bcdUSB;
	UCHAR bDeviceClass;
	UCHAR bDeviceSubClass;
	UCHAR bDeviceProtocol;
	UCHAR bMaxPacketSize0;
	USHORT idVendor;
	USHORT idProduct;
	USHORT bcdDevice;
	UCHAR iManufacturer;
	UCHAR iProduct;
	UCHAR iSerialNumber;
	UCHAR bNumConfigurations;
} USB_DEVICE_DESCRIPTOR;

typedef struct _USB_ENDPOINT_DESCRIPTOR {
	UCHAR bLength;
	UCHAR bDescriptorType;
	UCHAR bEndpointAddress;
	UCHAR bmAttributes;
	USHORT wMaxPacketSize;
	UCHAR bInterval;
} USB_ENDPOINT_DESCRIPTOR;

typedef struct _USB_PIPE_INFO {
	USB_ENDPOINT_DESCRIPTOR EndpointDescriptor;
	ULONG ScheduleOffset;
} USB_PIPE_INFO;

typedef enum _USB_CONNECTION_STATUS {
	NoDeviceConnected,
	DeviceConnected,
	DeviceFailedEnumeration,
	DeviceGeneralFailure,
	DeviceCausedOvercurrent,
	DeviceNotEnoughPower,
	DeviceNotEnoughBandwidth,
	DeviceHubNestedTooDeeply,
	DeviceInLegacyHub
} USB_CONNECTION_STATUS;

typedef struct _USB_NODE_CONNECTION_INFORMATION {               // GStruct115
	ULONG ConnectionIndex;
	USB_DEVICE_DESCRIPTOR DeviceDescriptor;
	UCHAR CurrentConfigurationValue;
	BOOLEAN LowSpeed;
	BOOLEAN DeviceIsHub;
	USHORT DeviceAddress;
	ULONG NumberOfOpenPipes;
	USB_CONNECTION_STATUS ConnectionStatus;
	USB_PIPE_INFO PipeList[32];
} USB_NODE_CONNECTION_INFORMATION;

typedef struct _USB_HUB_DESCRIPTOR {
	UCHAR bDescriptorLength;
	UCHAR bDescriptorType;
	UCHAR bNumberOfPorts;
	USHORT wHubCharacteristics;
	UCHAR bPowerOnToPowerGood;
	UCHAR bHubControlCurrent;
	UCHAR bRemoveAndPowerMask[64];
} USB_HUB_DESCRIPTOR;

typedef struct _USB_HUB_INFORMATION {
	USB_HUB_DESCRIPTOR HubDescriptor;
	BOOLEAN HubIsBusPowered;
} USB_HUB_INFORMATION;

typedef struct _USB_MI_PARENT_INFORMATION {
	ULONG NumberOfInterfaces;
} USB_MI_PARENT_INFORMATION;

typedef enum _USB_HUB_NODE {
	UsbHub,
	UsbMIParent
} USB_HUB_NODE;

typedef struct _USB_NODE_INFORMATION {                          // GStruct113
	USB_HUB_NODE NodeType;
	union {
		USB_HUB_INFORMATION HubInformation;
		USB_MI_PARENT_INFORMATION MiParentInformation;
	} u;
} USB_NODE_INFORMATION;

typedef struct _USB_DESCRIPTOR_REQUEST {                        // GStruct111
	ULONG ConnectionIndex;
	struct {
		UCHAR bmRequest;
		UCHAR bRequest;
		USHORT wValue;
		USHORT wIndex;
		USHORT wLength;
	} SetupPacket;
	UCHAR Data[2048];
} USB_DESCRIPTOR_REQUEST;

typedef struct _USB_NODE_CONNECTION_NAME {                      // GStruct112
	ULONG ConnectionIndex;
	ULONG ActualLength;
	WCHAR NodeName[256];
} USB_NODE_CONNECTION_NAME;

typedef struct _USB_NODE_CONNECTION_DRIVERKEY_NAME {            // GStruct114
	ULONG ConnectionIndex;
	ULONG ActualLength;
	WCHAR DriverKeyName[256];
} USB_NODE_CONNECTION_DRIVERKEY_NAME;

typedef struct _USB_HCD_DRIVERKEY_NAME {                        // GStruct116: also the root hub's name
	ULONG ActualLength;
	WCHAR DriverKeyName[256];
} USB_HCD_DRIVERKEY_NAME;

#include <poppack.h>

// For the hubs' and host controllers' CreateFileA (gstruct100_0): EnumerateUsbDevices sets it.
SECURITY_ATTRIBUTES usbSecurity;

// Reads string descriptor index of the device on the hub's port connectionIndex into out ("%ws"); a
// languageID of 0 asks the device for its first language first. Returns the language ID, or 0xFFFF if
// asking for it failed.
USHORT GetStringDescriptor(HANDLE hHub, ULONG connectionIndex, USHORT languageID, UCHAR index, char *out)   // smethod_127
{
	BOOL success;
	ULONG nBytes;
	USB_DESCRIPTOR_REQUEST request;

	if (languageID == 0)
	{
		memset(&request, 0, sizeof(request));
		request.ConnectionIndex = connectionIndex;
		request.SetupPacket.bmRequest = 0x80;
		request.SetupPacket.bRequest = 6;                       // GET_DESCRIPTOR
		request.SetupPacket.wValue = 0x300;                     // string descriptor 0: the language IDs
		request.SetupPacket.wLength = 4;
		success = DeviceIoControl(hHub, IOCTL_USB_GET_DESCRIPTOR_FROM_NODE_CONNECTION, &request, sizeof(request),
			&request, sizeof(request), &nBytes, NULL);
		languageID = request.Data[2] + (request.Data[3] << 8);
		if (!success)
			return 0xFFFF;
	}
	memset(&request, 0, sizeof(request));
	request.ConnectionIndex = connectionIndex;
	request.SetupPacket.bmRequest = 0x80;
	request.SetupPacket.bRequest = 6;
	request.SetupPacket.wValue = index | 0x300;
	request.SetupPacket.wIndex = languageID & 0xFFFF;
	request.SetupPacket.wLength = 0xFF;
	success = DeviceIoControl(hHub, IOCTL_USB_GET_DESCRIPTOR_FROM_NODE_CONNECTION, &request, sizeof(request),
		&request, sizeof(request), &nBytes, NULL);
	sprintf(out, "%ws", request.Data + 2);
	return languageID;
}

// Reads the manufacturer, product and serial number strings (the indexes in the device descriptor) of
// the device on the hub's port connectionIndex into usbDevices[slot]. Returns the language ID, or 0xFFFF.
USHORT GetDeviceStrings(HANDLE hHub, ULONG connectionIndex, USHORT languageID, UCHAR *deviceDescriptor, int slot)   // smethod_128
{
	deviceDescriptor = deviceDescriptor + 14;                   // iManufacturer
	if (*deviceDescriptor)
		languageID = GetStringDescriptor(hHub, connectionIndex, languageID, *deviceDescriptor, usbDevices[slot].manufacturer);
	if (languageID == 0xFFFF)
		return languageID;
	deviceDescriptor = deviceDescriptor + 1;                    // iProduct
	if (*deviceDescriptor)
		languageID = GetStringDescriptor(hHub, connectionIndex, languageID, *deviceDescriptor, usbDevices[slot].product);
	deviceDescriptor = deviceDescriptor + 1;                    // iSerialNumber
	if (*deviceDescriptor)
		languageID = GetStringDescriptor(hHub, connectionIndex, languageID, *deviceDescriptor, usbDevices[slot].serial);
	return languageID;
}

// Walks the hub's ports 1 to numPorts: a device found in usbDevices (by its driver key name) gets its port
// and strings; a hub is walked too.
void EnumerateHubPorts(HANDLE hHub, UCHAR numPorts, int level)                  // smethod_129
{
	ULONG index;
	int i = 0;
	HANDLE hNextHub;
	BOOL success;
	int slot = 0;
	USHORT languageID;
	UCHAR status;
	int length = 0;
	USB_NODE_INFORMATION nodeInfo;
	USB_NODE_CONNECTION_NAME nodeName;
	int connected;
	char driverKey[1024];
	USB_NODE_CONNECTION_DRIVERKEY_NAME driverKeyName;
	ULONG nBytes;
	USB_NODE_CONNECTION_INFORMATION connectionInfo;
	char path[256] = "\\\\.\\";

	for (index = 1; index < numPorts + 1; index++)
	{
		languageID = 0;
		connectionInfo.ConnectionIndex = index;
		success = DeviceIoControl(hHub, IOCTL_USB_GET_NODE_CONNECTION_INFORMATION, &connectionInfo, sizeof(connectionInfo),
			&connectionInfo, sizeof(connectionInfo), &nBytes, NULL);
		status = connectionInfo.ConnectionStatus;
		driverKeyName.ConnectionIndex = index;
		success = DeviceIoControl(hHub, IOCTL_USB_GET_NODE_CONNECTION_DRIVERKEY_NAME, &driverKeyName, sizeof(driverKeyName),
			&driverKeyName, sizeof(driverKeyName), &nBytes, NULL);
		WideCharToMultiByte(CP_ACP, 0, driverKeyName.DriverKeyName, driverKeyName.ActualLength / 2, driverKey, 252, NULL, NULL);
		length = strlen(driverKey);
		if (status != DeviceConnected)
			connected = 0;
		else if (!connectionInfo.DeviceIsHub)
		{
			for (i = 0; i < 20; i++)
			{
				if (memcmp(driverKey, usbDevices[i].driverKey, 43) == 0)
				{
					slot = i;
					usbDevices[i].port = index;
					break;
				}
				slot = 20;
			}
			languageID = GetDeviceStrings(hHub, index, languageID, (UCHAR*)&connectionInfo.DeviceDescriptor, slot);
		}
		else
		{
			nodeName.ConnectionIndex = index;
			success = DeviceIoControl(hHub, IOCTL_USB_GET_NODE_CONNECTION_NAME, &nodeName, sizeof(nodeName),
				&nodeName, sizeof(nodeName), &nBytes, NULL);
			WideCharToMultiByte(CP_ACP, 0, nodeName.NodeName, nodeName.ActualLength / 2, path + 4, 252, NULL, NULL);
			hNextHub = CreateFileA(path, GENERIC_WRITE, FILE_SHARE_WRITE, &usbSecurity, OPEN_EXISTING, 0, NULL);
			success = DeviceIoControl(hNextHub, IOCTL_USB_GET_NODE_INFORMATION, &nodeInfo, sizeof(nodeInfo),
				&nodeInfo, sizeof(nodeInfo), &nBytes, NULL);
			EnumerateHubPorts(hNextHub, nodeInfo.u.HubInformation.HubDescriptor.bNumberOfPorts, level + 1);
			CloseHandle(hNextHub);
		}
	}
}

// Walks host controller hHC's root hub. Returns 0, or GetLastError() of the step that failed.
DWORD EnumerateHostController(HANDLE hHC)                                       // smethod_130
{
	HANDLE hRootHub;
	BOOL success;
	USB_NODE_INFORMATION nodeInfo;
	ULONG nBytes;
	USB_HCD_DRIVERKEY_NAME name;
	char path[256] = "\\\\.\\";

	success = DeviceIoControl(hHC, IOCTL_GET_HCD_DRIVERKEY_NAME, &name, sizeof(name), &name, sizeof(name), &nBytes, NULL);
	if (!success)
		return GetLastError();
	success = DeviceIoControl(hHC, IOCTL_USB_GET_ROOT_HUB_NAME, &name, sizeof(name), &name, sizeof(name), &nBytes, NULL);
	WideCharToMultiByte(CP_ACP, 0, name.DriverKeyName, name.ActualLength / 2, path + 4, 252, NULL, NULL);
	hRootHub = CreateFileA(path, GENERIC_WRITE, FILE_SHARE_WRITE, &usbSecurity, OPEN_EXISTING, 0, NULL);
	if (hRootHub == INVALID_HANDLE_VALUE)
		return GetLastError();
	success = DeviceIoControl(hRootHub, IOCTL_USB_GET_NODE_INFORMATION, &nodeInfo, sizeof(nodeInfo), &nodeInfo, sizeof(nodeInfo), &nBytes, NULL);
	if (!success)
		return GetLastError();
	EnumerateHubPorts(hRootHub, nodeInfo.u.HubInformation.HubDescriptor.bNumberOfPorts, 0);
	CloseHandle(hRootHub);
	return 0;
}

// Walks the host controllers \\.\HCD0 to 9 that open, until one fails; returns 0, or that one's error.
int EnumerateUsbDevices()                                                       // smethod_131
{
	int i;
	HANDLE hHC;
	DWORD result;
	char name[9] = "\\\\.\\HCD0";

	result = 0;
	usbSecurity.nLength = sizeof(SECURITY_ATTRIBUTES);
	usbSecurity.lpSecurityDescriptor = NULL;
	usbSecurity.bInheritHandle = FALSE;
	for (i = 0; i < 10; i++)
	{
		name[7] = i + '0';
		hHC = CreateFileA(name, GENERIC_WRITE, FILE_SHARE_WRITE, &usbSecurity, OPEN_EXISTING, 0, NULL);
		if ((hHC != INVALID_HANDLE_VALUE) & (result == 0))
		{
			result = EnumerateHostController(hHC);
			CloseHandle(hHC);
		}
	}
	return result;
}
