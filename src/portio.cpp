// JungleFlasher's two kernel drivers (reference: <Module>::smethod_132 to 141 and 146 to 158; 142 to 145 are
// crypto.cpp's, between them in method order):
//
// * portio (\\.\portio), which JungleFlasher installs as a service from its embedded portio32/64.sys and
//   talks to through IOCTLs 0x222000 to 0x2220FF on a handle the caller keeps (smethod_132 to 150);
// * a generic port I/O driver like the DDK's genport sample (device type 40000, IOCTLs 0x9C40xxxx), whose
//   handle is in a global (smethod_151 to 156): the ATA registers of a drive on a PC's own controller,
//   and PCI configuration space through ports 0xCF8/0xCFC (smethod_157 and setupdi.cpp's PCI scan).
//
// The portio IOCTLs' meanings aren't known yet; those functions are named after their IOCTL code.

#include <windows.h>
#include <string.h>
#include "structs.h"

#using <mscorlib.dll>

#pragma comment(lib, "advapi32.lib")

// The input of the port I/O driver's write IOCTLs (ns0.GStruct120), as in the DDK's genport sample.
struct PORT_WRITE_INPUT
{
	ULONG PortNumber;
	union
	{
		ULONG LongData;
		short ShortData;
		char CharData;
	};
};

GStruct101 portDriver;                                          // gstruct101_0: +4 its handle

int PortioWrite50(HANDLE h, int value)                          // smethod_132: IOCTL 0x222050, 1 byte
{
	int ok;
	DWORD bytes;
	ok = DeviceIoControl(h, 0x222050, &value, 1, NULL, 0, &bytes, NULL);
	return ok;
}

int PortioReadByte(HANDLE h, unsigned char* data)               // smethod_133
{
	int ok;
	DWORD bytes;
	ok = DeviceIoControl(h, 0x222060, NULL, 0, data, 1, &bytes, NULL);
	return ok;
}

int PortioWrite58(HANDLE h, unsigned char value)                // smethod_134: IOCTL 0x222058
{
	int ok;
	DWORD bytes;
	ok = DeviceIoControl(h, 0x222058, &value, 1, NULL, 0, &bytes, NULL);
	return ok;
}

int PortioWrite54(HANDLE h, int value)                          // smethod_135: IOCTL 0x222054, 1 byte
{
	int ok;
	DWORD bytes;
	ok = DeviceIoControl(h, 0x222054, &value, 1, NULL, 0, &bytes, NULL);
	return ok;
}

int PortioRead64(HANDLE h, unsigned char* data)                 // smethod_136: IOCTL 0x222064
{
	int ok;
	DWORD bytes;
	ok = DeviceIoControl(h, 0x222064, NULL, 0, data, 1, &bytes, NULL);
	return ok;
}

int PortioWrite5C(HANDLE h, unsigned char value)                // smethod_137: IOCTL 0x22205C
{
	int ok;
	DWORD bytes;
	ok = DeviceIoControl(h, 0x22205C, &value, 1, NULL, 0, &bytes, NULL);
	return ok;
}

int PortioWrite0C(HANDLE h, unsigned char value)                // smethod_138: IOCTL 0x22200C, {13, value}
{
	int ok;
	DWORD bytes;
	unsigned short buffer[2];
	buffer[0] = 0;
	buffer[1] = 0;
	buffer[0] = 13;
	buffer[1] = value;
	ok = DeviceIoControl(h, 0x22200C, buffer, 4, NULL, 0, &bytes, NULL);
	return ok;
}

int PortioQuery98(HANDLE h, unsigned char* data)                // smethod_139: IOCTL 0x222098, {0x8D} in and out
{
	int ok;
	DWORD bytes;
	unsigned short buffer[2];
	buffer[0] = 0;
	buffer[1] = 0;
	buffer[0] = 0x8D;
	ok = DeviceIoControl(h, 0x222098, buffer, 4, buffer, 4, &bytes, NULL);
	if (ok)
		*data = buffer[0];
	return ok;
}

int PortioReadWord90(HANDLE h, unsigned short* data)            // smethod_140: IOCTL 0x222090
{
	int ok;
	unsigned short value;
	DWORD bytes;
	ok = DeviceIoControl(h, 0x222090, NULL, 0, &value, 2, &bytes, NULL);
	if (ok)
		*data = value;
	return ok;
}

int PortioWriteWord8C(HANDLE h, unsigned short data)            // smethod_141: IOCTL 0x22208C
{
	int ok;
	DWORD bytes;
	unsigned short value = data;
	ok = DeviceIoControl(h, 0x22208C, &value, 2, NULL, 0, &bytes, NULL);
	return ok;
}

int GetExeFolder(char* path)                                    // smethod_146
{
	char* p;
	memset(path, 0, MAX_PATH);
	if (GetModuleFileNameA(NULL, path, MAX_PATH) == 0)
		return 1;
	p = strrchr(path, '\\');
	*p = 0;
	return 0;
}

