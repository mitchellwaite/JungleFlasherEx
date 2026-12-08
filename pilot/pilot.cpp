// VS .NET 2003 pilot (docs/PLAN.md phase 3): a few JungleFlasher functions written as MC++ source, compiled
// with cl 13.10.3077 in the XP VM (pilot\build.cmd), and compared with the reference's IL by
// tools\match_il.py using pilot\pairs.txt. Names here are ours; the comparison is structural.

#include <windows.h>
#include <mmsystem.h>
#include <string.h>
#undef GetObject
#undef MessageBox

#using <mscorlib.dll>
#using <System.dll>
#using <System.Data.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>
#using <System.Xml.dll>

#pragma comment(lib, "winmm.lib")
#pragma comment(lib, "advapi32.lib")

#include "Job_history.h"

// The body of a stub: a method written only so that the code around it compiles (a delegate's target, a
// callee). tools\match_il.py recognizes the call and doesn't compare the stub.
void PilotStub()
{
}

// ---- USB block transfers (reference: <Module>::smethod_4, 5): a second copy of usbdev.cpp's block
// read, and the block write that does copy its data.

int UsbTransfer(char *out, int outLen, char *in, int inLen);   // usbdev.cpp

void UsbReadBlock2(unsigned char *data, unsigned char length)   // smethod_4
{
	char out[64] = {0};
	char in[64] = {0};
	int outLen = 2;
	int inLen = length;

	out[0] = 0x40;
	out[1] = length;
	if (UsbTransfer(out, outLen, in, inLen) == 1)
		memcpy(data, in, length);
}

void UsbWriteBlock(unsigned char *data, unsigned char length)   // smethod_5
{
	char out[64] = {0};
	char in[64] = {0};
	int outLen = length + 2;
	int inLen = 2;
	int ok;

	out[0] = 0x41;
	out[1] = length;
	memcpy(&out[2], data, length);
	if (UsbTransfer(out, outLen, in, inLen) == 1 && inLen == 2)
		ok = 1;
}

// ---- portio driver helpers (reference: <Module>::smethod_6, 133, 146, 147, 149)

int GetTime()                                                   // smethod_6
{
	DWORD t = timeGetTime();
	return t;
}

int PortioReadByte(HANDLE h, unsigned char* data)               // smethod_133
{
	int ok;
	DWORD bytes;
	ok = DeviceIoControl(h, 0x222060, NULL, 0, data, 1, &bytes, NULL);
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

int OpenPortio(HANDLE& h)                                       // smethod_149
{
	h = CreateFileA("\\\\.\\portio", GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if (h == INVALID_HANDLE_VALUE)
		return 1;
	return 0;
}

int APIENTRY WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
	Application::Run(new JungleFlasher::Job_history());
	return 0;
}
