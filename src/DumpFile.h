#pragma once
// JungleFlasher's DumpFile (reference: ns0.DumpFile), laid out as the VS .NET 2003 designer writes a form: the whole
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

	public __gc class DumpFile : public System::Windows::Forms::Form
	{
	public:
		DumpFile(void)
		{
			InitializeComponent();
		}

	protected:
		void Dispose(Boolean disposing)
		{
			if (disposing && container_0)
			{
				container_0->Dispose();
			}
			__super::Dispose(disposing);
		}

	private: System::Windows::Forms::TextBox* textBox5;
	private: System::Windows::Forms::Button* button5;
	private: System::Windows::Forms::Button* button4;
	private: System::Windows::Forms::TextBox* textBox8;
	private: System::Windows::Forms::Button* button7;
	private: System::Windows::Forms::TextBox* textBox1;
	private: System::Windows::Forms::Button* button1;
	private: System::Windows::Forms::Button* button3;
	private: System::Windows::Forms::Label* label15;
	private: System::Windows::Forms::Label* label1;
	private: System::Windows::Forms::Label* label2;
	private: System::Windows::Forms::Button* button2;
	private: System::Windows::Forms::TextBox* textBox2;
	private: System::Windows::Forms::Label* label3;
	private: System::ComponentModel::Container* container_0;
	private: unsigned char* pByte_0;
	private: unsigned char* pByte_1;
	private: unsigned char* pByte_2;
	private: unsigned char* pByte_3;
	public: unsigned char* pByte_4;
	public: bool bool_0;
	public: bool bool_1;
	public: bool bool_2;
	public: bool bool_3;
	public: System::String* string_0;
	public: bool bool_4;
	public: System::String* string_1;

	private:
		void InitializeComponent(void)
		{
			System::Resources::ResourceManager *  resources = new System::Resources::ResourceManager(__typeof(JungleFlasher::DumpFile));
			this->textBox5 = new System::Windows::Forms::TextBox();
			this->button5 = new System::Windows::Forms::Button();
			this->button4 = new System::Windows::Forms::Button();
			this->textBox8 = new System::Windows::Forms::TextBox();
			this->button7 = new System::Windows::Forms::Button();
			this->textBox1 = new System::Windows::Forms::TextBox();
			this->button1 = new System::Windows::Forms::Button();
			this->button3 = new System::Windows::Forms::Button();
			this->label15 = new System::Windows::Forms::Label();
			this->label1 = new System::Windows::Forms::Label();
			this->label2 = new System::Windows::Forms::Label();
			this->button2 = new System::Windows::Forms::Button();
			this->textBox2 = new System::Windows::Forms::TextBox();
			this->label3 = new System::Windows::Forms::Label();
			this->SuspendLayout();
			// 
			// textBox5
			// 
			this->textBox5->Location = System::Drawing::Point(64, 72);
			this->textBox5->Name = S"textBox5";
			this->textBox5->ReadOnly = true;
			this->textBox5->Size = System::Drawing::Size(424, 20);
			this->textBox5->TabIndex = 23;
			this->textBox5->Text = S"";
			this->textBox5->TextChanged += new System::EventHandler(this, textBox5_TextChanged);
			// 
			// button5
			// 
			this->button5->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button5->Location = System::Drawing::Point(16, 72);
			this->button5->Name = S"button5";
			this->button5->Size = System::Drawing::Size(36, 20);
			this->button5->TabIndex = 24;
			this->button5->Text = S"...";
			this->button5->Click += new System::EventHandler(this, button5_Click);
			// 
			// button4
			// 
			this->button4->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button4->Location = System::Drawing::Point(16, 24);
			this->button4->Name = S"button4";
			this->button4->Size = System::Drawing::Size(36, 20);
			this->button4->TabIndex = 25;
			this->button4->Text = S"...";
			this->button4->Click += new System::EventHandler(this, button4_Click);
			// 
			// textBox8
			// 
			this->textBox8->Location = System::Drawing::Point(64, 24);
			this->textBox8->Name = S"textBox8";
			this->textBox8->ReadOnly = true;
			this->textBox8->Size = System::Drawing::Size(424, 20);
			this->textBox8->TabIndex = 26;
			this->textBox8->Text = S"";
			this->textBox8->TextChanged += new System::EventHandler(this, textBox8_TextChanged);
			// 
			// button7
			// 
			this->button7->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button7->Location = System::Drawing::Point(16, 120);
			this->button7->Name = S"button7";
			this->button7->Size = System::Drawing::Size(36, 20);
			this->button7->TabIndex = 27;
			this->button7->Text = S"...";
			this->button7->Click += new System::EventHandler(this, button7_Click);
			// 
			// textBox1
			// 
			this->textBox1->Location = System::Drawing::Point(64, 120);
			this->textBox1->Name = S"textBox1";
			this->textBox1->ReadOnly = true;
			this->textBox1->Size = System::Drawing::Size(424, 20);
			this->textBox1->TabIndex = 28;
			this->textBox1->Text = S"";
			this->textBox1->TextChanged += new System::EventHandler(this, textBox1_TextChanged);
			// 
			// button1
			// 
			this->button1->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->button1->Enabled = false;
			this->button1->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button1->Location = System::Drawing::Point(288, 200);
			this->button1->Name = S"button1";
			this->button1->Size = System::Drawing::Size(80, 24);
			this->button1->TabIndex = 30;
			this->button1->Text = S"OK";
			this->button1->Click += new System::EventHandler(this, button1_Click);
			// 
			// button3
			// 
			this->button3->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->button3->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button3->Location = System::Drawing::Point(136, 200);
			this->button3->Name = S"button3";
			this->button3->Size = System::Drawing::Size(80, 24);
			this->button3->TabIndex = 32;
			this->button3->Text = S"Cancel";
			// 
			// label15
			// 
			this->label15->Location = System::Drawing::Point(64, 8);
			this->label15->Name = S"label15";
			this->label15->Size = System::Drawing::Size(88, 16);
			this->label15->TabIndex = 33;
			this->label15->Text = S"Key.bin";
			// 
			// label1
			// 
			this->label1->Location = System::Drawing::Point(64, 56);
			this->label1->Name = S"label1";
			this->label1->Size = System::Drawing::Size(88, 16);
			this->label1->TabIndex = 34;
			this->label1->Text = S"Inquiry.bin";
			// 
			// label2
			// 
			this->label2->Location = System::Drawing::Point(64, 104);
			this->label2->Name = S"label2";
			this->label2->Size = System::Drawing::Size(88, 16);
			this->label2->TabIndex = 35;
			this->label2->Text = S"Identify.bin";
			// 
			// button2
			// 
			this->button2->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button2->Location = System::Drawing::Point(16, 168);
			this->button2->Name = S"button2";
			this->button2->Size = System::Drawing::Size(36, 20);
			this->button2->TabIndex = 36;
			this->button2->Text = S"...";
			this->button2->Click += new System::EventHandler(this, button2_Click);
			// 
			// textBox2
			// 
			this->textBox2->Location = System::Drawing::Point(64, 168);
			this->textBox2->Name = S"textBox2";
			this->textBox2->ReadOnly = true;
			this->textBox2->Size = System::Drawing::Size(424, 20);
			this->textBox2->TabIndex = 37;
			this->textBox2->Text = S"";
			// 
			// label3
			// 
			this->label3->Location = System::Drawing::Point(64, 152);
			this->label3->Name = S"label3";
			this->label3->Size = System::Drawing::Size(88, 16);
			this->label3->TabIndex = 38;
			this->label3->Text = S"Serial.bin";
			// 
			// DumpFile
			// 
			this->AutoScaleBaseSize = System::Drawing::Size(5, 13);
			this->ClientSize = System::Drawing::Size(506, 240);
			this->ControlBox = false;
			this->Controls->Add(this->label3);
			this->Controls->Add(this->textBox2);
			this->Controls->Add(this->button2);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->label1);
			this->Controls->Add(this->label15);
			this->Controls->Add(this->button3);
			this->Controls->Add(this->button1);
			this->Controls->Add(this->textBox1);
			this->Controls->Add(this->textBox8);
			this->Controls->Add(this->textBox5);
			this->Controls->Add(this->button7);
			this->Controls->Add(this->button4);
			this->Controls->Add(this->button5);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->Icon = (__try_cast<System::Drawing::Icon *  >(resources->GetObject(S"$this.Icon")));
			this->Location = System::Drawing::Point(150, 150);
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = S"DumpFile";
			this->ShowInTaskbar = false;
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = S"Load DVDKey Extracts";
			this->Load += new System::EventHandler(this, DumpFile_Load);
			this->Closed += new System::EventHandler(this, DumpFile_Closed);
			this->ResumeLayout(false);

		}

	private: void DumpFile_Load(System::Object* sender, System::EventArgs* e)
	{
		String* msg;
		int result;
		msg = String::Concat(S"You are about to generate a Dummy.bin from previously     ", S"\n");
		msg = String::Concat(msg, S"dumped files. This is intended for Legacy support only ", S"\n");
		msg = String::Concat(msg, S"and creating a Dummy.bin in this way will mean ", S"\n");
		msg = String::Concat(msg, S"certain drive specific info will be missing!", S"\n");
		msg = String::Concat(msg, S"Only use this method if the drive is no longer available.", S"\n\n");
		msg = String::Concat(msg, S"If possible you should re-extract your drive info with the", S"\n");
		msg = String::Concat(msg, S"latest tools..", "\n");
		msg = String::Concat(msg, S"        1. JungleFlasher, this tool - DVDKey32 Tab", S"\n");
		msg = String::Concat(msg, S"        2. Dosflash 1.7+", S"\n");
		msg = String::Concat(msg, S"        3. DVDKey32 0.7+", S"\n");
		msg = String::Concat(msg, S"Do you wish to proceed anyway ?", S"\n");
		hDumpFileHook = SetWindowsHookExA(WH_CBT, &CBTProcDvdKey, 0, GetCurrentThreadId());
		result = MessageBox::Show(msg, S"Load from dump files", MessageBoxButtons::YesNo, MessageBoxIcon::Hand,
			MessageBoxDefaultButton::Button2);
		UnhookWindowsHookEx(hDumpFileHook);
		if (result == DialogResult::No)
			Close();
		bool_0 = false;
		bool_1 = false;
		bool_2 = false;
		bool_3 = false;
	}
	private: void button4_Click(System::Object* sender, System::EventArgs* e)
	{
		OpenFileDialog* dlg;
		FILE* file;
		String* path;
		int size;
		char* name;
		unsigned char key[16];
		bool_0 = false;
		dlg = new OpenFileDialog();
		dlg->Filter = S"Key file (*.bin)|*.bin|All Files (*.*)|*.*";
		dlg->FileName = S"Key.bin";
		dlg->DefaultExt = S".bin";
		dlg->CheckFileExists = true;
		dlg->CheckPathExists = true;
		dlg->RestoreDirectory = false;
		if (bool_4)
			dlg->InitialDirectory = string_1;
		if (dlg->ShowDialog() == DialogResult::OK)
		{
			path = System::IO::Path::GetFullPath(dlg->FileName);
			name = (char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(path);
			file = fopen(name, "rb");
			if (!file)
			{
				hDumpFileHook = SetWindowsHookExA(WH_CBT, &CBTProcDvdKey, 0, GetCurrentThreadId());
				MessageBox::Show(dlg->FileName->ToString(), S"Can't open file", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hDumpFileHook);
				textBox8->Text = "";
				bool_0 = false;
				return;
			}
			fseek(file, 0, SEEK_END);
			size = ftell(file);
			rewind(file);
			if (size != 16)
			{
				hDumpFileHook = SetWindowsHookExA(WH_CBT, &CBTProcDvdKey, 0, GetCurrentThreadId());
				MessageBox::Show(S"Key file should be 16 bytes", S"Loading File", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hDumpFileHook);
				fclose(file);
				textBox8->Text = "";
				bool_0 = false;
				return;
			}
			if (fread(key, 16, 1, file) != 1)
			{
				hDumpFileHook = SetWindowsHookExA(WH_CBT, &CBTProcDvdKey, 0, GetCurrentThreadId());
				MessageBox::Show(S"Key file should be 16 bytes", S"Loading File", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hDumpFileHook);
				fclose(file);
				textBox8->Text = "";
				bool_0 = false;
				return;
			}
			bool_0 = true;
			textBox8->Text = dlg->FileName;
			if (!pByte_2)
				pByte_2 = (unsigned char*)malloc(16);
			memcpy(pByte_2, key, 16);
			fclose(file);
		}
	}
	private: void button5_Click(System::Object* sender, System::EventArgs* e)
	{
		OpenFileDialog* dlg;
		FILE* file;
		String* path;
		int size;
		char* name;
		unsigned char inquiry[96];
		bool_1 = false;
		dlg = new OpenFileDialog();
		dlg->Filter = S"Inquiry file (*.bin)|*.bin|All Files (*.*)|*.*";
		dlg->FileName = S"Inquiry.bin";
		dlg->DefaultExt = S".bin";
		dlg->CheckFileExists = true;
		dlg->CheckPathExists = true;
		dlg->RestoreDirectory = false;
		if (bool_4)
			dlg->InitialDirectory = string_1;
		if (dlg->ShowDialog() == DialogResult::OK)
		{
			path = System::IO::Path::GetFullPath(dlg->FileName);
			name = (char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(path);
			file = fopen(name, "rb");
			if (!file)
			{
				hDumpFileHook = SetWindowsHookExA(WH_CBT, &CBTProcDvdKey, 0, GetCurrentThreadId());
				MessageBox::Show(dlg->FileName->ToString(), S"Can't open file", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hDumpFileHook);
				textBox5->Text = "";
				bool_1 = false;
				return;
			}
			fseek(file, 0, SEEK_END);
			size = ftell(file);
			rewind(file);
			if (size != 96)
			{
				hDumpFileHook = SetWindowsHookExA(WH_CBT, &CBTProcDvdKey, 0, GetCurrentThreadId());
				MessageBox::Show(this, S"Inquiry file should be 96 bytes", S"Loading File", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hDumpFileHook);
				fclose(file);
				textBox5->Text = "";
				bool_1 = false;
				return;
			}
			if (fread(inquiry, 96, 1, file) != 1)
			{
				hDumpFileHook = SetWindowsHookExA(WH_CBT, &CBTProcDvdKey, 0, GetCurrentThreadId());
				MessageBox::Show(S"Inquiry file should be 96 bytes", S"Loading File", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hDumpFileHook);
				fclose(file);
				textBox5->Text = "";
				bool_1 = false;
				return;
			}
			if (inquiry[0] == 5 && inquiry[1] == 0x80 && inquiry[2] == 0 && inquiry[3] == 50 && inquiry[5] == 0 && inquiry[6] == 0)
			{
				bool_1 = true;
				textBox5->Text = dlg->FileName;
				if (!pByte_1)
					pByte_1 = (unsigned char*)malloc(96);
				memcpy(pByte_1, inquiry, 96);
				fclose(file);
			}
			else
			{
				hDumpFileHook = SetWindowsHookExA(WH_CBT, &CBTProcDvdKey, 0, GetCurrentThreadId());
				MessageBox::Show(S"Inquiry file is invalid!", S"Loading File", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hDumpFileHook);
				fclose(file);
				textBox5->Text = "";
				bool_1 = false;
			}
		}
	}
	private: void button7_Click(System::Object* sender, System::EventArgs* e)
	{
		OpenFileDialog* dlg;
		FILE* file;
		String* path;
		int size;
		char* name;
		unsigned char identify[512];
		bool_2 = false;
		dlg = new OpenFileDialog();
		dlg->Filter = S"Identify file (*.bin)|*.bin|All Files (*.*)|*.*";
		dlg->FileName = S"Identify.bin";
		dlg->DefaultExt = S".bin";
		dlg->CheckFileExists = true;
		dlg->CheckPathExists = true;
		dlg->RestoreDirectory = false;
		if (bool_4)
			dlg->InitialDirectory = string_1;
		if (dlg->ShowDialog() == DialogResult::OK)
		{
			path = System::IO::Path::GetFullPath(dlg->FileName);
			name = (char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(path);
			file = fopen(name, "rb");
			if (!file)
			{
				hDumpFileHook = SetWindowsHookExA(WH_CBT, &CBTProcDvdKey, 0, GetCurrentThreadId());
				MessageBox::Show(dlg->FileName->ToString(), S"Can't open file", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hDumpFileHook);
				textBox1->Text = "";
				bool_2 = false;
				return;
			}
			fseek(file, 0, SEEK_END);
			size = ftell(file);
			rewind(file);
			if (size != 512)
			{
				hDumpFileHook = SetWindowsHookExA(WH_CBT, &CBTProcDvdKey, 0, GetCurrentThreadId());
				MessageBox::Show(S"Identify file should be 512 bytes", S"Loading File", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hDumpFileHook);
				fclose(file);
				textBox1->Text = "";
				bool_2 = false;
				return;
			}
			if (fread(identify, 512, 1, file) != 1)
			{
				hDumpFileHook = SetWindowsHookExA(WH_CBT, &CBTProcDvdKey, 0, GetCurrentThreadId());
				MessageBox::Show(S"Identify file should be 512 bytes", S"Loading File", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hDumpFileHook);
				fclose(file);
				textBox1->Text = "";
				bool_2 = false;
				return;
			}
			if (identify[0] == 0xC0 && identify[1] == 0x85 && identify[2] == 0 && identify[3] == 0 && identify[4] == 0
				&& identify[5] == 0)
			{
				bool_2 = true;
				textBox1->Text = dlg->FileName;
				if (!pByte_0)
					pByte_0 = (unsigned char*)malloc(512);
				memcpy(pByte_0, identify, 512);
			}
			else
			{
				hDumpFileHook = SetWindowsHookExA(WH_CBT, &CBTProcDvdKey, 0, GetCurrentThreadId());
				MessageBox::Show(S"Identify file is invalid!", S"Loading File", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hDumpFileHook);
				fclose(file);
				textBox1->Text = "";
				bool_2 = false;
			}
		}
	}
	private: void button2_Click(System::Object* sender, System::EventArgs* e)
	{
		OpenFileDialog* dlg;
		FILE* file;
		String* path;
		int size;
		char* name;
		unsigned char serial[80];
		bool_3 = false;
		dlg = new OpenFileDialog();
		dlg->Filter = S"Serial file (*.bin)|*.bin|All Files (*.*)|*.*";
		dlg->FileName = S"Serial.bin";
		dlg->DefaultExt = S".bin";
		dlg->CheckFileExists = true;
		dlg->CheckPathExists = true;
		dlg->RestoreDirectory = false;
		if (bool_4)
			dlg->InitialDirectory = string_1;
		if (dlg->ShowDialog() == DialogResult::OK)
		{
			path = System::IO::Path::GetFullPath(dlg->FileName);
			name = (char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(path);
			file = fopen(name, "rb");
			if (!file)
			{
				hDumpFileHook = SetWindowsHookExA(WH_CBT, &CBTProcDvdKey, 0, GetCurrentThreadId());
				MessageBox::Show(dlg->FileName->ToString(), S"Can't open file", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hDumpFileHook);
				textBox2->Text = "";
				bool_3 = false;
				return;
			}
			fseek(file, 0, SEEK_END);
			size = ftell(file);
			rewind(file);
			if (size != 80)
			{
				hDumpFileHook = SetWindowsHookExA(WH_CBT, &CBTProcDvdKey, 0, GetCurrentThreadId());
				MessageBox::Show(this, S"Serial file should be 80 bytes", S"Loading File", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hDumpFileHook);
				fclose(file);
				textBox2->Text = "";
				bool_3 = false;
				return;
			}
			if (fread(serial, 80, 1, file) != 1)
			{
				hDumpFileHook = SetWindowsHookExA(WH_CBT, &CBTProcDvdKey, 0, GetCurrentThreadId());
				MessageBox::Show(S"Serial file should be 80 bytes", S"Loading File", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hDumpFileHook);
				fclose(file);
				textBox2->Text = "";
				bool_3 = false;
				return;
			}
			bool_3 = true;
			textBox2->Text = dlg->FileName;
			if (!pByte_3)
				pByte_3 = (unsigned char*)malloc(80);
			memcpy(pByte_3, serial, 80);
			fclose(file);
		}
	}
	private: void textBox8_TextChanged(System::Object* sender, System::EventArgs* e)
	{
		if (bool_0 && bool_1 && bool_2)
			button1->Enabled = true;
		else
			button1->Enabled = false;
	}
	private: void textBox5_TextChanged(System::Object* sender, System::EventArgs* e)
	{
		if (bool_0 && bool_1 && bool_2)
			button1->Enabled = true;
		else
			button1->Enabled = false;
	}
	private: void textBox1_TextChanged(System::Object* sender, System::EventArgs* e)
	{
		if (bool_0 && bool_1 && bool_2)
			button1->Enabled = true;
		else
			button1->Enabled = false;
	}
	private: void button1_Click(System::Object* sender, System::EventArgs* e)
	{
		unsigned char* dst;
		unsigned char* src;
		int i;
		if (bool_0 && bool_1 && bool_2)
		{
			unsigned char header[48] = {0x7F, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
				0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x11,
				0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFA};
			unsigned char tag[16] = {'D', 'V', 'D', 'K', 'e', 'y', '3', '2', ' ', 'e', 'x', 't', 'r', 'a', 'c', 't'};
			unsigned char identify[512];
			unsigned char image_a[0x40000];
			unsigned char ff[0x1000];
			memcpy(identify, pByte_0, 512);
			for (i = 46; i < 93; i += 2)
			{
				identify[i] = pByte_0[i + 1];
				identify[i + 1] = pByte_0[i];
			}
			memset(image_a, 0, 0x40000);
			memset(ff, 0xFF, 0x1000);
			dst = image_a + 0x2C00;
			memcpy(dst, identify, 512);
			dst = image_a + 0x2E00;
			memcpy(dst, pByte_1, 96);
			dst = image_a + 0x5FC0;
			memcpy(dst, tag, 16);
			dst = image_a + 0xA000;
			memcpy(dst, ff, 0x1000);
			dst = image_a + 0xA000;
			memcpy(dst, header, 48);
			dst = image_a + 0xA030;
			memcpy(dst, pByte_2, 16);
			dst = image_a + 0x1FF00;
			memset(dst, 0xFF, 80);
			dst = image_a + 0x1FF00;
			src = pByte_1 + 42;
			memcpy(dst, src, 20);
			dst = image_a + 0x1FF28;
			src = pByte_1 + 38;
			memcpy(dst, src, 2);
			dst = image_a + 0x1FF4C;
			src = pByte_1 + 40;
			memcpy(dst, src, 2);
			if (bool_3)
			{
				dst = image_a + 0x1FF00;
				src = pByte_3;
				memcpy(dst, src, 80);
				dst = image_a + 0x2C14;
				memcpy(dst, src, 20);
				dst = image_a + 0x2E2A;
				memcpy(dst, src, 20);
				dst = image_a + 0x2E26;
				src = pByte_3 + 40;
				memcpy(dst, src, 2);
				dst = image_a + 0x2E28;
				src = pByte_3 + 76;
				memcpy(dst, src, 2);
			}
			if (pByte_4)
				free(pByte_4);
			pByte_4 = (unsigned char*)malloc(0x40000);
			memcpy(pByte_4, image_a, 0x40000);
		}
	}
	private: void DumpFile_Closed(System::Object* sender, System::EventArgs* e)
	{
		if (pByte_0)
			free(pByte_0);
		if (pByte_1)
			free(pByte_1);
		if (pByte_1)
			free(pByte_2);
	}
	};
}
