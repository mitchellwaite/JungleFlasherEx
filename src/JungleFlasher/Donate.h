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
			if (disposing && components)
			{
				components->Dispose();
			}
			__super::Dispose(disposing);
		}

	private: System::Windows::Forms::PictureBox* logoPictureBox;
	private: System::Windows::Forms::Button* yesButton;
	private: System::Windows::Forms::Button* noButton;
	private: System::Windows::Forms::Label* messageLine1Label;
	private: System::Windows::Forms::Label* messageLine2Label;
	private: System::Windows::Forms::Label* messageLine3Label;
	private: System::Windows::Forms::Label* messageLine4Label;
	private: System::Windows::Forms::Label* messageLine5Label;
	private: System::ComponentModel::Container* components;

	private:
		void InitializeComponent(void)
		{
			System::Resources::ResourceManager *  resources = new System::Resources::ResourceManager(__typeof(JungleFlasher::Donate));
			this->logoPictureBox = new System::Windows::Forms::PictureBox();
			this->yesButton = new System::Windows::Forms::Button();
			this->noButton = new System::Windows::Forms::Button();
			this->messageLine1Label = new System::Windows::Forms::Label();
			this->messageLine2Label = new System::Windows::Forms::Label();
			this->messageLine3Label = new System::Windows::Forms::Label();
			this->messageLine4Label = new System::Windows::Forms::Label();
			this->messageLine5Label = new System::Windows::Forms::Label();
			this->SuspendLayout();
			// 
			// logoPictureBox
			// 
			this->logoPictureBox->Image = (__try_cast<System::Drawing::Image *  >(resources->GetObject(S"logoPictureBox.Image")));
			this->logoPictureBox->Location = System::Drawing::Point(16, 16);
			this->logoPictureBox->Name = S"logoPictureBox";
			this->logoPictureBox->Size = System::Drawing::Size(60, 38);
			this->logoPictureBox->TabIndex = 0;
			this->logoPictureBox->TabStop = false;
			// 
			// yesButton
			// 
			this->yesButton->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->yesButton->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->yesButton->Location = System::Drawing::Point(136, 104);
			this->yesButton->Name = S"yesButton";
			this->yesButton->Size = System::Drawing::Size(72, 24);
			this->yesButton->TabIndex = 1;
			this->yesButton->Text = S"Yes";
			// 
			// noButton
			// 
			this->noButton->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->noButton->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->noButton->Location = System::Drawing::Point(224, 104);
			this->noButton->Name = S"noButton";
			this->noButton->Size = System::Drawing::Size(72, 24);
			this->noButton->TabIndex = 2;
			this->noButton->Text = S"No";
			// 
			// messageLine1Label
			// 
			this->messageLine1Label->Location = System::Drawing::Point(104, 16);
			this->messageLine1Label->Name = S"messageLine1Label";
			this->messageLine1Label->Size = System::Drawing::Size(320, 16);
			this->messageLine1Label->TabIndex = 5;
			this->messageLine1Label->Text = S"As a heavy user of JungleFlasher, Maybe you would";
			// 
			// messageLine2Label
			// 
			this->messageLine2Label->Location = System::Drawing::Point(104, 32);
			this->messageLine2Label->Name = S"messageLine2Label";
			this->messageLine2Label->Size = System::Drawing::Size(320, 16);
			this->messageLine2Label->TabIndex = 6;
			this->messageLine2Label->Text = S"consider a donation to the dev Team, as a sign of";
			// 
			// messageLine3Label
			// 
			this->messageLine3Label->Location = System::Drawing::Point(104, 48);
			this->messageLine3Label->Name = S"messageLine3Label";
			this->messageLine3Label->Size = System::Drawing::Size(320, 16);
			this->messageLine3Label->TabIndex = 7;
			this->messageLine3Label->Text = S"appreciation and recognition of all the hard work and";
			// 
			// messageLine4Label
			// 
			this->messageLine4Label->Location = System::Drawing::Point(104, 64);
			this->messageLine4Label->Name = S"messageLine4Label";
			this->messageLine4Label->Size = System::Drawing::Size(320, 16);
			this->messageLine4Label->TabIndex = 8;
			this->messageLine4Label->Text = S"dedication that goes into developing such a full";
			// 
			// messageLine5Label
			// 
			this->messageLine5Label->Location = System::Drawing::Point(104, 80);
			this->messageLine5Label->Name = S"messageLine5Label";
			this->messageLine5Label->Size = System::Drawing::Size(320, 16);
			this->messageLine5Label->TabIndex = 9;
			this->messageLine5Label->Text = S"featured application.";
			// 
			// Donate
			// 
			this->AcceptButton = this->yesButton;
			this->AutoScaleBaseSize = System::Drawing::Size(5, 13);
			this->CancelButton = this->noButton;
			this->ClientSize = System::Drawing::Size(434, 144);
			this->ControlBox = false;
			this->Controls->Add(this->messageLine5Label);
			this->Controls->Add(this->messageLine4Label);
			this->Controls->Add(this->messageLine3Label);
			this->Controls->Add(this->noButton);
			this->Controls->Add(this->yesButton);
			this->Controls->Add(this->logoPictureBox);
			this->Controls->Add(this->messageLine1Label);
			this->Controls->Add(this->messageLine2Label);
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
