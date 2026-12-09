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
			if (disposing && components)
			{
				components->Dispose();
			}
			__super::Dispose(disposing);
		}

	private: System::Windows::Forms::Label* crFileCaptionLabel;
	private: System::Windows::Forms::Label* keyFileCaptionLabel;
	private: System::Windows::Forms::Button* cancelDialogButton;
	private: System::Windows::Forms::Button* okButton;
	private: System::Windows::Forms::TextBox* keyFileTextBox;
	private: System::Windows::Forms::TextBox* crFileTextBox;
	private: System::Windows::Forms::Button* browseKeyButton;
	private: System::Windows::Forms::Button* browseCrButton;
	private: System::ComponentModel::Container* components;
	public: unsigned char* rghImage;
	public: unsigned char* unusedBuffer;
	public: bool isKeyLoaded;
	public: bool isCrLoaded;
	public: bool unusedFlag1;
	public: bool unusedFlag2;
	public: bool useWorkingFolder;
	public: System::String* workingFolder;

	private:
		void InitializeComponent(void)
		{
			this->crFileCaptionLabel = new System::Windows::Forms::Label();
			this->keyFileCaptionLabel = new System::Windows::Forms::Label();
			this->cancelDialogButton = new System::Windows::Forms::Button();
			this->okButton = new System::Windows::Forms::Button();
			this->keyFileTextBox = new System::Windows::Forms::TextBox();
			this->crFileTextBox = new System::Windows::Forms::TextBox();
			this->browseKeyButton = new System::Windows::Forms::Button();
			this->browseCrButton = new System::Windows::Forms::Button();
			this->SuspendLayout();
			// 
			// crFileCaptionLabel
			// 
			this->crFileCaptionLabel->Location = System::Drawing::Point(64, 73);
			this->crFileCaptionLabel->Name = S"crFileCaptionLabel";
			this->crFileCaptionLabel->Size = System::Drawing::Size(88, 16);
			this->crFileCaptionLabel->TabIndex = 48;
			this->crFileCaptionLabel->Text = S"C-R.bin";
			this->crFileCaptionLabel->Click += new System::EventHandler(this, &KeyCR::crFileCaptionLabel_Click);
			// 
			// keyFileCaptionLabel
			// 
			this->keyFileCaptionLabel->Location = System::Drawing::Point(64, 25);
			this->keyFileCaptionLabel->Name = S"keyFileCaptionLabel";
			this->keyFileCaptionLabel->Size = System::Drawing::Size(88, 16);
			this->keyFileCaptionLabel->TabIndex = 47;
			this->keyFileCaptionLabel->Text = S"Key.bin";
			// 
			// cancelDialogButton
			// 
			this->cancelDialogButton->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->cancelDialogButton->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->cancelDialogButton->Location = System::Drawing::Point(136, 128);
			this->cancelDialogButton->Name = S"cancelDialogButton";
			this->cancelDialogButton->Size = System::Drawing::Size(80, 24);
			this->cancelDialogButton->TabIndex = 46;
			this->cancelDialogButton->Text = S"Cancel";
			// 
			// okButton
			// 
			this->okButton->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->okButton->Enabled = false;
			this->okButton->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->okButton->Location = System::Drawing::Point(288, 128);
			this->okButton->Name = S"okButton";
			this->okButton->Size = System::Drawing::Size(80, 24);
			this->okButton->TabIndex = 45;
			this->okButton->Text = S"OK";
			// 
			// keyFileTextBox
			// 
			this->keyFileTextBox->AllowDrop = true;
			this->keyFileTextBox->Location = System::Drawing::Point(64, 41);
			this->keyFileTextBox->Name = S"keyFileTextBox";
			this->keyFileTextBox->ReadOnly = true;
			this->keyFileTextBox->Size = System::Drawing::Size(424, 20);
			this->keyFileTextBox->TabIndex = 42;
			this->keyFileTextBox->Text = S"";
			this->keyFileTextBox->DragDrop += new System::Windows::Forms::DragEventHandler(this, &KeyCR::keyFileTextBox_DragDrop);
			this->keyFileTextBox->TextChanged += new System::EventHandler(this, &KeyCR::keyFileTextBox_TextChanged);
			this->keyFileTextBox->DragEnter += new System::Windows::Forms::DragEventHandler(this, &KeyCR::keyFileTextBox_DragEnter);
			// 
			// crFileTextBox
			// 
			this->crFileTextBox->AllowDrop = true;
			this->crFileTextBox->Location = System::Drawing::Point(64, 89);
			this->crFileTextBox->Name = S"crFileTextBox";
			this->crFileTextBox->ReadOnly = true;
			this->crFileTextBox->Size = System::Drawing::Size(424, 20);
			this->crFileTextBox->TabIndex = 39;
			this->crFileTextBox->Text = S"";
			this->crFileTextBox->DragDrop += new System::Windows::Forms::DragEventHandler(this, &KeyCR::crFileTextBox_DragDrop);
			this->crFileTextBox->TextChanged += new System::EventHandler(this, &KeyCR::crFileTextBox_TextChanged);
			this->crFileTextBox->DragEnter += new System::Windows::Forms::DragEventHandler(this, &KeyCR::crFileTextBox_DragEnter);
			// 
			// browseKeyButton
			// 
			this->browseKeyButton->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->browseKeyButton->Location = System::Drawing::Point(16, 41);
			this->browseKeyButton->Name = S"browseKeyButton";
			this->browseKeyButton->Size = System::Drawing::Size(36, 20);
			this->browseKeyButton->TabIndex = 41;
			this->browseKeyButton->Text = S"...";
			this->browseKeyButton->Click += new System::EventHandler(this, &KeyCR::browseKeyButton_Click);
			// 
			// browseCrButton
			// 
			this->browseCrButton->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->browseCrButton->Location = System::Drawing::Point(16, 89);
			this->browseCrButton->Name = S"browseCrButton";
			this->browseCrButton->Size = System::Drawing::Size(36, 20);
			this->browseCrButton->TabIndex = 40;
			this->browseCrButton->Text = S"...";
			this->browseCrButton->Click += new System::EventHandler(this, &KeyCR::browseCrButton_Click);
			// 
			// KeyCR
			// 
			this->AutoScaleBaseSize = System::Drawing::Size(5, 13);
			this->ClientSize = System::Drawing::Size(504, 166);
			this->ControlBox = false;
			this->Controls->Add(this->crFileCaptionLabel);
			this->Controls->Add(this->keyFileCaptionLabel);
			this->Controls->Add(this->cancelDialogButton);
			this->Controls->Add(this->okButton);
			this->Controls->Add(this->keyFileTextBox);
			this->Controls->Add(this->crFileTextBox);
			this->Controls->Add(this->browseKeyButton);
			this->Controls->Add(this->browseCrButton);
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = S"KeyCR";
			this->ShowInTaskbar = false;
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = S"Load RGH Exports";
			this->Load += new System::EventHandler(this, &KeyCR::KeyCR_Load);
			this->ResumeLayout(false);

		}

	private: void crFileCaptionLabel_Click(System::Object* sender, System::EventArgs* e)
	{
	}
	private: void browseKeyButton_Click(System::Object* sender, System::EventArgs* e)
	{
		OpenFileDialog* dlg;
		FILE* file;
		String* path;
		int size;
		char* name;
		unsigned char key[16];
		isKeyLoaded = false;
		dlg = new OpenFileDialog();
		dlg->Filter = S"Key file (*.bin)|*.bin|All Files (*.*)|*.*";
		dlg->FileName = S"Key.bin";
		dlg->DefaultExt = S".bin";
		dlg->CheckFileExists = true;
		dlg->CheckPathExists = true;
		dlg->RestoreDirectory = false;
		if (useWorkingFolder)
			dlg->InitialDirectory = workingFolder;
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
				keyFileTextBox->Text = "";
				isKeyLoaded = false;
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
				keyFileTextBox->Text = "";
				isKeyLoaded = false;
				return;
			}
			if (fread(key, 16, 1, file) != 1)
			{
				hKeyCRHook_e = SetWindowsHookExA(WH_CBT, &CBTProcRgh, 0, GetCurrentThreadId());
				MessageBox::Show(S"Key file should be 16 bytes", S"Loading File", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hKeyCRHook_e);
				fclose(file);
				keyFileTextBox->Text = "";
				isKeyLoaded = false;
				return;
			}
			isKeyLoaded = true;
			keyFileTextBox->Text = dlg->FileName;
			memcpy(rghImage + 0x1EFF0, key, 16);
			fclose(file);
		}
	}
	private: void browseCrButton_Click(System::Object* sender, System::EventArgs* e)
	{
		OpenFileDialog* dlg;
		FILE* file;
		String* path;
		int size;
		char* name;
		unsigned char cr[9538];
		isCrLoaded = false;
		dlg = new OpenFileDialog();
		dlg->Filter = S"CR File (*.bin)|*.bin|All Files (*.*)|*.*";
		dlg->FileName = S"C-R.bin";
		dlg->DefaultExt = S".bin";
		dlg->CheckFileExists = true;
		dlg->CheckPathExists = true;
		dlg->RestoreDirectory = false;
		if (useWorkingFolder)
			dlg->InitialDirectory = workingFolder;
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
				crFileTextBox->Text = "";
				isCrLoaded = false;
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
				crFileTextBox->Text = "";
				isCrLoaded = false;
				return;
			}
			if (fread(cr, 9538, 1, file) != 1)
			{
				hKeyCRHook_e = SetWindowsHookExA(WH_CBT, &CBTProcRgh, 0, GetCurrentThreadId());
				MessageBox::Show(S"CR file should be 9538 bytes", S"Loading File", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hKeyCRHook_e);
				fclose(file);
				crFileTextBox->Text = "";
				isCrLoaded = false;
				return;
			}
			isCrLoaded = true;
			crFileTextBox->Text = dlg->FileName;
			memcpy(rghImage + 0x2D900, cr, 9538);
			fclose(file);
		}
	}
	private: void keyFileTextBox_TextChanged(System::Object* sender, System::EventArgs* e)
	{
		if (isKeyLoaded && isCrLoaded)
			okButton->Enabled = true;
		else
			okButton->Enabled = false;
	}
	private: void crFileTextBox_TextChanged(System::Object* sender, System::EventArgs* e)
	{
		if (isKeyLoaded && isCrLoaded)
			okButton->Enabled = true;
		else
			okButton->Enabled = false;
	}
	private: void KeyCR_Load(System::Object* sender, System::EventArgs* e)
	{
		if (rghImage)
			free(rghImage);
		rghImage = (unsigned char*)malloc(0x40000);
	}
	private: void keyFileTextBox_DragEnter(System::Object* sender, System::Windows::Forms::DragEventArgs* e)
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
	private: void crFileTextBox_DragEnter(System::Object* sender, System::Windows::Forms::DragEventArgs* e)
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
	private: void keyFileTextBox_DragDrop(System::Object* sender, System::Windows::Forms::DragEventArgs* e)
	{
		String* files[];
		String* path;
		FILE* file;
		int size;
		char* name;
		unsigned char key[16];
		isKeyLoaded = false;
		keyFileTextBox->Clear();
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
			keyFileTextBox->Text = "";
			isKeyLoaded = false;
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
			keyFileTextBox->Text = "";
			isKeyLoaded = false;
			return;
		}
		if (fread(key, 16, 1, file) != 1)
		{
			hKeyCRHook_e = SetWindowsHookExA(WH_CBT, &CBTProcRgh, 0, GetCurrentThreadId());
			MessageBox::Show(S"Key file should be 16 bytes", S"Loading File", MessageBoxButtons::OK);
			UnhookWindowsHookEx(hKeyCRHook_e);
			fclose(file);
			keyFileTextBox->Text = "";
			isKeyLoaded = false;
			return;
		}
		isKeyLoaded = true;
		keyFileTextBox->Text = files[0];
		memcpy(rghImage + 0x1EFF0, key, 16);
		fclose(file);
	}
	private: void crFileTextBox_DragDrop(System::Object* sender, System::Windows::Forms::DragEventArgs* e)
	{
		String* files[];
		String* path;
		FILE* file;
		int size;
		char* name;
		unsigned char cr[9538];
		isCrLoaded = false;
		crFileTextBox->Clear();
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
			crFileTextBox->Text = "";
			isCrLoaded = false;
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
			crFileTextBox->Text = "";
			isCrLoaded = false;
			return;
		}
		if (fread(cr, 9538, 1, file) != 1)
		{
			hKeyCRHook_e = SetWindowsHookExA(WH_CBT, &CBTProcRgh, 0, GetCurrentThreadId());
			MessageBox::Show(S"CR file should be 9538 bytes", S"Loading File", MessageBoxButtons::OK);
			UnhookWindowsHookEx(hKeyCRHook_e);
			fclose(file);
			crFileTextBox->Text = "";
			isCrLoaded = false;
			return;
		}
		isCrLoaded = true;
		crFileTextBox->Text = files[0];
		memcpy(rghImage + 0x2D900, cr, 9538);
		fclose(file);
	}
	};
}
