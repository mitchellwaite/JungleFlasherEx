#pragma once
// JungleFlasher's Donate (reference: ns0.Donate), laid out as the VS .NET 2003 designer writes a form: the whole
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

	public __gc class Donate : public System::Windows::Forms::Form
	{
	public:
		Donate(void)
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

	private: System::Windows::Forms::PictureBox* pictureBox1;
	private: System::Windows::Forms::Button* button1;
	private: System::Windows::Forms::Button* button2;
	private: System::Windows::Forms::Label* label10;
	private: System::Windows::Forms::Label* label11;
	private: System::Windows::Forms::Label* label1;
	private: System::Windows::Forms::Label* label2;
	private: System::Windows::Forms::Label* label3;
	private: System::ComponentModel::Container* container_0;

	private:
		void InitializeComponent(void)
		{
			System::Resources::ResourceManager *  resources = new System::Resources::ResourceManager(__typeof(JungleFlasher::Donate));
			this->pictureBox1 = new System::Windows::Forms::PictureBox();
			this->button1 = new System::Windows::Forms::Button();
			this->button2 = new System::Windows::Forms::Button();
			this->label10 = new System::Windows::Forms::Label();
			this->label11 = new System::Windows::Forms::Label();
			this->label1 = new System::Windows::Forms::Label();
			this->label2 = new System::Windows::Forms::Label();
			this->label3 = new System::Windows::Forms::Label();
			this->SuspendLayout();
			// 
			// pictureBox1
			// 
			this->pictureBox1->Image = (__try_cast<System::Drawing::Image *  >(resources->GetObject(S"pictureBox1.Image")));
			this->pictureBox1->Location = System::Drawing::Point(16, 16);
			this->pictureBox1->Name = S"pictureBox1";
			this->pictureBox1->Size = System::Drawing::Size(60, 38);
			this->pictureBox1->TabIndex = 0;
			this->pictureBox1->TabStop = false;
			// 
			// button1
			// 
			this->button1->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->button1->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button1->Location = System::Drawing::Point(136, 104);
			this->button1->Name = S"button1";
			this->button1->Size = System::Drawing::Size(72, 24);
			this->button1->TabIndex = 1;
			this->button1->Text = S"Yes";
			// 
			// button2
			// 
			this->button2->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->button2->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button2->Location = System::Drawing::Point(224, 104);
			this->button2->Name = S"button2";
			this->button2->Size = System::Drawing::Size(72, 24);
			this->button2->TabIndex = 2;
			this->button2->Text = S"No";
			// 
			// label10
			// 
			this->label10->Location = System::Drawing::Point(104, 16);
			this->label10->Name = S"label10";
			this->label10->Size = System::Drawing::Size(320, 16);
			this->label10->TabIndex = 5;
			this->label10->Text = S"As a heavy user of JungleFlasher, Maybe you would";
			// 
			// label11
			// 
			this->label11->Location = System::Drawing::Point(104, 32);
			this->label11->Name = S"label11";
			this->label11->Size = System::Drawing::Size(320, 16);
			this->label11->TabIndex = 6;
			this->label11->Text = S"consider a donation to the dev Team, as a sign of";
			// 
			// label1
			// 
			this->label1->Location = System::Drawing::Point(104, 48);
			this->label1->Name = S"label1";
			this->label1->Size = System::Drawing::Size(320, 16);
			this->label1->TabIndex = 7;
			this->label1->Text = S"appreciation and recognition of all the hard work and";
			// 
			// label2
			// 
			this->label2->Location = System::Drawing::Point(104, 64);
			this->label2->Name = S"label2";
			this->label2->Size = System::Drawing::Size(320, 16);
			this->label2->TabIndex = 8;
			this->label2->Text = S"dedication that goes into developing such a full";
			// 
			// label3
			// 
			this->label3->Location = System::Drawing::Point(104, 80);
			this->label3->Name = S"label3";
			this->label3->Size = System::Drawing::Size(320, 16);
			this->label3->TabIndex = 9;
			this->label3->Text = S"featured application.";
			// 
			// Donate
			// 
			this->AcceptButton = this->button1;
			this->AutoScaleBaseSize = System::Drawing::Size(5, 13);
			this->CancelButton = this->button2;
			this->ClientSize = System::Drawing::Size(434, 144);
			this->ControlBox = false;
			this->Controls->Add(this->label3);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->label1);
			this->Controls->Add(this->button2);
			this->Controls->Add(this->button1);
			this->Controls->Add(this->pictureBox1);
			this->Controls->Add(this->label10);
			this->Controls->Add(this->label11);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->Icon = (__try_cast<System::Drawing::Icon *  >(resources->GetObject(S"$this.Icon")));
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = S"Donate";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = S"Donate";
			this->ResumeLayout(false);

		}

	};
}
