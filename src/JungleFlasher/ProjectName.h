#pragma once
// JungleFlasher's ProjectName (reference: ns0.ProjectName), laid out as the VS .NET 2003 designer writes a form: the whole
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

	public __gc class ProjectName : public System::Windows::Forms::Form
	{
	public:
		ProjectName(void)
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

	private: System::Windows::Forms::Button* cancelDialogButton;
	private: System::Windows::Forms::Button* okButton;
	public: System::Windows::Forms::TextBox* jobNameTextBox;
	private: System::ComponentModel::Container* components;

	private:
		void InitializeComponent(void)
		{
			System::Resources::ResourceManager *  resources = new System::Resources::ResourceManager(__typeof(JungleFlasher::ProjectName));
			this->cancelDialogButton = new System::Windows::Forms::Button();
			this->okButton = new System::Windows::Forms::Button();
			this->jobNameTextBox = new System::Windows::Forms::TextBox();
			this->SuspendLayout();
			// 
			// cancelDialogButton
			// 
			this->cancelDialogButton->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->cancelDialogButton->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->cancelDialogButton->Location = System::Drawing::Point(32, 48);
			this->cancelDialogButton->Name = S"cancelDialogButton";
			this->cancelDialogButton->Size = System::Drawing::Size(80, 24);
			this->cancelDialogButton->TabIndex = 3;
			this->cancelDialogButton->Text = S"Cancel";
			// 
			// okButton
			// 
			this->okButton->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->okButton->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->okButton->Location = System::Drawing::Point(128, 48);
			this->okButton->Name = S"okButton";
			this->okButton->Size = System::Drawing::Size(80, 24);
			this->okButton->TabIndex = 2;
			this->okButton->Text = S"OK";
			// 
			// jobNameTextBox
			// 
			this->jobNameTextBox->Location = System::Drawing::Point(24, 16);
			this->jobNameTextBox->Name = S"jobNameTextBox";
			this->jobNameTextBox->Size = System::Drawing::Size(192, 20);
			this->jobNameTextBox->TabIndex = 1;
			this->jobNameTextBox->Text = S"";
			// 
			// ProjectName
			// 
			this->AcceptButton = this->okButton;
			this->AutoScaleBaseSize = System::Drawing::Size(5, 13);
			this->CancelButton = this->cancelDialogButton;
			this->ClientSize = System::Drawing::Size(242, 88);
			this->ControlBox = false;
			this->Controls->Add(this->jobNameTextBox);
			this->Controls->Add(this->cancelDialogButton);
			this->Controls->Add(this->okButton);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->Icon = (__try_cast<System::Drawing::Icon *  >(resources->GetObject(S"$this.Icon")));
			this->Name = S"ProjectName";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = S"Enter Job Name";
			this->Load += new System::EventHandler(this, &ProjectName::ProjectName_Load);
			this->ResumeLayout(false);

		}

	private: void ProjectName_Load(System::Object* sender, System::EventArgs* e)
	{
	}
	};
}
