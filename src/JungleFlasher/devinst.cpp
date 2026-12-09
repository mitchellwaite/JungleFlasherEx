// JungleFlasher's devices (reference: <Module>::smethod_118 to 141), one unit in the release: its 24
// IL bodies are followed by their 24 native entry thunks, where separate units each have their own run.
//
// The device instances over SetupAPI and the configuration manager (smethod_118 to 126): the serial ports
// and the USB device table (usbDeviceList), re-enumeration, and a drive's removal or the CD-ROM class's
// disabling and enabling.
// smethod_122 is the well-known RemoveDriveByLetter sample (without its messages, removing the drive's
// own devnode), smethod_123 its GetDrivesDevInstByDeviceNumber with two changes: removable drives that
// are floppies, and fixed drives, return 0. Its sparse switch on the drive type compiles to a compare
// chain on a temporary. smethod_124 is the sample's start with a disable (DIF_PROPERTYCHANGE) instead.
// The GUIDs are the Platform SDK's, from uuid.lib (the release has them among the libraries' data, after the
// program's): the reference's public const GUID fields gstruct0_3 to 7.

#include <windows.h>
#include <devguid.h>
#include <setupapi.h>
#include <stdio.h>
#include <string.h>
#include "cfgmgr.h"
#include "structs.h"

#using <mscorlib.dll>

// The serial ports and USB devices found (struct122_0): FindCommPorts fills it (Form1 passes it), this
// file's ReadUsbLocation and ReadUsbDriverKey and the USB device walk below add to an entry.
CommPortInfo usbDeviceList[20];

int ReadUsbDriverKey(int slot, DEVINST devInst);

