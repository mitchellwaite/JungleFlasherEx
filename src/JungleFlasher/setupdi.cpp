// JungleFlasher's search for the drives' ATA channels (reference: <Module>::smethod_81 to 87): SetupAPI
// device enumeration with each device's I/O port resources (the DDK DevCon sample's resource dump), and
// a PCI bus scan through the port I/O driver; and the WinfordIO driver's state.
// Each search adds the channels it finds to channels[count] onwards and returns the new count (1: no
// device list, 2: a device's status can't be read). Hardware IDs are lowercased before most tests, so the
// tests with uppercase IDs never match; that, the missing count++ and the leaks are the release's.

#include <windows.h>
#include <setupapi.h>
#include <devguid.h>
#include <string.h>
#include "cfgmgr.h"
#include "structs.h"

#using <mscorlib.dll>

unsigned int InPciData();                   // portio.cpp: read the PCI configuration data port (0xCFC)
void OutPciAddress(unsigned int address);   // portio.cpp: write the PCI configuration address port (0xCF8)
unsigned int LastPciBus();                  // portio.cpp: the last PCI bus number

// Form1's ATA channels (struct38_0) and firmware slots (struct39_0 and struct40_0) are defined in this unit, with
// four slots. Form1.h declares three; the release has those declarations' fields too (struct121_0 and
// struct123_0, at the same addresses), as their types differ from these. The compiler orders a unit's globals
// (their fields, and their addresses in .bss) by a hash of their names: these names give the release's order.
AtaChannelInfo channelList[20];
FirmwareSlot slotData[4];
FirmwareSlot* slotPointers[4];

