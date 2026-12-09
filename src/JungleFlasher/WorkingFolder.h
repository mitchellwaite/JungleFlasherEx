#pragma once
// JungleFlasher's WorkingFolder (reference: ns0.WorkingFolder), laid out as the VS .NET 2003 designer writes a form: the whole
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

	public __gc class WorkingFolder : public System::Windows::Forms::Form
	{
	public:
		WorkingFolder(void)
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
	public: System::Windows::Forms::TextBox* folderPathTextBox;
	private: System::Windows::Forms::Button* browseFolderButton;
	private: System::ComponentModel::Container* components;

	private:
		void InitializeComponent(void)
		{
			System::Resources::ResourceManager *  resources = new System::Resources::ResourceManager(__typeof(JungleFlasher::WorkingFolder));
			this->cancelDialogButton = new System::Windows::Forms::Button();
			this->okButton = new System::Windows::Forms::Button();
			this->folderPathTextBox = new System::Windows::Forms::TextBox();
			this->browseFolderButton = new System::Windows::Forms::Button();
			this->SuspendLayout();
			// 
			// cancelDialogButton
			// 
			this->cancelDialogButton->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->cancelDialogButton->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->cancelDialogButton->Location = System::Drawing::Point(101, 56);
			this->cancelDialogButton->Name = S"cancelDialogButton";
			this->cancelDialogButton->Size = System::Drawing::Size(80, 24);
			this->cancelDialogButton->TabIndex = 6;
			this->cancelDialogButton->Text = S"Cancel";
			// 
			// okButton
			// 
			this->okButton->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->okButton->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->okButton->Location = System::Drawing::Point(205, 56);
			this->okButton->Name = S"okButton";
			this->okButton->Size = System::Drawing::Size(80, 24);
			this->okButton->TabIndex = 5;
			this->okButton->Text = S"OK";
			// 
			// folderPathTextBox
			// 
			this->folderPathTextBox->Location = System::Drawing::Point(64, 16);
			this->folderPathTextBox->Name = S"folderPathTextBox";
			this->folderPathTextBox->Size = System::Drawing::Size(304, 20);
			this->folderPathTextBox->TabIndex = 28;
			this->folderPathTextBox->Text = S"";
			// 
			// browseFolderButton
			// 
			this->browseFolderButton->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->browseFolderButton->Location = System::Drawing::Point(16, 16);
			this->browseFolderButton->Name = S"browseFolderButton";
			this->browseFolderButton->Size = System::Drawing::Size(36, 20);
			this->browseFolderButton->TabIndex = 27;
			this->browseFolderButton->Text = S"...";
			this->browseFolderButton->Click += new System::EventHandler(this, &WorkingFolder::browseFolderButton_Click);
			// 
			// WorkingFolder
			// 
			this->AutoScaleBaseSize = System::Drawing::Size(5, 13);
			this->ClientSize = System::Drawing::Size(386, 94);
			this->ControlBox = false;
			this->Controls->Add(this->folderPathTextBox);
			this->Controls->Add(this->browseFolderButton);
			this->Controls->Add(this->cancelDialogButton);
			this->Controls->Add(this->okButton);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->Icon = (__try_cast<System::Drawing::Icon *  >(resources->GetObject(S"$this.Icon")));
			this->Name = S"WorkingFolder";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = S"Set Working Folder";
			this->Load += new System::EventHandler(this, &WorkingFolder::WorkingFolder_Load);
			this->ResumeLayout(false);

		}

	private: void browseFolderButton_Click(System::Object* sender, System::EventArgs* e)
	{
		FolderBrowserDialog* dlg;
		String* path;
		dlg = new FolderBrowserDialog();
		dlg->SelectedPath = folderPathTextBox->Text;
		if (dlg->ShowDialog() == DialogResult::OK)
		{
			path = System::IO::Path::GetFullPath(dlg->SelectedPath);
			folderPathTextBox->Text = String::Concat(path, S"\\");
		}
	}
	private: void WorkingFolder_Load(System::Object* sender, System::EventArgs* e)
	{
	}
	};
}