// Lists the COM port interfaces into ports[count] onwards while count < max, with their kind from the
// hardware ID: 0 USB, 1 other; FTDI's (whose USB parent's driver key goes to usbDeviceList[i], i the
// enumeration index), 4 Prolific PL2303 or USB ID 11D4:832D, 7 11D4:832E, 6 11D4:832F, 9 11D4:8339 (with
// the parent devnode). Returns the new count; 1 if there is no device list, 2 if a device's status can't
// be read.
int FindCommPorts(CommPortInfo *ports, int count, unsigned short max)       // smethod_118
{
	HDEVINFO hDevInfo;
	DEVINST parent;
	DWORD i;
	HKEY hKey_a;
	DWORD size;
	char hardwareID[1024];
	ULONG status, problem;
	SP_DRVINFO_DETAIL_DATA driverDetail;
	SP_DEVINFO_LIST_DETAIL_DATA listDetail;
	DWORD unused1, unused2;
	SP_DRVINFO_DATA driverInfo_a;
	SP_DEVINFO_DATA devInfo;

	hDevInfo = SetupDiGetClassDevs(&GUID_DEVINTERFACE_COMPORT, NULL, NULL, DIGCF_PRESENT | DIGCF_DEVICEINTERFACE);
	if (hDevInfo == INVALID_HANDLE_VALUE)
		return 1;
	devInfo.cbSize = sizeof(SP_DEVINFO_DATA);
	driverInfo_a.cbSize = sizeof(SP_DRVINFO_DATA);
	unused1 = 0;
	unused2 = 0;
	for (i = 0; SetupDiEnumDeviceInfo(hDevInfo, i, &devInfo); i++)
	{
		listDetail.cbSize = sizeof(SP_DEVINFO_LIST_DETAIL_DATA);
		driverDetail.cbSize = sizeof(SP_DRVINFO_DETAIL_DATA);
		status = 0;
		problem = 0;
		parent = 0;
		if (!SetupDiGetDeviceInfoListDetail(hDevInfo, &listDetail) &&
			CM_Get_DevNode_Status_Ex(&status, &problem, devInfo.DevInst, 0, NULL) != CR_SUCCESS)
			return 2;
		if (count < max)
		{
			memset(hardwareID, 0, 1024);
			size = 10;
			hKey_a = SetupDiOpenDevRegKey(hDevInfo, &devInfo, DICS_FLAG_GLOBAL, 0, DIREG_DEV, KEY_ALL_ACCESS);
			RegQueryValueEx(hKey_a, "portname", NULL, NULL, (LPBYTE)ports[count].portName, &size);
			RegCloseKey(hKey_a);
			SetupDiGetDeviceRegistryProperty(hDevInfo, &devInfo, SPDRP_DEVICEDESC, NULL, (PBYTE)ports[count].description, 1024, NULL);
			SetupDiGetDeviceRegistryProperty(hDevInfo, &devInfo, SPDRP_DRIVER, NULL, (PBYTE)ports[count].driverKey, 1024, NULL);
			SetupDiGetDeviceRegistryProperty(hDevInfo, &devInfo, SPDRP_HARDWAREID, NULL, (PBYTE)hardwareID, 1024, NULL);
			_strlwr(hardwareID);
			if (memcmp(hardwareID, "usb", 3) == 0)
				ports[count].type = 0;
			else
				ports[count].type = 1;
			if (memcmp(hardwareID, "ftdibus\\comport", 15) == 0)
			{
				ports[count].type = 0;
				CM_Get_Parent(&parent, devInfo.DevInst, 0);
				ReadUsbDriverKey(i, parent);
			}
			if (strstr(hardwareID, "vid_067b") && strstr(hardwareID, "pid_2303"))
			{
				ports[count].type = 4;
				CM_Get_Parent(&parent, devInfo.DevInst, 0);
				ports[count].parent = parent;
			}
			if (strstr(hardwareID, "vid_11d4") && strstr(hardwareID, "pid_832d"))
			{
				ports[count].type = 4;
				CM_Get_Parent(&parent, devInfo.DevInst, 0);
				ports[count].parent = parent;
			}
			if (strstr(hardwareID, "vid_11d4") && strstr(hardwareID, "pid_832e"))
			{
				ports[count].type = 7;
				CM_Get_Parent(&parent, devInfo.DevInst, 0);
				ports[count].parent = parent;
			}
			if (strstr(hardwareID, "vid_11d4") && strstr(hardwareID, "pid_832f"))
			{
				ports[count].type = 6;
				CM_Get_Parent(&parent, devInfo.DevInst, 0);
				ports[count].parent = parent;
			}
			if (strstr(hardwareID, "vid_11d4") && strstr(hardwareID, "pid_8339"))
			{
				ports[count].type = 9;
				CM_Get_Parent(&parent, devInfo.DevInst, 0);
				ports[count].parent = parent;
			}
			count++;
		}
	}
	SetupDiDestroyDeviceInfoList(hDevInfo);
	return count;
}

// usbDeviceList[slot]'s kind from USB device devInst's location ("USB Xtractor" 2, "360 Xtractor" 3, else 0).
int ReadUsbLocation(int slot, DEVINST devInst)                            // smethod_119
{
	HDEVINFO hDevInfo;
	DWORD i;
	char location[1024];
	ULONG status, problem;
	SP_DEVINFO_LIST_DETAIL_DATA listDetail;
	SP_DEVINFO_DATA devInfo;

	hDevInfo = SetupDiGetClassDevs(&GUID_DEVCLASS_USB, NULL, NULL, DIGCF_PRESENT);
	if (hDevInfo == INVALID_HANDLE_VALUE)
		return 1;
	devInfo.cbSize = sizeof(SP_DEVINFO_DATA);
	for (i = 0; SetupDiEnumDeviceInfo(hDevInfo, i, &devInfo); i++)
	{
		listDetail.cbSize = sizeof(SP_DEVINFO_LIST_DETAIL_DATA);
		status = 0;
		problem = 0;
		if (!SetupDiGetDeviceInfoListDetail(hDevInfo, &listDetail) &&
			CM_Get_DevNode_Status_Ex(&status, &problem, devInfo.DevInst, 0, NULL) != CR_SUCCESS)
			return 2;
		if (devInfo.DevInst != devInst)
			continue;
		memset(location, 0, 1024);
		SetupDiGetDeviceRegistryProperty(hDevInfo, &devInfo, SPDRP_LOCATION_INFORMATION, NULL, (PBYTE)location, 1024, NULL);
		if (memcmp(location, "USB Xtractor", 12) == 0)
			usbDeviceList[slot].type = 2;
		else if (memcmp(location, "360 Xtractor", 12) == 0)
			usbDeviceList[slot].type = 3;
		else
			usbDeviceList[slot].type = 0;
		break;
	}
	SetupDiDestroyDeviceInfoList(hDevInfo);
	return 0;
}