// The IDE controllers' channels (the HDC class): an 8-port I/O range at 0x1F0 or 0x170 is a legacy channel,
// any other one a native channel (the secondary flag alternates). The hardware ID tells whether the
// controller has one drive per channel (kind 1: the SATA controllers listed) or two (kind 0: the PATA ones;
// kind 2: unknown).
int FindHdcChannels(AtaChannelInfo *channels, int count, unsigned short max)       // smethod_81
{
	HDEVINFO hDevInfo;
	DWORD kind;
	PIO_RESOURCE io_c;
	unsigned char secondary;
	RES_DES prevResDes;
	bool found;
	BYTE *data;
	LOG_CONF logConf;
	RES_DES resDes;
	DWORD i;
	ULONG dataSize;
	ULONG status, problem;
	char hardwareID[1024];
	SP_DEVINFO_LIST_DETAIL_DATA listDetail;
	SP_DEVINFO_DATA devInfo_a;

	hDevInfo = SetupDiGetClassDevs(&GUID_DEVCLASS_HDC, NULL, NULL, DIGCF_PRESENT);
	if (hDevInfo == INVALID_HANDLE_VALUE)
		return 1;
	devInfo_a.cbSize = sizeof(SP_DEVINFO_DATA);
	secondary = 1;
	for (i = 0; SetupDiEnumDeviceInfo(hDevInfo, i, &devInfo_a); i++)
	{
		listDetail.cbSize = sizeof(SP_DEVINFO_LIST_DETAIL_DATA);
		status = 0;
		problem = 0;
		if (!SetupDiGetDeviceInfoListDetail(hDevInfo, &listDetail) &&
			CM_Get_DevNode_Status_Ex(&status, &problem, devInfo_a.DevInst, 0, NULL) != CR_SUCCESS)
			return 2;
		logConf = 0;
		found = false;
		if (!(status & DN_HAS_PROBLEM) && CM_Get_First_Log_Conf_Ex(&logConf, devInfo_a.DevInst, ALLOC_LOG_CONF, NULL) == CR_SUCCESS)
			found = true;
		if (!found && CM_Get_First_Log_Conf_Ex(&logConf, devInfo_a.DevInst, FORCED_LOG_CONF, NULL) == CR_SUCCESS)
			found = true;
		if (!found && (!(status & DN_HAS_PROBLEM) || problem != CM_PROB_HARDWARE_DISABLED) &&
			CM_Get_First_Log_Conf_Ex(&logConf, devInfo_a.DevInst, BOOT_LOG_CONF, NULL) == CR_SUCCESS)
			found = true;
		if (!found)
			continue;
		resDes = 0;
		prevResDes = logConf;
		kind = 0;
		while (CM_Get_Next_Res_Des_Ex(&resDes, prevResDes, ResType_IO, NULL, 0, NULL) == CR_SUCCESS)
		{
			if (prevResDes != logConf)
				CM_Free_Res_Des_Handle(prevResDes);
			prevResDes = resDes;
			if (CM_Get_Res_Des_Data_Size_Ex(&dataSize, resDes, 0, NULL) != CR_SUCCESS)
				continue;
			data = new BYTE[dataSize];
			if (!data)
				continue;
			if (CM_Get_Res_Des_Data_Ex(resDes, data, dataSize, 0, NULL) != CR_SUCCESS)
			{
				delete [] data;
				continue;
			}
			io_c = (PIO_RESOURCE)data;
			if (io_c->IO_Header.IOD_Alloc_End - io_c->IO_Header.IOD_Alloc_Base + 1 &&
				io_c->IO_Header.IOD_Alloc_Base + 7 == io_c->IO_Header.IOD_Alloc_End && count < max)
			{
				memset(hardwareID, 0, 1024);
				SetupDiGetDeviceRegistryProperty(hDevInfo, &devInfo_a, SPDRP_HARDWAREID, NULL, (PBYTE)hardwareID, 1024, NULL);
				_strlwr(hardwareID);
				if (((strstr(hardwareID, "nvidia") || strstr(hardwareID, "10de")) && strstr(hardwareID, "0065")) ||
						((strstr(hardwareID, "nvidia") || strstr(hardwareID, "10de")) && strstr(hardwareID, "0053")) ||
						((strstr(hardwareID, "intel") || strstr(hardwareID, "197b")) && strstr(hardwareID, "2363")) ||
						((strstr(hardwareID, "intel") || strstr(hardwareID, "8086")) && strstr(hardwareID, "2411")) ||
						((strstr(hardwareID, "intel") || strstr(hardwareID, "8086")) && strstr(hardwareID, "2421")) ||
						((strstr(hardwareID, "intel") || strstr(hardwareID, "8086")) && strstr(hardwareID, "244A")) ||
						((strstr(hardwareID, "intel") || strstr(hardwareID, "8086")) && strstr(hardwareID, "244B")) ||
						((strstr(hardwareID, "intel") || strstr(hardwareID, "8086")) && strstr(hardwareID, "245B")) ||
						((strstr(hardwareID, "intel") || strstr(hardwareID, "8086")) && strstr(hardwareID, "248A")) ||
						((strstr(hardwareID, "intel") || strstr(hardwareID, "8086")) && strstr(hardwareID, "248B")) ||
						((strstr(hardwareID, "intel") || strstr(hardwareID, "8086")) && strstr(hardwareID, "24CA")) ||
						((strstr(hardwareID, "intel") || strstr(hardwareID, "8086")) && strstr(hardwareID, "24CB")) ||
						((strstr(hardwareID, "intel") || strstr(hardwareID, "8086")) && strstr(hardwareID, "24DB")) ||
						((strstr(hardwareID, "intel") || strstr(hardwareID, "8086")) && strstr(hardwareID, "25A2")) ||
						((strstr(hardwareID, "intel") || strstr(hardwareID, "8086")) && strstr(hardwareID, "266F")) ||
						((strstr(hardwareID, "intel") || strstr(hardwareID, "8086")) && strstr(hardwareID, "269E")) ||
						((strstr(hardwareID, "intel") || strstr(hardwareID, "8086")) && strstr(hardwareID, "27DF")) ||
						((strstr(hardwareID, "intel") || strstr(hardwareID, "8086")) && strstr(hardwareID, "7010")) ||
						((strstr(hardwareID, "intel") || strstr(hardwareID, "8086")) && strstr(hardwareID, "7199")) ||
						((strstr(hardwareID, "intel") || strstr(hardwareID, "8086")) && strstr(hardwareID, "7111")) ||
						((strstr(hardwareID, "intel") || strstr(hardwareID, "8086")) && strstr(hardwareID, "7601")) ||
						((strstr(hardwareID, "intel") || strstr(hardwareID, "8086")) && strstr(hardwareID, "84CA")))
					kind = 0;
				else if (((strstr(hardwareID, "nvidia") || strstr(hardwareID, "10de")) && strstr(hardwareID, "0054")) ||
						((strstr(hardwareID, "nvidia") || strstr(hardwareID, "10de")) && strstr(hardwareID, "0055")) ||
						((strstr(hardwareID, "nvidia") || strstr(hardwareID, "10de")) && strstr(hardwareID, "008E")) ||
						((strstr(hardwareID, "nvidia") || strstr(hardwareID, "10de")) && strstr(hardwareID, "00E3")) ||
						((strstr(hardwareID, "nvidia") || strstr(hardwareID, "10de")) && strstr(hardwareID, "00EE")) ||
						((strstr(hardwareID, "nvidia") || strstr(hardwareID, "10de")) && strstr(hardwareID, "0036")) ||
						((strstr(hardwareID, "nvidia") || strstr(hardwareID, "10de")) && strstr(hardwareID, "003E")) ||
						((strstr(hardwareID, "nvidia") || strstr(hardwareID, "10de")) && strstr(hardwareID, "0266")) ||
						((strstr(hardwareID, "nvidia") || strstr(hardwareID, "10de")) && strstr(hardwareID, "0267")) ||
						((strstr(hardwareID, "nvidia") || strstr(hardwareID, "10de")) && strstr(hardwareID, "037E")) ||
						((strstr(hardwareID, "nvidia") || strstr(hardwareID, "10de")) && strstr(hardwareID, "037F")) ||
						((strstr(hardwareID, "nvidia") || strstr(hardwareID, "10de")) && strstr(hardwareID, "03E7")) ||
						((strstr(hardwareID, "nvidia") || strstr(hardwareID, "10de")) && strstr(hardwareID, "03F6")) ||
						((strstr(hardwareID, "nvidia") || strstr(hardwareID, "10de")) && strstr(hardwareID, "03F7")) ||
						((strstr(hardwareID, "intel") || strstr(hardwareID, "8086")) && strstr(hardwareID, "24D1")) ||
						((strstr(hardwareID, "intel") || strstr(hardwareID, "8086")) && strstr(hardwareID, "25A3")) ||
						((strstr(hardwareID, "intel") || strstr(hardwareID, "8086")) && strstr(hardwareID, "25B0")) ||
						((strstr(hardwareID, "intel") || strstr(hardwareID, "8086")) && strstr(hardwareID, "2651")) ||
						((strstr(hardwareID, "intel") || strstr(hardwareID, "8086")) && strstr(hardwareID, "2652")) ||
						((strstr(hardwareID, "intel") || strstr(hardwareID, "8086")) && strstr(hardwareID, "2653")) ||
						((strstr(hardwareID, "intel") || strstr(hardwareID, "8086")) && strstr(hardwareID, "2680")) ||
						((strstr(hardwareID, "intel") || strstr(hardwareID, "8086")) && strstr(hardwareID, "27C0")) ||
						((strstr(hardwareID, "intel") || strstr(hardwareID, "8086")) && strstr(hardwareID, "27C4")) ||
						((strstr(hardwareID, "intel") || strstr(hardwareID, "8086")) && strstr(hardwareID, "2820")) ||
						((strstr(hardwareID, "intel") || strstr(hardwareID, "8086")) && strstr(hardwareID, "2825")) ||
						((strstr(hardwareID, "intel") || strstr(hardwareID, "8086")) && strstr(hardwareID, "2828")) ||
						((strstr(hardwareID, "intel") || strstr(hardwareID, "8086")) && strstr(hardwareID, "2920")) ||
						((strstr(hardwareID, "intel") || strstr(hardwareID, "8086")) && strstr(hardwareID, "2921")) ||
						((strstr(hardwareID, "intel") || strstr(hardwareID, "8086")) && strstr(hardwareID, "2926")) ||
						((strstr(hardwareID, "intel") || strstr(hardwareID, "8086")) && strstr(hardwareID, "2928")) ||
						((strstr(hardwareID, "intel") || strstr(hardwareID, "8086")) && strstr(hardwareID, "292D")) ||
						((strstr(hardwareID, "intel") || strstr(hardwareID, "8086")) && strstr(hardwareID, "292E")))
					kind = 1;
				else
					kind = 2;
				if (io_c->IO_Header.IOD_Alloc_Base == 0x1F0)
				{
					if (kind == 0 || kind == 2)
					{
						channels[count].port = 0x1F0;
						channels[count].portType = 0;
						channels[count].secondary = 0;
						channels[count].drive = 0xA0;
						memset(hardwareID, 0, 1024);
						SetupDiGetDeviceRegistryProperty(hDevInfo, &devInfo_a, SPDRP_DEVICEDESC, NULL, (PBYTE)channels[count].description, 1024, NULL);
						count++;
						channels[count].port = 0x1F0;
						channels[count].portType = 0;
						channels[count].secondary = 0;
						channels[count].drive = 0xB0;
						memset(hardwareID, 0, 1024);
						SetupDiGetDeviceRegistryProperty(hDevInfo, &devInfo_a, SPDRP_DEVICEDESC, NULL, (PBYTE)channels[count].description, 1024, NULL);
						count++;
					}
					else if (kind == 1)
					{
						channels[count].port = 0x1F0;
						channels[count].portType = 1;
						channels[count].secondary = 0;
						channels[count].drive = 0xA0;
						memset(hardwareID, 0, 1024);
						SetupDiGetDeviceRegistryProperty(hDevInfo, &devInfo_a, SPDRP_DEVICEDESC, NULL, (PBYTE)channels[count].description, 1024, NULL);
						count++;
					}
				}
				else if (io_c->IO_Header.IOD_Alloc_Base == 0x170)
				{
					if (kind == 0 || kind == 2)
					{
						channels[count].port = 0x170;
						channels[count].portType = 0;
						channels[count].secondary = 1;
						channels[count].drive = 0xA0;
						memset(hardwareID, 0, 1024);
						SetupDiGetDeviceRegistryProperty(hDevInfo, &devInfo_a, SPDRP_DEVICEDESC, NULL, (PBYTE)channels[count].description, 1024, NULL);
						count++;
						channels[count].port = 0x170;
						channels[count].portType = 0;
						channels[count].secondary = 1;
						channels[count].drive = 0xB0;
						memset(hardwareID, 0, 1024);
						SetupDiGetDeviceRegistryProperty(hDevInfo, &devInfo_a, SPDRP_DEVICEDESC, NULL, (PBYTE)channels[count].description, 1024, NULL);
						count++;
					}
					else if (kind == 1)
					{
						channels[count].port = 0x170;
						channels[count].portType = 1;
						channels[count].secondary = 1;
						channels[count].drive = 0xA0;
						memset(hardwareID, 0, 1024);
						SetupDiGetDeviceRegistryProperty(hDevInfo, &devInfo_a, SPDRP_DEVICEDESC, NULL, (PBYTE)channels[count].description, 1024, NULL);
						count++;
					}
				}
				else if (kind == 1 || kind == 2)
				{
					channels[count].port = io_c->IO_Header.IOD_Alloc_Base;
					channels[count].portType = 1;
					if (secondary == 1)
					{
						channels[count].secondary = 0;
						secondary = 0;
					}
					else
					{
						channels[count].secondary = 1;
						secondary = 1;
					}
					channels[count].drive = 0xA0;
					memset(hardwareID, 0, 1024);
					SetupDiGetDeviceRegistryProperty(hDevInfo, &devInfo_a, SPDRP_DEVICEDESC, NULL, (PBYTE)channels[count].description, 1024, NULL);
					count++;
				}
				else if (kind == 0)
				{
					channels[count].port = io_c->IO_Header.IOD_Alloc_Base;
					channels[count].portType = 0;
					if (secondary == 1)
						channels[count].secondary = 0;
					else
						channels[count].secondary = 1;
					channels[count].drive = 0xA0;
					memset(hardwareID, 0, 1024);
					SetupDiGetDeviceRegistryProperty(hDevInfo, &devInfo_a, SPDRP_DEVICEDESC, NULL, (PBYTE)channels[count].description, 1024, NULL);
					count++;
					channels[count].port = io_c->IO_Header.IOD_Alloc_Base;
					channels[count].portType = 0;
					if (secondary == 1)
					{
						channels[count].secondary = 0;
						secondary = 0;
					}
					else
					{
						channels[count].secondary = 1;
						secondary = 1;
					}
					channels[count].drive = 0xB0;
					memset(hardwareID, 0, 1024);
					SetupDiGetDeviceRegistryProperty(hDevInfo, &devInfo_a, SPDRP_DEVICEDESC, NULL, (PBYTE)channels[count].description, 1024, NULL);
					count++;
				}
			}
			delete [] data;
		}
		if (prevResDes != logConf)
			CM_Free_Res_Des_Handle(prevResDes);
		CM_Free_Log_Conf_Handle(logConf);
	}
	SetupDiDestroyDeviceInfoList(hDevInfo);
	return count;
}

