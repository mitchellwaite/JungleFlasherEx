#pragma once
// JungleFlasher's Welcome (reference: ns0.Welcome), laid out as the VS .NET 2003 designer writes a form: the whole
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

	public __gc class Welcome : public System::Windows::Forms::Form
	{
	public:
		Welcome(void)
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
	private: System::Windows::Forms::LinkLabel* linkLabel2;
	private: static System::Windows::Forms::Timer* timer_0;
	private: System::Windows::Forms::GroupBox* groupBox1;
	private: System::Windows::Forms::PictureBox* pictureBox1;
	private: System::ComponentModel::Container* container_0;

	private:
		void InitializeComponent(void)
		{
			System::Resources::ResourceManager *  resources = new System::Resources::ResourceManager(__typeof(JungleFlasher::Welcome));
			this->label1 = new System::Windows::Forms::Label();
			this->linkLabel2 = new System::Windows::Forms::LinkLabel();
			this->groupBox1 = new System::Windows::Forms::GroupBox();
			this->pictureBox1 = new System::Windows::Forms::PictureBox();
			this->groupBox1->SuspendLayout();
			this->SuspendLayout();
			// 
			// label1
			// 
			this->label1->BackColor = System::Drawing::SystemColors::Control;
			this->label1->Font = new System::Drawing::Font(S"Microsoft Sans Serif", 15.75F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point, (System::Byte)0);
			this->label1->ForeColor = System::Drawing::SystemColors::ControlText;
			this->label1->Location = System::Drawing::Point(69, 24);
			this->label1->Name = S"label1";
			this->label1->Size = System::Drawing::Size(242, 40);
			this->label1->TabIndex = 1;
			this->label1->Text = S"JungleFlasher 0.1.96 b";
			this->label1->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			// 
			// linkLabel2
			// 
			this->linkLabel2->BackColor = System::Drawing::Color::Transparent;
			this->linkLabel2->Font = new System::Drawing::Font(S"Microsoft Sans Serif", 11.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (System::Byte)0);
			this->linkLabel2->Location = System::Drawing::Point(18, 80);
			this->linkLabel2->Name = S"linkLabel2";
			this->linkLabel2->Size = System::Drawing::Size(344, 16);
			this->linkLabel2->TabIndex = 5;
			this->linkLabel2->TabStop = true;
			this->linkLabel2->Text = S"For Support join #JungleFlasher on EFnet";
			this->linkLabel2->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			this->linkLabel2->LinkClicked += new System::Windows::Forms::LinkLabelLinkClickedEventHandler(this, linkLabel2_LinkClicked);
			// 
			// groupBox1
			// 
			this->groupBox1->Controls->Add(this->pictureBox1);
			this->groupBox1->Location = System::Drawing::Point(3, -2);
			this->groupBox1->Name = S"groupBox1";
			this->groupBox1->Size = System::Drawing::Size(375, 128);
			this->groupBox1->TabIndex = 6;
			this->groupBox1->TabStop = false;
			// 
			// pictureBox1
			// 
			this->pictureBox1->Image = (__try_cast<System::Drawing::Image *  >(resources->GetObject(S"pictureBox1.Image")));
			this->pictureBox1->Location = System::Drawing::Point(320, 32);
			this->pictureBox1->Name = S"pictureBox1";
			this->pictureBox1->Size = System::Drawing::Size(32, 32);
			this->pictureBox1->TabIndex = 0;
			this->pictureBox1->TabStop = false;
			// 
			// Welcome
			// 
			this->AutoScaleBaseSize = System::Drawing::Size(5, 13);
			this->BackColor = System::Drawing::SystemColors::Control;
			this->ClientSize = System::Drawing::Size(380, 128);
			this->ControlBox = false;
			this->Controls->Add(this->linkLabel2);
			this->Controls->Add(this->label1);
			this->Controls->Add(this->groupBox1);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::None;
			this->Icon = (__try_cast<System::Drawing::Icon *  >(resources->GetObject(S"$this.Icon")));
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = S"Welcome";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = S"Welcome";
			this->Load += new System::EventHandler(this, Welcome_Load);
			this->groupBox1->ResumeLayout(false);
			this->ResumeLayout(false);

		}

	private: void linkLabel2_LinkClicked(System::Object* sender, System::Windows::Forms::LinkLabelLinkClickedEventArgs* e)
	{
		method_0();
	}
	private: void method_0()
	{
		linkLabel2->LinkVisited = true;
		System::Diagnostics::Process::Start(S"irc://irc.efnet.org/JungleFlasher");
	}
	private: void Welcome_Load(System::Object* sender, System::EventArgs* e)
	{
		timer_0->Tick += new System::EventHandler(this, &Welcome::method_1);
		timer_0->Interval = 4000;
		timer_0->Start();
	}
	private: void method_1(System::Object* sender, System::EventArgs* e)
	{
		timer_0->Stop();
		Close();
	}
	public: static Welcome() { timer_0 = new System::Windows::Forms::Timer(); }
	};
}
