// JungleFlasher's entry point, WinMain (reference: <Module>::smethod_89), and the named mutex it uses to keep
// one instance running (ns0.Class0).

#include <windows.h>
#undef GetObject
#undef MessageBox

#using <mscorlib.dll>
#using <System.dll>
#using <System.Windows.Forms.dll>

// The body of a stub: a method written only so that the code around it compiles (a delegate's target, a
// callee, a method not written yet). tools\match_il.py recognizes the call and doesn't compare the stub.
void PilotStub()
{
}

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

int APIENTRY WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)   // smethod_89
{
	PilotStub();
	return 0;
}
