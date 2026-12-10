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

	public ref class ProjectName : public System::Windows::Forms::Form
	{
	public:
		ProjectName(void)
		{
			InitializeComponent();
		}

	protected:
		~ProjectName()
		{
			if (components)
			{
				delete components;
			}
		}

	private: System::Windows::Forms::Button^ cancelDialogButton;
	private: System::Windows::Forms::Button^ okButton;
	public: System::Windows::Forms::TextBox^ jobNameTextBox;
	private: System::ComponentModel::Container^ components;

	private:
		void InitializeComponent(void)
		{
			System::Resources::ResourceManager^  resources = gcnew System::Resources::ResourceManager(JungleFlasher::ProjectName::typeid);
			this->cancelDialogButton = gcnew System::Windows::Forms::Button();
			this->okButton = gcnew System::Windows::Forms::Button();
			this->jobNameTextBox = gcnew System::Windows::Forms::TextBox();
			this->SuspendLayout();
			// 
			// cancelDialogButton
			// 
			this->cancelDialogButton->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->cancelDialogButton->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->cancelDialogButton->Location = System::Drawing::Point(32, 48);
			this->cancelDialogButton->Name = "cancelDialogButton";
			this->cancelDialogButton->Size = System::Drawing::Size(80, 24);
			this->cancelDialogButton->TabIndex = 3;
			this->cancelDialogButton->Text = "Cancel";
			// 
			// okButton
			// 
			this->okButton->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->okButton->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->okButton->Location = System::Drawing::Point(128, 48);
			this->okButton->Name = "okButton";
			this->okButton->Size = System::Drawing::Size(80, 24);
			this->okButton->TabIndex = 2;
			this->okButton->Text = "OK";
			// 
			// jobNameTextBox
			// 
			this->jobNameTextBox->Location = System::Drawing::Point(24, 16);
			this->jobNameTextBox->Name = "jobNameTextBox";
			this->jobNameTextBox->Size = System::Drawing::Size(192, 20);
			this->jobNameTextBox->TabIndex = 1;
			this->jobNameTextBox->Text = "";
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
			this->Icon = (safe_cast<System::Drawing::Icon^  >(resources->GetObject("$this.Icon")));
			this->Name = "ProjectName";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = "Enter Job Name";
			this->Load += gcnew System::EventHandler(this, &ProjectName::ProjectName_Load);
			this->ResumeLayout(false);

		}

	private: void ProjectName_Load(System::Object^ sender, System::EventArgs^ e)
	{
	}
	};
}