// The VIA VT6421 SATA controller's channels (VEN_1106&DEV_3249, any class): its first four I/O ranges.
// Returns 3 when channels is full.
int FindVt6421Channels(AtaChannelInfo *channels, int count, unsigned short max)    // smethod_82
{
	HDEVINFO hDevInfo;
	int n;
	RES_DES prevResDes;
	bool found;
	BYTE *data;
	ULONG problem;
	char *buffer;
	PIO_RESOURCE io;
	LOG_CONF logConf;
	RES_DES resDes;
	DWORD i;
	ULONG dataSize;
	ULONG status;
	DWORD bufferSize;
	SP_DEVINFO_LIST_DETAIL_DATA listDetail;
	char hardwareID[1024];
	SP_DEVINFO_DATA devInfo;

	hDevInfo = SetupDiGetClassDevs(NULL, NULL, NULL, DIGCF_PRESENT | DIGCF_ALLCLASSES);
	if (hDevInfo == INVALID_HANDLE_VALUE)
		return 1;
	devInfo.cbSize = sizeof(SP_DEVINFO_DATA);
	for (i = 0; SetupDiEnumDeviceInfo(hDevInfo, i, &devInfo); i++)
	{
		buffer = NULL;
		bufferSize = 0;
		memset(hardwareID, 0, 1024);
		while (!SetupDiGetDeviceRegistryProperty(hDevInfo, &devInfo, SPDRP_HARDWAREID, NULL, (PBYTE)hardwareID, 1024, NULL))
		{
			if (GetLastError() == ERROR_INSUFFICIENT_BUFFER)
			{
				if (buffer)
					LocalFree(buffer);
				buffer = (char*)LocalAlloc(LPTR, bufferSize);
			}
			else
				break;
		}
		if (strstr(hardwareID, "VEN_1106") && strstr(hardwareID, "DEV_3249"))
		{
			listDetail.cbSize = sizeof(SP_DEVINFO_LIST_DETAIL_DATA);
			status = 0;
			problem = 0;
			if (!SetupDiGetDeviceInfoListDetail(hDevInfo, &listDetail) &&
				CM_Get_DevNode_Status_Ex(&status, &problem, devInfo.DevInst, 0, NULL) != CR_SUCCESS)
				return 2;
			logConf = 0;
			found = false;
			if (!(status & DN_HAS_PROBLEM) && CM_Get_First_Log_Conf_Ex(&logConf, devInfo.DevInst, ALLOC_LOG_CONF, NULL) == CR_SUCCESS)
				found = true;
			if (!found && CM_Get_First_Log_Conf_Ex(&logConf, devInfo.DevInst, FORCED_LOG_CONF, NULL) == CR_SUCCESS)
				found = true;
			if (!found && (!(status & DN_HAS_PROBLEM) || problem != CM_PROB_HARDWARE_DISABLED) &&
				CM_Get_First_Log_Conf_Ex(&logConf, devInfo.DevInst, BOOT_LOG_CONF, NULL) == CR_SUCCESS)
				found = true;
			if (!found)
				continue;
			resDes = 0;
			prevResDes = logConf;
			n = 0;
			CM_Get_DevNode_Status(&status, &problem, devInfo.DevInst, 0);
			while (CM_Get_Next_Res_Des_Ex(&resDes, prevResDes, ResType_IO, NULL, 0, NULL) == CR_SUCCESS)
			{
				if (prevResDes != logConf)
					CM_Free_Res_Des_Handle(prevResDes);
				prevResDes = resDes;
				if (CM_Get_Res_Des_Data_Size_Ex(&dataSize, resDes, 0, NULL) != CR_SUCCESS)
					continue;
				data = new BYTE[dataSize];
				if (!data)
					continue;
				if (CM_Get_Res_Des_Data_Ex(resDes, data, dataSize, 0, NULL) != CR_SUCCESS)
				{
					delete [] data;
					continue;
				}
				io = (PIO_RESOURCE)data;
				if (io->IO_Header.IOD_Alloc_End - io->IO_Header.IOD_Alloc_Base + 1 && count < max && n < 4)
				{
					channels[count].port = io->IO_Header.IOD_Alloc_Base;
					if (n == 0)
					{
						channels[count].portType = 1;
						channels[count].secondary = 0;
						channels[count].drive = 0xA0;
						channels[count].problem = problem;
						SetupDiGetDeviceRegistryProperty(hDevInfo, &devInfo, SPDRP_DEVICEDESC, NULL, (PBYTE)channels[count].description, 1024, NULL);
					}
					else if (n == 1)
					{
						channels[count].portType = 1;
						channels[count].secondary = 0;
						channels[count].drive = 0xA0;
						channels[count].problem = problem;
						SetupDiGetDeviceRegistryProperty(hDevInfo, &devInfo, SPDRP_DEVICEDESC, NULL, (PBYTE)channels[count].description, 1024, NULL);
					}
					else if (n == 2)
					{
						channels[count].portType = 0;
						channels[count].secondary = 0;
						channels[count].drive = 0xA0;
						channels[count].problem = problem;
						SetupDiGetDeviceRegistryProperty(hDevInfo, &devInfo, SPDRP_DEVICEDESC, NULL, (PBYTE)channels[count].description, 1024, NULL);
						count++;
						n++;
						if (count > max)
							return 3;
						channels[count].port = io->IO_Header.IOD_Alloc_Base;
						channels[count].portType = 0;
						channels[count].secondary = 0;
						channels[count].drive = 0xB0;
						channels[count].problem = problem;
						SetupDiGetDeviceRegistryProperty(hDevInfo, &devInfo, SPDRP_DEVICEDESC, NULL, (PBYTE)channels[count].description, 1024, NULL);
					}
					count++;
					n++;
				}
				delete [] data;
			}
			if (prevResDes != logConf)
				CM_Free_Res_Des_Handle(prevResDes);
			CM_Free_Log_Conf_Handle(logConf);
		}
		if (buffer)
			LocalFree(buffer);
	}
	SetupDiDestroyDeviceInfoList(hDevInfo);
	return count;
}

