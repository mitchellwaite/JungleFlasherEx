#pragma once
// JungleFlasher's FreeKey (reference: ns0.FreeKey), laid out as the VS .NET 2003 designer writes a form: the whole
// class in this header, its methods defined in the class body in the reference's method order. Generated
// by tools/gen_class.py --all.

#using <mscorlib.dll>
#using <System.dll>
#using <System.Data.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>
#using <System.Xml.dll>

// The CBT hook procedure of its message boxes (hook_spoof.cpp) and their HHOOK. The HHOOK is static: each unit
// that includes this header has its own, pGstruct14_12 (Form1.cpp's copy) and pGstruct14_13 (FreeKey.cpp's, unused).
LRESULT CALLBACK CBTProcSpoof(int nCode, WPARAM wParam, LPARAM lParam);
static HHOOK hFreeKeyHook;

namespace JungleFlasher
{
	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	public __gc class FreeKey : public System::Windows::Forms::Form
	{
	public:
		FreeKey(void)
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

	private: System::Windows::Forms::TextBox* textBox8;
	private: System::Windows::Forms::Button* button4;
	private: System::Windows::Forms::Button* button3;
	private: System::Windows::Forms::Button* button1;
	public: System::Windows::Forms::TextBox* textBox1;
	private: System::Windows::Forms::Button* button2;
	private: System::Windows::Forms::ComboBox* comboBox1;
	public: System::Windows::Forms::Label* label2;
	public: System::Windows::Forms::Label* label3;
	public: System::Windows::Forms::GroupBox* groupBox1;
	public: System::Windows::Forms::Label* label4;
	public: System::Windows::Forms::Label* label5;
	public: System::Windows::Forms::GroupBox* groupBox2;
	private: System::Windows::Forms::GroupBox* groupBox3;
	public: System::Windows::Forms::TextBox* textBox2;
	private: System::Windows::Forms::Button* button5;
	private: System::Windows::Forms::TextBox* textBox3;
	private: System::Windows::Forms::Button* button6;
	private: System::Windows::Forms::ToolTip* toolTip_0;
	public: System::Windows::Forms::TextBox* textBox4;
	private: System::ComponentModel::IContainer* components;
	public: unsigned char* pByte_0;
	public: unsigned char* pByte_1;
	public: unsigned char* pByte_2;
	public: unsigned char* pByte_3;
	public: unsigned char* pByte_4;
	public: unsigned char* pByte_5;
	public: unsigned short keyFamily;     // ushort_0: drive family of label3
	public: unsigned short keyModel;      // ushort_1
	public: unsigned short driveFamily;   // ushort_2: drive family of label2 and comboBox1
	public: unsigned short driveModel;    // ushort_3
	public: bool ok0;                // bool_0
	public: bool ok1;                // bool_1
	public: bool ok2;                // bool_2
	public: bool ok3;                // bool_3
	public: bool bool_4;
	public: System::String* string_0;
	public: System::String* string_1;
	public: System::String* string_2;

	private:
		void InitializeComponent(void)
		{
			this->components = new System::ComponentModel::Container();
			System::Resources::ResourceManager *  resources = new System::Resources::ResourceManager(__typeof(JungleFlasher::FreeKey));
			this->textBox8 = new System::Windows::Forms::TextBox();
			this->button4 = new System::Windows::Forms::Button();
			this->button3 = new System::Windows::Forms::Button();
			this->button1 = new System::Windows::Forms::Button();
			this->textBox1 = new System::Windows::Forms::TextBox();
			this->button2 = new System::Windows::Forms::Button();
			this->comboBox1 = new System::Windows::Forms::ComboBox();
			this->label2 = new System::Windows::Forms::Label();
			this->label3 = new System::Windows::Forms::Label();
			this->groupBox1 = new System::Windows::Forms::GroupBox();
			this->label5 = new System::Windows::Forms::Label();
			this->label4 = new System::Windows::Forms::Label();
			this->groupBox2 = new System::Windows::Forms::GroupBox();
			this->groupBox3 = new System::Windows::Forms::GroupBox();
			this->textBox4 = new System::Windows::Forms::TextBox();
			this->textBox2 = new System::Windows::Forms::TextBox();
			this->button5 = new System::Windows::Forms::Button();
			this->textBox3 = new System::Windows::Forms::TextBox();
			this->button6 = new System::Windows::Forms::Button();
			this->toolTip_0 = new System::Windows::Forms::ToolTip(this->components);
			this->groupBox1->SuspendLayout();
			this->groupBox2->SuspendLayout();
			this->groupBox3->SuspendLayout();
			this->SuspendLayout();
			// 
			// textBox8
			// 
			this->textBox8->Location = System::Drawing::Point(16, 64);
			this->textBox8->Name = S"textBox8";
			this->textBox8->ReadOnly = true;
			this->textBox8->Size = System::Drawing::Size(432, 20);
			this->textBox8->TabIndex = 35;
			this->textBox8->Text = S"";
			// 
			// button4
			// 
			this->button4->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button4->Location = System::Drawing::Point(16, 24);
			this->button4->Name = S"button4";
			this->button4->Size = System::Drawing::Size(80, 24);
			this->button4->TabIndex = 34;
			this->button4->Text = S"Load key.bin";
			this->button4->Click += new System::EventHandler(this, button4_Click);
			// 
			// button3
			// 
			this->button3->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->button3->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button3->Location = System::Drawing::Point(376, 288);
			this->button3->Name = S"button3";
			this->button3->Size = System::Drawing::Size(104, 40);
			this->button3->TabIndex = 38;
			this->button3->Text = S"Cancel";
			// 
			// button1
			// 
			this->button1->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->button1->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button1->Location = System::Drawing::Point(376, 232);
			this->button1->Name = S"button1";
			this->button1->Size = System::Drawing::Size(104, 40);
			this->button1->TabIndex = 37;
			this->button1->Text = S"OK";
			this->button1->Click += new System::EventHandler(this, button1_Click);
			// 
			// textBox1
			// 
			this->textBox1->Font = new System::Drawing::Font(S"Courier New", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (System::Byte)0);
			this->textBox1->Location = System::Drawing::Point(112, 24);
			this->textBox1->MaxLength = 32;
			this->textBox1->Name = S"textBox1";
			this->textBox1->Size = System::Drawing::Size(264, 22);
			this->textBox1->TabIndex = 39;
			this->textBox1->Text = S"55AA55AA55AA55AA55AA55AA55AA55AA";
			this->textBox1->KeyPress += new System::Windows::Forms::KeyPressEventHandler(this, textBox1_KeyPress);
			this->textBox1->TextChanged += new System::EventHandler(this, textBox1_TextChanged);
			this->textBox1->Leave += new System::EventHandler(this, textBox1_Leave);
			// 
			// button2
			// 
			this->button2->Enabled = false;
			this->button2->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button2->Location = System::Drawing::Point(392, 24);
			this->button2->Name = S"button2";
			this->button2->Size = System::Drawing::Size(56, 22);
			this->button2->TabIndex = 41;
			this->button2->Text = S"Check";
			this->button2->Click += new System::EventHandler(this, button2_Click);
			// 
			// comboBox1
			// 
			this->comboBox1->Font = new System::Drawing::Font(S"Courier New", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (System::Byte)0);
			this->comboBox1->Location = System::Drawing::Point(87, 72);
			this->comboBox1->Name = S"comboBox1";
			this->comboBox1->Size = System::Drawing::Size(248, 24);
			this->comboBox1->TabIndex = 42;
			this->comboBox1->SelectedIndexChanged += new System::EventHandler(this, comboBox1_SelectedIndexChanged);
			// 
			// label2
			// 
			this->label2->Font = new System::Drawing::Font(S"Courier New", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (System::Byte)0);
			this->label2->Location = System::Drawing::Point(88, 46);
			this->label2->Name = S"label2";
			this->label2->Size = System::Drawing::Size(240, 16);
			this->label2->TabIndex = 43;
			// 
			// label3
			// 
			this->label3->Font = new System::Drawing::Font(S"Courier New", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (System::Byte)0);
			this->label3->Location = System::Drawing::Point(88, 22);
			this->label3->Name = S"label3";
			this->label3->Size = System::Drawing::Size(240, 16);
			this->label3->TabIndex = 44;
			// 
			// groupBox1
			// 
			this->groupBox1->Controls->Add(this->label2);
			this->groupBox1->Controls->Add(this->label5);
			this->groupBox1->Controls->Add(this->comboBox1);
			this->groupBox1->Controls->Add(this->label3);
			this->groupBox1->Controls->Add(this->label4);
			this->groupBox1->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->groupBox1->Location = System::Drawing::Point(16, 224);
			this->groupBox1->Name = S"groupBox1";
			this->groupBox1->Size = System::Drawing::Size(344, 112);
			this->groupBox1->TabIndex = 46;
			this->groupBox1->TabStop = false;
			this->groupBox1->Text = S"OSIG:";
			this->toolTip_0->SetToolTip(this->groupBox1, S"Select the desired drive type to Spoof as");
			// 
			// label5
			// 
			this->label5->Location = System::Drawing::Point(16, 46);
			this->label5->Name = S"label5";
			this->label5->Size = System::Drawing::Size(72, 16);
			this->label5->TabIndex = 46;
			this->label5->Text = S"Spoofed As:";
			// 
			// label4
			// 
			this->label4->Location = System::Drawing::Point(16, 22);
			this->label4->Name = S"label4";
			this->label4->Size = System::Drawing::Size(56, 16);
			this->label4->TabIndex = 45;
			this->label4->Text = S"Current:";
			// 
			// groupBox2
			// 
			this->groupBox2->Controls->Add(this->textBox1);
			this->groupBox2->Controls->Add(this->button2);
			this->groupBox2->Controls->Add(this->textBox8);
			this->groupBox2->Controls->Add(this->button4);
			this->groupBox2->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->groupBox2->Location = System::Drawing::Point(16, 8);
			this->groupBox2->Name = S"groupBox2";
			this->groupBox2->Size = System::Drawing::Size(464, 96);
			this->groupBox2->TabIndex = 47;
			this->groupBox2->TabStop = false;
			this->groupBox2->Text = S"Drive Key";
			this->toolTip_0->SetToolTip(this->groupBox2, S"Enter 16 bytes DVD key");
			// 
			// groupBox3
			// 
			this->groupBox3->Controls->Add(this->textBox4);
			this->groupBox3->Controls->Add(this->textBox2);
			this->groupBox3->Controls->Add(this->button5);
			this->groupBox3->Controls->Add(this->textBox3);
			this->groupBox3->Controls->Add(this->button6);
			this->groupBox3->Enabled = false;
			this->groupBox3->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->groupBox3->Location = System::Drawing::Point(16, 112);
			this->groupBox3->Name = S"groupBox3";
			this->groupBox3->Size = System::Drawing::Size(464, 104);
			this->groupBox3->TabIndex = 48;
			this->groupBox3->TabStop = false;
			this->groupBox3->Text = S"Lite-On Barcode";
			this->toolTip_0->SetToolTip(this->groupBox3, S"Enter 17 digit Drive Barcode from Lite-On drive Lid");
			// 
			// textBox4
			// 
			this->textBox4->Font = new System::Drawing::Font(S"Courier New", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (System::Byte)0);
			this->textBox4->Location = System::Drawing::Point(336, 24);
			this->textBox4->MaxLength = 4;
			this->textBox4->Name = S"textBox4";
			this->textBox4->Size = System::Drawing::Size(44, 22);
			this->textBox4->TabIndex = 42;
			this->textBox4->Text = S"A0A1";
			this->textBox4->KeyPress += new System::Windows::Forms::KeyPressEventHandler(this, textBox4_KeyPress);
			this->textBox4->Leave += new System::EventHandler(this, textBox4_Leave);
			// 
			// textBox2
			// 
			this->textBox2->Font = new System::Drawing::Font(S"Courier New", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (System::Byte)0);
			this->textBox2->Location = System::Drawing::Point(148, 24);
			this->textBox2->MaxLength = 20;
			this->textBox2->Name = S"textBox2";
			this->textBox2->Size = System::Drawing::Size(168, 22);
			this->textBox2->TabIndex = 39;
			this->textBox2->Text = S"D608CG833907010F0   ";
			this->toolTip_0->SetToolTip(this->textBox2, S"Lite-On Barcode");
			this->textBox2->KeyPress += new System::Windows::Forms::KeyPressEventHandler(this, textBox2_KeyPress);
			this->textBox2->Leave += new System::EventHandler(this, textBox2_Leave);
			// 
			// button5
			// 
			this->button5->Enabled = false;
			this->button5->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button5->Location = System::Drawing::Point(392, 24);
			this->button5->Name = S"button5";
			this->button5->Size = System::Drawing::Size(56, 22);
			this->button5->TabIndex = 41;
			this->button5->Text = S"Check";
			this->button5->Click += new System::EventHandler(this, button5_Click);
			// 
			// textBox3
			// 
			this->textBox3->Location = System::Drawing::Point(16, 64);
			this->textBox3->Name = S"textBox3";
			this->textBox3->ReadOnly = true;
			this->textBox3->Size = System::Drawing::Size(432, 20);
			this->textBox3->TabIndex = 35;
			this->textBox3->Text = S"";
			// 
			// button6
			// 
			this->button6->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button6->Location = System::Drawing::Point(16, 24);
			this->button6->Name = S"button6";
			this->button6->Size = System::Drawing::Size(104, 24);
			this->button6->TabIndex = 34;
			this->button6->Text = S"Load bin file";
			this->button6->Click += new System::EventHandler(this, button6_Click);
			// 
			// FreeKey
			// 
			this->AcceptButton = this->button1;
			this->AutoScaleBaseSize = System::Drawing::Size(5, 13);
			this->CancelButton = this->button3;
			this->ClientSize = System::Drawing::Size(498, 352);
			this->ControlBox = false;
			this->Controls->Add(this->groupBox3);
			this->Controls->Add(this->groupBox2);
			this->Controls->Add(this->groupBox1);
			this->Controls->Add(this->button3);
			this->Controls->Add(this->button1);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->Icon = (__try_cast<System::Drawing::Icon *  >(resources->GetObject(S"$this.Icon")));
			this->Location = System::Drawing::Point(150, 150);
			this->Name = S"FreeKey";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = S"Manual Spoof";
			this->Load += new System::EventHandler(this, FreeKey_Load);
			this->groupBox1->ResumeLayout(false);
			this->groupBox2->ResumeLayout(false);
			this->groupBox3->ResumeLayout(false);
			this->ResumeLayout(false);

		}

	private: System::Void FreeKey_Load(System::Object *  sender, System::EventArgs *  e)
			 {
#include "../work/src_gen/freekey_arrays.inc"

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
	private: void button4_Click(System::Object* sender, System::EventArgs* e)
	{
		OpenFileDialog* dlg;
		FILE* file;
		String* path;
		int size;
		char* name;
		unsigned char key[16];
		ok0 = false;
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
				hFreeKeyHook = SetWindowsHookExA(WH_CBT, &CBTProcSpoof, 0, GetCurrentThreadId());
				MessageBox::Show(dlg->FileName->ToString(), S"Can't open file", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hFreeKeyHook);
				textBox8->Text = "";
				ok0 = false;
				return;
			}
			fseek(file, 0, SEEK_END);
			size = ftell(file);
			rewind(file);
			if (size != 16)
			{
				hFreeKeyHook = SetWindowsHookExA(WH_CBT, &CBTProcSpoof, 0, GetCurrentThreadId());
				MessageBox::Show(S"Key file should be 16 bytes", S"Loading File", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hFreeKeyHook);
				fclose(file);
				textBox8->Text = "";
				ok0 = false;
				return;
			}
			if (fread(key, 16, 1, file) != 1)
			{
				hFreeKeyHook = SetWindowsHookExA(WH_CBT, &CBTProcSpoof, 0, GetCurrentThreadId());
				MessageBox::Show(S"Key file should be 16 bytes", S"Loading File", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hFreeKeyHook);
				fclose(file);
				textBox8->Text = "";
				ok0 = false;
				return;
			}
			button1->Enabled = true;
			textBox8->Text = dlg->FileName;
			if (pByte_0)
				free(pByte_0);
			pByte_0 = (unsigned char*)malloc(16);
			memcpy(pByte_0, key, 16);
			fclose(file);
			textBox1->Clear();
			method_3(pByte_0, 16, 0);
			textBox1->Text = string_2;
			string_1 = dlg->FileName;
			ok0 = true;
			UpdateButton();
		}
	}
	private: void UpdateButton()           // method_0
			 {
				 if (ok0 & ok3 & ok1 & ok2)
					 button1->Enabled = true;
				 else
					 button1->Enabled = false;
			 }
	private: int method_1(void* pVoid_0, char* pSbyte_0, int int_0)
	{
		int i;
		int n;
		unsigned char val;
		int last;
		memset(pVoid_0, 0, int_0);
		last = strlen(pSbyte_0) - 1;
		for (i = last; i >= 0; i--)
		{
			if (pSbyte_0[i] >= 48 && pSbyte_0[i] <= 57)
				val = pSbyte_0[i] - 48;
			else if (pSbyte_0[i] >= 97 && pSbyte_0[i] <= 102)
				val = pSbyte_0[i] - 96 + 9;
			else if (pSbyte_0[i] >= 65 && pSbyte_0[i] <= 70)
				val = pSbyte_0[i] - 64 + 9;
			else
				return 1;
			n = last - i;
			if (n & 1)
				val = val << 4;
			n = n >> 1;
			if (n >= int_0 || n < 0)
				break;
			((unsigned char*)pVoid_0)[n] = ((unsigned char*)pVoid_0)[n] | val;
		}
		return 0;
	}
	private: void method_2(unsigned char* pByte_6, unsigned int uint_0)
	{
		String* hex;
		String* text;
		char buf[1];
		for (unsigned int i = 0; i < uint_0; i++)
		{
			if (pByte_6[i] >= 32 && pByte_6[i] <= 126)
			{
				if (pByte_6[i] >= 97 && pByte_6[i] <= 122)
					pByte_6[i] = pByte_6[i] - 32;
				sprintf(buf, "%c", pByte_6[i]);
				hex = "";
				hex = String::Concat(hex, new String(buf));
				text = String::Concat(text, hex);
			}
			else
				text = String::Concat(text, S" ");
		}
		string_2 = text;
	}
	private: void method_3(unsigned char* pByte_6, unsigned int uint_0, unsigned int uint_1)
	{
		String* hex;
		String* text;
		char buf[2];
		for (unsigned int i = 0; i < uint_0; i++)
		{
			sprintf(buf, "%02X", pByte_6[i]);
			hex = "";
			hex = String::Concat(hex, new String(buf));
			text = String::Concat(text, hex);
		}
		string_2 = text;
	}
	private: void textBox1_KeyPress(System::Object* sender, System::Windows::Forms::KeyPressEventArgs* e)
	{
		button1->Enabled = false;
		button2->Enabled = true;
	}
	private: void button2_Click(System::Object* sender, System::EventArgs* e)
	{
		method_4();
	}
	private: void method_4()
	{
		String* text;
		String* hexByte;
		unsigned char val;
		char* p;
		unsigned char key[16];
		int i;
		ok0 = false;
		text = Convert::ToString(textBox1->Text);
		if (textBox1->TextLength != 32)
		{
			hFreeKeyHook = SetWindowsHookExA(WH_CBT, &CBTProcSpoof, 0, GetCurrentThreadId());
			MessageBox::Show(S"Key must be 16 Bytes (32 chars)", S"Edit DVD key", MessageBoxButtons::OK, MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hFreeKeyHook);
			return;
		}
		for (i = 0; i < 32; i += 2)
		{
			hexByte = text->Substring(i, 2);
			p = (char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(hexByte);
			if (method_1(&val, p, 2))
			{
				hFreeKeyHook = SetWindowsHookExA(WH_CBT, &CBTProcSpoof, 0, GetCurrentThreadId());
				MessageBox::Show(Parent, S"Key must be Hexdecimal, [0 - 9, A - F]", S"Edit DVD key", MessageBoxButtons::OK,
					MessageBoxIcon::Hand);
				UnhookWindowsHookEx(hFreeKeyHook);
				return;
			}
			key[i / 2] = val;
		}
		if (textBox1->TextLength == 0)
		{
			textBox1->Text = "Typed Key";
			string_1 = textBox1->Text;
		}
		pByte_0 = (unsigned char*)malloc(16);
		memcpy(pByte_0, key, 16);
		button1->Enabled = true;
		button2->Enabled = false;
		textBox1->Clear();
		method_3(pByte_0, 16, 0);
		textBox1->Text = string_2;
		ok0 = true;
		UpdateButton();
	}
	private: int method_5(unsigned char* pByte_6, unsigned int uint_0)
	{
		for (unsigned int i = 0; i < uint_0; i++)
		{
			if (pByte_6[i] == 32)
				continue;
			if (pByte_6[i] >= 48 && pByte_6[i] <= 57)
				continue;
			if (pByte_6[i] >= 97 && pByte_6[i] <= 122)
				continue;
			if (pByte_6[i] >= 65 && pByte_6[i] <= 90)
				continue;
			return 1;
		}
		return 0;
	}
	private: System::Void comboBox1_SelectedIndexChanged(System::Object *  sender, System::EventArgs *  e)
			 {
#include "../work/src_gen/freekey_arrays.inc"

				 if (!groupBox1->Enabled)
				 	this->Text = S"Set Hitachi Drive Key";
				 if (!groupBox2->Enabled)
				 	this->Text = S"Set Hitachi ID-Strings";
				 ok3 = true;
				 ok1 = true;
				 ok2 = true;
				 UpdateButton();
				 groupBox3->Enabled = false;
				 if (comboBox1->SelectedIndex == 0)
				 {
				 	memcpy(pByte_1, blk130, 96);
				 	memcpy(pByte_2, blk131, 180);
				 	label2->Text = S"TSSTcorpDVD-ROM TS-H943Ams25";
				 	driveFamily = 1;
				 	driveModel = 1;
				 }
				 else if (comboBox1->SelectedIndex == 1)
				 {
				 	memcpy(pByte_1, blk127, 96);
				 	memcpy(pByte_2, blk128, 180);
				 	label2->Text = S"TSSTcorpDVD-ROM TS-H943Ams28";
				 	driveFamily = 1;
				 	driveModel = 2;
				 }
				 else if (comboBox1->SelectedIndex == 2)
				 {
				 	memcpy(pByte_1, blk118, 96);
				 	memcpy(pByte_2, blk119, 180);
				 	label2->Text = S"HL-DT-STDVD-ROM GDR3120L0032";
				 	driveFamily = 2;
				 	driveModel = 1;
				 }
				 else if (comboBox1->SelectedIndex == 3)
				 {
				 	memcpy(pByte_1, blk115, 96);
				 	memcpy(pByte_2, blk116, 180);
				 	label2->Text = S"HL-DT-STDVD-ROM GDR3120L0036";
				 	driveFamily = 2;
				 	driveModel = 2;
				 }
				 else if (comboBox1->SelectedIndex == 4)
				 {
				 	memcpy(pByte_1, blk112, 96);
				 	memcpy(pByte_2, blk113, 180);
				 	label2->Text = S"HL-DT-STDVD-ROM GDR3120L0040";
				 	driveFamily = 2;
				 	driveModel = 3;
				 }
				 else if (comboBox1->SelectedIndex == 5)
				 {
				 	memcpy(pByte_1, blk109, 96);
				 	memcpy(pByte_2, blk110, 180);
				 	label2->Text = S"HL-DT-STDVD-ROM GDR3120L0046";
				 	driveFamily = 2;
				 	driveModel = 4;
				 }
				 else if (comboBox1->SelectedIndex == 6)
				 {
				 	memcpy(pByte_1, blk106, 96);
				 	memcpy(pByte_2, blk107, 180);
				 	label2->Text = S"HL-DT-STDVD-ROM GDR3120L0047";
				 	driveFamily = 2;
				 	driveModel = 5;
				 }
				 else if (comboBox1->SelectedIndex == 7)
				 {
				 	memcpy(pByte_1, blk103, 96);
				 	memcpy(pByte_2, blk104, 180);
				 	label2->Text = "HL-DT-STDVD-ROM GDR3120L0058";     // a native literal, unlike the others
				 	driveFamily = 2;
				 	driveModel = 6;
				 }
				 else if (comboBox1->SelectedIndex == 8)
				 {
				 	memcpy(pByte_1, blk100, 96);
				 	memcpy(pByte_2, blk101, 180);
				 	label2->Text = S"HL-DT-STDVD-ROM GDR3120L0059";
				 	driveFamily = 2;
				 	driveModel = 7;
				 }
				 else if (comboBox1->SelectedIndex == 9)
				 {
				 	memcpy(pByte_1, blk97, 96);
				 	memcpy(pByte_2, blk98, 180);
				 	label2->Text = S"HL-DT-STDVD-ROM GDR3120L0078";
				 	driveFamily = 2;
				 	driveModel = 8;
				 }
				 else if (comboBox1->SelectedIndex == 10)
				 {
				 	memcpy(pByte_1, blk94, 96);
				 	memcpy(pByte_2, blk95, 180);
				 	label2->Text = S"HL-DT-STDVD-ROM GDR3120L0079";
				 	driveFamily = 2;
				 	driveModel = 12;
				 }
				 else if (comboBox1->SelectedIndex == 11)
				 {
				 	memcpy(pByte_1, blk124, 96);
				 	memcpy(pByte_2, blk125, 180);
				 	label2->Text = S"SATA    DVD-ROM         6243";
				 	driveFamily = 3;
				 	driveModel = 1;
				 }
				 else if (comboBox1->SelectedIndex == 12)
				 {
				 	memcpy(pByte_1, blk121, 96);
				 	memcpy(pByte_2, blk122, 180);
				 	label2->Text = S"PBDS    VAD6038-64930C      ";
				 	driveFamily = 3;
				 	driveModel = 2;
				 }
				 else if (comboBox1->SelectedIndex == 13)
				 {
				 	memcpy(pByte_1, blk92, 96);
				 	memcpy(pByte_2, blk91, 180);
				 	label2->Text = S"PLDS    DG-16D2S        7485";
				 	groupBox3->Enabled = true;
				 	ok1 = false;
				 	ok2 = false;
				 	method_6();
				 	method_7();
				 	driveFamily = 4;
				 	driveModel = 1;
				 }
				 else if (comboBox1->SelectedIndex == 14)
				 {
				 	memcpy(pByte_1, blk89, 96);
				 	memcpy(pByte_2, blk88, 180);
				 	label2->Text = S"PLDS    DG-16D2S        8385";
				 	groupBox3->Enabled = true;
				 	ok1 = false;
				 	ok2 = false;
				 	method_6();
				 	method_7();
				 	driveFamily = 4;
				 	driveModel = 2;
				 }
				 else if (comboBox1->SelectedIndex == 15)
				 {
				 	memcpy(pByte_1, blk87, 96);
				 	memcpy(pByte_2, blk86, 180);
				 	label2->Text = S"PLDS    DG-16D2S        9345";
				 	groupBox3->Enabled = true;
				 	ok1 = false;
				 	ok2 = false;
				 	method_6();
				 	method_7();
				 	driveFamily = 4;
				 	driveModel = 4;
				 }
				 else if (comboBox1->SelectedIndex == 16)
				 {
				 	label2->Text = S"";
				 	driveFamily = keyFamily;
				 	driveModel = keyModel;
				 }
				 else
				 {
				 	ok3 = false;
				 	ok2 = false;
				 }
				 UpdateButton();
				 if (keyFamily == 4)
				 	groupBox3->Enabled = false;
				 if (keyFamily == 4 && driveFamily == 4 && keyModel != driveModel)
				 {
				 	comboBox1->SelectedIndex = 16;
				 	label2->Text = S"";
				 	hFreeKeyHook = SetWindowsHookExA(WH_CBT, &CBTProcSpoof, 0, GetCurrentThreadId());
				 	MessageBox::Show(String::Concat(S"Cross spoofing between versions of Lite-On encrypted", S"\n",
				 		S"iXtreme is not supported.", S"\n\n", S"Please load correct version."), S"Spoofing iXtreme",
				 		MessageBoxButtons::OK, MessageBoxIcon::Error);
				 	UnhookWindowsHookEx(hFreeKeyHook);
				 }
				 if (keyFamily == driveFamily && keyModel == driveModel)
				 {
				 	comboBox1->SelectedIndex = 16;
				 	label2->Text = S"";
				 }
			 }
	private: void textBox1_TextChanged(System::Object* sender, System::EventArgs* e)
	{
		ok0 = false;
		UpdateButton();
	}
	private: void button6_Click(System::Object* sender, System::EventArgs* e)
	{
		OpenFileDialog* dlg;
		FILE* file;
		String* path;
		int size;
		char* name;
		unsigned char inquiry[96];
		ok1 = false;
		dlg = new OpenFileDialog();
		dlg->Filter = S"Inquiry file (*.bin)|*.bin|All Files (*.*)|*.*";
		dlg->FileName = S"Inquiry.bin";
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
				hFreeKeyHook = SetWindowsHookExA(WH_CBT, &CBTProcSpoof, 0, GetCurrentThreadId());
				MessageBox::Show(dlg->FileName->ToString(), S"Can't open file", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hFreeKeyHook);
				textBox8->Text = "";
				ok0 = false;
				return;
			}
			fseek(file, 0, SEEK_END);
			size = ftell(file);
			rewind(file);
			if (size != 96)
			{
				hFreeKeyHook = SetWindowsHookExA(WH_CBT, &CBTProcSpoof, 0, GetCurrentThreadId());
				MessageBox::Show(S"Inquiry file should be 96 bytes", S"Loading File", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hFreeKeyHook);
				fclose(file);
				textBox3->Text = "";
				ok1 = false;
				return;
			}
			if (fread(inquiry, 96, 1, file) != 1)
			{
				hFreeKeyHook = SetWindowsHookExA(WH_CBT, &CBTProcSpoof, 0, GetCurrentThreadId());
				MessageBox::Show(S"Inquiry file should be 96 bytes", S"Loading File", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hFreeKeyHook);
				fclose(file);
				textBox3->Text = "";
				ok1 = false;
				return;
			}
			textBox3->Text = dlg->FileName;
			if (pByte_4)
				free(pByte_4);
			pByte_4 = (unsigned char*)malloc(20);
			memset(pByte_4, 32, 20);
			memcpy(pByte_4, inquiry + 42, 20);
			memcpy(pByte_1 + 42, pByte_4, 20);
			memcpy(pByte_2 + 20, pByte_4, 20);
			if (pByte_5)
				free(pByte_5);
			pByte_5 = (unsigned char*)malloc(4);
			memset(pByte_5, 32, 4);
			memcpy(pByte_5, inquiry + 38, 4);
			memcpy(pByte_1 + 38, pByte_5, 4);
			fclose(file);
			textBox2->Clear();
			method_2(pByte_4, 20);
			textBox2->Text = string_2;
			textBox4->Clear();
			method_2(pByte_5, 4);
			textBox4->Text = string_2;
			string_1 = dlg->FileName;
			ok1 = true;
			ok2 = true;
			UpdateButton();
		}
	}
	private: void button5_Click(System::Object* sender, System::EventArgs* e)
	{
		method_6();
		method_7();
	}
	private: void method_6()
	{
		String* text;
		unsigned char* p;
		unsigned char barcode[20];
		ok1 = false;
		text = Convert::ToString(textBox2->Text);
		if (textBox2->TextLength != 20)
		{
			hFreeKeyHook = SetWindowsHookExA(WH_CBT, &CBTProcSpoof, 0, GetCurrentThreadId());
			MessageBox::Show(String::Concat(S"Cover Barcode must be 20 chars ( 17 alpha-numeric and 3 spaces)", S"\n",
				S"e.g. [D608CG833907010F0___]"), S"Edit Drive Barcode", MessageBoxButtons::OK, MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hFreeKeyHook);
			return;
		}
		p = (unsigned char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(text);
		memcpy(barcode, p, 20);
		if (method_5(barcode, 20))
		{
			hFreeKeyHook = SetWindowsHookExA(WH_CBT, &CBTProcSpoof, 0, GetCurrentThreadId());
			MessageBox::Show(String::Concat(S"Cover Barcode must be 20 chars.. ( 17 alpha-numeric and 3 spaces)", S"\n",
				S"e.g. [D608CG833907010F0___]"), S"Edit Drive Barcode", MessageBoxButtons::OK, MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hFreeKeyHook);
			return;
		}
		if (textBox2->TextLength == 0)
		{
			textBox2->Text = "Typed Key";
			string_1 = textBox2->Text;
		}
		if (pByte_4)
			free(pByte_4);
		pByte_4 = (unsigned char*)malloc(20);
		memcpy(pByte_4, barcode, 20);
		memcpy(pByte_1 + 42, pByte_4, 20);
		memcpy(pByte_2 + 20, pByte_4, 20);
		button5->Enabled = false;
		textBox2->Clear();
		method_2(pByte_4, 20);
		textBox2->Text = string_2;
		ok1 = true;
		UpdateButton();
	}
	private: void method_7()
	{
		String* text;
		unsigned char* p;
		unsigned char rev[4];
		ok2 = false;
		text = Convert::ToString(textBox4->Text);
		if (textBox4->TextLength != 4)
		{
			hFreeKeyHook = SetWindowsHookExA(WH_CBT, &CBTProcSpoof, 0, GetCurrentThreadId());
			MessageBox::Show(String::Concat(S"H/W rev is 4 charachers", S"\n", S"e.g. [A0A1]"), S"Edit Drive Barcode",
				MessageBoxButtons::OK, MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hFreeKeyHook);
			return;
		}
		p = (unsigned char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(text);
		memcpy(rev, p, 4);
		if (method_5(rev, 4))
		{
			hFreeKeyHook = SetWindowsHookExA(WH_CBT, &CBTProcSpoof, 0, GetCurrentThreadId());
			MessageBox::Show(String::Concat(S"H/W rev is 4 charachers", S"\n", S"e.g. [A0A1]"), S"Edit H/W Rev",
				MessageBoxButtons::OK, MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hFreeKeyHook);
			return;
		}
		if (textBox4->TextLength == 0)
		{
			textBox4->Text = "Typed Key";
			string_1 = textBox4->Text;
		}
		if (pByte_5)
			free(pByte_5);
		pByte_5 = (unsigned char*)malloc(4);
		memcpy(pByte_5, rev, 4);
		memcpy(pByte_1 + 38, rev, 4);
		button5->Enabled = false;
		textBox4->Clear();
		method_2(rev, 4);
		textBox4->Text = string_2;
		ok2 = true;
		UpdateButton();
	}
	private: void textBox2_KeyPress(System::Object* sender, System::Windows::Forms::KeyPressEventArgs* e)
	{
		button1->Enabled = false;
		button5->Enabled = true;
	}
	private: void textBox4_KeyPress(System::Object* sender, System::Windows::Forms::KeyPressEventArgs* e)
	{
		button1->Enabled = false;
		button5->Enabled = true;
	}
	private: void textBox1_Leave(System::Object* sender, System::EventArgs* e)
	{
		method_4();
	}
	private: void textBox2_Leave(System::Object* sender, System::EventArgs* e)
	{
		method_6();
	}
	private: void textBox4_Leave(System::Object* sender, System::EventArgs* e)
	{
		method_7();
	}
	private: void method_8(System::Object* sender, System::Windows::Forms::MouseEventArgs* e)
	{
		method_4();
	}
	private: void button1_Click(System::Object* sender, System::EventArgs* e)
	{
	}
	};
}
