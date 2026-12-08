// JungleFlasher's device instances over SetupAPI and the configuration manager (reference:
// <Module>::smethod_118 to 126): the serial ports and the USB device table (usbDevices), re-enumeration,
// and a drive's removal or the CD-ROM class's disabling and enabling.
// smethod_122 is the well-known RemoveDriveByLetter sample (without its messages, removing the drive's
// own devnode), smethod_123 its GetDrivesDevInstByDeviceNumber with two changes: removable drives that
// are floppies, and fixed drives, return 0. Its sparse switch on the drive type compiles to a compare
// chain on a temporary. smethod_124 is the sample's start with a disable (DIF_PROPERTYCHANGE) instead.
// The GUIDs are the Platform SDK's, defined here through INITGUID (selectany, external linkage), as
// the reference's public const GUID fields gstruct0_3 to 7 are.

#include <initguid.h>
#include <windows.h>        // includes winioctl.h, whose GUID block has no include guard
#include <devguid.h>
#include <setupapi.h>
#include <string.h>
#include "cfgmgr.h"
#include "structs.h"

#using <mscorlib.dll>

#pragma comment(lib, "setupapi.lib")

// The serial ports and USB devices found (struct122_0): EnumComPorts fills it (Form1 passes it), this
// file's ReadUsbLocation and ReadUsbDriverKey and usbhub.cpp add to an entry.
GStruct99 usbDevices[20];

int ReadUsbDriverKey(int slot, DEVINST devInst);

// Lists the COM port interfaces into ports[count] onwards while count < max, with their kind from the
// hardware ID: 0 USB, 1 other; FTDI's (whose USB parent's driver key goes to usbDevices[i], i the
// enumeration index), 4 Prolific PL2303 or USB ID 11D4:832D, 7 11D4:832E, 6 11D4:832F, 9 11D4:8339 (with
// the parent devnode). Returns the new count; 1 if there is no device list, 2 if a device's status can't
// be read.
int EnumComPorts(GStruct99 *ports, int count, unsigned short max)          // smethod_118
{
	HDEVINFO hDevInfo;
	DEVINST parent;
	DWORD i;
	HKEY hKey;
	DWORD size;
	char hardwareID[1024];
	ULONG status, problem;
	SP_DRVINFO_DETAIL_DATA driverDetail;
	SP_DEVINFO_LIST_DETAIL_DATA listDetail;
	DWORD unused1, unused2;
	SP_DRVINFO_DATA driverInfo;
	SP_DEVINFO_DATA devInfo;

	hDevInfo = SetupDiGetClassDevs(&GUID_DEVINTERFACE_COMPORT, NULL, NULL, DIGCF_PRESENT | DIGCF_DEVICEINTERFACE);
	if (hDevInfo == INVALID_HANDLE_VALUE)
		return 1;
	devInfo.cbSize = sizeof(SP_DEVINFO_DATA);
	driverInfo.cbSize = sizeof(SP_DRVINFO_DATA);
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
			hKey = SetupDiOpenDevRegKey(hDevInfo, &devInfo, DICS_FLAG_GLOBAL, 0, DIREG_DEV, KEY_ALL_ACCESS);
			RegQueryValueEx(hKey, "portname", NULL, NULL, (LPBYTE)ports[count].portName, &size);
			RegCloseKey(hKey);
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

// usbDevices[slot]'s kind from USB device devInst's location ("USB Xtractor" 2, "360 Xtractor" 3, else 0).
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
			usbDevices[slot].type = 2;
		else if (memcmp(location, "360 Xtractor", 12) == 0)
			usbDevices[slot].type = 3;
		else
			usbDevices[slot].type = 0;
		break;
	}
	SetupDiDestroyDeviceInfoList(hDevInfo);
	return 0;
}

// usbDevices[slot]'s driver key name: USB device devInst's SPDRP_DRIVER.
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
		SetupDiGetDeviceRegistryProperty(hDevInfo, &devInfo, SPDRP_DRIVER, NULL, (PBYTE)usbDevices[slot].driverKey, 1024, NULL);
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
