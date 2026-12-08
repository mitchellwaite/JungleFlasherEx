#pragma once
// JungleFlasher's DumpFile (reference: ns0.DumpFile), laid out as the VS .NET 2003 designer writes a form: the whole
// class in this header, its methods defined in the class body in the reference's method order. Generated
// by tools/gen_class.py --all; a stub (calls PilotStub()) is replaced by the method when it is written.

#using <mscorlib.dll>
#using <System.dll>
#using <System.Data.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>
#using <System.Xml.dll>

void PilotStub();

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
			this->textBox5->Location = System::Drawing::Point(64, 72);
			this->textBox5->Name = S"textBox5";
			this->textBox5->ReadOnly = true;
			this->textBox5->Size = System::Drawing::Size(424, 20);
			this->textBox5->TabIndex = 23;
			this->textBox5->Text = S"";
			this->textBox5->TextChanged += new System::EventHandler(this, &DumpFile::textBox5_TextChanged);
			this->button5->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button5->Location = System::Drawing::Point(16, 72);
			this->button5->Name = S"button5";
			this->button5->Size = System::Drawing::Size(36, 20);
			this->button5->TabIndex = 24;
			this->button5->Text = S"...";
			this->button5->Click += new System::EventHandler(this, &DumpFile::button5_Click);
			this->button4->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button4->Location = System::Drawing::Point(16, 24);
			this->button4->Name = S"button4";
			this->button4->Size = System::Drawing::Size(36, 20);
			this->button4->TabIndex = 25;
			this->button4->Text = S"...";
			this->button4->Click += new System::EventHandler(this, &DumpFile::button4_Click);
			this->textBox8->Location = System::Drawing::Point(64, 24);
			this->textBox8->Name = S"textBox8";
			this->textBox8->ReadOnly = true;
			this->textBox8->Size = System::Drawing::Size(424, 20);
			this->textBox8->TabIndex = 26;
			this->textBox8->Text = S"";
			this->textBox8->TextChanged += new System::EventHandler(this, &DumpFile::textBox8_TextChanged);
			this->button7->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button7->Location = System::Drawing::Point(16, 120);
			this->button7->Name = S"button7";
			this->button7->Size = System::Drawing::Size(36, 20);
			this->button7->TabIndex = 27;
			this->button7->Text = S"...";
			this->button7->Click += new System::EventHandler(this, &DumpFile::button7_Click);
			this->textBox1->Location = System::Drawing::Point(64, 120);
			this->textBox1->Name = S"textBox1";
			this->textBox1->ReadOnly = true;
			this->textBox1->Size = System::Drawing::Size(424, 20);
			this->textBox1->TabIndex = 28;
			this->textBox1->Text = S"";
			this->textBox1->TextChanged += new System::EventHandler(this, &DumpFile::textBox1_TextChanged);
			this->button1->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->button1->Enabled = false;
			this->button1->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button1->Location = System::Drawing::Point(288, 200);
			this->button1->Name = S"button1";
			this->button1->Size = System::Drawing::Size(80, 24);
			this->button1->TabIndex = 30;
			this->button1->Text = S"OK";
			this->button1->Click += new System::EventHandler(this, &DumpFile::button1_Click);
			this->button3->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->button3->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button3->Location = System::Drawing::Point(136, 200);
			this->button3->Name = S"button3";
			this->button3->Size = System::Drawing::Size(80, 24);
			this->button3->TabIndex = 32;
			this->button3->Text = S"Cancel";
			this->label15->Location = System::Drawing::Point(64, 8);
			this->label15->Name = S"label15";
			this->label15->Size = System::Drawing::Size(88, 16);
			this->label15->TabIndex = 33;
			this->label15->Text = S"Key.bin";
			this->label1->Location = System::Drawing::Point(64, 56);
			this->label1->Name = S"label1";
			this->label1->Size = System::Drawing::Size(88, 16);
			this->label1->TabIndex = 34;
			this->label1->Text = S"Inquiry.bin";
			this->label2->Location = System::Drawing::Point(64, 104);
			this->label2->Name = S"label2";
			this->label2->Size = System::Drawing::Size(88, 16);
			this->label2->TabIndex = 35;
			this->label2->Text = S"Identify.bin";
			this->button2->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button2->Location = System::Drawing::Point(16, 168);
			this->button2->Name = S"button2";
			this->button2->Size = System::Drawing::Size(36, 20);
			this->button2->TabIndex = 36;
			this->button2->Text = S"...";
			this->button2->Click += new System::EventHandler(this, &DumpFile::button2_Click);
			this->textBox2->Location = System::Drawing::Point(64, 168);
			this->textBox2->Name = S"textBox2";
			this->textBox2->ReadOnly = true;
			this->textBox2->Size = System::Drawing::Size(424, 20);
			this->textBox2->TabIndex = 37;
			this->textBox2->Text = S"";
			this->label3->Location = System::Drawing::Point(64, 152);
			this->label3->Name = S"label3";
			this->label3->Size = System::Drawing::Size(88, 16);
			this->label3->TabIndex = 38;
			this->label3->Text = S"Serial.bin";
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
			this->Icon = __try_cast<System::Drawing::Icon*>(resources->GetObject(S"$this.Icon"));
			this->Location = System::Drawing::Point(150, 150);
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = S"DumpFile";
			this->ShowInTaskbar = false;
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = S"Load DVDKey Extracts";
			this->Load += new System::EventHandler(this, &DumpFile::DumpFile_Load);
			this->Closed += new System::EventHandler(this, &DumpFile::DumpFile_Closed);
			this->ResumeLayout(false);
		}

	private: void DumpFile_Load(System::Object* sender, System::EventArgs* e) { PilotStub(); }
	private: void button4_Click(System::Object* sender, System::EventArgs* e) { PilotStub(); }
	private: void button5_Click(System::Object* sender, System::EventArgs* e) { PilotStub(); }
	private: void button7_Click(System::Object* sender, System::EventArgs* e) { PilotStub(); }
	private: void button2_Click(System::Object* sender, System::EventArgs* e) { PilotStub(); }
	private: void textBox8_TextChanged(System::Object* sender, System::EventArgs* e) { PilotStub(); }
	private: void textBox5_TextChanged(System::Object* sender, System::EventArgs* e) { PilotStub(); }
	private: void textBox1_TextChanged(System::Object* sender, System::EventArgs* e) { PilotStub(); }
	private: void button1_Click(System::Object* sender, System::EventArgs* e) { PilotStub(); }
	private: void DumpFile_Closed(System::Object* sender, System::EventArgs* e) { PilotStub(); }
	};
}
