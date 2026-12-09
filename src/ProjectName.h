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
			if (disposing && container_0)
			{
				container_0->Dispose();
			}
			__super::Dispose(disposing);
		}

	private: System::Windows::Forms::Button* button3;
	private: System::Windows::Forms::Button* button1;
	public: System::Windows::Forms::TextBox* textBox1;
	private: System::ComponentModel::Container* container_0;

	private:
		void InitializeComponent(void)
		{
			System::Resources::ResourceManager *  resources = new System::Resources::ResourceManager(__typeof(JungleFlasher::ProjectName));
			this->button3 = new System::Windows::Forms::Button();
			this->button1 = new System::Windows::Forms::Button();
			this->textBox1 = new System::Windows::Forms::TextBox();
			this->SuspendLayout();
			// 
			// button3
			// 
			this->button3->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->button3->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button3->Location = System::Drawing::Point(32, 48);
			this->button3->Name = S"button3";
			this->button3->Size = System::Drawing::Size(80, 24);
			this->button3->TabIndex = 3;
			this->button3->Text = S"Cancel";
			// 
			// button1
			// 
			this->button1->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->button1->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button1->Location = System::Drawing::Point(128, 48);
			this->button1->Name = S"button1";
			this->button1->Size = System::Drawing::Size(80, 24);
			this->button1->TabIndex = 2;
			this->button1->Text = S"OK";
			// 
			// textBox1
			// 
			this->textBox1->Location = System::Drawing::Point(24, 16);
			this->textBox1->Name = S"textBox1";
			this->textBox1->Size = System::Drawing::Size(192, 20);
			this->textBox1->TabIndex = 1;
			this->textBox1->Text = S"";
			// 
			// ProjectName
			// 
			this->AcceptButton = this->button1;
			this->AutoScaleBaseSize = System::Drawing::Size(5, 13);
			this->CancelButton = this->button3;
			this->ClientSize = System::Drawing::Size(242, 88);
			this->ControlBox = false;
			this->Controls->Add(this->textBox1);
			this->Controls->Add(this->button3);
			this->Controls->Add(this->button1);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->Icon = (__try_cast<System::Drawing::Icon *  >(resources->GetObject(S"$this.Icon")));
			this->Name = S"ProjectName";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = S"Enter Job Name";
			this->Load += new System::EventHandler(this, ProjectName_Load);
			this->ResumeLayout(false);

		}

	private: void ProjectName_Load(System::Object* sender, System::EventArgs* e)
	{
	}
	};
}
