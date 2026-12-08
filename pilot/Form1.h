// Pilot: JungleFlasher's main form (reference: ns0.Form1), as the VS .NET 2003 designer lays a form out:
// the whole class in one header, its methods defined in the class body.
//
// Generated from the reference, under work\pilot (JungleFlasher's own text and layout, so not kept here):
//   form1_members.h  the 417 fields in declaration order, and stubs for the methods the code below uses
//                    (tools\gen_class.py)
//   form1_ic.inc     the body of InitializeComponent (tools\designer_to_mcpp.py, from ILSpy's C#)
// Written by hand: the constructor, Dispose, method_0 (the interop assembly resolver) and method_361
// (the search for a Hitachi drive, with the program's one dense switch).

#pragma once

#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "scsi.h"
#undef GetObject
#undef MessageBox

#using <mscorlib.dll>
#using <System.dll>
#using <System.Data.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>
#using "Interop.SHDocVw.dll"
#using "AxInterop.SHDocVw.dll"

void PilotStub();

namespace JungleFlasher
{
	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	public __gc class Form1 : public System::Windows::Forms::Form
	{
	public:
		Form1(void)
		{
			this->Cursor = Cursors::AppStarting;
			AppDomain::CurrentDomain->AssemblyResolve += new ResolveEventHandler(this, &Form1::method_0);
			InitializeComponent();
		}

	protected:
		void Dispose(Boolean disposing)
		{
			if (disposing && icontainer_0)
			{
				icontainer_0->Dispose();
			}
			__super::Dispose(disposing);
		}

#include "../work/pilot/form1_members.h"

	private:
		void InitializeComponent(void)
		{
#include "../work/pilot/form1_ic.inc"
		}

		// Loads the SHDocVw interop assemblies, which JungleFlasher carries as resources.
		System::Reflection::Assembly* method_0(Object* sender, ResolveEventArgs* args)
		{
			String* name = args->Name;
			System::Reflection::Assembly* assembly = 0;
			System::IO::Stream* stream;
			Byte buffer[];
			Byte buffer2[];

			if (String::Compare(args->Name->Substring(0, args->Name->IndexOf(",")), S"AxInterop.SHDocVw") == 0)
			{
				stream = System::Reflection::Assembly::GetExecutingAssembly()->GetManifestResourceStream(S"AxInterop.SHDocVw.dll");
				buffer = new Byte[(int)stream->Length];
				stream->Read(buffer, 0, buffer->Length);
				return System::Reflection::Assembly::Load(buffer);
			}
			else if (String::Compare(args->Name->Substring(0, args->Name->IndexOf(",")), S"Interop.SHDocVw") == 0)
			{
				stream = System::Reflection::Assembly::GetExecutingAssembly()->GetManifestResourceStream(S"Interop.SHDocVw.dll");
				buffer2 = new Byte[(int)stream->Length];
				stream->Read(buffer2, 0, buffer2->Length);
				return System::Reflection::Assembly::Load(buffer2);
			}
			else
				return 0;
		}

		// Lists the drive letters, sends an INQUIRY to each CD/DVD drive, and selects the first Hitachi
		// GDR3120L, setting its revision's radio button. Returns 1 if one was found.
		int method_361()
		{
			String* text;
			String* text2;
			DWORD mask = GetLogicalDrives();
			int letter = 'A';
			int count = 0;
			int found = 0;
			int selected = 0;
			bool hitachi = false;
			char drive[1];                  // JungleFlasher's size: sprintf writes 3 bytes into it
			char path[7];
			unsigned char inquiry[56];
			unsigned char buffer[62];
			DWORD returned;
			HANDLE hDrive;
			int i;

			int_10 = 0;
			comboBox16->Items->Clear();
			comboBox16->Text = S"";
			SCSI_PASS_THROUGH_DIRECT* spt = (SCSI_PASS_THROUGH_DIRECT*)buffer;
			unsigned char* sense = buffer + sizeof(SCSI_PASS_THROUGH_DIRECT);
			for (i = 0; i <= 26; i++)
			{
				if (mask & 1)
				{
					sprintf(drive, "%c:", letter);
					textBox6->AppendText(String::Concat(S"Found drive ", new String(drive), S" - "));
					int type = GetDriveType(drive);
					switch (type)
					{
					case DRIVE_UNKNOWN:
						textBox6->AppendText(String::Concat(S"Unknown.", "\r\n"));
						break;
					case DRIVE_NO_ROOT_DIR:
						textBox6->AppendText(String::Concat(S"Invalid.", "\r\n"));
						break;
					case DRIVE_REMOVABLE:
						textBox6->AppendText(String::Concat(S"Removable.", "\r\n"));
						break;
					case DRIVE_FIXED:
						textBox6->AppendText(String::Concat(S"Hard Drive.", "\r\n"));
						break;
					case DRIVE_REMOTE:
						textBox6->AppendText(String::Concat(S"Network.", "\r\n"));
						break;
					case DRIVE_CDROM:
						textBox6->AppendText(S"CD/DVD.");
						sprintf(path, "\\\\.\\%c:", letter);
						hDrive = CreateFile(path, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL,
							OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
						if (hDrive != INVALID_HANDLE_VALUE)
						{
							count++;
							text = S"";
							text = String::Concat(S"Inquiry failed to drive ", Convert::ToString(i));
							memset(inquiry, '0', 56);
							memset(spt, 0, 62);
							spt->Cdb[0] = 0x12;     // INQUIRY
							spt->Cdb[4] = 56;
							spt->Cdb[5] = 0xC0;
							spt->Length = sizeof(SCSI_PASS_THROUGH_DIRECT);
							spt->CdbLength = 12;
							spt->SenseInfoLength = 18;
							spt->DataIn = SCSI_IOCTL_DATA_IN;
							spt->DataTransferLength = 56;
							spt->TimeOutValue = 15;
							spt->DataBuffer = inquiry;
							spt->SenseInfoOffset = sizeof(SCSI_PASS_THROUGH_DIRECT);
							try
							{
								DeviceIoControl(hDrive, IOCTL_SCSI_PASS_THROUGH_DIRECT, spt, 62, spt, 62, &returned, NULL);
							}
							catch (Exception* ex)
							{
								text2 = ex->Message;
								CloseHandle(hDrive);
								continue;
							}
							found++;
							method_5(inquiry, 56, 0);
							unsigned char* product = inquiry + 8;
							String* model = method_176(product, 28);
							comboBox16->Items->Add(String::Concat(new String(drive), S"\\ [", model, S"]"));
							if (memcmp(inquiry + 24, "GDR3120L", 8) == 0)
							{
								selected = found - 1;
								hitachi = true;
								textBox6->AppendText(String::Concat(S" <--- Hitachi found", "\r\n"));
								if (inquiry[34] == '5')
									radioButton4->Checked = true;
								else if (inquiry[34] == '7')
									radioButton5->Checked = true;
								else if ((inquiry[34] == '4') & (inquiry[35] != '0'))
									radioButton3->Checked = true;
								else if ((inquiry[34] == '3') & (inquiry[35] == '6'))
									radioButton2->Checked = true;
								else
									radioButton1->Checked = true;
							}
							else
								textBox6->AppendText("\r\n");
						}
						CloseHandle(hDrive);
						break;
					case DRIVE_RAMDISK:
						textBox6->AppendText(String::Concat(S"Ramdisk.", "\r\n"));
						break;
					}
				}
				mask >>= 1;
				letter++;
				if (!mask)
					break;
			}
			if (hitachi)
			{
				comboBox16->SelectedIndex = selected;
				int_10 = found;
				return 1;
			}
			else
			{
				textBox6->AppendText(String::Concat(S"No Hitachi drives were found!", S"\r\n"));
				if (found > 0)
					comboBox16->SelectedIndex = 0;
				int_10 = found;
				return 0;
			}
		}
	};
}
