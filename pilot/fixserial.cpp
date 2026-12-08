// Pilot: a native callback and managed catch blocks, from JungleFlasher's FixSerial form.
//
// The click handlers (ns0.FixSerial::pictureBox1_Click/2_Click) pass &CBTProc (pilot/cbtproc.cpp) to
// SetWindowsHookExA, which compiles to a load of this translation unit's __unep pointer global (the
// thunk native code calls), and show the error inside a managed catch block. As in the release, they
// install the hook into a different HHOOK from the one CBTProc unhooks.

#include <windows.h>
#undef GetObject
#undef MessageBox

#using <mscorlib.dll>
#using <System.dll>
#using <System.Data.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>
#using <System.Xml.dll>

#pragma comment(lib, "user32.lib")

LRESULT CALLBACK CBTProc(int nCode, WPARAM wParam, LPARAM lParam);   // pilot/cbtproc.cpp

HHOOK hMsgHook;                                                 // pGstruct14_7

using namespace System;
using namespace System::Windows::Forms;

namespace JungleFlasher
{
	public __gc class FixSerial : public System::Windows::Forms::Form
	{
	private: System::Void pictureBox1_Click(System::Object *  sender, System::EventArgs *  e)
			 {
				 try
				 {
					 System::Diagnostics::Process::Start(S"http://www.jungleflasher.net/files/IMAGE_094.jpg");
				 }
				 catch (Exception* ex)
				 {
					 hMsgHook = SetWindowsHookExA(WH_CBT, &CBTProc, 0, GetCurrentThreadId());
					 MessageBox::Show(ex->Message, this->Text, MessageBoxButtons::OK, MessageBoxIcon::Error);
					 UnhookWindowsHookEx(hMsgHook);
				 }
			 }

	private: System::Void pictureBox2_Click(System::Object *  sender, System::EventArgs *  e)
			 {
				 try
				 {
					 System::Diagnostics::Process::Start(S"http://www.jungleflasher.net/files/IMAGE_095.jpg");
				 }
				 catch (Exception* ex)
				 {
					 hMsgHook = SetWindowsHookExA(WH_CBT, &CBTProc, 0, GetCurrentThreadId());
					 MessageBox::Show(ex->Message, this->Text, MessageBoxButtons::OK, MessageBoxIcon::Error);
					 UnhookWindowsHookEx(hMsgHook);
				 }
			 }
	};
}
