// The translation unit for Form1.h (the class is defined in the header, as the designer does), with
// JungleFlasher's entry point, WinMain, as the VS .NET 2003 Windows Forms template has it.

#include "Form1.h"

#pragma comment(lib, "gdi32.lib")              // CreateDC, GetDeviceCaps (method_11)

GStruct86 channels[20];                         // struct38_0
GStruct90* slotInfo[3];                         // struct123_0
GStruct90 slots[3];                             // struct121_0
HHOOK hForm1Hook;                                // pGstruct14_10
HHOOK hKeyCRHook;                                // pGstruct14_11: KeyCR's (KeyCR.cpp)
HHOOK hKeyHook;                                  // pGstruct14_9
unsigned char uploadBufScsi[392];               // struct119_1
unsigned char uploadBufAta[392];                // struct119_0
unsigned char uploadChunk[2048];                // struct120_0
unsigned char uploadChunkAta[2048];             // struct120_1

// Form1's initialized data (the GDR3120L code blobs and RAM pokes), generated from the reference as it is
// JungleFlasher's data: work/src_gen/form1_data.inc, git-ignored (README, "The XP VM").
#include "../work/src_gen/form1_data.inc"

namespace JungleFlasher
{
	using namespace System;

	// A named mutex: method_0 is true when another instance holds it. The destructor compiles to Finalize,
	// and the compiler adds __dtor (the reference's method_1: GC::SuppressFinalize, then Finalize).
	__gc class Class0
	{
	private:
		System::Threading::Mutex* mutex_0;

	public:
		Class0(String* name)
		{
			mutex_0 = new System::Threading::Mutex(false, name);
		}

		~Class0()
		{
			try
			{
				mutex_0->ReleaseMutex();
			}
			catch (Exception* e)
			{
				e = 0;
			}
		}

		bool method_0()
		{
			return !mutex_0->WaitOne(10, true);
		}
	};
}

using namespace JungleFlasher;

// Only one JungleFlasher runs: a second instance hands its command line (a file to load into the Source or
// Target buffer, or into the key database, from the Explorer verbs method_12 registers) to the first one's
// hidden "EasyToFind..." text boxes with WM_SETTEXT, brings it to the front and exits.
int APIENTRY WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)   // smethod_89
{
	Class0* mutex = new Class0("{94374E65-3574-4fde-ABBD-4E943E70E8E8}");
	if (mutex->method_0())
	{
		HWND hwnd = FindWindow(NULL, "JungleFlasher 0.1.96 Beta");
		if (!hwnd)
		{
			hwnd = FindWindow("WindowsForms10.Window.8.app4", NULL);
			if (!hwnd)
				hwnd = FindWindow("WindowsForms10.Window.8.app.0.378734a", NULL);
		}
		HWND hSource = FindWindowEx(hwnd, NULL, NULL, "EasyToFindSource");
		HWND hTarget = FindWindowEx(hwnd, NULL, NULL, "EasyToFindTarget");
		HWND hUpdate = FindWindowEx(hwnd, NULL, NULL, "EasyToFindUpdate");
		String* args[] = Environment::GetCommandLineArgs();
		if (args->Length == 3)
		{
			LPARAM path = (LPARAM)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(args[1]);
			if (String::Compare(args[2], S"Source") == 0)
				SendMessage(hSource, WM_SETTEXT, 0, path);
			else if (String::Compare(args[2], S"Target") == 0)
				SendMessage(hTarget, WM_SETTEXT, 0, path);
			else if (String::Compare(args[2], S"DBupdate") == 0)
				SendMessage(hUpdate, WM_SETTEXT, 0, path);
		}
		else if (args->Length == 2)
		{
			LPARAM path = (LPARAM)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(args[1]);
			SendMessage(hSource, WM_SETTEXT, 0, path);
		}
		ShowWindow(hwnd, SW_RESTORE);
		return 0;
	}
	System::Threading::Thread::CurrentThread->ApartmentState = System::Threading::ApartmentState::STA;
	Application::Run(new Form1());
	return 0;
}