// The channels of VIA's other controllers (the IDs listed, any class): their first two I/O ranges.
int FindViaChannels(AtaChannelInfo *channels, int count, unsigned short max)       // smethod_83
{
	RES_DES prevResDes;
	BOOL found;
	HDEVINFO hDevInfo;
	BYTE *data;
	int n;
	LOG_CONF logConf;
	PIO_RESOURCE io;
	RES_DES resDes;
	DWORD i;
	ULONG dataSize;
	ULONG problem;
	ULONG status;
	SP_DEVINFO_LIST_DETAIL_DATA listDetail;
	char hardwareID[1024];
	SP_DEVINFO_DATA devInfo;

	hDevInfo = SetupDiGetClassDevs(NULL, NULL, NULL, DIGCF_PRESENT | DIGCF_ALLCLASSES);
	if (hDevInfo == INVALID_HANDLE_VALUE)
		return 1;
	devInfo.cbSize = sizeof(SP_DEVINFO_DATA);
	for (i = 0; SetupDiEnumDeviceInfo(hDevInfo, i, &devInfo); i++)
	{
		memset(hardwareID, 0, 1024);
		SetupDiGetDeviceRegistryProperty(hDevInfo, &devInfo, SPDRP_HARDWAREID, NULL, (PBYTE)hardwareID, 1024, NULL);
		_strlwr(hardwareID);
		if (((strstr(hardwareID, "via") || strstr(hardwareID, "1106")) && strstr(hardwareID, "5337")) ||
				((strstr(hardwareID, "via") || strstr(hardwareID, "1106")) && strstr(hardwareID, "0591")) ||
				((strstr(hardwareID, "via") || strstr(hardwareID, "1106")) && strstr(hardwareID, "3149")) ||
				((strstr(hardwareID, "via") || strstr(hardwareID, "1106")) && strstr(hardwareID, "5287")) ||
				((strstr(hardwareID, "via") || strstr(hardwareID, "1106")) && strstr(hardwareID, "5372")) ||
				((strstr(hardwareID, "via") || strstr(hardwareID, "1106")) && strstr(hardwareID, "7372")))
		{
			listDetail.cbSize = sizeof(SP_DEVINFO_LIST_DETAIL_DATA);
			status = 0;
			problem = 0;
			if (!SetupDiGetDeviceInfoListDetail(hDevInfo, &listDetail) &&
				CM_Get_DevNode_Status_Ex(&status, &problem, devInfo.DevInst, 0, NULL) != CR_SUCCESS)
				return 2;
			logConf = 0;
			found = FALSE;
			if (!(status & DN_HAS_PROBLEM) && CM_Get_First_Log_Conf_Ex(&logConf, devInfo.DevInst, ALLOC_LOG_CONF, NULL) == CR_SUCCESS)
				found = TRUE;
			if (!found && CM_Get_First_Log_Conf_Ex(&logConf, devInfo.DevInst, FORCED_LOG_CONF, NULL) == CR_SUCCESS)
				found = TRUE;
			if (!found && (!(status & DN_HAS_PROBLEM) || problem != CM_PROB_HARDWARE_DISABLED) &&
				CM_Get_First_Log_Conf_Ex(&logConf, devInfo.DevInst, BOOT_LOG_CONF, NULL) == CR_SUCCESS)
				found = TRUE;
			if (!found)
				continue;
			resDes = 0;
			prevResDes = logConf;
			CM_Get_DevNode_Status(&status, &problem, devInfo.DevInst, 0);
			n = 0;
			while (CM_Get_Next_Res_Des_Ex(&resDes, prevResDes, ResType_IO, NULL, 0, NULL) == CR_SUCCESS)
			{
				if (prevResDes != logConf)
					CM_Free_Res_Des_Handle(prevResDes);
				prevResDes = resDes;
				if (CM_Get_Res_Des_Data_Size_Ex(&dataSize, resDes, 0, NULL) != CR_SUCCESS)
					continue;
				data = new BYTE[dataSize];
				if (!data)
					continue;
				if (CM_Get_Res_Des_Data_Ex(resDes, data, dataSize, 0, NULL) != CR_SUCCESS)
				{
					delete [] data;
					continue;
				}
				io = (PIO_RESOURCE)data;
				if (io->IO_Header.IOD_Alloc_End - io->IO_Header.IOD_Alloc_Base + 1 && count < max && n < 2)
				{
					channels[count].port = io->IO_Header.IOD_Alloc_Base;
					if (n == 0 || n == 2)
					{
						channels[count].portType = 1;
						channels[count].secondary = 0;
						channels[count].drive = 0xA0;
						channels[count].problem = problem;
						SetupDiGetDeviceRegistryProperty(hDevInfo, &devInfo, SPDRP_DEVICEDESC, NULL, (PBYTE)channels[count].description, 1024, NULL);
					}
					count++;
					n++;
				}
				delete [] data;
			}
			if (prevResDes != logConf)
				CM_Free_Res_Des_Handle(prevResDes);
			CM_Free_Log_Conf_Handle(logConf);
		}
	}
	SetupDiDestroyDeviceInfoList(hDevInfo);
	return count;
}

