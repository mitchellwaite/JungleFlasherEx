#pragma once
// JungleFlasher's KeyCR (reference: ns0.KeyCR), laid out as the VS .NET 2003 designer writes a form: the whole
// class in this header, its methods defined in the class body in the reference's method order. Generated
// by tools/gen_class.py --all.

#using <mscorlib.dll>
#using <System.dll>
#using <System.Data.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>
#using <System.Xml.dll>

// The CBT hook procedure of its message boxes (hook_rgh.cpp) and their HHOOK. The HHOOK is static: each unit
// that includes this header has its own, pGstruct14_11 (Form1.cpp's copy) and pGstruct14_14 (KeyCR.cpp's, unused).
LRESULT CALLBACK CBTProcRgh(int nCode, WPARAM wParam, LPARAM lParam);
static HHOOK hKeyCRHook_e;

namespace JungleFlasher
{
	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	public __gc class KeyCR : public System::Windows::Forms::Form
	{
	public:
		KeyCR(void)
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

	private: System::Windows::Forms::Label* label1;
	private: System::Windows::Forms::Label* label15;
	private: System::Windows::Forms::Button* button3;
	private: System::Windows::Forms::Button* button1;
	private: System::Windows::Forms::TextBox* textBox8;
	private: System::Windows::Forms::TextBox* textBox5;
	private: System::Windows::Forms::Button* button4;
	private: System::Windows::Forms::Button* button5;
	private: System::ComponentModel::Container* container_0;
	public: unsigned char* pByte_0;
	public: unsigned char* pByte_1;
	public: bool bool_0;
	public: bool bool_1;
	public: bool bool_2;
	public: bool bool_3;
	public: bool bool_4;
	public: System::String* string_0;

	private:
		void InitializeComponent(void)
		{
			this->label1 = new System::Windows::Forms::Label();
			this->label15 = new System::Windows::Forms::Label();
			this->button3 = new System::Windows::Forms::Button();
			this->button1 = new System::Windows::Forms::Button();
			this->textBox8 = new System::Windows::Forms::TextBox();
			this->textBox5 = new System::Windows::Forms::TextBox();
			this->button4 = new System::Windows::Forms::Button();
			this->button5 = new System::Windows::Forms::Button();
			this->SuspendLayout();
			// 
			// label1
			// 
			this->label1->Location = System::Drawing::Point(64, 73);
			this->label1->Name = S"label1";
			this->label1->Size = System::Drawing::Size(88, 16);
			this->label1->TabIndex = 48;
			this->label1->Text = S"C-R.bin";
			this->label1->Click += new System::EventHandler(this, label1_Click);
			// 
			// label15
			// 
			this->label15->Location = System::Drawing::Point(64, 25);
			this->label15->Name = S"label15";
			this->label15->Size = System::Drawing::Size(88, 16);
			this->label15->TabIndex = 47;
			this->label15->Text = S"Key.bin";
			// 
			// button3
			// 
			this->button3->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->button3->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button3->Location = System::Drawing::Point(136, 128);
			this->button3->Name = S"button3";
			this->button3->Size = System::Drawing::Size(80, 24);
			this->button3->TabIndex = 46;
			this->button3->Text = S"Cancel";
			// 
			// button1
			// 
			this->button1->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->button1->Enabled = false;
			this->button1->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button1->Location = System::Drawing::Point(288, 128);
			this->button1->Name = S"button1";
			this->button1->Size = System::Drawing::Size(80, 24);
			this->button1->TabIndex = 45;
			this->button1->Text = S"OK";
			// 
			// textBox8
			// 
			this->textBox8->AllowDrop = true;
			this->textBox8->Location = System::Drawing::Point(64, 41);
			this->textBox8->Name = S"textBox8";
			this->textBox8->ReadOnly = true;
			this->textBox8->Size = System::Drawing::Size(424, 20);
			this->textBox8->TabIndex = 42;
			this->textBox8->Text = S"";
			this->textBox8->DragDrop += new System::Windows::Forms::DragEventHandler(this, textBox8_DragDrop);
			this->textBox8->TextChanged += new System::EventHandler(this, textBox8_TextChanged);
			this->textBox8->DragEnter += new System::Windows::Forms::DragEventHandler(this, textBox8_DragEnter);
			// 
			// textBox5
			// 
			this->textBox5->AllowDrop = true;
			this->textBox5->Location = System::Drawing::Point(64, 89);
			this->textBox5->Name = S"textBox5";
			this->textBox5->ReadOnly = true;
			this->textBox5->Size = System::Drawing::Size(424, 20);
			this->textBox5->TabIndex = 39;
			this->textBox5->Text = S"";
			this->textBox5->DragDrop += new System::Windows::Forms::DragEventHandler(this, textBox5_DragDrop);
			this->textBox5->TextChanged += new System::EventHandler(this, textBox5_TextChanged);
			this->textBox5->DragEnter += new System::Windows::Forms::DragEventHandler(this, textBox5_DragEnter);
			// 
			// button4
			// 
			this->button4->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button4->Location = System::Drawing::Point(16, 41);
			this->button4->Name = S"button4";
			this->button4->Size = System::Drawing::Size(36, 20);
			this->button4->TabIndex = 41;
			this->button4->Text = S"...";
			this->button4->Click += new System::EventHandler(this, button4_Click);
			// 
			// button5
			// 
			this->button5->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button5->Location = System::Drawing::Point(16, 89);
			this->button5->Name = S"button5";
			this->button5->Size = System::Drawing::Size(36, 20);
			this->button5->TabIndex = 40;
			this->button5->Text = S"...";
			this->button5->Click += new System::EventHandler(this, button5_Click);
			// 
			// KeyCR
			// 
			this->AutoScaleBaseSize = System::Drawing::Size(5, 13);
			this->ClientSize = System::Drawing::Size(504, 166);
			this->ControlBox = false;
			this->Controls->Add(this->label1);
			this->Controls->Add(this->label15);
			this->Controls->Add(this->button3);
			this->Controls->Add(this->button1);
			this->Controls->Add(this->textBox8);
			this->Controls->Add(this->textBox5);
			this->Controls->Add(this->button4);
			this->Controls->Add(this->button5);
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = S"KeyCR";
			this->ShowInTaskbar = false;
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = S"Load RGH Exports";
			this->Load += new System::EventHandler(this, KeyCR_Load);
			this->ResumeLayout(false);

		}

	private: void label1_Click(System::Object* sender, System::EventArgs* e)
	{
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
			dlg->InitialDirectory = string_0;
		if (dlg->ShowDialog() == DialogResult::OK)
		{
			path = System::IO::Path::GetFullPath(dlg->FileName);
			name = (char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(path);
			file = fopen(name, "rb");
			if (!file)
			{
				hKeyCRHook_e = SetWindowsHookExA(WH_CBT, &CBTProcRgh, 0, GetCurrentThreadId());
				MessageBox::Show(dlg->FileName->ToString(), S"Can't open file", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hKeyCRHook_e);
				textBox8->Text = "";
				bool_0 = false;
				return;
			}
			fseek(file, 0, SEEK_END);
			size = ftell(file);
			rewind(file);
			if (size != 16)
			{
				hKeyCRHook_e = SetWindowsHookExA(WH_CBT, &CBTProcRgh, 0, GetCurrentThreadId());
				MessageBox::Show(S"Key file should be 16 bytes", S"Loading File", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hKeyCRHook_e);
				fclose(file);
				textBox8->Text = "";
				bool_0 = false;
				return;
			}
			if (fread(key, 16, 1, file) != 1)
			{
				hKeyCRHook_e = SetWindowsHookExA(WH_CBT, &CBTProcRgh, 0, GetCurrentThreadId());
				MessageBox::Show(S"Key file should be 16 bytes", S"Loading File", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hKeyCRHook_e);
				fclose(file);
				textBox8->Text = "";
				bool_0 = false;
				return;
			}
			bool_0 = true;
			textBox8->Text = dlg->FileName;
			memcpy(pByte_0 + 0x1EFF0, key, 16);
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
		unsigned char cr[9538];
		bool_1 = false;
		dlg = new OpenFileDialog();
		dlg->Filter = S"CR File (*.bin)|*.bin|All Files (*.*)|*.*";
		dlg->FileName = S"C-R.bin";
		dlg->DefaultExt = S".bin";
		dlg->CheckFileExists = true;
		dlg->CheckPathExists = true;
		dlg->RestoreDirectory = false;
		if (bool_4)
			dlg->InitialDirectory = string_0;
		if (dlg->ShowDialog() == DialogResult::OK)
		{
			path = System::IO::Path::GetFullPath(dlg->FileName);
			name = (char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(path);
			file = fopen(name, "rb");
			if (!file)
			{
				hKeyCRHook_e = SetWindowsHookExA(WH_CBT, &CBTProcRgh, 0, GetCurrentThreadId());
				MessageBox::Show(dlg->FileName->ToString(), S"Can't open file", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hKeyCRHook_e);
				textBox5->Text = "";
				bool_1 = false;
				return;
			}
			fseek(file, 0, SEEK_END);
			size = ftell(file);
			rewind(file);
			if (size != 9538)
			{
				hKeyCRHook_e = SetWindowsHookExA(WH_CBT, &CBTProcRgh, 0, GetCurrentThreadId());
				MessageBox::Show(S"CR file should be 9538 bytes", S"Loading File", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hKeyCRHook_e);
				fclose(file);
				textBox5->Text = "";
				bool_1 = false;
				return;
			}
			if (fread(cr, 9538, 1, file) != 1)
			{
				hKeyCRHook_e = SetWindowsHookExA(WH_CBT, &CBTProcRgh, 0, GetCurrentThreadId());
				MessageBox::Show(S"CR file should be 9538 bytes", S"Loading File", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hKeyCRHook_e);
				fclose(file);
				textBox5->Text = "";
				bool_1 = false;
				return;
			}
			bool_1 = true;
			textBox5->Text = dlg->FileName;
			memcpy(pByte_0 + 0x2D900, cr, 9538);
			fclose(file);
		}
	}
	private: void textBox8_TextChanged(System::Object* sender, System::EventArgs* e)
	{
		if (bool_0 && bool_1)
			button1->Enabled = true;
		else
			button1->Enabled = false;
	}
	private: void textBox5_TextChanged(System::Object* sender, System::EventArgs* e)
	{
		if (bool_0 && bool_1)
			button1->Enabled = true;
		else
			button1->Enabled = false;
	}
	private: void KeyCR_Load(System::Object* sender, System::EventArgs* e)
	{
		if (pByte_0)
			free(pByte_0);
		pByte_0 = (unsigned char*)malloc(0x40000);
	}
	private: void textBox8_DragEnter(System::Object* sender, System::Windows::Forms::DragEventArgs* e)
	{
		String* files[];
		if (e->Data->GetDataPresent(DataFormats::FileDrop))
			e->Effect = DragDropEffects::All;
		else
			e->Effect = DragDropEffects::None;
		files = __try_cast<String*[]>(e->Data->GetData(DataFormats::FileDrop));
		if (files->Length > 1)
			e->Effect = DragDropEffects::None;
	}
	private: void textBox5_DragEnter(System::Object* sender, System::Windows::Forms::DragEventArgs* e)
	{
		String* files[];
		if (e->Data->GetDataPresent(DataFormats::FileDrop))
			e->Effect = DragDropEffects::All;
		else
			e->Effect = DragDropEffects::None;
		files = __try_cast<String*[]>(e->Data->GetData(DataFormats::FileDrop));
		if (files->Length > 1)
			e->Effect = DragDropEffects::None;
	}
	private: void textBox8_DragDrop(System::Object* sender, System::Windows::Forms::DragEventArgs* e)
	{
		String* files[];
		String* path;
		FILE* file;
		int size;
		char* name;
		unsigned char key[16];
		bool_0 = false;
		textBox8->Clear();
		files = __try_cast<String*[]>(e->Data->GetData(DataFormats::FileDrop));
		path = files[0];
		path = System::IO::Path::GetFullPath(files[0]);
		name = (char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(path);
		file = fopen(name, "rb");
		if (!file)
		{
			hKeyCRHook_e = SetWindowsHookExA(WH_CBT, &CBTProcRgh, 0, GetCurrentThreadId());
			MessageBox::Show(files[0], S"Can't open file", MessageBoxButtons::OK);
			UnhookWindowsHookEx(hKeyCRHook_e);
			textBox8->Text = "";
			bool_0 = false;
			return;
		}
		fseek(file, 0, SEEK_END);
		size = ftell(file);
		rewind(file);
		if (size != 16)
		{
			hKeyCRHook_e = SetWindowsHookExA(WH_CBT, &CBTProcRgh, 0, GetCurrentThreadId());
			MessageBox::Show(S"Key file should be 16 bytes", S"Loading File", MessageBoxButtons::OK);
			UnhookWindowsHookEx(hKeyCRHook_e);
			fclose(file);
			textBox8->Text = "";
			bool_0 = false;
			return;
		}
		if (fread(key, 16, 1, file) != 1)
		{
			hKeyCRHook_e = SetWindowsHookExA(WH_CBT, &CBTProcRgh, 0, GetCurrentThreadId());
			MessageBox::Show(S"Key file should be 16 bytes", S"Loading File", MessageBoxButtons::OK);
			UnhookWindowsHookEx(hKeyCRHook_e);
			fclose(file);
			textBox8->Text = "";
			bool_0 = false;
			return;
		}
		bool_0 = true;
		textBox8->Text = files[0];
		memcpy(pByte_0 + 0x1EFF0, key, 16);
		fclose(file);
	}
	private: void textBox5_DragDrop(System::Object* sender, System::Windows::Forms::DragEventArgs* e)
	{
		String* files[];
		String* path;
		FILE* file;
		int size;
		char* name;
		unsigned char cr[9538];
		bool_1 = false;
		textBox5->Clear();
		files = __try_cast<String*[]>(e->Data->GetData(DataFormats::FileDrop));
		path = files[0];
		path = System::IO::Path::GetFullPath(files[0]);
		name = (char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(path);
		file = fopen(name, "rb");
		if (!file)
		{
			hKeyCRHook_e = SetWindowsHookExA(WH_CBT, &CBTProcRgh, 0, GetCurrentThreadId());
			MessageBox::Show(files[0], S"Can't open file", MessageBoxButtons::OK);
			UnhookWindowsHookEx(hKeyCRHook_e);
			textBox5->Text = "";
			bool_1 = false;
			return;
		}
		fseek(file, 0, SEEK_END);
		size = ftell(file);
		rewind(file);
		if (size != 9538)
		{
			hKeyCRHook_e = SetWindowsHookExA(WH_CBT, &CBTProcRgh, 0, GetCurrentThreadId());
			MessageBox::Show(S"CR file should be 9538 bytes", S"Loading File", MessageBoxButtons::OK);
			UnhookWindowsHookEx(hKeyCRHook_e);
			fclose(file);
			textBox5->Text = "";
			bool_1 = false;
			return;
		}
		if (fread(cr, 9538, 1, file) != 1)
		{
			hKeyCRHook_e = SetWindowsHookExA(WH_CBT, &CBTProcRgh, 0, GetCurrentThreadId());
			MessageBox::Show(S"CR file should be 9538 bytes", S"Loading File", MessageBoxButtons::OK);
			UnhookWindowsHookEx(hKeyCRHook_e);
			fclose(file);
			textBox5->Text = "";
			bool_1 = false;
			return;
		}
		bool_1 = true;
		textBox5->Text = files[0];
		memcpy(pByte_0 + 0x2D900, cr, 9538);
		fclose(file);
	}
	};
}
