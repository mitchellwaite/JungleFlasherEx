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

	public ref class DumpFile : public System::Windows::Forms::Form
	{
	public:
		DumpFile(void)
		{
			InitializeComponent();
		}

	protected:
		~DumpFile()
		{
			if (components)
			{
				delete components;
			}
		}

	private: System::Windows::Forms::TextBox^ inquiryFileTextBox;
	private: System::Windows::Forms::Button^ browseInquiryButton;
	private: System::Windows::Forms::Button^ browseKeyButton;
	private: System::Windows::Forms::TextBox^ keyFileTextBox;
	private: System::Windows::Forms::Button^ browseIdentifyButton;
	private: System::Windows::Forms::TextBox^ identifyFileTextBox;
	private: System::Windows::Forms::Button^ okButton;
	private: System::Windows::Forms::Button^ cancelDialogButton;
	private: System::Windows::Forms::Label^ keyFileCaptionLabel;
	private: System::Windows::Forms::Label^ inquiryFileCaptionLabel;
	private: System::Windows::Forms::Label^ identifyFileCaptionLabel;
	private: System::Windows::Forms::Button^ browseSerialButton;
	private: System::Windows::Forms::TextBox^ serialFileTextBox;
	private: System::Windows::Forms::Label^ serialFileCaptionLabel;
	private: System::ComponentModel::Container^ components;
	private: unsigned char* identifyData;
	private: unsigned char* inquiryData;
	private: unsigned char* dvdKeyData;
	private: unsigned char* serialData;
	public: unsigned char* dummyImage;
	public: bool isKeyLoaded;
	public: bool isInquiryLoaded;
	public: bool isIdentifyLoaded;
	public: bool isSerialLoaded;
	public: System::String^ unusedString;
	public: bool useWorkingFolder;
	public: System::String^ workingFolder;

	private:
		void InitializeComponent(void)
		{
			System::Resources::ResourceManager^  resources = gcnew System::Resources::ResourceManager(JungleFlasher::DumpFile::typeid);
			this->inquiryFileTextBox = gcnew System::Windows::Forms::TextBox();
			this->browseInquiryButton = gcnew System::Windows::Forms::Button();
			this->browseKeyButton = gcnew System::Windows::Forms::Button();
			this->keyFileTextBox = gcnew System::Windows::Forms::TextBox();
			this->browseIdentifyButton = gcnew System::Windows::Forms::Button();
			this->identifyFileTextBox = gcnew System::Windows::Forms::TextBox();
			this->okButton = gcnew System::Windows::Forms::Button();
			this->cancelDialogButton = gcnew System::Windows::Forms::Button();
			this->keyFileCaptionLabel = gcnew System::Windows::Forms::Label();
			this->inquiryFileCaptionLabel = gcnew System::Windows::Forms::Label();
			this->identifyFileCaptionLabel = gcnew System::Windows::Forms::Label();
			this->browseSerialButton = gcnew System::Windows::Forms::Button();
			this->serialFileTextBox = gcnew System::Windows::Forms::TextBox();
			this->serialFileCaptionLabel = gcnew System::Windows::Forms::Label();
			this->SuspendLayout();
			// 
			// inquiryFileTextBox
			// 
			this->inquiryFileTextBox->Location = System::Drawing::Point(64, 72);
			this->inquiryFileTextBox->Name = "inquiryFileTextBox";
			this->inquiryFileTextBox->ReadOnly = true;
			this->inquiryFileTextBox->Size = System::Drawing::Size(424, 20);
			this->inquiryFileTextBox->TabIndex = 23;
			this->inquiryFileTextBox->Text = "";
			this->inquiryFileTextBox->TextChanged += gcnew System::EventHandler(this, &DumpFile::inquiryFileTextBox_TextChanged);
			// 
			// browseInquiryButton
			// 
			this->browseInquiryButton->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->browseInquiryButton->Location = System::Drawing::Point(16, 72);
			this->browseInquiryButton->Name = "browseInquiryButton";
			this->browseInquiryButton->Size = System::Drawing::Size(36, 20);
			this->browseInquiryButton->TabIndex = 24;
			this->browseInquiryButton->Text = "...";
			this->browseInquiryButton->Click += gcnew System::EventHandler(this, &DumpFile::browseInquiryButton_Click);
			// 
			// browseKeyButton
			// 
			this->browseKeyButton->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->browseKeyButton->Location = System::Drawing::Point(16, 24);
			this->browseKeyButton->Name = "browseKeyButton";
			this->browseKeyButton->Size = System::Drawing::Size(36, 20);
			this->browseKeyButton->TabIndex = 25;
			this->browseKeyButton->Text = "...";
			this->browseKeyButton->Click += gcnew System::EventHandler(this, &DumpFile::browseKeyButton_Click);
			// 
			// keyFileTextBox
			// 
			this->keyFileTextBox->Location = System::Drawing::Point(64, 24);
			this->keyFileTextBox->Name = "keyFileTextBox";
			this->keyFileTextBox->ReadOnly = true;
			this->keyFileTextBox->Size = System::Drawing::Size(424, 20);
			this->keyFileTextBox->TabIndex = 26;
			this->keyFileTextBox->Text = "";
			this->keyFileTextBox->TextChanged += gcnew System::EventHandler(this, &DumpFile::keyFileTextBox_TextChanged);
			// 
			// browseIdentifyButton
			// 
			this->browseIdentifyButton->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->browseIdentifyButton->Location = System::Drawing::Point(16, 120);
			this->browseIdentifyButton->Name = "browseIdentifyButton";
			this->browseIdentifyButton->Size = System::Drawing::Size(36, 20);
			this->browseIdentifyButton->TabIndex = 27;
			this->browseIdentifyButton->Text = "...";
			this->browseIdentifyButton->Click += gcnew System::EventHandler(this, &DumpFile::browseIdentifyButton_Click);
			// 
			// identifyFileTextBox
			// 
			this->identifyFileTextBox->Location = System::Drawing::Point(64, 120);
			this->identifyFileTextBox->Name = "identifyFileTextBox";
			this->identifyFileTextBox->ReadOnly = true;
			this->identifyFileTextBox->Size = System::Drawing::Size(424, 20);
			this->identifyFileTextBox->TabIndex = 28;
			this->identifyFileTextBox->Text = "";
			this->identifyFileTextBox->TextChanged += gcnew System::EventHandler(this, &DumpFile::identifyFileTextBox_TextChanged);
			// 
			// okButton
			// 
			this->okButton->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->okButton->Enabled = false;
			this->okButton->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->okButton->Location = System::Drawing::Point(288, 200);
			this->okButton->Name = "okButton";
			this->okButton->Size = System::Drawing::Size(80, 24);
			this->okButton->TabIndex = 30;
			this->okButton->Text = "OK";
			this->okButton->Click += gcnew System::EventHandler(this, &DumpFile::okButton_Click);
			// 
			// cancelDialogButton
			// 
			this->cancelDialogButton->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->cancelDialogButton->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->cancelDialogButton->Location = System::Drawing::Point(136, 200);
			this->cancelDialogButton->Name = "cancelDialogButton";
			this->cancelDialogButton->Size = System::Drawing::Size(80, 24);
			this->cancelDialogButton->TabIndex = 32;
			this->cancelDialogButton->Text = "Cancel";
			// 
			// keyFileCaptionLabel
			// 
			this->keyFileCaptionLabel->Location = System::Drawing::Point(64, 8);
			this->keyFileCaptionLabel->Name = "keyFileCaptionLabel";
			this->keyFileCaptionLabel->Size = System::Drawing::Size(88, 16);
			this->keyFileCaptionLabel->TabIndex = 33;
			this->keyFileCaptionLabel->Text = "Key.bin";
			// 
			// inquiryFileCaptionLabel
			// 
			this->inquiryFileCaptionLabel->Location = System::Drawing::Point(64, 56);
			this->inquiryFileCaptionLabel->Name = "inquiryFileCaptionLabel";
			this->inquiryFileCaptionLabel->Size = System::Drawing::Size(88, 16);
			this->inquiryFileCaptionLabel->TabIndex = 34;
			this->inquiryFileCaptionLabel->Text = "Inquiry.bin";
			// 
			// identifyFileCaptionLabel
			// 
			this->identifyFileCaptionLabel->Location = System::Drawing::Point(64, 104);
			this->identifyFileCaptionLabel->Name = "identifyFileCaptionLabel";
			this->identifyFileCaptionLabel->Size = System::Drawing::Size(88, 16);
			this->identifyFileCaptionLabel->TabIndex = 35;
			this->identifyFileCaptionLabel->Text = "Identify.bin";
			// 
			// browseSerialButton
			// 
			this->browseSerialButton->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->browseSerialButton->Location = System::Drawing::Point(16, 168);
			this->browseSerialButton->Name = "browseSerialButton";
			this->browseSerialButton->Size = System::Drawing::Size(36, 20);
			this->browseSerialButton->TabIndex = 36;
			this->browseSerialButton->Text = "...";
			this->browseSerialButton->Click += gcnew System::EventHandler(this, &DumpFile::browseSerialButton_Click);
			// 
			// serialFileTextBox
			// 
			this->serialFileTextBox->Location = System::Drawing::Point(64, 168);
			this->serialFileTextBox->Name = "serialFileTextBox";
			this->serialFileTextBox->ReadOnly = true;
			this->serialFileTextBox->Size = System::Drawing::Size(424, 20);
			this->serialFileTextBox->TabIndex = 37;
			this->serialFileTextBox->Text = "";
			// 
			// serialFileCaptionLabel
			// 
			this->serialFileCaptionLabel->Location = System::Drawing::Point(64, 152);
			this->serialFileCaptionLabel->Name = "serialFileCaptionLabel";
			this->serialFileCaptionLabel->Size = System::Drawing::Size(88, 16);
			this->serialFileCaptionLabel->TabIndex = 38;
			this->serialFileCaptionLabel->Text = "Serial.bin";
			// 
			// DumpFile
			// 
			this->AutoScaleBaseSize = System::Drawing::Size(5, 13);
			this->ClientSize = System::Drawing::Size(506, 240);
			this->ControlBox = false;
			this->Controls->Add(this->serialFileCaptionLabel);
			this->Controls->Add(this->serialFileTextBox);
			this->Controls->Add(this->browseSerialButton);
			this->Controls->Add(this->identifyFileCaptionLabel);
			this->Controls->Add(this->inquiryFileCaptionLabel);
			this->Controls->Add(this->keyFileCaptionLabel);
			this->Controls->Add(this->cancelDialogButton);
			this->Controls->Add(this->okButton);
			this->Controls->Add(this->identifyFileTextBox);
			this->Controls->Add(this->keyFileTextBox);
			this->Controls->Add(this->inquiryFileTextBox);
			this->Controls->Add(this->browseIdentifyButton);
			this->Controls->Add(this->browseKeyButton);
			this->Controls->Add(this->browseInquiryButton);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->Icon = (safe_cast<System::Drawing::Icon^  >(resources->GetObject("$this.Icon")));
			this->Location = System::Drawing::Point(150, 150);
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = "DumpFile";
			this->ShowInTaskbar = false;
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = "Load DVDKey Extracts";
			this->Load += gcnew System::EventHandler(this, &DumpFile::DumpFile_Load);
			this->Closed += gcnew System::EventHandler(this, &DumpFile::DumpFile_Closed);
			this->ResumeLayout(false);

		}

	private: void DumpFile_Load(System::Object^ sender, System::EventArgs^ e)
	{
		String^ msg;
		int answer;
		msg = String::Concat("You are about to generate a Dummy.bin from previously     ", "\n");
		msg = String::Concat(msg, "dumped files. This is intended for Legacy support only ", "\n");
		msg = String::Concat(msg, "and creating a Dummy.bin in this way will mean ", "\n");
		msg = String::Concat(msg, "certain drive specific info will be missing!", "\n");
		msg = String::Concat(msg, "Only use this method if the drive is no longer available.", "\n\n");
		msg = String::Concat(msg, "If possible you should re-extract your drive info with the", "\n");
		msg = String::Concat(msg, "latest tools..", "\n");
		msg = String::Concat(msg, "        1. JungleFlasher, this tool - DVDKey32 Tab", "\n");
		msg = String::Concat(msg, "        2. Dosflash 1.7+", "\n");
		msg = String::Concat(msg, "        3. DVDKey32 0.7+", "\n");
		msg = String::Concat(msg, "Do you wish to proceed anyway ?", "\n");
		hDumpFileHook = SetWindowsHookExA(WH_CBT, &CBTProcDvdKey, 0, GetCurrentThreadId());
		answer = (int)MessageBox::Show(msg, "Load from dump files", MessageBoxButtons::YesNo, MessageBoxIcon::Hand,
			MessageBoxDefaultButton::Button2);
		UnhookWindowsHookEx(hDumpFileHook);
		if (answer == (int)System::Windows::Forms::DialogResult::No)
			Close();
		isKeyLoaded = false;
		isInquiryLoaded = false;
		isIdentifyLoaded = false;
		isSerialLoaded = false;
	}
	private: void browseKeyButton_Click(System::Object^ sender, System::EventArgs^ e)
	{
		OpenFileDialog^ dlg;
		FILE* file;
		String^ path;
		int size;
		char* name;
		unsigned char key[16];
		isKeyLoaded = false;
		dlg = gcnew OpenFileDialog();
		dlg->Filter = "Key file (*.bin)|*.bin|All Files (*.*)|*.*";
		dlg->FileName = "Key.bin";
		dlg->DefaultExt = ".bin";
		dlg->CheckFileExists = true;
		dlg->CheckPathExists = true;
		dlg->RestoreDirectory = false;
		if (useWorkingFolder)
			dlg->InitialDirectory = workingFolder;
		if (dlg->ShowDialog() == System::Windows::Forms::DialogResult::OK)
		{
			path = System::IO::Path::GetFullPath(dlg->FileName);
			name = (char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(path);
			file = fopen(name, "rb");
			if (!file)
			{
				hDumpFileHook = SetWindowsHookExA(WH_CBT, &CBTProcDvdKey, 0, GetCurrentThreadId());
				MessageBox::Show(dlg->FileName->ToString(), "Can't open file", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hDumpFileHook);
				keyFileTextBox->Text = "";
				isKeyLoaded = false;
				return;
			}
			fseek(file, 0, SEEK_END);
			size = ftell(file);
			rewind(file);
			if (size != 16)
			{
				hDumpFileHook = SetWindowsHookExA(WH_CBT, &CBTProcDvdKey, 0, GetCurrentThreadId());
				MessageBox::Show("Key file should be 16 bytes", "Loading File", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hDumpFileHook);
				fclose(file);
				keyFileTextBox->Text = "";
				isKeyLoaded = false;
				return;
			}
			if (fread(key, 16, 1, file) != 1)
			{
				hDumpFileHook = SetWindowsHookExA(WH_CBT, &CBTProcDvdKey, 0, GetCurrentThreadId());
				MessageBox::Show("Key file should be 16 bytes", "Loading File", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hDumpFileHook);
				fclose(file);
				keyFileTextBox->Text = "";
				isKeyLoaded = false;
				return;
			}
			isKeyLoaded = true;
			keyFileTextBox->Text = dlg->FileName;
			if (!dvdKeyData)
				dvdKeyData = (unsigned char*)malloc(16);
			memcpy(dvdKeyData, key, 16);
			fclose(file);
		}
	}
	private: void browseInquiryButton_Click(System::Object^ sender, System::EventArgs^ e)
	{
		OpenFileDialog^ dlg;
		FILE* file;
		String^ path;
		int size;
		char* name;
		unsigned char inquiry[96];
		isInquiryLoaded = false;
		dlg = gcnew OpenFileDialog();
		dlg->Filter = "Inquiry file (*.bin)|*.bin|All Files (*.*)|*.*";
		dlg->FileName = "Inquiry.bin";
		dlg->DefaultExt = ".bin";
		dlg->CheckFileExists = true;
		dlg->CheckPathExists = true;
		dlg->RestoreDirectory = false;
		if (useWorkingFolder)
			dlg->InitialDirectory = workingFolder;
		if (dlg->ShowDialog() == System::Windows::Forms::DialogResult::OK)
		{
			path = System::IO::Path::GetFullPath(dlg->FileName);
			name = (char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(path);
			file = fopen(name, "rb");
			if (!file)
			{
				hDumpFileHook = SetWindowsHookExA(WH_CBT, &CBTProcDvdKey, 0, GetCurrentThreadId());
				MessageBox::Show(dlg->FileName->ToString(), "Can't open file", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hDumpFileHook);
				inquiryFileTextBox->Text = "";
				isInquiryLoaded = false;
				return;
			}
			fseek(file, 0, SEEK_END);
			size = ftell(file);
			rewind(file);
			if (size != 96)
			{
				hDumpFileHook = SetWindowsHookExA(WH_CBT, &CBTProcDvdKey, 0, GetCurrentThreadId());
				MessageBox::Show(this, "Inquiry file should be 96 bytes", "Loading File", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hDumpFileHook);
				fclose(file);
				inquiryFileTextBox->Text = "";
				isInquiryLoaded = false;
				return;
			}
			if (fread(inquiry, 96, 1, file) != 1)
			{
				hDumpFileHook = SetWindowsHookExA(WH_CBT, &CBTProcDvdKey, 0, GetCurrentThreadId());
				MessageBox::Show("Inquiry file should be 96 bytes", "Loading File", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hDumpFileHook);
				fclose(file);
				inquiryFileTextBox->Text = "";
				isInquiryLoaded = false;
				return;
			}
			if (inquiry[0] == 5 && inquiry[1] == 0x80 && inquiry[2] == 0 && inquiry[3] == 0x32 && inquiry[5] == 0 && inquiry[6] == 0)
			{
				isInquiryLoaded = true;
				inquiryFileTextBox->Text = dlg->FileName;
				if (!inquiryData)
					inquiryData = (unsigned char*)malloc(96);
				memcpy(inquiryData, inquiry, 96);
				fclose(file);
			}
			else
			{
				hDumpFileHook = SetWindowsHookExA(WH_CBT, &CBTProcDvdKey, 0, GetCurrentThreadId());
				MessageBox::Show("Inquiry file is invalid!", "Loading File", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hDumpFileHook);
				fclose(file);
				inquiryFileTextBox->Text = "";
				isInquiryLoaded = false;
			}
		}
	}
	private: void browseIdentifyButton_Click(System::Object^ sender, System::EventArgs^ e)
	{
		OpenFileDialog^ dlg;
		FILE* file;
		String^ path;
		int size;
		char* name;
		unsigned char identify[512];
		isIdentifyLoaded = false;
		dlg = gcnew OpenFileDialog();
		dlg->Filter = "Identify file (*.bin)|*.bin|All Files (*.*)|*.*";
		dlg->FileName = "Identify.bin";
		dlg->DefaultExt = ".bin";
		dlg->CheckFileExists = true;
		dlg->CheckPathExists = true;
		dlg->RestoreDirectory = false;
		if (useWorkingFolder)
			dlg->InitialDirectory = workingFolder;
		if (dlg->ShowDialog() == System::Windows::Forms::DialogResult::OK)
		{
			path = System::IO::Path::GetFullPath(dlg->FileName);
			name = (char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(path);
			file = fopen(name, "rb");
			if (!file)
			{
				hDumpFileHook = SetWindowsHookExA(WH_CBT, &CBTProcDvdKey, 0, GetCurrentThreadId());
				MessageBox::Show(dlg->FileName->ToString(), "Can't open file", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hDumpFileHook);
				identifyFileTextBox->Text = "";
				isIdentifyLoaded = false;
				return;
			}
			fseek(file, 0, SEEK_END);
			size = ftell(file);
			rewind(file);
			if (size != 512)
			{
				hDumpFileHook = SetWindowsHookExA(WH_CBT, &CBTProcDvdKey, 0, GetCurrentThreadId());
				MessageBox::Show("Identify file should be 512 bytes", "Loading File", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hDumpFileHook);
				fclose(file);
				identifyFileTextBox->Text = "";
				isIdentifyLoaded = false;
				return;
			}
			if (fread(identify, 512, 1, file) != 1)
			{
				hDumpFileHook = SetWindowsHookExA(WH_CBT, &CBTProcDvdKey, 0, GetCurrentThreadId());
				MessageBox::Show("Identify file should be 512 bytes", "Loading File", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hDumpFileHook);
				fclose(file);
				identifyFileTextBox->Text = "";
				isIdentifyLoaded = false;
				return;
			}
			if (identify[0] == 0xC0 && identify[1] == 0x85 && identify[2] == 0 && identify[3] == 0 && identify[4] == 0
				&& identify[5] == 0)
			{
				isIdentifyLoaded = true;
				identifyFileTextBox->Text = dlg->FileName;
				if (!identifyData)
					identifyData = (unsigned char*)malloc(512);
				memcpy(identifyData, identify, 512);
			}
			else
			{
				hDumpFileHook = SetWindowsHookExA(WH_CBT, &CBTProcDvdKey, 0, GetCurrentThreadId());
				MessageBox::Show("Identify file is invalid!", "Loading File", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hDumpFileHook);
				fclose(file);
				identifyFileTextBox->Text = "";
				isIdentifyLoaded = false;
			}
		}
	}
	private: void browseSerialButton_Click(System::Object^ sender, System::EventArgs^ e)
	{
		OpenFileDialog^ dlg;
		FILE* file;
		String^ path;
		int size;
		char* name;
		unsigned char serial[80];
		isSerialLoaded = false;
		dlg = gcnew OpenFileDialog();
		dlg->Filter = "Serial file (*.bin)|*.bin|All Files (*.*)|*.*";
		dlg->FileName = "Serial.bin";
		dlg->DefaultExt = ".bin";
		dlg->CheckFileExists = true;
		dlg->CheckPathExists = true;
		dlg->RestoreDirectory = false;
		if (useWorkingFolder)
			dlg->InitialDirectory = workingFolder;
		if (dlg->ShowDialog() == System::Windows::Forms::DialogResult::OK)
		{
			path = System::IO::Path::GetFullPath(dlg->FileName);
			name = (char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(path);
			file = fopen(name, "rb");
			if (!file)
			{
				hDumpFileHook = SetWindowsHookExA(WH_CBT, &CBTProcDvdKey, 0, GetCurrentThreadId());
				MessageBox::Show(dlg->FileName->ToString(), "Can't open file", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hDumpFileHook);
				serialFileTextBox->Text = "";
				isSerialLoaded = false;
				return;
			}
			fseek(file, 0, SEEK_END);
			size = ftell(file);
			rewind(file);
			if (size != 80)
			{
				hDumpFileHook = SetWindowsHookExA(WH_CBT, &CBTProcDvdKey, 0, GetCurrentThreadId());
				MessageBox::Show(this, "Serial file should be 80 bytes", "Loading File", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hDumpFileHook);
				fclose(file);
				serialFileTextBox->Text = "";
				isSerialLoaded = false;
				return;
			}
			if (fread(serial, 80, 1, file) != 1)
			{
				hDumpFileHook = SetWindowsHookExA(WH_CBT, &CBTProcDvdKey, 0, GetCurrentThreadId());
				MessageBox::Show("Serial file should be 80 bytes", "Loading File", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hDumpFileHook);
				fclose(file);
				serialFileTextBox->Text = "";
				isSerialLoaded = false;
				return;
			}
			isSerialLoaded = true;
			serialFileTextBox->Text = dlg->FileName;
			if (!serialData)
				serialData = (unsigned char*)malloc(80);
			memcpy(serialData, serial, 80);
			fclose(file);
		}
	}
	private: void keyFileTextBox_TextChanged(System::Object^ sender, System::EventArgs^ e)
	{
		if (isKeyLoaded && isInquiryLoaded && isIdentifyLoaded)
			okButton->Enabled = true;
		else
			okButton->Enabled = false;
	}
	private: void inquiryFileTextBox_TextChanged(System::Object^ sender, System::EventArgs^ e)
	{
		if (isKeyLoaded && isInquiryLoaded && isIdentifyLoaded)
			okButton->Enabled = true;
		else
			okButton->Enabled = false;
	}
	private: void identifyFileTextBox_TextChanged(System::Object^ sender, System::EventArgs^ e)
	{
		if (isKeyLoaded && isInquiryLoaded && isIdentifyLoaded)
			okButton->Enabled = true;
		else
			okButton->Enabled = false;
	}
	private: void okButton_Click(System::Object^ sender, System::EventArgs^ e)
	{
		unsigned char* dst;
		unsigned char* src;
		int i;
		if (isKeyLoaded && isInquiryLoaded && isIdentifyLoaded)
		{
			unsigned char header[48] = {0x7F, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
				0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x11,
				0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFA};
			unsigned char tag[16] = {'D', 'V', 'D', 'K', 'e', 'y', '3', '2', ' ', 'e', 'x', 't', 'r', 'a', 'c', 't'};
			unsigned char identify[512];
			unsigned char image_a[0x40000];
			unsigned char ff[0x1000];
			memcpy(identify, identifyData, 512);
			for (i = 46; i < 93; i += 2)
			{
				identify[i] = identifyData[i + 1];
				identify[i + 1] = identifyData[i];
			}
			memset(image_a, 0, 0x40000);
			memset(ff, 0xFF, 0x1000);
			dst = image_a + 0x2C00;
			memcpy(dst, identify, 512);
			dst = image_a + 0x2E00;
			memcpy(dst, inquiryData, 96);
			dst = image_a + 0x5FC0;
			memcpy(dst, tag, 16);
			dst = image_a + 0xA000;
			memcpy(dst, ff, 0x1000);
			dst = image_a + 0xA000;
			memcpy(dst, header, 48);
			dst = image_a + 0xA030;
			memcpy(dst, dvdKeyData, 16);
			dst = image_a + 0x1FF00;
			memset(dst, 0xFF, 80);
			dst = image_a + 0x1FF00;
			src = inquiryData + 42;
			memcpy(dst, src, 20);
			dst = image_a + 0x1FF28;
			src = inquiryData + 38;
			memcpy(dst, src, 2);
			dst = image_a + 0x1FF4C;
			src = inquiryData + 40;
			memcpy(dst, src, 2);
			if (isSerialLoaded)
			{
				dst = image_a + 0x1FF00;
				src = serialData;
				memcpy(dst, src, 80);
				dst = image_a + 0x2C14;
				memcpy(dst, src, 20);
				dst = image_a + 0x2E2A;
				memcpy(dst, src, 20);
				dst = image_a + 0x2E26;
				src = serialData + 40;
				memcpy(dst, src, 2);
				dst = image_a + 0x2E28;
				src = serialData + 76;
				memcpy(dst, src, 2);
			}
			if (dummyImage)
				free(dummyImage);
			dummyImage = (unsigned char*)malloc(0x40000);
			memcpy(dummyImage, image_a, 0x40000);
		}
	}
	private: void DumpFile_Closed(System::Object^ sender, System::EventArgs^ e)
	{
		if (identifyData)
			free(identifyData);
		if (inquiryData)
			free(inquiryData);
		if (inquiryData)
			free(dvdKeyData);
	}
	};
}
