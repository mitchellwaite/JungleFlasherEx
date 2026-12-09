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

	public __gc class FixSerial : public System::Windows::Forms::Form
	{
	public:
		FixSerial(void)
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

	private: System::Windows::Forms::PictureBox* pictureBox1;
	private: System::Windows::Forms::TextBox* textBox1;
	private: System::Windows::Forms::GroupBox* groupBox1;
	private: System::Windows::Forms::PictureBox* pictureBox2;
	private: System::Windows::Forms::GroupBox* groupBox2;
	private: System::Windows::Forms::TextBox* textBox2;
	private: System::Windows::Forms::GroupBox* groupBox3;
	private: System::Windows::Forms::PictureBox* pictureBox3;
	private: System::Windows::Forms::TextBox* textBox3;
	private: System::Windows::Forms::TextBox* textBox4;
	private: System::Windows::Forms::GroupBox* groupBox4;
	private: System::Windows::Forms::TextBox* textBox5;
	private: System::Windows::Forms::Button* button1;
	private: System::Windows::Forms::Button* button2;
	private: System::Windows::Forms::ToolTip* toolTip_0;
	private: System::ComponentModel::IContainer* components;
	public: unsigned char* pByte_0;
	public: unsigned char* pByte_1;
	public: unsigned long uint_0;
	public: unsigned int uint_1;
	public: unsigned int uint_2;
	public: bool bool_0;
	public: bool bool_1;
	public: bool bool_2;
	public: bool bool_3;
	public: bool bool_4;
	public: System::String* string_0;

	private:
		void InitializeComponent(void)
		{
			this->components = new System::ComponentModel::Container();
			System::Resources::ResourceManager *  resources = new System::Resources::ResourceManager(__typeof(JungleFlasher::FixSerial));
			this->pictureBox1 = new System::Windows::Forms::PictureBox();
			this->textBox1 = new System::Windows::Forms::TextBox();
			this->groupBox1 = new System::Windows::Forms::GroupBox();
			this->pictureBox2 = new System::Windows::Forms::PictureBox();
			this->groupBox2 = new System::Windows::Forms::GroupBox();
			this->textBox4 = new System::Windows::Forms::TextBox();
			this->textBox2 = new System::Windows::Forms::TextBox();
			this->groupBox3 = new System::Windows::Forms::GroupBox();
			this->textBox3 = new System::Windows::Forms::TextBox();
			this->pictureBox3 = new System::Windows::Forms::PictureBox();
			this->groupBox4 = new System::Windows::Forms::GroupBox();
			this->textBox5 = new System::Windows::Forms::TextBox();
			this->button1 = new System::Windows::Forms::Button();
			this->button2 = new System::Windows::Forms::Button();
			this->toolTip_0 = new System::Windows::Forms::ToolTip(this->components);
			this->groupBox1->SuspendLayout();
			this->groupBox2->SuspendLayout();
			this->groupBox3->SuspendLayout();
			this->groupBox4->SuspendLayout();
			this->SuspendLayout();
			// 
			// pictureBox1
			// 
			this->pictureBox1->Image = (__try_cast<System::Drawing::Image *  >(resources->GetObject(S"pictureBox1.Image")));
			this->pictureBox1->Location = System::Drawing::Point(24, 24);
			this->pictureBox1->Name = S"pictureBox1";
			this->pictureBox1->Size = System::Drawing::Size(32, 32);
			this->pictureBox1->TabIndex = 0;
			this->pictureBox1->TabStop = false;
			this->toolTip_0->SetToolTip(this->pictureBox1, S"Click to see an Example");
			this->pictureBox1->Click += new System::EventHandler(this, pictureBox1_Click);
			this->pictureBox1->MouseEnter += new System::EventHandler(this, pictureBox1_MouseEnter);
			this->pictureBox1->MouseLeave += new System::EventHandler(this, pictureBox1_MouseLeave);
			// 
			// textBox1
			// 
			this->textBox1->Font = new System::Drawing::Font(S"Courier New", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (System::Byte)0);
			this->textBox1->Location = System::Drawing::Point(16, 72);
			this->textBox1->MaxLength = 16;
			this->textBox1->Multiline = true;
			this->textBox1->Name = S"textBox1";
			this->textBox1->Size = System::Drawing::Size(48, 80);
			this->textBox1->TabIndex = 4;
			this->textBox1->Text = S"8G241076170514XX";
			this->toolTip_0->SetToolTip(this->textBox1, S"Enter 16 digit barcode from drive laser, 4 x 4 ends in XX");
			this->textBox1->TextChanged += new System::EventHandler(this, textBox1_TextChanged);
			this->textBox1->Leave += new System::EventHandler(this, textBox1_Leave);
			// 
			// groupBox1
			// 
			this->groupBox1->Controls->Add(this->pictureBox1);
			this->groupBox1->Controls->Add(this->textBox1);
			this->groupBox1->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->groupBox1->Location = System::Drawing::Point(320, 16);
			this->groupBox1->Name = S"groupBox1";
			this->groupBox1->Size = System::Drawing::Size(80, 168);
			this->groupBox1->TabIndex = 2;
			this->groupBox1->TabStop = false;
			this->groupBox1->Text = S"Laser";
			// 
			// pictureBox2
			// 
			this->pictureBox2->Image = (__try_cast<System::Drawing::Image *  >(resources->GetObject(S"pictureBox2.Image")));
			this->pictureBox2->Location = System::Drawing::Point(136, 32);
			this->pictureBox2->Name = S"pictureBox2";
			this->pictureBox2->Size = System::Drawing::Size(48, 48);
			this->pictureBox2->TabIndex = 3;
			this->pictureBox2->TabStop = false;
			this->toolTip_0->SetToolTip(this->pictureBox2, S"Click to see an Example");
			this->pictureBox2->Click += new System::EventHandler(this, pictureBox2_Click);
			this->pictureBox2->MouseEnter += new System::EventHandler(this, pictureBox2_MouseEnter);
			this->pictureBox2->MouseLeave += new System::EventHandler(this, pictureBox2_MouseLeave);
			// 
			// groupBox2
			// 
			this->groupBox2->Controls->Add(this->textBox4);
			this->groupBox2->Controls->Add(this->textBox2);
			this->groupBox2->Controls->Add(this->pictureBox2);
			this->groupBox2->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->groupBox2->Location = System::Drawing::Point(16, 128);
			this->groupBox2->Name = S"groupBox2";
			this->groupBox2->Size = System::Drawing::Size(192, 96);
			this->groupBox2->TabIndex = 4;
			this->groupBox2->TabStop = false;
			this->groupBox2->Text = S"PCB";
			// 
			// textBox4
			// 
			this->textBox4->Font = new System::Drawing::Font(S"Courier New", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (System::Byte)0);
			this->textBox4->Location = System::Drawing::Point(16, 56);
			this->textBox4->MaxLength = 8;
			this->textBox4->Name = S"textBox4";
			this->textBox4->Size = System::Drawing::Size(88, 26);
			this->textBox4->TabIndex = 6;
			this->textBox4->Text = S"00240924";
			this->toolTip_0->SetToolTip(this->textBox4, S"Enter 8 digit third row of PCB label");
			this->textBox4->TextChanged += new System::EventHandler(this, textBox4_TextChanged);
			this->textBox4->Leave += new System::EventHandler(this, textBox4_Leave);
			// 
			// textBox2
			// 
			this->textBox2->Font = new System::Drawing::Font(S"Courier New", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (System::Byte)0);
			this->textBox2->Location = System::Drawing::Point(16, 24);
			this->textBox2->MaxLength = 10;
			this->textBox2->Name = S"textBox2";
			this->textBox2->Size = System::Drawing::Size(112, 26);
			this->textBox2->TabIndex = 5;
			this->textBox2->Text = S"S4P8731000";
			this->toolTip_0->SetToolTip(this->textBox2, S"Enter 10 digit second row of PCB label");
			this->textBox2->TextChanged += new System::EventHandler(this, textBox2_TextChanged);
			this->textBox2->Leave += new System::EventHandler(this, textBox2_Leave);
			// 
			// groupBox3
			// 
			this->groupBox3->Controls->Add(this->textBox3);
			this->groupBox3->Controls->Add(this->pictureBox3);
			this->groupBox3->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->groupBox3->Location = System::Drawing::Point(16, 16);
			this->groupBox3->Name = S"groupBox3";
			this->groupBox3->Size = System::Drawing::Size(288, 104);
			this->groupBox3->TabIndex = 5;
			this->groupBox3->TabStop = false;
			this->groupBox3->Text = S"Cover";
			// 
			// textBox3
			// 
			this->textBox3->Font = new System::Drawing::Font(S"Courier New", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (System::Byte)0);
			this->textBox3->Location = System::Drawing::Point(41, 24);
			this->textBox3->MaxLength = 20;
			this->textBox3->Name = S"textBox3";
			this->textBox3->Size = System::Drawing::Size(206, 26);
			this->textBox3->TabIndex = 3;
			this->textBox3->Text = S"D608CG83290200BCZ   ";
			this->toolTip_0->SetToolTip(this->textBox3, S"Enter 17 digit barcode from drive lid");
			this->textBox3->TextChanged += new System::EventHandler(this, textBox3_TextChanged);
			// 
			// pictureBox3
			// 
			this->pictureBox3->Image = (__try_cast<System::Drawing::Image *  >(resources->GetObject(S"pictureBox3.Image")));
			this->pictureBox3->Location = System::Drawing::Point(14, 56);
			this->pictureBox3->Name = S"pictureBox3";
			this->pictureBox3->Size = System::Drawing::Size(260, 40);
			this->pictureBox3->TabIndex = 0;
			this->pictureBox3->TabStop = false;
			// 
			// groupBox4
			// 
			this->groupBox4->Controls->Add(this->textBox5);
			this->groupBox4->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->groupBox4->Location = System::Drawing::Point(224, 128);
			this->groupBox4->Name = S"groupBox4";
			this->groupBox4->Size = System::Drawing::Size(80, 56);
			this->groupBox4->TabIndex = 6;
			this->groupBox4->TabStop = false;
			this->groupBox4->Text = S"HW Ver";
			// 
			// textBox5
			// 
			this->textBox5->Font = new System::Drawing::Font(S"Courier New", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (System::Byte)0);
			this->textBox5->Location = System::Drawing::Point(16, 16);
			this->textBox5->MaxLength = 4;
			this->textBox5->Name = S"textBox5";
			this->textBox5->Size = System::Drawing::Size(48, 26);
			this->textBox5->TabIndex = 7;
			this->textBox5->Text = S"A0A1";
			this->toolTip_0->SetToolTip(this->textBox5, S"Enter H/W rev from Lid label");
			this->textBox5->TextChanged += new System::EventHandler(this, textBox5_TextChanged);
			this->textBox5->Leave += new System::EventHandler(this, textBox5_Leave);
			// 
			// button1
			// 
			this->button1->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->button1->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button1->Location = System::Drawing::Point(224, 192);
			this->button1->Name = S"button1";
			this->button1->Size = System::Drawing::Size(80, 32);
			this->button1->TabIndex = 1;
			this->button1->Text = S"OK";
			this->button1->Click += new System::EventHandler(this, button1_Click);
			// 
			// button2
			// 
			this->button2->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->button2->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button2->Location = System::Drawing::Point(320, 192);
			this->button2->Name = S"button2";
			this->button2->Size = System::Drawing::Size(80, 32);
			this->button2->TabIndex = 2;
			this->button2->Text = S"Cancel";
			// 
			// FixSerial
			// 
			this->AcceptButton = this->button1;
			this->AutoScaleBaseSize = System::Drawing::Size(5, 13);
			this->CancelButton = this->button2;
			this->ClientSize = System::Drawing::Size(418, 240);
			this->ControlBox = false;
			this->Controls->Add(this->button2);
			this->Controls->Add(this->button1);
			this->Controls->Add(this->groupBox4);
			this->Controls->Add(this->groupBox3);
			this->Controls->Add(this->groupBox2);
			this->Controls->Add(this->groupBox1);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->Icon = (__try_cast<System::Drawing::Icon *  >(resources->GetObject(S"$this.Icon")));
			this->Name = S"FixSerial";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = S"Update Serial Info";
			this->Load += new System::EventHandler(this, FixSerial_Load);
			this->groupBox1->ResumeLayout(false);
			this->groupBox2->ResumeLayout(false);
			this->groupBox3->ResumeLayout(false);
			this->groupBox4->ResumeLayout(false);
			this->ResumeLayout(false);

		}

	public: System::String* method_0(unsigned char* pByte_2, unsigned int uint_3)
	{
		String* hex;
		String* text;
		char buf[1];
		for (unsigned int i = 0; i < uint_3; i++)
		{
			if (pByte_2[i] >= 32 && pByte_2[i] <= 126)
			{
				if (pByte_2[i] >= 97 && pByte_2[i] <= 122)
					pByte_2[i] = pByte_2[i] - 32;
				sprintf(buf, "%c", pByte_2[i]);
				hex = "";
				hex = String::Concat(hex, new String(buf));
				text = String::Concat(text, hex);
			}
			else
				text = String::Concat(text, S"?");
		}
		return text;
	}
	public: int method_1(unsigned char* pByte_2, unsigned int uint_3)
	{
		for (unsigned int i = 0; i < uint_3; i++)
		{
			if (pByte_2[i] == 32)
				continue;
			if (pByte_2[i] >= 48 && pByte_2[i] <= 57)
				continue;
			if (pByte_2[i] >= 97 && pByte_2[i] <= 122)
				continue;
			if (pByte_2[i] >= 65 && pByte_2[i] <= 90)
				continue;
			return 1;
		}
		return 0;
	}
	private: void FixSerial_Load(System::Object* sender, System::EventArgs* e)
	{
		unsigned char ff[18] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
			0xFF, 0xFF};
		if (uint_1 == 5 && uint_2 == 1)
		{
			memset(pByte_0 + 17, 32, 3);
			memset(pByte_1 + 0x1FF11, 32, 3);
		}
		textBox3->Text = method_0(pByte_0, 20);
		bool_0 = true;
		textBox1->Text = method_0(pByte_0 + 24, 16);
		if (memcmp(pByte_0 + 24, ff, 18))
			bool_1 = true;
		else
			bool_1 = false;
		textBox2->Text = method_0(pByte_0 + 44, 10);
		if (memcmp(pByte_0 + 24, ff, 10))
			bool_2 = true;
		else
			bool_2 = false;
		textBox4->Text = method_0(pByte_0 + 54, 8);
		if (memcmp(pByte_0 + 54, ff, 8))
			bool_3 = true;
		else
			bool_3 = false;
		textBox5->Text = String::Concat(method_0(pByte_0 + 40, 2), method_0(pByte_0 + 76, 2));
		bool_4 = true;
		method_7();
	}
	private: void method_2()
	{
		unsigned char* p;
		String* text;
		unsigned char barcode[20];
		bool_0 = false;
		text = Convert::ToString(textBox3->Text);
		if (textBox3->TextLength != 20)
		{
			hMsgHook_ga = SetWindowsHookExA(WH_CBT, &CBTProc, 0, GetCurrentThreadId());
			MessageBox::Show(String::Concat(S"Cover Barcode must be 20 chars ( 17 alpha-numeric and 3 spaces)", S"\n",
				S"e.g. [D608CG833907010F0___]"), S"Case Barcode", MessageBoxButtons::OK, MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hMsgHook_ga);
			return;
		}
		p = (unsigned char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(text);
		memset(barcode, 0, 20);
		if (method_1(p, 20))
		{
			hMsgHook_ga = SetWindowsHookExA(WH_CBT, &CBTProc, 0, GetCurrentThreadId());
			MessageBox::Show(String::Concat(S"Cover Barcode must be 20 chars.. ( 17 alpha-numeric and 3 spaces)", S"\n",
				S"e.g. [D608CG833907010F0___]"), S"Case Barcode", MessageBoxButtons::OK, MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hMsgHook_ga);
			return;
		}
		memcpy(pByte_0, p, 20);
		memcpy(pByte_1 + 0x1FF00, p, 20);
		if (uint_0 == 0xA030)
		{
			memcpy(pByte_1 + 0x2E2A, p, 20);
			memcpy(pByte_1 + 0x2C14, p, 20);
		}
		button1->Enabled = false;
		textBox3->Clear();
		textBox3->Text = method_0(pByte_0, 20);
		bool_0 = true;
		method_7();
	}
	private: void method_3()
	{
		unsigned char* p;
		String* text;
		bool_4 = false;
		text = Convert::ToString(textBox5->Text);
		if (textBox5->TextLength != 4)
		{
			hMsgHook_ga = SetWindowsHookExA(WH_CBT, &CBTProc, 0, GetCurrentThreadId());
			MessageBox::Show(String::Concat(S"Rev must be 4 chars", S"\n", S"e.g. [A0A1]"), S"H/W Rev", MessageBoxButtons::OK,
				MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hMsgHook_ga);
			return;
		}
		p = (unsigned char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(text);
		if (method_1(p, 4))
		{
			hMsgHook_ga = SetWindowsHookExA(WH_CBT, &CBTProc, 0, GetCurrentThreadId());
			MessageBox::Show(String::Concat(S"Rev must be 4 chars", S"\n", S"e.g. [A0A1]"), S"H/W Rev", MessageBoxButtons::OK,
				MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hMsgHook_ga);
			return;
		}
		memcpy(pByte_0 + 40, p, 2);
		memcpy(pByte_0 + 76, p + 2, 2);
		memcpy(pByte_1 + 0x1FF28, p, 2);
		memcpy(pByte_1 + 0x1FF4C, p + 2, 2);
		if (uint_0 == 0xA030)
		{
			memcpy(pByte_1 + 0x2E26, p, 2);
			memcpy(pByte_1 + 0x2E28, p + 2, 2);
		}
		button1->Enabled = false;
		textBox5->Clear();
		textBox5->Text = String::Concat(method_0(pByte_0 + 40, 2), method_0(pByte_0 + 76, 2));
		bool_4 = true;
		method_7();
	}
	private: void method_4()
	{
		unsigned char* p;
		String* text;
		bool_1 = false;
		text = Convert::ToString(textBox1->Text);
		if (textBox1->TextLength != 16)
		{
			hMsgHook_ga = SetWindowsHookExA(WH_CBT, &CBTProc, 0, GetCurrentThreadId());
			MessageBox::Show(String::Concat(S"Laser Barcode must be 16 chars 4 lines of", S"\n", S"e.g. [8G241076170514XX]"),
				S"Laser Barcode", MessageBoxButtons::OK, MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hMsgHook_ga);
			return;
		}
		p = (unsigned char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(text);
		if (method_1(p, 16))
		{
			hMsgHook_ga = SetWindowsHookExA(WH_CBT, &CBTProc, 0, GetCurrentThreadId());
			MessageBox::Show(String::Concat(S"Laser Barcode must be 16 chars 4 lines of", S"\n", S"e.g. [8G241076170514XX]"),
				S"Laser Barcode", MessageBoxButtons::OK, MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hMsgHook_ga);
			return;
		}
		memcpy(pByte_0 + 24, p, 16);
		memcpy(pByte_1 + 0x1FF18, p, 16);
		button1->Enabled = false;
		textBox1->Clear();
		textBox1->Text = method_0(pByte_0 + 24, 16);
		bool_1 = true;
		method_7();
	}
	private: void method_5()
	{
		unsigned char* p;
		String* text;
		bool_2 = false;
		text = Convert::ToString(textBox2->Text);
		if (textBox2->TextLength != 10)
		{
			hMsgHook_ga = SetWindowsHookExA(WH_CBT, &CBTProc, 0, GetCurrentThreadId());
			MessageBox::Show(String::Concat(S"PCB barcode first line must be 10 chars", S"\n", S"e.g. [S4P8731000]"),
				S"PCB barcode", MessageBoxButtons::OK, MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hMsgHook_ga);
			return;
		}
		p = (unsigned char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(text);
		if (method_1(p, 10))
		{
			hMsgHook_ga = SetWindowsHookExA(WH_CBT, &CBTProc, 0, GetCurrentThreadId());
			MessageBox::Show(String::Concat(S"PCB barcode first line must be 10 chars", S"\n", S"e.g. [S4P8731000]"),
				S"PCB barcode", MessageBoxButtons::OK, MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hMsgHook_ga);
			return;
		}
		memcpy(pByte_0 + 44, p, 10);
		memcpy(pByte_1 + 0x1FF2C, p, 10);
		button1->Enabled = false;
		textBox2->Clear();
		textBox2->Text = method_0(pByte_0 + 44, 10);
		bool_2 = true;
		method_7();
	}
	private: void method_6()
	{
		unsigned char* p;
		String* text;
		bool_3 = false;
		text = Convert::ToString(textBox4->Text);
		if (textBox4->TextLength != 8)
		{
			hMsgHook_ga = SetWindowsHookExA(WH_CBT, &CBTProc, 0, GetCurrentThreadId());
			MessageBox::Show(String::Concat(S"PCB barcode second line must be 8 chars", S"\n", S"e.g. [00240924]"),
				S"PCB barcode", MessageBoxButtons::OK, MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hMsgHook_ga);
			return;
		}
		p = (unsigned char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(text);
		if (method_1(p, 8))
		{
			hMsgHook_ga = SetWindowsHookExA(WH_CBT, &CBTProc, 0, GetCurrentThreadId());
			MessageBox::Show(String::Concat(S"PCB barcode second line must be 8 chars", S"\n", S"e.g. [00240924]"),
				S"PCB barcode", MessageBoxButtons::OK, MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hMsgHook_ga);
			return;
		}
		memcpy(pByte_0 + 54, p, 8);
		pByte_0[62] = 0;
		pByte_0[63] = 0;
		memcpy(pByte_1 + 0x1FF36, p, 8);
		pByte_1[0x1FF3E] = 0;
		pByte_1[0x1FF3F] = 0;
		button1->Enabled = false;
		textBox4->Clear();
		textBox4->Text = method_0(pByte_0 + 54, 8);
		bool_3 = true;
		method_7();
	}
	private: void method_7()
	{
		if (bool_0 & bool_1 & bool_2 & bool_3 & bool_4)
			button1->Enabled = true;
		else
			button1->Enabled = false;
	}
	private: void method_8(System::Object* sender, System::EventArgs* e)
	{
		method_2();
	}
	private: void textBox1_Leave(System::Object* sender, System::EventArgs* e)
	{
		method_4();
	}
	private: void textBox2_Leave(System::Object* sender, System::EventArgs* e)
	{
		method_5();
	}
	private: void textBox4_Leave(System::Object* sender, System::EventArgs* e)
	{
		method_6();
	}
	private: void textBox5_Leave(System::Object* sender, System::EventArgs* e)
	{
		method_3();
	}
	private: void button1_Click(System::Object* sender, System::EventArgs* e)
	{
		SaveFileDialog* dlg;
		FILE* file;
		String* path;
		char* name;
		method_2();
		method_3();
		method_4();
		method_5();
		method_6();
		if (uint_1 == 5 && uint_2 == 1)
		{
			memset(pByte_0 + 17, 0, 3);
			memset(pByte_1 + 0x1FF11, 0, 3);
		}
		dlg = new SaveFileDialog();
		dlg->Filter = S"Firmware Images (*.bin)|*.bin|All Files (*.*)|*.*";
		dlg->DefaultExt = S".bin";
		dlg->FileName = S"dummy_fixed.bin";
		dlg->RestoreDirectory = false;
		if (dlg->ShowDialog() == DialogResult::OK)
		{
			path = System::IO::Path::GetFullPath(dlg->FileName);
			name = (char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(path);
			string_0 = dlg->FileName;
			file = fopen(name, "wb");
			if (!file)
			{
				hMsgHook_ga = SetWindowsHookExA(WH_CBT, &CBTProc, 0, GetCurrentThreadId());
				MessageBox::Show(dlg->FileName->ToString(), S"Can't open file", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hMsgHook_ga);
				return;
			}
			fwrite(pByte_1, 0x40000, 1, file);
			fclose(file);
		}
		else
			this->DialogResult = System::Windows::Forms::DialogResult::Cancel;
	}
	private: void textBox3_TextChanged(System::Object* sender, System::EventArgs* e)
	{
		button1->Enabled = false;
	}
	private: void textBox2_TextChanged(System::Object* sender, System::EventArgs* e)
	{
		button1->Enabled = false;
	}
	private: void textBox4_TextChanged(System::Object* sender, System::EventArgs* e)
	{
		button1->Enabled = false;
	}
	private: void textBox5_TextChanged(System::Object* sender, System::EventArgs* e)
	{
		button1->Enabled = false;
	}
	private: void textBox1_TextChanged(System::Object* sender, System::EventArgs* e)
	{
		button1->Enabled = false;
	}
	private: System::Void pictureBox2_Click(System::Object *  sender, System::EventArgs *  e)
			 {
				 try
				 {
					 System::Diagnostics::Process::Start(S"http://www.jungleflasher.net/files/IMAGE_095.jpg");
				 }
				 catch (Exception* ex)
				 {
					 hMsgHook_ga = SetWindowsHookExA(WH_CBT, &CBTProc, 0, GetCurrentThreadId());
					 MessageBox::Show(ex->Message, this->Text, MessageBoxButtons::OK, MessageBoxIcon::Error);
					 UnhookWindowsHookEx(hMsgHook_ga);
				 }
			 }
	private: System::Void pictureBox1_Click(System::Object *  sender, System::EventArgs *  e)
			 {
				 try
				 {
					 System::Diagnostics::Process::Start(S"http://www.jungleflasher.net/files/IMAGE_094.jpg");
				 }
				 catch (Exception* ex)
				 {
					 hMsgHook_ga = SetWindowsHookExA(WH_CBT, &CBTProc, 0, GetCurrentThreadId());
					 MessageBox::Show(ex->Message, this->Text, MessageBoxButtons::OK, MessageBoxIcon::Error);
					 UnhookWindowsHookEx(hMsgHook_ga);
				 }
			 }
	private: void pictureBox2_MouseEnter(System::Object* sender, System::EventArgs* e)
	{
		Cursor = Cursors::Hand;
	}
	private: void pictureBox2_MouseLeave(System::Object* sender, System::EventArgs* e)
	{
		Cursor = Cursors::Arrow;
	}
	private: void pictureBox1_MouseEnter(System::Object* sender, System::EventArgs* e)
	{
		Cursor = Cursors::Hand;
	}
	private: void pictureBox1_MouseLeave(System::Object* sender, System::EventArgs* e)
	{
		Cursor = Cursors::Arrow;
	}
	};
}