// The SCSI adapters' channels (but not the VT6421's, nor those described as SCSI or Promise): every I/O
// range is a channel.
int FindScsiChannels(AtaChannelInfo *channels, int count, unsigned short max)      // smethod_84
{
	HDEVINFO hDevInfo;
	RES_DES prevResDes;
	bool found;
	BYTE *data;
	char *buffer;
	LOG_CONF logConf;
	PIO_RESOURCE io;
	RES_DES resDes;
	DWORD i;
	ULONG dataSize;
	ULONG status, problem;
	DWORD bufferSize;
	int n;
	SP_DEVINFO_LIST_DETAIL_DATA listDetail;
	char description[1024];
	char hardwareID[1024];
	SP_DEVINFO_DATA devInfo;

	hDevInfo = SetupDiGetClassDevs(&GUID_DEVCLASS_SCSIADAPTER, NULL, NULL, DIGCF_PRESENT);
	if (hDevInfo == INVALID_HANDLE_VALUE)
		return 1;
	devInfo.cbSize = sizeof(SP_DEVINFO_DATA);
	for (i = 0; SetupDiEnumDeviceInfo(hDevInfo, i, &devInfo); i++)
	{
		buffer = NULL;
		bufferSize = 0;
		memset(hardwareID, 0, 1024);
		memset(description, 0, 1024);
		while (!SetupDiGetDeviceRegistryProperty(hDevInfo, &devInfo, SPDRP_HARDWAREID, NULL, (PBYTE)hardwareID, 1024, NULL))
		{
			if (GetLastError() == ERROR_INSUFFICIENT_BUFFER)
			{
				if (buffer)
					LocalFree(buffer);
				buffer = (char*)LocalAlloc(LPTR, bufferSize);
			}
			else
				break;
		}
		if (!strstr(hardwareID, "VEN_1106") || !strstr(hardwareID, "DEV_3249"))
		{
			listDetail.cbSize = sizeof(SP_DEVINFO_LIST_DETAIL_DATA);
			status = 0;
			problem = 0;
			if (!SetupDiGetDeviceInfoListDetail(hDevInfo, &listDetail) &&
				CM_Get_DevNode_Status_Ex(&status, &problem, devInfo.DevInst, 0, NULL) != CR_SUCCESS)
				return 2;
			logConf = 0;
			found = false;
			if (!(status & DN_HAS_PROBLEM) && CM_Get_First_Log_Conf_Ex(&logConf, devInfo.DevInst, ALLOC_LOG_CONF, NULL) == CR_SUCCESS)
				found = true;
			if (!found && CM_Get_First_Log_Conf_Ex(&logConf, devInfo.DevInst, FORCED_LOG_CONF, NULL) == CR_SUCCESS)
				found = true;
			if (!found && (!(status & DN_HAS_PROBLEM) || problem != CM_PROB_HARDWARE_DISABLED) &&
				CM_Get_First_Log_Conf_Ex(&logConf, devInfo.DevInst, BOOT_LOG_CONF, NULL) == CR_SUCCESS)
				found = true;
			if (!found)
				continue;
			resDes = 0;
			prevResDes = logConf;
			n = 0;
			while (CM_Get_Next_Res_Des_Ex(&resDes, prevResDes, ResType_IO, NULL, 0, NULL) == CR_SUCCESS)
			{
				if (prevResDes != logConf)
					CM_Free_Res_Des_Handle(prevResDes);
				prevResDes = resDes;
				if (CM_Get_Res_Des_Data_Size_Ex(&dataSize, resDes, 0, NULL) != CR_SUCCESS)
					continue;
				data = new BYTE[dataSize];
				if (!data)
					continue;
				if (CM_Get_Res_Des_Data_Ex(resDes, data, dataSize, 0, NULL) != CR_SUCCESS)
				{
					delete [] data;
					continue;
				}
				SetupDiGetDeviceRegistryProperty(hDevInfo, &devInfo, SPDRP_DEVICEDESC, NULL, (PBYTE)description, 1024, NULL);
				if (!((strstr(description, "SCSI") != NULL) | (strstr(description, "Promise") != NULL)))
				{
					io = (PIO_RESOURCE)data;
					if (io->IO_Header.IOD_Alloc_End - io->IO_Header.IOD_Alloc_Base + 1)
					{
						channels[count].port = io->IO_Header.IOD_Alloc_Base;
						channels[count].portType = 1;
						channels[count].secondary = 0;
						channels[count].drive = 0xA0;
						SetupDiGetDeviceRegistryProperty(hDevInfo, &devInfo, SPDRP_DEVICEDESC, NULL, (PBYTE)channels[count].description, 1024, NULL);
						count++;
					}
				}
				delete [] data;
			}
			if (prevResDes != logConf)
				CM_Free_Res_Des_Handle(prevResDes);
			CM_Free_Log_Conf_Handle(logConf);
		}
		if (buffer)
			LocalFree(buffer);
	}
	SetupDiDestroyDeviceInfoList(hDevInfo);
	return count;
}

