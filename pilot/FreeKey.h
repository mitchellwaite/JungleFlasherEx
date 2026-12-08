#pragma once
// Pilot: FreeKey_Load and method_0 of JungleFlasher's FreeKey form (reference: ns0.FreeKey), the method
// with 42,201 single-byte stores. Its 132 local arrays are generated from the reference by
// tools/gen_arrays.py into work/pilot/freekey_arrays.inc (JungleFlasher's data, git-ignored); the rest
// is written here. Only the members these two methods use are declared.

using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;

namespace JungleFlasher
{
	public __gc class FreeKey : public System::Windows::Forms::Form
	{
	private: System::Windows::Forms::ComboBox *  comboBox1;
	private: System::Windows::Forms::GroupBox *  groupBox3;
	public: System::Windows::Forms::Label *  label2;     // public in the release (the designer writes private)
	public: System::Windows::Forms::Label *  label3;
	private: System::Windows::Forms::Button *  button1;

	public: unsigned short keyFamily;      // ushort_0: drive family of label3
	public: unsigned short keyModel;       // ushort_1
	public: unsigned short driveFamily;    // ushort_2: drive family of label2 and comboBox1
	public: unsigned short driveModel;     // ushort_3
	public: bool ok0;                      // bool_0
	public: bool ok1;                      // bool_1
	public: bool ok2;                      // bool_2
	public: bool ok3;                      // bool_3

	private: void UpdateButton()           // method_0
			 {
				 if (ok0 & ok3 & ok1 & ok2)
					 button1->Enabled = true;
				 else
					 button1->Enabled = false;
			 }

	private: System::Void FreeKey_Load(System::Object *  sender, System::EventArgs *  e)
			 {
#include "../work/pilot/freekey_arrays.inc"

				 comboBox1->Items->Add(S"TSSTcorpDVD-ROM TS-H943Ams25");
				 comboBox1->Items->Add(S"TSSTcorpDVD-ROM TS-H943Ams28");
				 comboBox1->Items->Add(S"HL-DT-STDVD-ROM GDR3120L0032");
				 comboBox1->Items->Add(S"HL-DT-STDVD-ROM GDR3120L0036");
				 comboBox1->Items->Add(S"HL-DT-STDVD-ROM GDR3120L0040");
				 comboBox1->Items->Add(S"HL-DT-STDVD-ROM GDR3120L0046");
				 comboBox1->Items->Add(S"HL-DT-STDVD-ROM GDR3120L0047");
				 comboBox1->Items->Add(S"HL-DT-STDVD-ROM GDR3120L0058");
				 comboBox1->Items->Add(S"HL-DT-STDVD-ROM GDR3120L0059");
				 comboBox1->Items->Add(S"HL-DT-STDVD-ROM GDR3120L0078");
				 comboBox1->Items->Add(S"HL-DT-STDVD-ROM GDR3120L0079");
				 comboBox1->Items->Add(S"SATA    DVD-ROM         6243");
				 comboBox1->Items->Add(S"PBDS    VAD6038-64930C      ");
				 comboBox1->Items->Add(S"PLDS    DG-16D2S        7485");
				 comboBox1->Items->Add(S"PLDS    DG-16D2S        8385");
				 comboBox1->Items->Add(S"PLDS    DG-16D2S        9345");
				 comboBox1->Items->Add(S" ");
				 groupBox3->Enabled = false;

				 if (driveFamily == 1)
				 {
					 comboBox1->SelectedIndex = driveModel - 1;
					 if (driveModel == 1)
						 label2->Text = S"TSSTcorpDVD-ROM TS-H943Ams25";
					 else if (driveModel == 2)
						 label2->Text = S"TSSTcorpDVD-ROM TS-H943Ams28";
				 }
				 else if (driveFamily == 2)
				 {
					 comboBox1->SelectedIndex = driveModel + 1;
					 if (driveModel == 1)
						 label2->Text = S"HL-DT-STDVD-ROM GDR3120L0032";
					 else if (driveModel == 2)
						 label2->Text = S"HL-DT-STDVD-ROM GDR3120L0036";
					 else if (driveModel == 3)
						 label2->Text = S"HL-DT-STDVD-ROM GDR3120L0040";
					 else if (driveModel == 4)
						 label2->Text = S"HL-DT-STDVD-ROM GDR3120L0046";
					 else if (driveModel == 5)
						 label2->Text = S"HL-DT-STDVD-ROM GDR3120L0047";
					 else if (driveModel == 6)
						 label2->Text = S"HL-DT-STDVD-ROM GDR3120L0058";
					 else if (driveModel == 7)
						 label2->Text = S"HL-DT-STDVD-ROM GDR3120L0059";
					 else if (driveModel > 7 && driveModel < 12)
					 {
						 label2->Text = S"HL-DT-STDVD-ROM GDR3120L0078";
						 comboBox1->SelectedIndex = 9;
					 }
					 else if (driveModel > 11)
					 {
						 label2->Text = S"HL-DT-STDVD-ROM GDR3120L0079";
						 comboBox1->SelectedIndex = 10;
					 }
				 }
				 else if (driveFamily == 3)
				 {
					 comboBox1->SelectedIndex = driveModel + 10;
					 if (driveModel == 1)
						 label2->Text = S"SATA    DVD-ROM         6243";
					 else if (driveModel == 2)
						 label2->Text = S"PBDS    VAD6038-64930C      ";
				 }
				 else if (driveFamily == 4)
				 {
					 groupBox3->Enabled = true;
					 if (driveModel < 3)
						 comboBox1->SelectedIndex = driveModel + 12;
					 if (driveModel > 2)
						 comboBox1->SelectedIndex = driveModel + 11;
					 if (driveModel == 1)
						 label2->Text = S"PLDS    DG-16D2S        7485";
					 else if (driveModel == 2)
						 label2->Text = S"PLDS    DG-16D2S        8385";
					 else if (driveModel == 3)
						 label2->Text = S"PLDS    DG-16D2S        8385";
					 else if (driveModel == 4)
						 label2->Text = S"PLDS    DG-16D2S        9345";
				 }

				 if (keyFamily == 1)
				 {
					 if (keyModel == 1)
						 label3->Text = S"TSSTcorpDVD-ROM TS-H943Ams25";
					 else if (keyModel == 2)
						 label3->Text = S"TSSTcorpDVD-ROM TS-H943Ams28";
				 }
				 else if (keyFamily == 2)
				 {
					 if (keyModel == 1)
						 label3->Text = S"HL-DT-STDVD-ROM GDR3120L0032";
					 else if (keyModel == 2)
						 label3->Text = S"HL-DT-STDVD-ROM GDR3120L0036";
					 else if (keyModel == 3)
						 label3->Text = S"HL-DT-STDVD-ROM GDR3120L0040";
					 else if (keyModel == 4)
						 label3->Text = S"HL-DT-STDVD-ROM GDR3120L0046";
					 else if (keyModel == 5)
						 label3->Text = S"HL-DT-STDVD-ROM GDR3120L0047";
					 else if (keyModel == 6)
						 label3->Text = S"HL-DT-STDVD-ROM GDR3120L0058";
					 else if (keyModel == 7)
						 label3->Text = S"HL-DT-STDVD-ROM GDR3120L0059";
					 else if (keyModel == 8)
						 label3->Text = S"HL-DT-STDVD-ROM GDR3120L0078";
					 else if (keyModel == 9)
						 label3->Text = S"HL-DT-STDVD-ROM GDR3120L0078";
					 else if (keyModel == 10)
						 label3->Text = S"HL-DT-STDVD-ROM GDR3120L0078";
					 else if (keyModel == 11)
						 label3->Text = S"HL-DT-STDVD-ROM GDR3120L0078";
					 else if (keyModel == 12)
						 label3->Text = S"HL-DT-STDVD-ROM GDR3120L0079";
					 else if (keyModel == 13)
						 label3->Text = S"HL-DT-STDVD-ROM GDR3120L0079";
					 else if (keyModel == 14)
						 label3->Text = S"HL-DT-STDVD-ROM GDR3120L0079";
					 else if (keyModel == 15)
						 label3->Text = S"HL-DT-STDVD-ROM GDR3120L0079";
				 }
				 else if (keyFamily == 3)
				 {
					 if (keyModel == 1)
						 label3->Text = S"SATA    DVD-ROM         6243";
					 else if (keyModel == 2)
						 label3->Text = S"PBDS    VAD6038-64930C      ";
				 }
				 else if (keyFamily == 4)
				 {
					 groupBox3->Enabled = false;
					 if (keyModel == 1)
						 label3->Text = S"PLDS    DG-16D2S        7485";
					 else if (keyModel == 2)
						 label3->Text = S"PLDS    DG-16D2S        8385";
					 else if (keyModel == 3)
						 label3->Text = S"PLDS    DG-16D2S        8385";
					 else if (keyModel == 4)
						 label3->Text = S"PLDS    DG-16D2S        9345";
				 }

				 ok0 = true;
				 ok3 = true;
				 ok1 = true;
				 ok2 = true;
				 UpdateButton();
			 }
	};
}
