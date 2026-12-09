#pragma once
// JungleFlasher's Common_Barcode (reference: ns0.Common_Barcode), laid out as the VS .NET 2003 designer writes a form: the whole
// class in this header, its methods defined in the class body in the reference's method order. Generated
// by tools/gen_class.py --all.

#using <mscorlib.dll>
#using <System.dll>
#using <System.Data.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>
#using <System.Xml.dll>

namespace JungleFlasher
{
	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	public __gc class Common_Barcode : public System::Windows::Forms::Form
	{
	public:
		Common_Barcode(void)
		{
			InitializeComponent();
		}

	protected:
		void Dispose(Boolean disposing)
		{
			if (disposing && components)
			{
				components->Dispose();
			}
			__super::Dispose(disposing);
		}

	private: System::Windows::Forms::GroupBox* coverGroupBox;
	private: System::Windows::Forms::PictureBox* coverBarcodePictureBox;
	public: System::Windows::Forms::TextBox* coverBarcodeTextBox;
	private: System::Windows::Forms::Button* okButton;
	private: System::Windows::Forms::Button* cancelDialogButton;
	private: System::Windows::Forms::ToolTip* toolTip;
	private: System::ComponentModel::IContainer* components;
	public: unsigned char* coverBarcode;
	public: bool isBarcodeValid;

	private:
		void InitializeComponent(void)
		{
			this->components = new System::ComponentModel::Container();
			System::Resources::ResourceManager *  resources = new System::Resources::ResourceManager(__typeof(JungleFlasher::Common_Barcode));
			this->coverGroupBox = new System::Windows::Forms::GroupBox();
			this->coverBarcodeTextBox = new System::Windows::Forms::TextBox();
			this->coverBarcodePictureBox = new System::Windows::Forms::PictureBox();
			this->okButton = new System::Windows::Forms::Button();
			this->cancelDialogButton = new System::Windows::Forms::Button();
			this->toolTip = new System::Windows::Forms::ToolTip(this->components);
			this->coverGroupBox->SuspendLayout();
			this->SuspendLayout();
			// 
			// coverGroupBox
			// 
			this->coverGroupBox->Controls->Add(this->coverBarcodeTextBox);
			this->coverGroupBox->Controls->Add(this->coverBarcodePictureBox);
			this->coverGroupBox->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->coverGroupBox->Location = System::Drawing::Point(16, 16);
			this->coverGroupBox->Name = S"coverGroupBox";
			this->coverGroupBox->Size = System::Drawing::Size(288, 104);
			this->coverGroupBox->TabIndex = 5;
			this->coverGroupBox->TabStop = false;
			this->coverGroupBox->Text = S"Cover";
			// 
			// coverBarcodeTextBox
			// 
			this->coverBarcodeTextBox->Font = new System::Drawing::Font(S"Courier New", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (System::Byte)0);
			this->coverBarcodeTextBox->Location = System::Drawing::Point(53, 24);
			this->coverBarcodeTextBox->MaxLength = 17;
			this->coverBarcodeTextBox->Name = S"coverBarcodeTextBox";
			this->coverBarcodeTextBox->Size = System::Drawing::Size(183, 26);
			this->coverBarcodeTextBox->TabIndex = 1;
			this->coverBarcodeTextBox->Text = S"D608CG73880800348   ";
			this->toolTip->SetToolTip(this->coverBarcodeTextBox, S"Enter 17 digit barcode from drive lid");
			// 
			// coverBarcodePictureBox
			// 
			this->coverBarcodePictureBox->Image = (__try_cast<System::Drawing::Image *  >(resources->GetObject(S"coverBarcodePictureBox.Image")));
			this->coverBarcodePictureBox->Location = System::Drawing::Point(14, 56);
			this->coverBarcodePictureBox->Name = S"coverBarcodePictureBox";
			this->coverBarcodePictureBox->Size = System::Drawing::Size(260, 40);
			this->coverBarcodePictureBox->TabIndex = 0;
			this->coverBarcodePictureBox->TabStop = false;
			// 
			// okButton
			// 
			this->okButton->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->okButton->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->okButton->Location = System::Drawing::Point(56, 136);
			this->okButton->Name = S"okButton";
			this->okButton->Size = System::Drawing::Size(80, 32);
			this->okButton->TabIndex = 2;
			this->okButton->Text = S"OK";
			// 
			// cancelDialogButton
			// 
			this->cancelDialogButton->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->cancelDialogButton->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->cancelDialogButton->Location = System::Drawing::Point(184, 136);
			this->cancelDialogButton->Name = S"cancelDialogButton";
			this->cancelDialogButton->Size = System::Drawing::Size(80, 32);
			this->cancelDialogButton->TabIndex = 3;
			this->cancelDialogButton->Text = S"Cancel";
			// 
			// Common_Barcode
			// 
			this->AcceptButton = this->okButton;
			this->AutoScaleBaseSize = System::Drawing::Size(5, 13);
			this->CancelButton = this->cancelDialogButton;
			this->ClientSize = System::Drawing::Size(322, 184);
			this->ControlBox = false;
			this->Controls->Add(this->cancelDialogButton);
			this->Controls->Add(this->okButton);
			this->Controls->Add(this->coverGroupBox);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->Name = S"Common_Barcode";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = S"Barcode Search";
			this->coverGroupBox->ResumeLayout(false);
			this->ResumeLayout(false);

		}

	public: void ApplyCoverBarcode()
	{
		unsigned char* p;
		String* text;
		unsigned char barcode[17];
		isBarcodeValid = false;
		text = Convert::ToString(coverBarcodeTextBox->Text);
		if (coverBarcodeTextBox->TextLength != 17)
		{
			hBarcodeHook = SetWindowsHookExA(WH_CBT, &CBTProc, 0, GetCurrentThreadId());
			MessageBox::Show(String::Concat(S"Cover Barcode must be 17 chars", S"\n", S"e.g. [D608CG833907010F0]"), S"Case Barcode",
				MessageBoxButtons::OK, MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hBarcodeHook);
			return;
		}
		p = (unsigned char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(text);
		memset(barcode, 0, 17);
		if (HasInvalidChars(p, 17))
		{
			hBarcodeHook = SetWindowsHookExA(WH_CBT, &CBTProc, 0, GetCurrentThreadId());
			MessageBox::Show(String::Concat(S"Cover Barcode must be 17 chars", S"\n", S"e.g. [D608CG833907010F0]"), S"Case Barcode",
				MessageBoxButtons::OK, MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hBarcodeHook);
			return;
		}
		memcpy(coverBarcode, p, 17);
		okButton->Enabled = false;
		coverBarcodeTextBox->Clear();
		coverBarcodeTextBox->Text = ConvertBytesToText(coverBarcode, 20);
		isBarcodeValid = true;
		UpdateOkButtonState();
	}
	public: void UpdateOkButtonState()
	{
		if (isBarcodeValid)
			okButton->Enabled = true;
		else
			okButton->Enabled = false;
	}
	public: System::String* ConvertBytesToText(unsigned char* pByte_1, unsigned int uint_0)
	{
		String* hex;
		String* text;
		char buf[1];
		for (unsigned int i = 0; i < uint_0; i++)
		{
			if (pByte_1[i] >= 32 && pByte_1[i] <= 126)
			{
				if (pByte_1[i] >= 97 && pByte_1[i] <= 122)
					pByte_1[i] = pByte_1[i] - 32;
				sprintf(buf, "%c", pByte_1[i]);
				hex = "";
				hex = String::Concat(hex, new String(buf));
				text = String::Concat(text, hex);
			}
			else
				text = String::Concat(text, S"?");
		}
		return text;
	}
	public: int HasInvalidChars(unsigned char* pByte_1, unsigned int uint_0)
	{
		for (unsigned int i = 0; i < uint_0; i++)
		{
			if (pByte_1[i] == 32)
				continue;
			if (pByte_1[i] >= 48 && pByte_1[i] <= 57)
				continue;
			if (pByte_1[i] >= 97 && pByte_1[i] <= 122)
				continue;
			if (pByte_1[i] >= 65 && pByte_1[i] <= 90)
				continue;
			return 1;
		}
		return 0;
	}
	};
}