// Scans the PCI bus through the portio driver's configuration-space access (address to 0xCF8, data from
// 0xCFC) for ATA channels: three VIA SATA controllers by device ID, then any IDE controller (class 01/01),
// whose mode the table of known controllers (vendor and device ID, mode) gives: legacy ports 0x1F0/0x170
// for a channel in compatibility mode, else the I/O BARs. Fills channels[count...max] and returns the new
// count. The table is generated (setupdi_arrays.inc, JungleFlasher's data).
int FindPciAtaChannels(AtaChannelInfo* channels, int count, unsigned short max)  // smethod_85
{
#include "setupdi_arrays.inc"
	unsigned char cfg[40];
	unsigned int reg;
	unsigned int type;
	unsigned int found;
	unsigned int bars1, bars2, bars3;
	unsigned int port1, port2, port3;
	int bus, dev, func;
	int addr;
	int maxBus;

	memset(cfg, 0, 40);
	type = 0;
	found = 0;
	maxBus = LastPciBus();
	for (bus = 0; bus <= maxBus; bus++)
	{
		for (dev = 0; dev <= 31; dev++)
		{
			for (func = 0; func <= 7; func++)
			{
				memset(cfg, 0, 40);
				for (reg = 0; reg <= 36; reg += 4)
				{
					addr = (((((bus | 0xFFFF8000) * 32) | (unsigned short)dev) * 8 | (unsigned short)func) << 8) | (reg & 0xFFFFFFFC);
					OutPciAddress(addr);
					*(unsigned int*)(cfg + reg) = InPciData();
				}
				if (cfg[0] == 0xFF && cfg[1] == 0xFF)
					continue;
				if (cfg[3] == 0x32 && cfg[2] == 0x49)
				{
					bars1 = 0;
					if ((cfg[14] & 0x7F) == 0)
						bars1 = 6;
					if ((cfg[14] & 0x7F) == 1)
						bars1 = 1;
					for (reg = 0; reg < bars1; reg++)
					{
						if ((cfg[reg * 4 + 16] & 1) == 1)
						{
							port1 = 0;
							port1 = cfg[reg * 4 + 17] << 8;
							port1 += cfg[reg * 4 + 16] & 0xFC;
							if (reg == 0)
							{
								if (count > max)
									return count;
								channels[count].port = port1;
								channels[count].portType = 1;
								channels[count].secondary = 0;
								channels[count].drive = 0xA0;
								count++;
							}
							else if (reg == 1)
							{
								if (count > max)
									return count;
								channels[count].port = port1;
								channels[count].portType = 1;
								channels[count].secondary = 0;
								channels[count].drive = 0xA0;
								count++;
							}
							else if (reg == 2)
							{
								if (count > max)
									return count;
								channels[count].port = port1;
								channels[count].portType = 0;
								channels[count].secondary = 0;
								channels[count].drive = 0xA0;
								count++;
								if (count > max)
									return count;
								channels[count].port = port1;
								channels[count].portType = 0;
								channels[count].secondary = 0;
								channels[count].drive = 0xB0;
								count++;
							}
						}
					}
				}
				if ((cfg[3] == 0x05 && cfg[2] == 0x91) || (cfg[3] == 0x31 && cfg[2] == 0x49) || (cfg[3] == 0x52 && cfg[2] == 0x87))
				{
					bars2 = 0;
					if ((cfg[14] & 0x7F) == 0)
						bars2 = 6;
					if ((cfg[14] & 0x7F) == 1)
						bars2 = 1;
					for (reg = 0; reg < bars2; reg++)
					{
						if ((cfg[reg * 4 + 16] & 1) == 1)
						{
							port2 = 0;
							port2 = cfg[reg * 4 + 17] << 8;
							port2 += cfg[reg * 4 + 16] & 0xFC;
							if (reg == 0)
							{
								if (count > max)
									return count;
								channels[count].port = port2;
								channels[count].portType = 1;
								channels[count].secondary = 0;
								channels[count].drive = 0xA0;   // the release doesn't count this one
							}
							else if (reg == 2)
							{
								if (count > max)
									return count;
								channels[count].port = port2;
								channels[count].portType = 1;
								channels[count].secondary = 0;
								channels[count].drive = 0xA0;
								count++;
							}
						}
					}
				}
				if (cfg[11] == 1 && cfg[10] == 1)
				{
					for (reg = 0; reg < 3678; reg += 6)
					{
						if (cfg[0] == blk15[reg] && cfg[1] == blk15[reg + 1] && cfg[2] == blk15[reg + 2] && cfg[3] == blk15[reg + 3])
						{
							type = blk15[reg + 4];
							break;
						}
					}
					if (reg == 3678)
						type = 2;
					found = 1;
					if ((cfg[9] & 1) == 0)
					{
						if (type == 0 || type == 2)
						{
							if (count > max)
								return count;
							channels[count].portType = 1;
							channels[count].port = 0x1F0;
							channels[count].portType = 0;
							channels[count].secondary = 0;
							channels[count].drive = 0xA0;
							count++;
							if (count > max)
								return count;
							channels[count].port = 0x1F0;
							channels[count].portType = 0;
							channels[count].secondary = 0;
							channels[count].drive = 0xB0;
							count++;
							found = 0;
						}
						else if (type == 1)
						{
							if (count > max)
								return count;
							channels[count].port = 0x1F0;
							channels[count].portType = 1;
							channels[count].secondary = 0;
							channels[count].drive = 0xA0;
							count++;
							found = 0;
						}
					}
					if ((cfg[9] & 4) == 0)
					{
						if (type == 0 || type == 2)
						{
							if (count > max)
								return count;
							channels[count].port = 0x170;
							channels[count].portType = 0;
							channels[count].secondary = 1;
							channels[count].drive = 0xA0;
							count++;
							if (count > max)
								return count;
							channels[count].port = 0x170;
							channels[count].portType = 0;
							channels[count].secondary = 1;
							channels[count].drive = 0xB0;
							count++;
							found = 0;
						}
						else if (type == 1)
						{
							if (count > max)
								return count;
							channels[count].port = 0x170;
							channels[count].portType = 1;
							channels[count].secondary = 1;
							channels[count].drive = 0xA0;
							count++;
							found = 0;
						}
					}
					if (found == 1)
					{
						bars3 = 0;
						if ((cfg[14] & 0x7F) == 0)
							bars3 = 6;
						if ((cfg[14] & 0x7F) == 1)
							bars3 = 1;
						for (reg = 0; reg < bars3; reg++)
						{
							if (cfg[reg * 4 + 16] + cfg[reg * 4 + 17] + cfg[reg * 4 + 18] + cfg[reg * 4 + 19] == 0)
								break;
							if ((cfg[reg * 4 + 16] & 1) == 1)
							{
								port3 = 0;
								port3 = cfg[reg * 4 + 17] << 8;
								port3 += cfg[reg * 4 + 16] & 0xFC;
								if (reg == 0 && (type == 1 || type == 2))
								{
									if (count > max)
										return count;
									channels[count].port = port3;
									channels[count].portType = 1;
									channels[count].secondary = 0;
									channels[count].drive = 0xA0;
									count++;
								}
								else if (reg == 0 && type == 0)
								{
									if (count > max)
										return count;
									channels[count].port = port3;
									channels[count].portType = 0;
									channels[count].secondary = 0;
									channels[count].drive = 0xA0;
									count++;
									if (count > max)
										return count;
									channels[count].port = port3;
									channels[count].portType = 0;
									channels[count].secondary = 0;
									channels[count].drive = 0xB0;
									count++;
								}
								else if (reg == 2 && (type == 1 || type == 2))
								{
									if (count > max)
										return count;
									channels[count].port = port3;
									channels[count].portType = 1;
									channels[count].secondary = 1;
									channels[count].drive = 0xA0;
									count++;
								}
								else if (reg == 2 && type == 0)
								{
									if (count > max)
										return count;
									channels[count].port = port3;
									channels[count].portType = 0;
									channels[count].secondary = 1;
									channels[count].drive = 0xA0;
									count++;
									if (count > max)
										return count;
									channels[count].port = port3;
									channels[count].portType = 0;
									channels[count].secondary = 1;
									channels[count].drive = 0xB0;
									count++;
								}
							}
						}
					}
				}
			}
		}
	}
	return count;
}