// usbDeviceList[slot]'s driver key name: USB device devInst's SPDRP_DRIVER.
int ReadUsbDriverKey(int slot, DEVINST devInst)                           // smethod_120
{
	HDEVINFO hDevInfo;
	DWORD i;
	ULONG status, problem;
	SP_DEVINFO_LIST_DETAIL_DATA listDetail;
	SP_DEVINFO_DATA devInfo;

	hDevInfo = SetupDiGetClassDevs(&GUID_DEVCLASS_USB, NULL, NULL, DIGCF_PRESENT);
	if (hDevInfo == INVALID_HANDLE_VALUE)
		return 1;
	devInfo.cbSize = sizeof(SP_DEVINFO_DATA);
	for (i = 0; SetupDiEnumDeviceInfo(hDevInfo, i, &devInfo); i++)
	{
		listDetail.cbSize = sizeof(SP_DEVINFO_LIST_DETAIL_DATA);
		status = 0;
		problem = 0;
		if (!SetupDiGetDeviceInfoListDetail(hDevInfo, &listDetail) &&
			CM_Get_DevNode_Status_Ex(&status, &problem, devInfo.DevInst, 0, NULL) != CR_SUCCESS)
			return 2;
		if (devInfo.DevInst != devInst)
			continue;
		SetupDiGetDeviceRegistryProperty(hDevInfo, &devInfo, SPDRP_DRIVER, NULL, (PBYTE)usbDeviceList[slot].driverKey, 1024, NULL);
		break;
	}
	SetupDiDestroyDeviceInfoList(hDevInfo);
	return 0;
}

// Re-enumerates the device tree from its root. Returns 0, or 1 on a failure.
int ReenumerateDevices()                                                  // smethod_121
{
	DEVINST devInst;

	if (CM_Locate_DevNode(&devInst, NULL, CM_LOCATE_DEVNODE_NORMAL) != CR_SUCCESS)
		return 1;
	if (CM_Reenumerate_DevNode(devInst, 0) != CR_SUCCESS)
		return 1;
	return 0;
}

DEVINST GetDrivesDevInstByDeviceNumber(long DeviceNumber, UINT DriveType, char* szDosDeviceName);

