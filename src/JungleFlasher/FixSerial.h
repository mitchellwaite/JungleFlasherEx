#pragma once
// JungleFlasher's FixSerial (reference: ns0.FixSerial), laid out as the VS .NET 2003 designer writes a form: the whole
// class in this header, its methods defined in the class body in the reference's method order. Generated
// by tools/gen_class.py --all.

#using <mscorlib.dll>
#using <System.dll>
#using <System.Data.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>
#using <System.Xml.dll>

// The CBT hook procedure of its message boxes (hook_serial.cpp) and their HHOOK. The HHOOK is static: each unit
// that includes this header has its own, pGstruct14_7 (FixSerial.cpp's copy) and pGstruct14_8 (Form1.cpp's, unused).
LRESULT CALLBACK CBTProc(int nCode, WPARAM wParam, LPARAM lParam);
static HHOOK hMsgHook_ga;

namespace JungleFlasher
{
	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	public ref class FixSerial : public System::Windows::Forms::Form
	{
	public:
		FixSerial(void)
		{
			InitializeComponent();
		}

	protected:
		~FixSerial()
		{
			if (components)
			{
				delete components;
			}
		}

	private: System::Windows::Forms::PictureBox^ laserExamplePictureBox;
	private: System::Windows::Forms::TextBox^ laserBarcodeTextBox;
	private: System::Windows::Forms::GroupBox^ laserGroupBox;
	private: System::Windows::Forms::PictureBox^ pcbExamplePictureBox;
	private: System::Windows::Forms::GroupBox^ pcbGroupBox;
	private: System::Windows::Forms::TextBox^ pcbLine1TextBox;
	private: System::Windows::Forms::GroupBox^ coverGroupBox;
	private: System::Windows::Forms::PictureBox^ coverBarcodePictureBox;
	private: System::Windows::Forms::TextBox^ coverBarcodeTextBox;
	private: System::Windows::Forms::TextBox^ pcbLine2TextBox;
	private: System::Windows::Forms::GroupBox^ hwVersionGroupBox;
	private: System::Windows::Forms::TextBox^ hwRevisionTextBox;
	private: System::Windows::Forms::Button^ okButton;
	private: System::Windows::Forms::Button^ cancelDialogButton;
	private: System::Windows::Forms::ToolTip^ toolTip;
	private: System::ComponentModel::IContainer^ components;
	public: unsigned char* serialData;
	public: unsigned char* firmwareImage;
	public: unsigned long driveKeyOffset;
	public: unsigned int firmwareType;
	public: unsigned int firmwareSubtype;
	public: bool isCoverBarcodeValid;
	public: bool isLaserBarcodeValid;
	public: bool isPcbLine1Valid;
	public: bool isPcbLine2Valid;
	public: bool isHwRevisionValid;
	public: System::String^ savedImagePath;

	private:
		void InitializeComponent(void)
		{
			this->components = gcnew System::ComponentModel::Container();
			System::Resources::ResourceManager^  resources = gcnew System::Resources::ResourceManager(JungleFlasher::FixSerial::typeid);
			this->laserExamplePictureBox = gcnew System::Windows::Forms::PictureBox();
			this->laserBarcodeTextBox = gcnew System::Windows::Forms::TextBox();
			this->laserGroupBox = gcnew System::Windows::Forms::GroupBox();
			this->pcbExamplePictureBox = gcnew System::Windows::Forms::PictureBox();
			this->pcbGroupBox = gcnew System::Windows::Forms::GroupBox();
			this->pcbLine2TextBox = gcnew System::Windows::Forms::TextBox();
			this->pcbLine1TextBox = gcnew System::Windows::Forms::TextBox();
			this->coverGroupBox = gcnew System::Windows::Forms::GroupBox();
			this->coverBarcodeTextBox = gcnew System::Windows::Forms::TextBox();
			this->coverBarcodePictureBox = gcnew System::Windows::Forms::PictureBox();
			this->hwVersionGroupBox = gcnew System::Windows::Forms::GroupBox();
			this->hwRevisionTextBox = gcnew System::Windows::Forms::TextBox();
			this->okButton = gcnew System::Windows::Forms::Button();
			this->cancelDialogButton = gcnew System::Windows::Forms::Button();
			this->toolTip = gcnew System::Windows::Forms::ToolTip(this->components);
			this->laserGroupBox->SuspendLayout();
			this->pcbGroupBox->SuspendLayout();
			this->coverGroupBox->SuspendLayout();
			this->hwVersionGroupBox->SuspendLayout();
			this->SuspendLayout();
			// 
			// laserExamplePictureBox
			// 
			this->laserExamplePictureBox->Image = (safe_cast<System::Drawing::Image^  >(resources->GetObject("laserExamplePictureBox.Image")));
			this->laserExamplePictureBox->Location = System::Drawing::Point(24, 24);
			this->laserExamplePictureBox->Name = "laserExamplePictureBox";
			this->laserExamplePictureBox->Size = System::Drawing::Size(32, 32);
			this->laserExamplePictureBox->TabIndex = 0;
			this->laserExamplePictureBox->TabStop = false;
			// 
			// laserBarcodeTextBox
			// 
			this->laserBarcodeTextBox->Font = gcnew System::Drawing::Font("Courier New", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (System::Byte)0);
			this->laserBarcodeTextBox->Location = System::Drawing::Point(16, 72);
			this->laserBarcodeTextBox->MaxLength = 16;
			this->laserBarcodeTextBox->Multiline = true;
			this->laserBarcodeTextBox->Name = "laserBarcodeTextBox";
			this->laserBarcodeTextBox->Size = System::Drawing::Size(48, 80);
			this->laserBarcodeTextBox->TabIndex = 4;
			this->laserBarcodeTextBox->Text = "8G241076170514XX";
			this->toolTip->SetToolTip(this->laserBarcodeTextBox, "Enter 16 digit barcode from drive laser, 4 x 4 ends in XX");
			this->laserBarcodeTextBox->TextChanged += gcnew System::EventHandler(this, &FixSerial::laserBarcodeTextBox_TextChanged);
			this->laserBarcodeTextBox->Leave += gcnew System::EventHandler(this, &FixSerial::laserBarcodeTextBox_Leave);
			// 
			// laserGroupBox
			// 
			this->laserGroupBox->Controls->Add(this->laserExamplePictureBox);
			this->laserGroupBox->Controls->Add(this->laserBarcodeTextBox);
			this->laserGroupBox->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->laserGroupBox->Location = System::Drawing::Point(320, 16);
			this->laserGroupBox->Name = "laserGroupBox";
			this->laserGroupBox->Size = System::Drawing::Size(80, 168);
			this->laserGroupBox->TabIndex = 2;
			this->laserGroupBox->TabStop = false;
			this->laserGroupBox->Text = "Laser";
			// 
			// pcbExamplePictureBox
			// 
			this->pcbExamplePictureBox->Image = (safe_cast<System::Drawing::Image^  >(resources->GetObject("pcbExamplePictureBox.Image")));
			this->pcbExamplePictureBox->Location = System::Drawing::Point(136, 32);
			this->pcbExamplePictureBox->Name = "pcbExamplePictureBox";
			this->pcbExamplePictureBox->Size = System::Drawing::Size(48, 48);
			this->pcbExamplePictureBox->TabIndex = 3;
			this->pcbExamplePictureBox->TabStop = false;
			// 
			// pcbGroupBox
			// 
			this->pcbGroupBox->Controls->Add(this->pcbLine2TextBox);
			this->pcbGroupBox->Controls->Add(this->pcbLine1TextBox);
			this->pcbGroupBox->Controls->Add(this->pcbExamplePictureBox);
			this->pcbGroupBox->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->pcbGroupBox->Location = System::Drawing::Point(16, 128);
			this->pcbGroupBox->Name = "pcbGroupBox";
			this->pcbGroupBox->Size = System::Drawing::Size(192, 96);
			this->pcbGroupBox->TabIndex = 4;
			this->pcbGroupBox->TabStop = false;
			this->pcbGroupBox->Text = "PCB";
			// 
			// pcbLine2TextBox
			// 
			this->pcbLine2TextBox->Font = gcnew System::Drawing::Font("Courier New", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (System::Byte)0);
			this->pcbLine2TextBox->Location = System::Drawing::Point(16, 56);
			this->pcbLine2TextBox->MaxLength = 8;
			this->pcbLine2TextBox->Name = "pcbLine2TextBox";
			this->pcbLine2TextBox->Size = System::Drawing::Size(88, 26);
			this->pcbLine2TextBox->TabIndex = 6;
			this->pcbLine2TextBox->Text = "00240924";
			this->toolTip->SetToolTip(this->pcbLine2TextBox, "Enter 8 digit third row of PCB label");
			this->pcbLine2TextBox->TextChanged += gcnew System::EventHandler(this, &FixSerial::pcbLine2TextBox_TextChanged);
			this->pcbLine2TextBox->Leave += gcnew System::EventHandler(this, &FixSerial::pcbLine2TextBox_Leave);
			// 
			// pcbLine1TextBox
			// 
			this->pcbLine1TextBox->Font = gcnew System::Drawing::Font("Courier New", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (System::Byte)0);
			this->pcbLine1TextBox->Location = System::Drawing::Point(16, 24);
			this->pcbLine1TextBox->MaxLength = 10;
			this->pcbLine1TextBox->Name = "pcbLine1TextBox";
			this->pcbLine1TextBox->Size = System::Drawing::Size(112, 26);
			this->pcbLine1TextBox->TabIndex = 5;
			this->pcbLine1TextBox->Text = "S4P8731000";
			this->toolTip->SetToolTip(this->pcbLine1TextBox, "Enter 10 digit second row of PCB label");
			this->pcbLine1TextBox->TextChanged += gcnew System::EventHandler(this, &FixSerial::pcbLine1TextBox_TextChanged);
			this->pcbLine1TextBox->Leave += gcnew System::EventHandler(this, &FixSerial::pcbLine1TextBox_Leave);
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
			this->coverBarcodeTextBox->Location = System::Drawing::Point(41, 24);
			this->coverBarcodeTextBox->MaxLength = 20;
			this->coverBarcodeTextBox->Name = "coverBarcodeTextBox";
			this->coverBarcodeTextBox->Size = System::Drawing::Size(206, 26);
			this->coverBarcodeTextBox->TabIndex = 3;
			this->coverBarcodeTextBox->Text = "D608CG83290200BCZ   ";
			this->toolTip->SetToolTip(this->coverBarcodeTextBox, "Enter 17 digit barcode from drive lid");
			this->coverBarcodeTextBox->TextChanged += gcnew System::EventHandler(this, &FixSerial::coverBarcodeTextBox_TextChanged);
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
			// hwVersionGroupBox
			// 
			this->hwVersionGroupBox->Controls->Add(this->hwRevisionTextBox);
			this->hwVersionGroupBox->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->hwVersionGroupBox->Location = System::Drawing::Point(224, 128);
			this->hwVersionGroupBox->Name = "hwVersionGroupBox";
			this->hwVersionGroupBox->Size = System::Drawing::Size(80, 56);
			this->hwVersionGroupBox->TabIndex = 6;
			this->hwVersionGroupBox->TabStop = false;
			this->hwVersionGroupBox->Text = "HW Ver";
			// 
			// hwRevisionTextBox
			// 
			this->hwRevisionTextBox->Font = gcnew System::Drawing::Font("Courier New", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (System::Byte)0);
			this->hwRevisionTextBox->Location = System::Drawing::Point(16, 16);
			this->hwRevisionTextBox->MaxLength = 4;
			this->hwRevisionTextBox->Name = "hwRevisionTextBox";
			this->hwRevisionTextBox->Size = System::Drawing::Size(48, 26);
			this->hwRevisionTextBox->TabIndex = 7;
			this->hwRevisionTextBox->Text = "A0A1";
			this->toolTip->SetToolTip(this->hwRevisionTextBox, "Enter H/W rev from Lid label");
			this->hwRevisionTextBox->TextChanged += gcnew System::EventHandler(this, &FixSerial::hwRevisionTextBox_TextChanged);
			this->hwRevisionTextBox->Leave += gcnew System::EventHandler(this, &FixSerial::hwRevisionTextBox_Leave);
			// 
			// okButton
			// 
			this->okButton->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->okButton->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->okButton->Location = System::Drawing::Point(224, 192);
			this->okButton->Name = "okButton";
			this->okButton->Size = System::Drawing::Size(80, 32);
			this->okButton->TabIndex = 1;
			this->okButton->Text = "OK";
			this->okButton->Click += gcnew System::EventHandler(this, &FixSerial::okButton_Click);
			// 
			// cancelDialogButton
			// 
			this->cancelDialogButton->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->cancelDialogButton->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->cancelDialogButton->Location = System::Drawing::Point(320, 192);
			this->cancelDialogButton->Name = "cancelDialogButton";
			this->cancelDialogButton->Size = System::Drawing::Size(80, 32);
			this->cancelDialogButton->TabIndex = 2;
			this->cancelDialogButton->Text = "Cancel";
			// 
			// FixSerial
			// 
			this->AcceptButton = this->okButton;
			this->AutoScaleBaseSize = System::Drawing::Size(5, 13);
			this->CancelButton = this->cancelDialogButton;
			this->ClientSize = System::Drawing::Size(418, 240);
			this->ControlBox = false;
			this->Controls->Add(this->cancelDialogButton);
			this->Controls->Add(this->okButton);
			this->Controls->Add(this->hwVersionGroupBox);
			this->Controls->Add(this->coverGroupBox);
			this->Controls->Add(this->pcbGroupBox);
			this->Controls->Add(this->laserGroupBox);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->Icon = (safe_cast<System::Drawing::Icon^  >(resources->GetObject("$this.Icon")));
			this->Name = "FixSerial";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = "Update Serial Info";
			this->Load += gcnew System::EventHandler(this, &FixSerial::FixSerial_Load);
			this->laserGroupBox->ResumeLayout(false);
			this->pcbGroupBox->ResumeLayout(false);
			this->coverGroupBox->ResumeLayout(false);
			this->hwVersionGroupBox->ResumeLayout(false);
			this->ResumeLayout(false);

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
	private: void FixSerial_Load(System::Object^ sender, System::EventArgs^ e)
	{
		unsigned char ff[18] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
			0xFF, 0xFF};
		if (firmwareType == 5 && firmwareSubtype == 1)
		{
			memset(serialData + 17, 32, 3);
			memset(firmwareImage + 0x1FF11, 32, 3);
		}
		coverBarcodeTextBox->Text = ConvertBytesToText(serialData, 20);
		isCoverBarcodeValid = true;
		laserBarcodeTextBox->Text = ConvertBytesToText(serialData + 24, 16);
		if (memcmp(serialData + 24, ff, 18))
			isLaserBarcodeValid = true;
		else
			isLaserBarcodeValid = false;
		pcbLine1TextBox->Text = ConvertBytesToText(serialData + 44, 10);
		if (memcmp(serialData + 24, ff, 10))
			isPcbLine1Valid = true;
		else
			isPcbLine1Valid = false;
		pcbLine2TextBox->Text = ConvertBytesToText(serialData + 54, 8);
		if (memcmp(serialData + 54, ff, 8))
			isPcbLine2Valid = true;
		else
			isPcbLine2Valid = false;
		hwRevisionTextBox->Text = String::Concat(ConvertBytesToText(serialData + 40, 2), ConvertBytesToText(serialData + 76, 2));
		isHwRevisionValid = true;
		UpdateOkButtonState();
	}
	private: void ApplyCoverBarcode()
	{
		unsigned char* p;
		String^ input;
		unsigned char barcode[20];
		isCoverBarcodeValid = false;
		input = Convert::ToString(coverBarcodeTextBox->Text);
		if (coverBarcodeTextBox->TextLength != 20)
		{
			hMsgHook_ga = SetWindowsHookExA(WH_CBT, &CBTProc, 0, GetCurrentThreadId());
			MessageBox::Show(String::Concat("Cover Barcode must be 20 chars ( 17 alpha-numeric and 3 spaces)", "\n",
				"e.g. [D608CG833907010F0___]"), "Case Barcode", MessageBoxButtons::OK, MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hMsgHook_ga);
			return;
		}
		p = (unsigned char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(input);
		memset(barcode, 0, 20);
		if (HasInvalidChars(p, 20))
		{
			hMsgHook_ga = SetWindowsHookExA(WH_CBT, &CBTProc, 0, GetCurrentThreadId());
			MessageBox::Show(String::Concat("Cover Barcode must be 20 chars.. ( 17 alpha-numeric and 3 spaces)", "\n",
				"e.g. [D608CG833907010F0___]"), "Case Barcode", MessageBoxButtons::OK, MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hMsgHook_ga);
			return;
		}
		memcpy(serialData, p, 20);
		memcpy(firmwareImage + 0x1FF00, p, 20);
		if (driveKeyOffset == 0xA030)
		{
			memcpy(firmwareImage + 0x2E2A, p, 20);
			memcpy(firmwareImage + 0x2C14, p, 20);
		}
		okButton->Enabled = false;
		coverBarcodeTextBox->Clear();
		coverBarcodeTextBox->Text = ConvertBytesToText(serialData, 20);
		isCoverBarcodeValid = true;
		UpdateOkButtonState();
	}
	private: void ApplyHardwareRevision()
	{
		unsigned char* p;
		String^ input;
		isHwRevisionValid = false;
		input = Convert::ToString(hwRevisionTextBox->Text);
		if (hwRevisionTextBox->TextLength != 4)
		{
			hMsgHook_ga = SetWindowsHookExA(WH_CBT, &CBTProc, 0, GetCurrentThreadId());
			MessageBox::Show(String::Concat("Rev must be 4 chars", "\n", "e.g. [A0A1]"), "H/W Rev", MessageBoxButtons::OK,
				MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hMsgHook_ga);
			return;
		}
		p = (unsigned char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(input);
		if (HasInvalidChars(p, 4))
		{
			hMsgHook_ga = SetWindowsHookExA(WH_CBT, &CBTProc, 0, GetCurrentThreadId());
			MessageBox::Show(String::Concat("Rev must be 4 chars", "\n", "e.g. [A0A1]"), "H/W Rev", MessageBoxButtons::OK,
				MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hMsgHook_ga);
			return;
		}
		memcpy(serialData + 40, p, 2);
		memcpy(serialData + 76, p + 2, 2);
		memcpy(firmwareImage + 0x1FF28, p, 2);
		memcpy(firmwareImage + 0x1FF4C, p + 2, 2);
		if (driveKeyOffset == 0xA030)
		{
			memcpy(firmwareImage + 0x2E26, p, 2);
			memcpy(firmwareImage + 0x2E28, p + 2, 2);
		}
		okButton->Enabled = false;
		hwRevisionTextBox->Clear();
		hwRevisionTextBox->Text = String::Concat(ConvertBytesToText(serialData + 40, 2), ConvertBytesToText(serialData + 76, 2));
		isHwRevisionValid = true;
		UpdateOkButtonState();
	}
	private: void ApplyLaserBarcode()
	{
		unsigned char* p;
		String^ input;
		isLaserBarcodeValid = false;
		input = Convert::ToString(laserBarcodeTextBox->Text);
		if (laserBarcodeTextBox->TextLength != 16)
		{
			hMsgHook_ga = SetWindowsHookExA(WH_CBT, &CBTProc, 0, GetCurrentThreadId());
			MessageBox::Show(String::Concat("Laser Barcode must be 16 chars 4 lines of", "\n", "e.g. [8G241076170514XX]"),
				"Laser Barcode", MessageBoxButtons::OK, MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hMsgHook_ga);
			return;
		}
		p = (unsigned char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(input);
		if (HasInvalidChars(p, 16))
		{
			hMsgHook_ga = SetWindowsHookExA(WH_CBT, &CBTProc, 0, GetCurrentThreadId());
			MessageBox::Show(String::Concat("Laser Barcode must be 16 chars 4 lines of", "\n", "e.g. [8G241076170514XX]"),
				"Laser Barcode", MessageBoxButtons::OK, MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hMsgHook_ga);
			return;
		}
		memcpy(serialData + 24, p, 16);
		memcpy(firmwareImage + 0x1FF18, p, 16);
		okButton->Enabled = false;
		laserBarcodeTextBox->Clear();
		laserBarcodeTextBox->Text = ConvertBytesToText(serialData + 24, 16);
		isLaserBarcodeValid = true;
		UpdateOkButtonState();
	}
	private: void ApplyPcbBarcodeLine1()
	{
		unsigned char* p;
		String^ input;
		isPcbLine1Valid = false;
		input = Convert::ToString(pcbLine1TextBox->Text);
		if (pcbLine1TextBox->TextLength != 10)
		{
			hMsgHook_ga = SetWindowsHookExA(WH_CBT, &CBTProc, 0, GetCurrentThreadId());
			MessageBox::Show(String::Concat("PCB barcode first line must be 10 chars", "\n", "e.g. [S4P8731000]"),
				"PCB barcode", MessageBoxButtons::OK, MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hMsgHook_ga);
			return;
		}
		p = (unsigned char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(input);
		if (HasInvalidChars(p, 10))
		{
			hMsgHook_ga = SetWindowsHookExA(WH_CBT, &CBTProc, 0, GetCurrentThreadId());
			MessageBox::Show(String::Concat("PCB barcode first line must be 10 chars", "\n", "e.g. [S4P8731000]"),
				"PCB barcode", MessageBoxButtons::OK, MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hMsgHook_ga);
			return;
		}
		memcpy(serialData + 44, p, 10);
		memcpy(firmwareImage + 0x1FF2C, p, 10);
		okButton->Enabled = false;
		pcbLine1TextBox->Clear();
		pcbLine1TextBox->Text = ConvertBytesToText(serialData + 44, 10);
		isPcbLine1Valid = true;
		UpdateOkButtonState();
	}
	private: void ApplyPcbBarcodeLine2()
	{
		unsigned char* p;
		String^ input;
		isPcbLine2Valid = false;
		input = Convert::ToString(pcbLine2TextBox->Text);
		if (pcbLine2TextBox->TextLength != 8)
		{
			hMsgHook_ga = SetWindowsHookExA(WH_CBT, &CBTProc, 0, GetCurrentThreadId());
			MessageBox::Show(String::Concat("PCB barcode second line must be 8 chars", "\n", "e.g. [00240924]"),
				"PCB barcode", MessageBoxButtons::OK, MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hMsgHook_ga);
			return;
		}
		p = (unsigned char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(input);
		if (HasInvalidChars(p, 8))
		{
			hMsgHook_ga = SetWindowsHookExA(WH_CBT, &CBTProc, 0, GetCurrentThreadId());
			MessageBox::Show(String::Concat("PCB barcode second line must be 8 chars", "\n", "e.g. [00240924]"),
				"PCB barcode", MessageBoxButtons::OK, MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hMsgHook_ga);
			return;
		}
		memcpy(serialData + 54, p, 8);
		serialData[62] = 0;
		serialData[63] = 0;
		memcpy(firmwareImage + 0x1FF36, p, 8);
		firmwareImage[0x1FF3E] = 0;
		firmwareImage[0x1FF3F] = 0;
		okButton->Enabled = false;
		pcbLine2TextBox->Clear();
		pcbLine2TextBox->Text = ConvertBytesToText(serialData + 54, 8);
		isPcbLine2Valid = true;
		UpdateOkButtonState();
	}
	private: void UpdateOkButtonState()
	{
		if (isCoverBarcodeValid & isLaserBarcodeValid & isPcbLine1Valid & isPcbLine2Valid & isHwRevisionValid)
			okButton->Enabled = true;
		else
			okButton->Enabled = false;
	}
	private: void HandleCoverBarcodeLeave(System::Object^ sender, System::EventArgs^ e)
	{
		ApplyCoverBarcode();
	}
	private: void laserBarcodeTextBox_Leave(System::Object^ sender, System::EventArgs^ e)
	{
		ApplyLaserBarcode();
	}
	private: void pcbLine1TextBox_Leave(System::Object^ sender, System::EventArgs^ e)
	{
		ApplyPcbBarcodeLine1();
	}
	private: void pcbLine2TextBox_Leave(System::Object^ sender, System::EventArgs^ e)
	{
		ApplyPcbBarcodeLine2();
	}
	private: void hwRevisionTextBox_Leave(System::Object^ sender, System::EventArgs^ e)
	{
		ApplyHardwareRevision();
	}
	private: void okButton_Click(System::Object^ sender, System::EventArgs^ e)
	{
		SaveFileDialog^ dlg;
		FILE* file;
		String^ path;
		char* name;
		ApplyCoverBarcode();
		ApplyHardwareRevision();
		ApplyLaserBarcode();
		ApplyPcbBarcodeLine1();
		ApplyPcbBarcodeLine2();
		if (firmwareType == 5 && firmwareSubtype == 1)
		{
			memset(serialData + 17, 0, 3);
			memset(firmwareImage + 0x1FF11, 0, 3);
		}
		dlg = gcnew SaveFileDialog();
		dlg->Filter = "Firmware Images (*.bin)|*.bin|All Files (*.*)|*.*";
		dlg->DefaultExt = ".bin";
		dlg->FileName = "dummy_fixed.bin";
		dlg->RestoreDirectory = false;
		if (dlg->ShowDialog() == System::Windows::Forms::DialogResult::OK)
		{
			path = System::IO::Path::GetFullPath(dlg->FileName);
			name = (char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(path);
			savedImagePath = dlg->FileName;
			file = fopen(name, "wb");
			if (!file)
			{
				hMsgHook_ga = SetWindowsHookExA(WH_CBT, &CBTProc, 0, GetCurrentThreadId());
				MessageBox::Show(dlg->FileName->ToString(), "Can't open file", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hMsgHook_ga);
				return;
			}
			fwrite(firmwareImage, 0x40000, 1, file);
			fclose(file);
		}
		else
			this->DialogResult = System::Windows::Forms::DialogResult::Cancel;
	}
	private: void coverBarcodeTextBox_TextChanged(System::Object^ sender, System::EventArgs^ e)
	{
		okButton->Enabled = false;
	}
	private: void pcbLine1TextBox_TextChanged(System::Object^ sender, System::EventArgs^ e)
	{
		okButton->Enabled = false;
	}
	private: void pcbLine2TextBox_TextChanged(System::Object^ sender, System::EventArgs^ e)
	{
		okButton->Enabled = false;
	}
	private: void hwRevisionTextBox_TextChanged(System::Object^ sender, System::EventArgs^ e)
	{
		okButton->Enabled = false;
	}
	private: void laserBarcodeTextBox_TextChanged(System::Object^ sender, System::EventArgs^ e)
	{
		okButton->Enabled = false;
	}
	};
}