// FindPciAtaChannels without its IDE class part: only the VIA SATA controllers found by device ID.
int FindPciSataChannels(AtaChannelInfo* channels, int count, unsigned short max) // smethod_86
{
	unsigned char cfg[40];
	unsigned int reg;
	unsigned int type;
	unsigned int found;
	unsigned int bars1, bars2;
	unsigned int port1, port2;
	int bus, dev, func;
	int addr;
	int maxBus;

	memset(cfg, 0, 40);
	type = 0;
	found = 0;
	maxBus = LastPciBus();
	for (bus = 0; bus <= maxBus; bus++)
	{
		for (dev = 0; dev <= 31; dev++)
		{
			for (func = 0; func <= 7; func++)
			{
				memset(cfg, 0, 40);
				for (reg = 0; reg <= 36; reg += 4)
				{
					addr = (((((bus | 0xFFFF8000) * 32) | (unsigned short)dev) * 8 | (unsigned short)func) << 8) | (reg & 0xFFFFFFFC);
					OutPciAddress(addr);
					*(unsigned int*)(cfg + reg) = InPciData();
				}
				if (cfg[0] == 0xFF && cfg[1] == 0xFF)
					continue;
				if (cfg[3] == 0x32 && cfg[2] == 0x49)
				{
					bars1 = 0;
					if ((cfg[14] & 0x7F) == 0)
						bars1 = 6;
					if ((cfg[14] & 0x7F) == 1)
						bars1 = 1;
					for (reg = 0; reg < bars1; reg++)
					{
						if ((cfg[reg * 4 + 16] & 1) == 1)
						{
							port1 = 0;
							port1 = cfg[reg * 4 + 17] << 8;
							port1 += cfg[reg * 4 + 16] & 0xFC;
							if (reg == 0)
							{
								if (count > max)
									return count;
								channels[count].port = port1;
								channels[count].portType = 1;
								channels[count].secondary = 0;
								channels[count].drive = 0xA0;
								count++;
							}
							else if (reg == 1)
							{
								if (count > max)
									return count;
								channels[count].port = port1;
								channels[count].portType = 1;
								channels[count].secondary = 0;
								channels[count].drive = 0xA0;
								count++;
							}
							else if (reg == 2)
							{
								if (count > max)
									return count;
								channels[count].port = port1;
								channels[count].portType = 0;
								channels[count].secondary = 0;
								channels[count].drive = 0xA0;
								count++;
								if (count > max)
									return count;
								channels[count].port = port1;
								channels[count].portType = 0;
								channels[count].secondary = 0;
								channels[count].drive = 0xB0;
								count++;
							}
						}
					}
				}
				if ((cfg[3] == 0x05 && cfg[2] == 0x91) || (cfg[3] == 0x31 && cfg[2] == 0x49) || (cfg[3] == 0x52 && cfg[2] == 0x87))
				{
					bars2 = 0;
					if ((cfg[14] & 0x7F) == 0)
						bars2 = 6;
					if ((cfg[14] & 0x7F) == 1)
						bars2 = 1;
					for (reg = 0; reg < bars2; reg++)
					{
						if ((cfg[reg * 4 + 16] & 1) == 1)
						{
							port2 = 0;
							port2 = cfg[reg * 4 + 17] << 8;
							port2 += cfg[reg * 4 + 16] & 0xFC;
							if (reg == 0)
							{
								if (count > max)
									return count;
								channels[count].port = port2;
								channels[count].portType = 1;
								channels[count].secondary = 0;
								channels[count].drive = 0xA0;   // the release doesn't count this one
							}
							else if (reg == 2)
							{
								if (count > max)
									return count;
								channels[count].port = port2;
								channels[count].portType = 1;
								channels[count].secondary = 0;
								channels[count].drive = 0xA0;
								count++;
							}
						}
					}
				}
			}
		}
	}
	return count;
}

