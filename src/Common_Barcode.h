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

	private: System::Windows::Forms::GroupBox* groupBox3;
	private: System::Windows::Forms::PictureBox* pictureBox3;
	public: System::Windows::Forms::TextBox* textBox3;
	private: System::Windows::Forms::Button* button1;
	private: System::Windows::Forms::Button* button2;
	private: System::Windows::Forms::ToolTip* toolTip_0;
	private: System::ComponentModel::IContainer* components;
	public: unsigned char* pByte_0;
	public: bool bool_0;

	private:
		void InitializeComponent(void)
		{
			this->components = new System::ComponentModel::Container();
			System::Resources::ResourceManager *  resources = new System::Resources::ResourceManager(__typeof(JungleFlasher::Common_Barcode));
			this->groupBox3 = new System::Windows::Forms::GroupBox();
			this->textBox3 = new System::Windows::Forms::TextBox();
			this->pictureBox3 = new System::Windows::Forms::PictureBox();
			this->button1 = new System::Windows::Forms::Button();
			this->button2 = new System::Windows::Forms::Button();
			this->toolTip_0 = new System::Windows::Forms::ToolTip(this->components);
			this->groupBox3->SuspendLayout();
			this->SuspendLayout();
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
			this->textBox3->Location = System::Drawing::Point(53, 24);
			this->textBox3->MaxLength = 17;
			this->textBox3->Name = S"textBox3";
			this->textBox3->Size = System::Drawing::Size(183, 26);
			this->textBox3->TabIndex = 1;
			this->textBox3->Text = S"D608CG73880800348   ";
			this->toolTip_0->SetToolTip(this->textBox3, S"Enter 17 digit barcode from drive lid");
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
			// button1
			// 
			this->button1->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->button1->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button1->Location = System::Drawing::Point(56, 136);
			this->button1->Name = S"button1";
			this->button1->Size = System::Drawing::Size(80, 32);
			this->button1->TabIndex = 2;
			this->button1->Text = S"OK";
			// 
			// button2
			// 
			this->button2->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->button2->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button2->Location = System::Drawing::Point(184, 136);
			this->button2->Name = S"button2";
			this->button2->Size = System::Drawing::Size(80, 32);
			this->button2->TabIndex = 3;
			this->button2->Text = S"Cancel";
			// 
			// Common_Barcode
			// 
			this->AcceptButton = this->button1;
			this->AutoScaleBaseSize = System::Drawing::Size(5, 13);
			this->CancelButton = this->button2;
			this->ClientSize = System::Drawing::Size(322, 184);
			this->ControlBox = false;
			this->Controls->Add(this->button2);
			this->Controls->Add(this->button1);
			this->Controls->Add(this->groupBox3);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->Name = S"Common_Barcode";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = S"Barcode Search";
			this->groupBox3->ResumeLayout(false);
			this->ResumeLayout(false);

		}

	public: void method_0()
	{
		unsigned char* p;
		String* text;
		unsigned char barcode[17];
		bool_0 = false;
		text = Convert::ToString(textBox3->Text);
		if (textBox3->TextLength != 17)
		{
			hBarcodeHook = SetWindowsHookExA(WH_CBT, &CBTProc, 0, GetCurrentThreadId());
			MessageBox::Show(String::Concat(S"Cover Barcode must be 17 chars", S"\n", S"e.g. [D608CG833907010F0]"), S"Case Barcode",
				MessageBoxButtons::OK, MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hBarcodeHook);
			return;
		}
		p = (unsigned char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(text);
		memset(barcode, 0, 17);
		if (method_3(p, 17))
		{
			hBarcodeHook = SetWindowsHookExA(WH_CBT, &CBTProc, 0, GetCurrentThreadId());
			MessageBox::Show(String::Concat(S"Cover Barcode must be 17 chars", S"\n", S"e.g. [D608CG833907010F0]"), S"Case Barcode",
				MessageBoxButtons::OK, MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hBarcodeHook);
			return;
		}
		memcpy(pByte_0, p, 17);
		button1->Enabled = false;
		textBox3->Clear();
		textBox3->Text = method_2(pByte_0, 20);
		bool_0 = true;
		method_1();
	}
	public: void method_1()
	{
		if (bool_0)
			button1->Enabled = true;
		else
			button1->Enabled = false;
	}
	public: System::String* method_2(unsigned char* pByte_1, unsigned int uint_0)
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
	public: int method_3(unsigned char* pByte_1, unsigned int uint_0)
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