// Removes the drive with letter letter[0] (its devnode and children; up to three tries). Returns 0, or 1.
int RemoveDriveByLetter(unsigned char *letter)                            // smethod_122
{
	char DriveLetter = letter[0];
	DriveLetter &= ~0x20; // uppercase

	if ( DriveLetter < 'A' || DriveLetter > 'Z' ) {
		return 1;
	}

	char szRootPath[] = "X:\\";   // "X:\"  -> for GetDriveType
	szRootPath[0] = DriveLetter;

	char szDevicePath[] = "X:";   // "X:"   -> for QueryDosDevice
	szDevicePath[0] = DriveLetter;

	char szVolumeAccessPath[] = "\\\\.\\X:";   // "\\.\X:"  -> to open the volume
	szVolumeAccessPath[4] = DriveLetter;

	long DeviceNumber = -1;

	// open the storage volume
	HANDLE hVolume = CreateFile(szVolumeAccessPath, 0, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, NULL, NULL);
	if (hVolume == INVALID_HANDLE_VALUE) {
		return 1;
	}

	// get the volume's device number
	STORAGE_DEVICE_NUMBER sdn;
	DWORD dwBytesReturned = 0;
	long res = DeviceIoControl(hVolume, IOCTL_STORAGE_GET_DEVICE_NUMBER, NULL, 0, &sdn, sizeof(sdn), &dwBytesReturned, NULL);
	if ( res ) {
		DeviceNumber = sdn.DeviceNumber;
	}
	CloseHandle(hVolume);

	if ( DeviceNumber == -1 ) {
		return 1;
	}

	// get the drive type which is required to match the device numbers correctely
	UINT DriveType = GetDriveType(szRootPath);

	// get the dos device name (like \device\floppy0) to decide if it's a floppy or not - who knows a better way?
	char szDosDeviceName[MAX_PATH];
	res = QueryDosDevice(szDevicePath, szDosDeviceName, MAX_PATH);
	if ( !res ) {
		return 1;
	}

	// get the device instance handle of the storage volume by means of a SetupDi enum and matching the device number
	DEVINST DevInst = GetDrivesDevInstByDeviceNumber(DeviceNumber, DriveType, szDosDeviceName);

	if ( DevInst == 0 ) {
		return 1;
	}

	PNP_VETO_TYPE VetoType = PNP_VetoTypeUnknown;
	WCHAR VetoNameW[MAX_PATH];
	VetoNameW[0] = 0;
	bool bSuccess = false;

	// get drives's parent, e.g. the USB bridge, the SATA port, an IDE channel with two drives!
	DEVINST DevInstParent = 0;
	res = CM_Get_Parent(&DevInstParent, DevInst, 0);

	for ( long tries=1; tries<=3; tries++ ) { // sometimes we need some tries...

		VetoNameW[0] = 0;

		res = CM_Query_And_Remove_SubTreeW(DevInst, &VetoType, VetoNameW, MAX_PATH, CM_REMOVE_NO_RESTART);

		bSuccess = (res==CR_SUCCESS && VetoType==PNP_VetoTypeUnknown);
		if ( bSuccess )  {
			break;
		}

		Sleep(500); // required to give the next tries a chance!
	}

	if ( bSuccess ) {
		return 0;
	}

	return 1;
}

DEVINST GetDrivesDevInstByDeviceNumber(long DeviceNumber, UINT DriveType, char* szDosDeviceName)   // smethod_123
{
	bool IsFloppy = (strstr(szDosDeviceName, "\\Floppy") != NULL);

	GUID* guid;

	switch (DriveType) {
	case DRIVE_REMOVABLE:
		if ( IsFloppy ) {
			return 0;
		} else {
			guid = (GUID*)&GUID_DEVINTERFACE_DISK;
		}
		break;
	case DRIVE_FIXED:
		return 0;
	case DRIVE_CDROM:
		guid = (GUID*)&GUID_DEVINTERFACE_CDROM;
		break;
	default:
		return 0;
	}

	// Get device interface info set handle for all devices attached to system
	HDEVINFO hDevInfo = SetupDiGetClassDevs(guid, NULL, NULL, DIGCF_PRESENT | DIGCF_DEVICEINTERFACE);

	if (hDevInfo == INVALID_HANDLE_VALUE) {
		return 0;
	}

	// Retrieve a context structure for a device interface of a device information set
	DWORD dwIndex = 0;
	long res;

	BYTE Buf[1024];
	PSP_DEVICE_INTERFACE_DETAIL_DATA pspdidd = (PSP_DEVICE_INTERFACE_DETAIL_DATA)Buf;
	SP_DEVICE_INTERFACE_DATA         spdid;
	SP_DEVINFO_DATA                  spdd;
	DWORD                            dwSize;

	spdid.cbSize = sizeof(spdid);

	while ( true ) {
		res = SetupDiEnumDeviceInterfaces(hDevInfo, NULL, guid, dwIndex, &spdid);
		if ( !res ) {
			break;
		}

		dwSize = 0;
		SetupDiGetDeviceInterfaceDetail(hDevInfo, &spdid, NULL, 0, &dwSize, NULL); // check the buffer size

		if ( dwSize!=0 && dwSize<=sizeof(Buf) ) {

			pspdidd->cbSize = sizeof(*pspdidd); // 5 Bytes!

			ZeroMemory(&spdd, sizeof(spdd));
			spdd.cbSize = sizeof(spdd);

			long res = SetupDiGetDeviceInterfaceDetail(hDevInfo, &spdid, pspdidd, dwSize, &dwSize, &spdd);
			if ( res ) {
				// open the disk or cdrom
				HANDLE hDrive = CreateFile(pspdidd->DevicePath, 0, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);
				if ( hDrive != INVALID_HANDLE_VALUE ) {
					// get its device number
					STORAGE_DEVICE_NUMBER sdn;
					DWORD dwBytesReturned = 0;
					res = DeviceIoControl(hDrive, IOCTL_STORAGE_GET_DEVICE_NUMBER, NULL, 0, &sdn, sizeof(sdn), &dwBytesReturned, NULL);
					if ( res ) {
						if ( DeviceNumber == (long)sdn.DeviceNumber ) {  // match the given device number with the one of the current device
							CloseHandle(hDrive);
							SetupDiDestroyDeviceInfoList(hDevInfo);
							return spdd.DevInst;
						}
					}
					CloseHandle(hDrive);
				}
			}
		}
		dwIndex++;
	}

	SetupDiDestroyDeviceInfoList(hDevInfo);

	return 0;
}

