// JungleFlasher's device instances: eject and re-enumeration over SetupAPI and the configuration manager
// (reference: <Module>::smethod_118 to 126). smethod_123 is the well-known GetDrivesDevInstByDeviceNumber
// sample with two changes: removable drives that are floppies, and fixed drives, return 0. Its sparse
// switch on the drive type compiles to a compare chain on a temporary.
// A stub (its body calls PilotStub()) has the reference's signature and is replaced by the function
// when it is written; reference names (smethod_N) until then, paired by name (src/pairs.txt).
// The GUIDs are the Platform SDK's, defined here through INITGUID (selectany, external linkage), as
// the reference's public const GUID fields gstruct0_5 (CD-ROM) and gstruct0_7 (disk) are.

#include <initguid.h>
#include <windows.h>        // includes winioctl.h, whose GUID block has no include guard
#include <setupapi.h>
#include <string.h>

// cfgmgr32.h needs the DDK's cfg.h, which VS .NET 2003's Platform SDK lacks; JungleFlasher calls
// CM_* functions too (smethod_120, 121), so its author had one of the two. Only DEVINST is used here.
typedef DWORD DEVINST;

#include "structs.h"

#using <mscorlib.dll>

#pragma comment(lib, "setupapi.lib")

void PilotStub();

int smethod_118(GStruct99* pGstruct99_0, int int_43, unsigned short ushort_0)
{
	PilotStub();
	return 0;
}

int smethod_119(int int_43, unsigned long uint_2)
{
	PilotStub();
	return 0;
}

int smethod_120(int int_43, unsigned long uint_2)
{
	PilotStub();
	return 0;
}

int smethod_121()
{
	PilotStub();
	return 0;
}

int smethod_122(unsigned char* pByte_0)
{
	PilotStub();
	return 0;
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


int smethod_124(unsigned char* pByte_0)
{
	PilotStub();
	return 0;
}

int smethod_125()
{
	PilotStub();
	return 0;
}

int smethod_126(unsigned char byte_0)
{
	PilotStub();
	return 0;
}
