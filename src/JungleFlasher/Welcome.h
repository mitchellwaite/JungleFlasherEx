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

	public ref class Welcome : public System::Windows::Forms::Form
	{
	public:
		Welcome(void)
		{
			InitializeComponent();
		}

	protected:
		~Welcome()
		{
			if (components)
			{
				delete components;
			}
		}

	private: System::Windows::Forms::Label^ titleLabel;
	private: System::Windows::Forms::LinkLabel^ supportLinkLabel;
	private: static System::Windows::Forms::Timer^ closeTimer;
	private: System::Windows::Forms::GroupBox^ frameGroupBox;
	private: System::Windows::Forms::PictureBox^ logoPictureBox;
	private: System::ComponentModel::Container^ components;

	private:
		void InitializeComponent(void)
		{
			System::Resources::ResourceManager^  resources = gcnew System::Resources::ResourceManager(JungleFlasher::Welcome::typeid);
			this->titleLabel = gcnew System::Windows::Forms::Label();
			this->supportLinkLabel = gcnew System::Windows::Forms::LinkLabel();
			this->frameGroupBox = gcnew System::Windows::Forms::GroupBox();
			this->logoPictureBox = gcnew System::Windows::Forms::PictureBox();
			this->frameGroupBox->SuspendLayout();
			this->SuspendLayout();
			// 
			// titleLabel
			// 
			this->titleLabel->BackColor = System::Drawing::SystemColors::Control;
			this->titleLabel->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 15.75F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point, (System::Byte)0);
			this->titleLabel->ForeColor = System::Drawing::SystemColors::ControlText;
			this->titleLabel->Location = System::Drawing::Point(29, 24);
			this->titleLabel->Name = "titleLabel";
			this->titleLabel->Size = System::Drawing::Size(282, 40);
			this->titleLabel->TabIndex = 1;
			this->titleLabel->Text = "JungleFlasherEx 0.1.97 b";
			this->titleLabel->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			// 
			// supportLinkLabel
			// 
			this->supportLinkLabel->BackColor = System::Drawing::Color::Transparent;
			this->supportLinkLabel->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 11.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (System::Byte)0);
			this->supportLinkLabel->Location = System::Drawing::Point(18, 80);
			this->supportLinkLabel->Name = "supportLinkLabel";
			this->supportLinkLabel->Size = System::Drawing::Size(344, 16);
			this->supportLinkLabel->TabIndex = 5;
			this->supportLinkLabel->TabStop = true;
			this->supportLinkLabel->Text = "For Support join #JungleFlasher on EFnet";
			this->supportLinkLabel->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			this->supportLinkLabel->LinkClicked += gcnew System::Windows::Forms::LinkLabelLinkClickedEventHandler(this, &Welcome::supportLinkLabel_LinkClicked);
			// 
			// frameGroupBox
			// 
			this->frameGroupBox->Controls->Add(this->logoPictureBox);
			this->frameGroupBox->Location = System::Drawing::Point(3, -2);
			this->frameGroupBox->Name = "frameGroupBox";
			this->frameGroupBox->Size = System::Drawing::Size(375, 128);
			this->frameGroupBox->TabIndex = 6;
			this->frameGroupBox->TabStop = false;
			// 
			// logoPictureBox
			// 
			this->logoPictureBox->Image = (safe_cast<System::Drawing::Image^  >(resources->GetObject("logoPictureBox.Image")));
			this->logoPictureBox->Location = System::Drawing::Point(320, 32);
			this->logoPictureBox->Name = "logoPictureBox";
			this->logoPictureBox->Size = System::Drawing::Size(32, 32);
			this->logoPictureBox->TabIndex = 0;
			this->logoPictureBox->TabStop = false;
			// 
			// Welcome
			// 
			this->AutoScaleBaseSize = System::Drawing::Size(5, 13);
			this->BackColor = System::Drawing::SystemColors::Control;
			this->ClientSize = System::Drawing::Size(380, 128);
			this->ControlBox = false;
			this->Controls->Add(this->supportLinkLabel);
			this->Controls->Add(this->titleLabel);
			this->Controls->Add(this->frameGroupBox);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::None;
			this->Icon = (safe_cast<System::Drawing::Icon^  >(resources->GetObject("$this.Icon")));
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = "Welcome";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = "Welcome";
			this->Load += gcnew System::EventHandler(this, &Welcome::Welcome_Load);
			this->frameGroupBox->ResumeLayout(false);
			this->ResumeLayout(false);

		}

	private: void supportLinkLabel_LinkClicked(System::Object^ sender, System::Windows::Forms::LinkLabelLinkClickedEventArgs^ e)
	{
		OpenSupportChannel();
	}
	private: void OpenSupportChannel()
	{
		supportLinkLabel->LinkVisited = true;
		System::Diagnostics::Process::Start("irc://irc.efnet.org/JungleFlasher");
	}
	private: void Welcome_Load(System::Object^ sender, System::EventArgs^ e)
	{
		closeTimer->Tick += gcnew System::EventHandler(this, &Welcome::HandleCloseTimerTick);
		closeTimer->Interval = 4000;
		closeTimer->Start();
	}
	private: void HandleCloseTimerTick(System::Object^ sender, System::EventArgs^ e)
	{
		closeTimer->Stop();
		Close();
	}
	public: static Welcome() { closeTimer = gcnew System::Windows::Forms::Timer(); }
	};
}