// Disables the CD-ROM class device of the drive with letter letter[0]. Returns 0; 1 if the drive isn't
// found, 2 or 3 if setting the state change fails.
int DisableDriveByLetter(unsigned char *letter)                           // smethod_124
{
	char DriveLetter = letter[0];
	DriveLetter &= ~0x20; // uppercase

	if ( DriveLetter < 'A' || DriveLetter > 'Z' ) {
		return 1;
	}

	char szRootPath[] = "X:\\";   // "X:\"  -> for GetDriveType
	szRootPath[0] = DriveLetter;

	char szDevicePath[] = "X:";   // "X:"   -> for QueryDosDevice
	szDevicePath[0] = DriveLetter;

	char szVolumeAccessPath[] = "\\\\.\\X:";   // "\\.\X:"  -> to open the volume
	szVolumeAccessPath[4] = DriveLetter;

	long DeviceNumber = -1;

	// open the storage volume
	HANDLE hVolume = CreateFile(szVolumeAccessPath, 0, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, NULL, NULL);
	if (hVolume == INVALID_HANDLE_VALUE) {
		return 1;
	}

	// get the volume's device number
	STORAGE_DEVICE_NUMBER sdn;
	DWORD dwBytesReturned = 0;
	long res = DeviceIoControl(hVolume, IOCTL_STORAGE_GET_DEVICE_NUMBER, NULL, 0, &sdn, sizeof(sdn), &dwBytesReturned, NULL);
	if ( res ) {
		DeviceNumber = sdn.DeviceNumber;
	}
	CloseHandle(hVolume);

	if ( DeviceNumber == -1 ) {
		return 1;
	}

	// get the drive type which is required to match the device numbers correctely
	UINT DriveType = GetDriveType(szRootPath);

	// get the dos device name (like \device\floppy0) to decide if it's a floppy or not - who knows a better way?
	char szDosDeviceName[MAX_PATH];
	res = QueryDosDevice(szDevicePath, szDosDeviceName, MAX_PATH);
	if ( !res ) {
		return 1;
	}

	// get the device instance handle of the storage volume by means of a SetupDi enum and matching the device number
	DEVINST DevInst = GetDrivesDevInstByDeviceNumber(DeviceNumber, DriveType, szDosDeviceName);

	if ( DevInst == 0 ) {
		return 1;
	}

	HDEVINFO hDevInfo = SetupDiGetClassDevs(&GUID_DEVCLASS_CDROM, NULL, NULL, DIGCF_PRESENT);
	if (hDevInfo == INVALID_HANDLE_VALUE)
		return 1;
	SP_DEVINFO_DATA DeviceInfoData;
	DeviceInfoData.cbSize = sizeof(SP_DEVINFO_DATA);
	for (DWORD i = 0; SetupDiEnumDeviceInfo(hDevInfo, i, &DeviceInfoData); i++)
	{
		if (DeviceInfoData.DevInst == DevInst)
		{
			SP_PROPCHANGE_PARAMS params = {0};
			params.ClassInstallHeader.cbSize = sizeof(SP_CLASSINSTALL_HEADER);
			params.ClassInstallHeader.InstallFunction = DIF_PROPERTYCHANGE;
			params.Scope = DICS_FLAG_GLOBAL;
			params.StateChange = DICS_DISABLE;
			if (!SetupDiSetClassInstallParams(hDevInfo, &DeviceInfoData, (PSP_CLASSINSTALL_HEADER)&params, sizeof(params)))
				return 2;
			if (!SetupDiCallClassInstaller(DIF_PROPERTYCHANGE, hDevInfo, &DeviceInfoData))
				return 3;
		}
	}
	SetupDiDestroyDeviceInfoList(hDevInfo);
	return 0;
}

