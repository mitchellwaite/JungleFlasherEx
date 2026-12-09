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
			if (disposing && container_0)
			{
				container_0->Dispose();
			}
			__super::Dispose(disposing);
		}

	private: System::Windows::Forms::Button* button3;
	private: System::Windows::Forms::Button* button1;
	public: System::Windows::Forms::TextBox* textBox8;
	private: System::Windows::Forms::Button* button4;
	private: System::ComponentModel::Container* container_0;

	private:
		void InitializeComponent(void)
		{
			System::Resources::ResourceManager *  resources = new System::Resources::ResourceManager(__typeof(JungleFlasher::WorkingFolder));
			this->button3 = new System::Windows::Forms::Button();
			this->button1 = new System::Windows::Forms::Button();
			this->textBox8 = new System::Windows::Forms::TextBox();
			this->button4 = new System::Windows::Forms::Button();
			this->SuspendLayout();
			// 
			// button3
			// 
			this->button3->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->button3->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button3->Location = System::Drawing::Point(101, 56);
			this->button3->Name = S"button3";
			this->button3->Size = System::Drawing::Size(80, 24);
			this->button3->TabIndex = 6;
			this->button3->Text = S"Cancel";
			// 
			// button1
			// 
			this->button1->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->button1->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button1->Location = System::Drawing::Point(205, 56);
			this->button1->Name = S"button1";
			this->button1->Size = System::Drawing::Size(80, 24);
			this->button1->TabIndex = 5;
			this->button1->Text = S"OK";
			// 
			// textBox8
			// 
			this->textBox8->Location = System::Drawing::Point(64, 16);
			this->textBox8->Name = S"textBox8";
			this->textBox8->Size = System::Drawing::Size(304, 20);
			this->textBox8->TabIndex = 28;
			this->textBox8->Text = S"";
			// 
			// button4
			// 
			this->button4->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button4->Location = System::Drawing::Point(16, 16);
			this->button4->Name = S"button4";
			this->button4->Size = System::Drawing::Size(36, 20);
			this->button4->TabIndex = 27;
			this->button4->Text = S"...";
			this->button4->Click += new System::EventHandler(this, button4_Click);
			// 
			// WorkingFolder
			// 
			this->AutoScaleBaseSize = System::Drawing::Size(5, 13);
			this->ClientSize = System::Drawing::Size(386, 94);
			this->ControlBox = false;
			this->Controls->Add(this->textBox8);
			this->Controls->Add(this->button4);
			this->Controls->Add(this->button3);
			this->Controls->Add(this->button1);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->Icon = (__try_cast<System::Drawing::Icon *  >(resources->GetObject(S"$this.Icon")));
			this->Name = S"WorkingFolder";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = S"Set Working Folder";
			this->Load += new System::EventHandler(this, WorkingFolder_Load);
			this->ResumeLayout(false);

		}

	private: void button4_Click(System::Object* sender, System::EventArgs* e)
	{
		FolderBrowserDialog* dlg;
		String* path;
		dlg = new FolderBrowserDialog();
		dlg->SelectedPath = textBox8->Text;
		if (dlg->ShowDialog() == DialogResult::OK)
		{
			path = System::IO::Path::GetFullPath(dlg->SelectedPath);
			textBox8->Text = String::Concat(path, S"\\");
		}
	}
	private: void WorkingFolder_Load(System::Object* sender, System::EventArgs* e)
	{
	}
	};
}
