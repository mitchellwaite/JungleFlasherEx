#pragma once
// Pilot: JungleFlasher's "Job History" form (reference: ns0.Job_history), written as the VS .NET 2003
// Windows Forms designer and the author would have, to see whether cl 13.10.3077 gives the same IL.

#using <mscorlib.dll>
#using <System.dll>
#using <System.Data.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>
#using <System.Xml.dll>

using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;
using namespace Microsoft::Win32;

namespace JungleFlasher
{
	/// <summary>
	/// Summary for Job_history
	///
	/// WARNING: If you change the name of this class, you will need to change the
	///          'Resource File Name' property for the managed resource compiler tool
	///          associated with all .resx files this class depends on.  Otherwise,
	///          the designers will not be able to interact properly with localized
	///          resources associated with this form.
	/// </summary>
	public __gc class Job_history : public System::Windows::Forms::Form
	{
	public:
		Job_history(void)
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
	private: System::Windows::Forms::ListBox *  historyListBox;

	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>
		System::ComponentModel::Container* components;

	public: int KeyNumber;

	private:
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			System::Resources::ResourceManager *  resources = new System::Resources::ResourceManager(__typeof(JungleFlasher::Job_history));
			this->historyListBox = new System::Windows::Forms::ListBox();
			this->SuspendLayout();
			// 
			// historyListBox
			// 
			this->historyListBox->Location = System::Drawing::Point(16, 16);
			this->historyListBox->Name = S"historyListBox";
			this->historyListBox->Size = System::Drawing::Size(264, 173);
			this->historyListBox->TabIndex = 0;
			// 
			// Job_history
			// 
			this->AutoScaleBaseSize = System::Drawing::Size(5, 13);
			this->ClientSize = System::Drawing::Size(298, 216);
			this->Controls->Add(this->historyListBox);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->Icon = (__try_cast<System::Drawing::Icon *  >(resources->GetObject(S"$this.Icon")));
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = S"Job_history";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = S"Job History";
			this->Load += new System::EventHandler(this, &Job_history::Job_history_Load);
			this->ResumeLayout(false);

		}
	private: System::Void Job_history_Load(System::Object *  sender, System::EventArgs *  e)
			 {
				 String* record;
				 RegistryKey* key;
				 String* lastDate;
				 String* updated;
				 int i = 1;

				 record = Convert::ToString(KeyNumber);
				 key = Registry::CurrentUser->CreateSubKey(String::Concat(S"JF_KeyDB\\", record));
				 if (key->GetValue("Created"))
					 historyListBox->Items->Add(String::Concat(S"Created", S"\t\t", key->GetValue("Created")->ToString()));
				 while (1)
				 {
					 if (!key->GetValue(String::Concat(S"Date", Convert::ToString(i))))
						 break;
					 historyListBox->Items->Add(String::Concat(Convert::ToString(i), S"\t\t", key->GetValue(String::Concat(S"Date", Convert::ToString(i)))->ToString()));
					 i++;
				 }
				 if (key->GetValue(String::Concat(S"Date", Convert::ToString(i - 1))))
					 lastDate = key->GetValue(String::Concat(S"Date", Convert::ToString(i - 1)))->ToString();
				 else
					 lastDate = S"";
				 if (key->GetValue(S"Updated"))
					 updated = key->GetValue(S"Updated")->ToString();
				 else
					 updated = S"x";
				 if (String::Compare(lastDate, updated) == 0)
					 historyListBox->Items->RemoveAt(i - 1);
				 if (key->GetValue(S"Updated"))
					 historyListBox->Items->Add(String::Concat(S"Last Update", S"\t", key->GetValue(S"Updated")->ToString()));
			 }
	};
}