// Enables every CD-ROM class device. Returns 0; 1 if there is no device list, 2 or 3 if setting the state
// change fails.
int EnableCdromDevices()                                                  // smethod_125
{
	HDEVINFO hDevInfo = SetupDiGetClassDevs(&GUID_DEVCLASS_CDROM, NULL, NULL, DIGCF_PRESENT);
	if (hDevInfo == INVALID_HANDLE_VALUE)
		return 1;
	SP_DEVINFO_DATA DeviceInfoData;
	DeviceInfoData.cbSize = sizeof(SP_DEVINFO_DATA);
	for (DWORD i = 0; SetupDiEnumDeviceInfo(hDevInfo, i, &DeviceInfoData); i++)
	{
		SP_PROPCHANGE_PARAMS params = {0};
		params.ClassInstallHeader.cbSize = sizeof(SP_CLASSINSTALL_HEADER);
		params.ClassInstallHeader.InstallFunction = DIF_PROPERTYCHANGE;
		params.Scope = DICS_FLAG_GLOBAL;
		params.StateChange = DICS_ENABLE;
		if (!SetupDiSetClassInstallParams(hDevInfo, &DeviceInfoData, (PSP_CLASSINSTALL_HEADER)&params, sizeof(params)))
			return 2;
		if (!SetupDiCallClassInstaller(DIF_PROPERTYCHANGE, hDevInfo, &DeviceInfoData))
			return 3;
	}
	SetupDiDestroyDeviceInfoList(hDevInfo);
	return 0;
}

// Enables (enable 1) or disables (0) every CD-ROM class device; another value leaves the state change 0.
int SetCdromDevicesState(unsigned char enable)                            // smethod_126
{
	HDEVINFO hDevInfo = SetupDiGetClassDevs(&GUID_DEVCLASS_CDROM, NULL, NULL, DIGCF_PRESENT);
	if (hDevInfo == INVALID_HANDLE_VALUE)
		return 1;
	SP_DEVINFO_DATA DeviceInfoData;
	DeviceInfoData.cbSize = sizeof(SP_DEVINFO_DATA);
	for (DWORD i = 0; SetupDiEnumDeviceInfo(hDevInfo, i, &DeviceInfoData); i++)
	{
		SP_PROPCHANGE_PARAMS params = {0};
		params.ClassInstallHeader.cbSize = sizeof(SP_CLASSINSTALL_HEADER);
		params.ClassInstallHeader.InstallFunction = DIF_PROPERTYCHANGE;
		params.Scope = DICS_FLAG_GLOBAL;
		if (enable == 1)
			params.StateChange = DICS_ENABLE;
		else if (enable == 0)
			params.StateChange = DICS_DISABLE;
		if (!SetupDiSetClassInstallParams(hDevInfo, &DeviceInfoData, (PSP_CLASSINSTALL_HEADER)&params, sizeof(params)))
			return 2;
		if (!SetupDiCallClassInstaller(DIF_PROPERTYCHANGE, hDevInfo, &DeviceInfoData))
			return 3;
	}
	SetupDiDestroyDeviceInfoList(hDevInfo);
	return 0;
}