// The WinfordIO driver's device: its CM problem number (0: running); 1 if the class isn't installed or has
// no device list, 2 if it has no device.
int GetWinfordIoProblem()                                                       // smethod_87
{
	DWORD i;
	HDEVINFO hDevInfo;
	DWORD found;
	ULONG problem;
	DWORD *requiredSize;
	const char *className;
	int guidListSize;
	SP_DEVINFO_LIST_DETAIL_DATA listDetail;
	int unused;
	ULONG status;
	SP_DEVINFO_DATA devInfo;
	GUID guid;

	guidListSize = 1;
	className = "WinfordIO";
	requiredSize = NULL;
	SetupDiClassGuidsFromName(className, &guid, guidListSize, requiredSize);
	if (guid == GUID_NULL)
		return 1;
	hDevInfo = SetupDiGetClassDevs(&guid, NULL, NULL, DIGCF_PRESENT);
	if (hDevInfo == INVALID_HANDLE_VALUE)
		return 1;
	devInfo.cbSize = sizeof(SP_DEVINFO_DATA);
	i = 0;
	status = 0;
	problem = 0;
	found = SetupDiEnumDeviceInfo(hDevInfo, i, &devInfo);
	if (!found)
	{
		SetupDiDestroyDeviceInfoList(hDevInfo);
		return 2;
	}
	for (i = 0; i < found; i++)
	{
		unused = 0;
		listDetail.cbSize = sizeof(SP_DEVINFO_LIST_DETAIL_DATA);
		SetupDiGetDeviceInfoListDetail(hDevInfo, &listDetail);
		CM_Get_DevNode_Status(&status, &problem, devInfo.DevInst, 0);
	}
	SetupDiDestroyDeviceInfoList(hDevInfo);
	return problem;
}