int InstallDriver(char* path, char* name)                       // smethod_147
{
	SC_HANDLE service;
	SC_HANDLE manager;
	manager = OpenSCManagerA(NULL, SERVICES_ACTIVE_DATABASEA, SC_MANAGER_ALL_ACCESS);
	if (!manager)
		return 1;
	service = CreateServiceA(manager, name, name, SERVICE_ALL_ACCESS, SERVICE_KERNEL_DRIVER, SERVICE_DEMAND_START,
	                         SERVICE_ERROR_NORMAL, path, NULL, NULL, NULL, NULL, NULL);
	CloseServiceHandle(manager);
	if (!service)
		return 2;
	if (!StartServiceA(service, 0, NULL))
	{
		CloseServiceHandle(service);
		return 3;
	}
	CloseServiceHandle(service);
	return 0;
}

int RemoveDriver(char* name)                                    // smethod_148
{
	SC_HANDLE service;
	SC_HANDLE manager;
	SERVICE_STATUS status;
	manager = OpenSCManagerA(NULL, SERVICES_ACTIVE_DATABASEA, SC_MANAGER_ALL_ACCESS);
	if (!manager)
		return 1;
	service = OpenServiceA(manager, name, SERVICE_ALL_ACCESS);
	CloseServiceHandle(manager);
	if (!service)
		return 2;
	ControlService(service, SERVICE_CONTROL_STOP, &status);
	if (!DeleteService(service))
	{
		CloseServiceHandle(service);
		return 3;
	}
	CloseServiceHandle(service);
	return 0;
}

int OpenPortio(HANDLE& h)                                       // smethod_149
{
	h = CreateFileA("\\\\.\\portio", GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if (h == INVALID_HANDLE_VALUE)
		return 1;
	return 0;
}

int ClosePortio(HANDLE h)                                       // smethod_150
{
	CloseHandle(h);
	return 0;
}

// The port I/O driver. The reads pass the port as a 4-byte input, from a 2-byte parameter.
unsigned char InPortByte(unsigned short port)                   // smethod_151
{
	unsigned char value = 0;
	int ok;
	DWORD bytes;
	ok = DeviceIoControl(portDriver.handle, 0x9C406400, &port, 4, &value, 1, &bytes, NULL);
	return value;
}

unsigned short InPortWord(unsigned short port)                  // smethod_152
{
	unsigned short value = 0;
	int ok;
	DWORD bytes;
	ok = DeviceIoControl(portDriver.handle, 0x9C406404, &port, 4, &value, 2, &bytes, NULL);
	return value;
}

unsigned int InPciData()                                        // smethod_153: the dword at port 0xCFC
{
	unsigned int value = 0;
	int ok;
	DWORD bytes;
	unsigned int port = 0xCFC;
	ok = DeviceIoControl(portDriver.handle, 0x9C406408, &port, 4, &value, 4, &bytes, NULL);
	return value;
}

void OutPortByte(unsigned short port, unsigned char value)      // smethod_154
{
	int ok;
	DWORD bytes;
	PORT_WRITE_INPUT input;
	input.PortNumber = port;
	input.CharData = value;
	ok = DeviceIoControl(portDriver.handle, 0x9C402440, &input, 5, NULL, 0, &bytes, NULL);
}

void OutPortWord(unsigned short port, unsigned short value)     // smethod_155
{
	int ok;
	DWORD bytes;
	PORT_WRITE_INPUT input;
	input.PortNumber = port;
	input.ShortData = value;
	ok = DeviceIoControl(portDriver.handle, 0x9C402444, &input, 6, NULL, 0, &bytes, NULL);
}

void OutPciAddress(unsigned int address)                        // smethod_156: the dword at port 0xCF8
{
	unsigned short port = 0xCF8;
	int ok;
	DWORD bytes;
	PORT_WRITE_INPUT input;
	input.PortNumber = port;
	input.LongData = address;
	ok = DeviceIoControl(portDriver.handle, 0x9C402448, &input, 8, NULL, 0, &bytes, NULL);
}

// The number of the last PCI bus with a device on it (0xFF if none answers).
unsigned int LastPciBus()                                       // smethod_157
{
	unsigned int bus;
	unsigned int func;
	unsigned int dev;
	unsigned int last;
	unsigned int id;

	bus = 0;
	last = 0xFF;
	for (bus = 0; bus < 0xFF; bus++)
	{
		for (dev = 0; dev < 31; dev++)
		{
			for (func = 0; func < 8; func++)
			{
				OutPciAddress((((bus | 0xFFFF8000) * 32 | (unsigned short)dev) * 8 | (unsigned short)func) << 8);
				id = InPciData();
				if ((unsigned short)id != 0xFFFF)
					last = bus;
			}
		}
	}
	return last;
}

// The ports of an ATA channel's command block registers, from its base port.
void SetAtaPorts(GStruct121* regs, short base)                  // smethod_158
{
	regs->data = base;
	regs->features = base + 1;
	regs->error = base + 1;
	regs->count = base + 2;
	regs->lbaLow = base + 3;
	regs->lbaMid = base + 4;
	regs->lbaHigh = base + 5;
	regs->device = base + 6;
	regs->command = base + 7;
	regs->status = base + 7;
}