// The USB device walk (reference: <Module>::smethod_127 to 131), after the DDK's USBView
// sample: each host controller (\\.\HCD0 to 9) until one is walked, its root hub and every hub's ports,
// recursively. A device whose driver key name (SPDRP_DRIVER) is in usbDeviceList gets its hub
// port and its manufacturer, product and serial number strings there.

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
SECURITY_ATTRIBUTES usbSecurity_c;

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
// the device on the hub's port connectionIndex into usbDeviceList[slot]. Returns the language ID, or 0xFFFF.
USHORT GetDeviceStrings(HANDLE hHub, ULONG connectionIndex, USHORT languageID, UCHAR *deviceDescriptor, int slot)   // smethod_128
{
	deviceDescriptor = deviceDescriptor + 14;                   // iManufacturer
	if (*deviceDescriptor)
		languageID = GetStringDescriptor(hHub, connectionIndex, languageID, *deviceDescriptor, usbDeviceList[slot].manufacturer);
	if (languageID == 0xFFFF)
		return languageID;
	deviceDescriptor = deviceDescriptor + 1;                    // iProduct
	if (*deviceDescriptor)
		languageID = GetStringDescriptor(hHub, connectionIndex, languageID, *deviceDescriptor, usbDeviceList[slot].product);
	deviceDescriptor = deviceDescriptor + 1;                    // iSerialNumber
	if (*deviceDescriptor)
		languageID = GetStringDescriptor(hHub, connectionIndex, languageID, *deviceDescriptor, usbDeviceList[slot].serial);
	return languageID;
}

