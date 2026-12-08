// JungleFlasher's portio kernel driver: installing and removing it, and its port I/O IOCTLs (reference:
// <Module>::smethod_132 to 141 and 146 to 158; 142 to 145 are crypto.cpp's, between them in method order).
// A stub (its body calls PilotStub()) has the reference's signature and is replaced by the function
// when it is written; reference names (smethod_N) until then, paired by name (src/pairs.txt).

#include <windows.h>
#include <string.h>
#include "structs.h"

#using <mscorlib.dll>

#pragma comment(lib, "advapi32.lib")

void PilotStub();

int smethod_132(void* pVoid_0, int int_43)
{
	PilotStub();
	return 0;
}

int PortioReadByte(HANDLE h, unsigned char* data)               // smethod_133
{
	int ok;
	DWORD bytes;
	ok = DeviceIoControl(h, 0x222060, NULL, 0, data, 1, &bytes, NULL);
	return ok;
}

int smethod_134(void* pVoid_0, unsigned char byte_0)
{
	PilotStub();
	return 0;
}

int smethod_135(void* pVoid_0, int int_43)
{
	PilotStub();
	return 0;
}

int smethod_136(void* pVoid_0, unsigned char* pByte_0)
{
	PilotStub();
	return 0;
}

int smethod_137(void* pVoid_0, unsigned char byte_0)
{
	PilotStub();
	return 0;
}

int smethod_138(void* pVoid_0, unsigned char byte_0)
{
	PilotStub();
	return 0;
}

int smethod_139(void* pVoid_0, unsigned char* pByte_0)
{
	PilotStub();
	return 0;
}

int smethod_140(void* pVoid_0, unsigned short* pUshort_0)
{
	PilotStub();
	return 0;
}

int smethod_141(void* pVoid_0, unsigned short ushort_0)
{
	PilotStub();
	return 0;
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

int smethod_148(char* pSbyte_0)
{
	PilotStub();
	return 0;
}

int OpenPortio(HANDLE& h)                                       // smethod_149
{
	h = CreateFileA("\\\\.\\portio", GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if (h == INVALID_HANDLE_VALUE)
		return 1;
	return 0;
}

int smethod_150(void* pVoid_0)
{
	PilotStub();
	return 0;
}

unsigned char smethod_151(unsigned short ushort_0)
{
	PilotStub();
	return 0;
}

unsigned short smethod_152(unsigned short ushort_0)
{
	PilotStub();
	return 0;
}

unsigned int smethod_153()
{
	PilotStub();
	return 0;
}

void smethod_154(unsigned short ushort_0, unsigned char byte_0)
{
	PilotStub();
}

void smethod_155(unsigned short ushort_0, unsigned short ushort_1)
{
	PilotStub();
}

void smethod_156(unsigned int uint_2)
{
	PilotStub();
}

unsigned int smethod_157()
{
	PilotStub();
	return 0;
}

void smethod_158(GStruct121* pGstruct121_0, short short_0)
{
	PilotStub();
}
