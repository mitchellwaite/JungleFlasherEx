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

	public ref class Common_Barcode : public System::Windows::Forms::Form
	{
	public:
		Common_Barcode(void)
		{
			InitializeComponent();
		}

	protected:
		~Common_Barcode()
		{
			if (components)
			{
				delete components;
			}
		}

	private: System::Windows::Forms::GroupBox^ coverGroupBox;
	private: System::Windows::Forms::PictureBox^ coverBarcodePictureBox;
	public: System::Windows::Forms::TextBox^ coverBarcodeTextBox;
	private: System::Windows::Forms::Button^ okButton;
	private: System::Windows::Forms::Button^ cancelDialogButton;
	private: System::Windows::Forms::ToolTip^ toolTip;
	private: System::ComponentModel::IContainer^ components;
	public: unsigned char* coverBarcode;
	public: bool isBarcodeValid;

	private:
		void InitializeComponent(void)
		{
			this->components = gcnew System::ComponentModel::Container();
			System::Resources::ResourceManager^  resources = gcnew System::Resources::ResourceManager(JungleFlasher::Common_Barcode::typeid);
			this->coverGroupBox = gcnew System::Windows::Forms::GroupBox();
			this->coverBarcodeTextBox = gcnew System::Windows::Forms::TextBox();
			this->coverBarcodePictureBox = gcnew System::Windows::Forms::PictureBox();
			this->okButton = gcnew System::Windows::Forms::Button();
			this->cancelDialogButton = gcnew System::Windows::Forms::Button();
			this->toolTip = gcnew System::Windows::Forms::ToolTip(this->components);
			this->coverGroupBox->SuspendLayout();
			this->SuspendLayout();
			// 
			// coverGroupBox
			// 
			this->coverGroupBox->Controls->Add(this->coverBarcodeTextBox);
			this->coverGroupBox->Controls->Add(this->coverBarcodePictureBox);
			this->coverGroupBox->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->coverGroupBox->Location = System::Drawing::Point(16, 16);
			this->coverGroupBox->Name = "coverGroupBox";
			this->coverGroupBox->Size = System::Drawing::Size(288, 104);
			this->coverGroupBox->TabIndex = 5;
			this->coverGroupBox->TabStop = false;
			this->coverGroupBox->Text = "Cover";
			// 
			// coverBarcodeTextBox
			// 
			this->coverBarcodeTextBox->Font = gcnew System::Drawing::Font("Courier New", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (System::Byte)0);
			this->coverBarcodeTextBox->Location = System::Drawing::Point(53, 24);
			this->coverBarcodeTextBox->MaxLength = 17;
			this->coverBarcodeTextBox->Name = "coverBarcodeTextBox";
			this->coverBarcodeTextBox->Size = System::Drawing::Size(183, 26);
			this->coverBarcodeTextBox->TabIndex = 1;
			this->coverBarcodeTextBox->Text = "D608CG73880800348   ";
			this->toolTip->SetToolTip(this->coverBarcodeTextBox, "Enter 17 digit barcode from drive lid");
			// 
			// coverBarcodePictureBox
			// 
			this->coverBarcodePictureBox->Image = (safe_cast<System::Drawing::Image^  >(resources->GetObject("coverBarcodePictureBox.Image")));
			this->coverBarcodePictureBox->Location = System::Drawing::Point(14, 56);
			this->coverBarcodePictureBox->Name = "coverBarcodePictureBox";
			this->coverBarcodePictureBox->Size = System::Drawing::Size(260, 40);
			this->coverBarcodePictureBox->TabIndex = 0;
			this->coverBarcodePictureBox->TabStop = false;
			// 
			// okButton
			// 
			this->okButton->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->okButton->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->okButton->Location = System::Drawing::Point(56, 136);
			this->okButton->Name = "okButton";
			this->okButton->Size = System::Drawing::Size(80, 32);
			this->okButton->TabIndex = 2;
			this->okButton->Text = "OK";
			// 
			// cancelDialogButton
			// 
			this->cancelDialogButton->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->cancelDialogButton->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->cancelDialogButton->Location = System::Drawing::Point(184, 136);
			this->cancelDialogButton->Name = "cancelDialogButton";
			this->cancelDialogButton->Size = System::Drawing::Size(80, 32);
			this->cancelDialogButton->TabIndex = 3;
			this->cancelDialogButton->Text = "Cancel";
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
			this->Name = "Common_Barcode";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = "Barcode Search";
			this->coverGroupBox->ResumeLayout(false);
			this->ResumeLayout(false);

		}

	public: void ApplyCoverBarcode()
	{
		unsigned char* p;
		String^ input;
		unsigned char barcode[17];
		isBarcodeValid = false;
		input = Convert::ToString(coverBarcodeTextBox->Text);
		if (coverBarcodeTextBox->TextLength != 17)
		{
			hBarcodeHook = SetWindowsHookExA(WH_CBT, &CBTProc, 0, GetCurrentThreadId());
			MessageBox::Show(String::Concat("Cover Barcode must be 17 chars", "\n", "e.g. [D608CG833907010F0]"), "Case Barcode",
				MessageBoxButtons::OK, MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hBarcodeHook);
			return;
		}
		p = (unsigned char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(input);
		memset(barcode, 0, 17);
		if (HasInvalidChars(p, 17))
		{
			hBarcodeHook = SetWindowsHookExA(WH_CBT, &CBTProc, 0, GetCurrentThreadId());
			MessageBox::Show(String::Concat("Cover Barcode must be 17 chars", "\n", "e.g. [D608CG833907010F0]"), "Case Barcode",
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
	public: System::String^ ConvertBytesToText(unsigned char* data, unsigned int length)
	{
		String^ hex;
		String^ text;
		char buf[1];
		for (unsigned int i = 0; i < length; i++)
		{
			if (data[i] >= 32 && data[i] <= 126)
			{
				if (data[i] >= 97 && data[i] <= 122)
					data[i] = data[i] - 32;
				sprintf(buf, "%c", data[i]);
				hex = "";
				hex = String::Concat(hex, gcnew String(buf));
				text = String::Concat(text, hex);
			}
			else
				text = String::Concat(text, "?");
		}
		return text;
	}
	public: int HasInvalidChars(unsigned char* data, unsigned int length)
	{
		for (unsigned int i = 0; i < length; i++)
		{
			if (data[i] == 32)
				continue;
			if (data[i] >= 48 && data[i] <= 57)
				continue;
			if (data[i] >= 97 && data[i] <= 122)
				continue;
			if (data[i] >= 65 && data[i] <= 90)
				continue;
			return 1;
		}
		return 0;
	}
	};
}