// Walks the hub's ports 1 to numPorts: a device found in usbDeviceList (by its driver key name) gets its port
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
	USB_NODE_CONNECTION_NAME nodeName_a;
	int connected;
	char driverKey[1024];
	USB_NODE_CONNECTION_DRIVERKEY_NAME driverKeyName_m;
	ULONG nBytes;
	USB_NODE_CONNECTION_INFORMATION connectionInfo;
	char path_c[256] = "\\\\.\\";

	for (index = 1; index < numPorts + 1; index++)
	{
		languageID = 0;
		connectionInfo.ConnectionIndex = index;
		success = DeviceIoControl(hHub, IOCTL_USB_GET_NODE_CONNECTION_INFORMATION, &connectionInfo, sizeof(connectionInfo),
			&connectionInfo, sizeof(connectionInfo), &nBytes, NULL);
		status = connectionInfo.ConnectionStatus;
		driverKeyName_m.ConnectionIndex = index;
		success = DeviceIoControl(hHub, IOCTL_USB_GET_NODE_CONNECTION_DRIVERKEY_NAME, &driverKeyName_m, sizeof(driverKeyName_m),
			&driverKeyName_m, sizeof(driverKeyName_m), &nBytes, NULL);
		WideCharToMultiByte(CP_ACP, 0, driverKeyName_m.DriverKeyName, driverKeyName_m.ActualLength / 2, driverKey, 252, NULL, NULL);
		length = strlen(driverKey);
		if (status != DeviceConnected)
			connected = 0;
		else if (!connectionInfo.DeviceIsHub)
		{
			for (i = 0; i < 20; i++)
			{
				if (memcmp(driverKey, usbDeviceList[i].driverKey, 43) == 0)
				{
					slot = i;
					usbDeviceList[i].port = index;
					break;
				}
				slot = 20;
			}
			languageID = GetDeviceStrings(hHub, index, languageID, (UCHAR*)&connectionInfo.DeviceDescriptor, slot);
		}
		else
		{
			nodeName_a.ConnectionIndex = index;
			success = DeviceIoControl(hHub, IOCTL_USB_GET_NODE_CONNECTION_NAME, &nodeName_a, sizeof(nodeName_a),
				&nodeName_a, sizeof(nodeName_a), &nBytes, NULL);
			WideCharToMultiByte(CP_ACP, 0, nodeName_a.NodeName, nodeName_a.ActualLength / 2, path_c + 4, 252, NULL, NULL);
			hNextHub = CreateFileA(path_c, GENERIC_WRITE, FILE_SHARE_WRITE, &usbSecurity_c, OPEN_EXISTING, 0, NULL);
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
	hRootHub = CreateFileA(path, GENERIC_WRITE, FILE_SHARE_WRITE, &usbSecurity_c, OPEN_EXISTING, 0, NULL);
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
	usbSecurity_c.nLength = sizeof(SECURITY_ATTRIBUTES);
	usbSecurity_c.lpSecurityDescriptor = NULL;
	usbSecurity_c.bInheritHandle = FALSE;
	for (i = 0; i < 10; i++)
	{
		name[7] = i + '0';
		hHC = CreateFileA(name, GENERIC_WRITE, FILE_SHARE_WRITE, &usbSecurity_c, OPEN_EXISTING, 0, NULL);
		if ((hHC != INVALID_HANDLE_VALUE) & (result == 0))
		{
			result = EnumerateHostController(hHC);
			CloseHandle(hHC);
		}
	}
	return result;
}


// The portio driver's IOCTLs (reference: <Module>::smethod_132 to 141). JungleFlasher installs portio
// (\\.\portio) as a service from its embedded portio32/64.sys (portio.cpp) and talks to it through IOCTLs
// 0x222000 to 0x2220FF on a handle the caller keeps. Their meanings aren't known yet; the functions are named
// after their IOCTL code. The rest of the driver code (portio.cpp) is linked after crypto.cpp.

int PortioWrite50(HANDLE h, int value)                          // smethod_132: IOCTL 0x222050, 1 byte
{
	int ok;
	DWORD returned;
	ok = DeviceIoControl(h, 0x222050, &value, 1, NULL, 0, &returned, NULL);
	return ok;
}

int PortioReadByte(HANDLE h, unsigned char* data)               // smethod_133
{
	int ok;
	DWORD returned;
	ok = DeviceIoControl(h, 0x222060, NULL, 0, data, 1, &returned, NULL);
	return ok;
}

int PortioWrite58(HANDLE h, unsigned char value)                // smethod_134: IOCTL 0x222058
{
	int ok;
	DWORD returned;
	ok = DeviceIoControl(h, 0x222058, &value, 1, NULL, 0, &returned, NULL);
	return ok;
}

int PortioWrite54(HANDLE h, int value)                          // smethod_135: IOCTL 0x222054, 1 byte
{
	int ok;
	DWORD returned;
	ok = DeviceIoControl(h, 0x222054, &value, 1, NULL, 0, &returned, NULL);
	return ok;
}

int PortioRead64(HANDLE h, unsigned char* data)                 // smethod_136: IOCTL 0x222064
{
	int ok;
	DWORD returned;
	ok = DeviceIoControl(h, 0x222064, NULL, 0, data, 1, &returned, NULL);
	return ok;
}

int PortioWrite5C(HANDLE h, unsigned char value)                // smethod_137: IOCTL 0x22205C
{
	int ok;
	DWORD returned;
	ok = DeviceIoControl(h, 0x22205C, &value, 1, NULL, 0, &returned, NULL);
	return ok;
}

int PortioWrite0C(HANDLE h, unsigned char value)                // smethod_138: IOCTL 0x22200C, {13, value}
{
	int ok;
	DWORD returned;
	unsigned short buffer[2];
	buffer[0] = 0;
	buffer[1] = 0;
	buffer[0] = 13;
	buffer[1] = value;
	ok = DeviceIoControl(h, 0x22200C, buffer, 4, NULL, 0, &returned, NULL);
	return ok;
}

int PortioQuery98(HANDLE h, unsigned char* data)                // smethod_139: IOCTL 0x222098, {0x8D} in and out
{
	int ok;
	DWORD returned;
	unsigned short buffer[2];
	buffer[0] = 0;
	buffer[1] = 0;
	buffer[0] = 0x8D;
	ok = DeviceIoControl(h, 0x222098, buffer, 4, buffer, 4, &returned, NULL);
	if (ok)
		*data = buffer[0];
	return ok;
}

int PortioReadWord90(HANDLE h, unsigned short* data)            // smethod_140: IOCTL 0x222090
{
	int ok;
	unsigned short value;
	DWORD returned;
	ok = DeviceIoControl(h, 0x222090, NULL, 0, &value, 2, &returned, NULL);
	if (ok)
		*data = value;
	return ok;
}

int PortioWriteWord8C(HANDLE h, unsigned short data)            // smethod_141: IOCTL 0x22208C
{
	int ok;
	DWORD returned;
	unsigned short value = data;
	ok = DeviceIoControl(h, 0x22208C, &value, 2, NULL, 0, &returned, NULL);
	return ok;
}
