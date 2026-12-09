#pragma once
// JungleFlasher's DataBaseView (reference: ns0.DataBaseView), laid out as the VS .NET 2003 designer writes a form: the whole
// class in this header, its methods defined in the class body in the reference's method order. Generated
// by tools/gen_class.py --all.

#using <mscorlib.dll>
#using <System.dll>
#using <System.Data.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>
#using <System.Xml.dll>

#include "Job_history.h"                       // button1_Click and dataGrid1_DoubleClick open it

namespace JungleFlasher
{
	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	public __gc class DataBaseView : public System::Windows::Forms::Form
	{
	public:
		DataBaseView(void)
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

	private: System::Windows::Forms::DataGrid* dataGrid1;
	private: System::Data::DataSet* dataSet_0;
	private: System::Data::DataTable* dataTable_0;
	public: System::Data::DataColumn* dataColumn_0;
	private: System::Data::DataColumn* dataColumn_1;
	private: System::Data::DataColumn* dataColumn_2;
	private: System::Data::DataColumn* dataColumn_3;
	private: System::Data::DataColumn* dataColumn_4;
	private: System::Data::DataColumn* dataColumn_5;
	private: System::Data::DataColumn* dataColumn_6;
	private: System::Data::DataColumn* dataColumn_7;
	private: System::Data::DataColumn* dataColumn_8;
	private: System::Data::DataColumn* dataColumn_9;
	private: System::Data::DataColumn* dataColumn_10;
	private: System::Data::DataColumn* dataColumn_11;
	private: System::Data::DataColumn* dataColumn_12;
	private: System::Windows::Forms::Label* label40;
	private: System::Windows::Forms::Label* label44;
	private: System::Windows::Forms::Label* label43;
	private: System::Windows::Forms::Label* label41;
	private: System::Windows::Forms::Label* label37;
	public: System::Windows::Forms::TextBox* textBox15;
	private: System::Windows::Forms::Label* label19;
	private: System::Windows::Forms::TextBox* textBox9;
	private: System::Windows::Forms::Label* label15;
	private: System::Windows::Forms::Label* label7;
	private: System::Windows::Forms::Label* label6;
	private: System::Windows::Forms::Label* label5;
	private: System::Windows::Forms::Label* label4;
	private: System::Windows::Forms::Label* label3;
	private: System::Windows::Forms::Label* label16;
	private: System::Windows::Forms::Label* label8;
	private: System::Windows::Forms::Label* label1;
	private: System::Windows::Forms::Label* label2;
	private: System::Windows::Forms::Label* label9;
	private: System::Windows::Forms::Label* label10;
	private: System::Windows::Forms::Button* button1;
	private: System::Windows::Forms::GroupBox* groupBox1;
	private: System::Windows::Forms::Label* label11;
	private: System::Windows::Forms::ContextMenu* contextMenu_0;
	private: System::Windows::Forms::MenuItem* menuItem_0;
	private: System::Windows::Forms::TextBox* textBox1;
	private: System::Data::DataTable* dataTable_1;
	private: System::Data::DataColumn* dataColumn_13;
	private: System::Windows::Forms::ToolTip* toolTip_0;
	private: System::Windows::Forms::Button* button2;
	public: System::Windows::Forms::TextBox* textBox2;
	private: System::Windows::Forms::Button* button3;
	private: System::Windows::Forms::Button* button4;
	private: System::ComponentModel::IContainer* components;
	public: int int_0;

	private:
		void InitializeComponent(void)
		{
			this->components = new System::ComponentModel::Container();
			System::Resources::ResourceManager *  resources = new System::Resources::ResourceManager(__typeof(JungleFlasher::DataBaseView));
			this->dataGrid1 = new System::Windows::Forms::DataGrid();
			this->contextMenu_0 = new System::Windows::Forms::ContextMenu();
			this->menuItem_0 = new System::Windows::Forms::MenuItem();
			this->dataTable_0 = new System::Data::DataTable();
			this->dataColumn_0 = new System::Data::DataColumn();
			this->dataColumn_1 = new System::Data::DataColumn();
			this->dataColumn_2 = new System::Data::DataColumn();
			this->dataColumn_3 = new System::Data::DataColumn();
			this->dataColumn_4 = new System::Data::DataColumn();
			this->dataColumn_5 = new System::Data::DataColumn();
			this->dataColumn_6 = new System::Data::DataColumn();
			this->dataColumn_7 = new System::Data::DataColumn();
			this->dataColumn_8 = new System::Data::DataColumn();
			this->dataColumn_9 = new System::Data::DataColumn();
			this->dataColumn_10 = new System::Data::DataColumn();
			this->dataColumn_11 = new System::Data::DataColumn();
			this->dataColumn_12 = new System::Data::DataColumn();
			this->dataSet_0 = new System::Data::DataSet();
			this->dataTable_1 = new System::Data::DataTable();
			this->dataColumn_13 = new System::Data::DataColumn();
			this->label40 = new System::Windows::Forms::Label();
			this->label44 = new System::Windows::Forms::Label();
			this->label43 = new System::Windows::Forms::Label();
			this->label41 = new System::Windows::Forms::Label();
			this->label37 = new System::Windows::Forms::Label();
			this->textBox15 = new System::Windows::Forms::TextBox();
			this->label19 = new System::Windows::Forms::Label();
			this->textBox9 = new System::Windows::Forms::TextBox();
			this->label15 = new System::Windows::Forms::Label();
			this->label7 = new System::Windows::Forms::Label();
			this->label6 = new System::Windows::Forms::Label();
			this->label5 = new System::Windows::Forms::Label();
			this->label4 = new System::Windows::Forms::Label();
			this->label3 = new System::Windows::Forms::Label();
			this->label16 = new System::Windows::Forms::Label();
			this->label8 = new System::Windows::Forms::Label();
			this->label1 = new System::Windows::Forms::Label();
			this->label2 = new System::Windows::Forms::Label();
			this->label9 = new System::Windows::Forms::Label();
			this->label10 = new System::Windows::Forms::Label();
			this->button1 = new System::Windows::Forms::Button();
			this->groupBox1 = new System::Windows::Forms::GroupBox();
			this->button4 = new System::Windows::Forms::Button();
			this->button3 = new System::Windows::Forms::Button();
			this->button2 = new System::Windows::Forms::Button();
			this->label11 = new System::Windows::Forms::Label();
			this->textBox2 = new System::Windows::Forms::TextBox();
			this->textBox1 = new System::Windows::Forms::TextBox();
			this->toolTip_0 = new System::Windows::Forms::ToolTip(this->components);
			(__try_cast<System::ComponentModel::ISupportInitialize *  >(this->dataGrid1))->BeginInit();
			(__try_cast<System::ComponentModel::ISupportInitialize *  >(this->dataTable_0))->BeginInit();
			(__try_cast<System::ComponentModel::ISupportInitialize *  >(this->dataSet_0))->BeginInit();
			(__try_cast<System::ComponentModel::ISupportInitialize *  >(this->dataTable_1))->BeginInit();
			this->groupBox1->SuspendLayout();
			this->SuspendLayout();
			// 
			// dataGrid1
			// 
			this->dataGrid1->CaptionVisible = false;
			this->dataGrid1->ContextMenu = this->contextMenu_0;
			this->dataGrid1->DataMember = S"";
			this->dataGrid1->HeaderForeColor = System::Drawing::SystemColors::ControlText;
			this->dataGrid1->Location = System::Drawing::Point(16, 48);
			this->dataGrid1->Name = S"dataGrid1";
			this->dataGrid1->ParentRowsVisible = false;
			this->dataGrid1->ReadOnly = true;
			this->dataGrid1->Size = System::Drawing::Size(520, 278);
			this->dataGrid1->TabIndex = 0;
			this->dataGrid1->MouseDown += new System::Windows::Forms::MouseEventHandler(this, dataGrid1_MouseDown);
			this->dataGrid1->DoubleClick += new System::EventHandler(this, dataGrid1_DoubleClick);
			this->dataGrid1->MouseUp += new System::Windows::Forms::MouseEventHandler(this, dataGrid1_MouseUp);
			this->dataGrid1->CurrentCellChanged += new System::EventHandler(this, dataGrid1_CurrentCellChanged);
			// 
			// contextMenu_0
			// 
			System::Windows::Forms::MenuItem* __mcTemp__1[] = new System::Windows::Forms::MenuItem*[1];
			__mcTemp__1[0] = this->menuItem_0;
			this->contextMenu_0->MenuItems->AddRange(__mcTemp__1);
			// 
			// menuItem_0
			// 
			this->menuItem_0->Index = 0;
			this->menuItem_0->Text = S"Delete";
			this->menuItem_0->Click += new System::EventHandler(this, menuItem_0_Click);
			// 
			// dataTable_0
			// 
			System::Data::DataColumn* __mcTemp__2[] = new System::Data::DataColumn*[13];
			__mcTemp__2[0] = this->dataColumn_0;
			__mcTemp__2[1] = this->dataColumn_1;
			__mcTemp__2[2] = this->dataColumn_2;
			__mcTemp__2[3] = this->dataColumn_3;
			__mcTemp__2[4] = this->dataColumn_4;
			__mcTemp__2[5] = this->dataColumn_5;
			__mcTemp__2[6] = this->dataColumn_6;
			__mcTemp__2[7] = this->dataColumn_7;
			__mcTemp__2[8] = this->dataColumn_8;
			__mcTemp__2[9] = this->dataColumn_9;
			__mcTemp__2[10] = this->dataColumn_10;
			__mcTemp__2[11] = this->dataColumn_11;
			__mcTemp__2[12] = this->dataColumn_12;
			this->dataTable_0->Columns->AddRange(__mcTemp__2);
			this->dataTable_0->TableName = S"Table1";
			// 
			// dataColumn_0
			// 
			this->dataColumn_0->ColumnName = S"ID";
			this->dataColumn_0->DataType = __typeof(System::Int32);
			// 
			// dataColumn_1
			// 
			this->dataColumn_1->ColumnName = S"Job_Name";
			// 
			// dataColumn_2
			// 
			this->dataColumn_2->ColumnName = S"Key";
			// 
			// dataColumn_3
			// 
			this->dataColumn_3->ColumnName = S"Vendor";
			// 
			// dataColumn_4
			// 
			this->dataColumn_4->ColumnName = S"Model";
			// 
			// dataColumn_5
			// 
			this->dataColumn_5->ColumnName = S"Rev";
			// 
			// dataColumn_6
			// 
			this->dataColumn_6->ColumnName = S"FileLoc";
			// 
			// dataColumn_7
			// 
			this->dataColumn_7->ColumnName = S"KeyLoc";
			// 
			// dataColumn_8
			// 
			this->dataColumn_8->ColumnName = S"Type";
			// 
			// dataColumn_9
			// 
			this->dataColumn_9->ColumnName = S"Spoof";
			// 
			// dataColumn_10
			// 
			this->dataColumn_10->ColumnName = S"Osig";
			// 
			// dataColumn_11
			// 
			this->dataColumn_11->ColumnName = S"Created";
			// 
			// dataColumn_12
			// 
			this->dataColumn_12->ColumnName = S"Updated";
			// 
			// dataSet_0
			// 
			this->dataSet_0->DataSetName = S"NewDataSet";
			this->dataSet_0->Locale = new System::Globalization::CultureInfo(S"en-IE");
			System::Data::DataTable* __mcTemp__3[] = new System::Data::DataTable*[2];
			__mcTemp__3[0] = this->dataTable_0;
			__mcTemp__3[1] = this->dataTable_1;
			this->dataSet_0->Tables->AddRange(__mcTemp__3);
			// 
			// dataTable_1
			// 
			System::Data::DataColumn* __mcTemp__4[] = new System::Data::DataColumn*[1];
			__mcTemp__4[0] = this->dataColumn_13;
			this->dataTable_1->Columns->AddRange(__mcTemp__4);
			this->dataTable_1->TableName = S"Table2";
			// 
			// dataColumn_13
			// 
			this->dataColumn_13->ColumnName = S"Vendor";
			// 
			// label40
			// 
			this->label40->Font = new System::Drawing::Font(S"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point, (System::Byte)0);
			this->label40->Location = System::Drawing::Point(312, 64);
			this->label40->Name = S"label40";
			this->label40->Size = System::Drawing::Size(208, 16);
			this->label40->TabIndex = 49;
			// 
			// label44
			// 
			this->label44->Font = new System::Drawing::Font(S"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (System::Byte)0);
			this->label44->Location = System::Drawing::Point(40, 64);
			this->label44->Name = S"label44";
			this->label44->Size = System::Drawing::Size(208, 16);
			this->label44->TabIndex = 52;
			// 
			// label43
			// 
			this->label43->Location = System::Drawing::Point(8, 64);
			this->label43->Name = S"label43";
			this->label43->Size = System::Drawing::Size(40, 16);
			this->label43->TabIndex = 51;
			this->label43->Text = S"OSIG:";
			// 
			// label41
			// 
			this->label41->Location = System::Drawing::Point(248, 64);
			this->label41->Name = S"label41";
			this->label41->Size = System::Drawing::Size(88, 16);
			this->label41->TabIndex = 50;
			this->label41->Text = S"Spoofed As:";
			// 
			// label37
			// 
			this->label37->Location = System::Drawing::Point(384, 16);
			this->label37->Name = S"label37";
			this->label37->Size = System::Drawing::Size(60, 16);
			this->label37->TabIndex = 48;
			// 
			// textBox15
			// 
			this->textBox15->BackColor = System::Drawing::SystemColors::Window;
			this->textBox15->Location = System::Drawing::Point(8, 120);
			this->textBox15->Name = S"textBox15";
			this->textBox15->ReadOnly = true;
			this->textBox15->Size = System::Drawing::Size(488, 20);
			this->textBox15->TabIndex = 47;
			this->textBox15->Text = S"";
			// 
			// label19
			// 
			this->label19->Location = System::Drawing::Point(312, 16);
			this->label19->Name = S"label19";
			this->label19->Size = System::Drawing::Size(72, 16);
			this->label19->TabIndex = 46;
			this->label19->Text = S"DVD Key @";
			// 
			// textBox9
			// 
			this->textBox9->BackColor = System::Drawing::SystemColors::Window;
			this->textBox9->Location = System::Drawing::Point(304, 40);
			this->textBox9->Name = S"textBox9";
			this->textBox9->ReadOnly = true;
			this->textBox9->Size = System::Drawing::Size(224, 20);
			this->textBox9->TabIndex = 45;
			this->textBox9->Text = S"";
			// 
			// label15
			// 
			this->label15->Location = System::Drawing::Point(160, 16);
			this->label15->Name = S"label15";
			this->label15->Size = System::Drawing::Size(120, 16);
			this->label15->TabIndex = 43;
			this->label15->Text = S"Firmware Type";
			// 
			// label7
			// 
			this->label7->Location = System::Drawing::Point(56, 40);
			this->label7->Name = S"label7";
			this->label7->Size = System::Drawing::Size(64, 16);
			this->label7->TabIndex = 41;
			// 
			// label6
			// 
			this->label6->Location = System::Drawing::Point(8, 40);
			this->label6->Name = S"label6";
			this->label6->Size = System::Drawing::Size(72, 16);
			this->label6->TabIndex = 40;
			// 
			// label5
			// 
			this->label5->Location = System::Drawing::Point(120, 16);
			this->label5->Name = S"label5";
			this->label5->Size = System::Drawing::Size(32, 16);
			this->label5->TabIndex = 39;
			this->label5->Text = S"Rev";
			// 
			// label4
			// 
			this->label4->Location = System::Drawing::Point(56, 16);
			this->label4->Name = S"label4";
			this->label4->Size = System::Drawing::Size(56, 16);
			this->label4->TabIndex = 38;
			this->label4->Text = S"Model ";
			// 
			// label3
			// 
			this->label3->Location = System::Drawing::Point(8, 16);
			this->label3->Name = S"label3";
			this->label3->Size = System::Drawing::Size(48, 16);
			this->label3->TabIndex = 37;
			this->label3->Text = S"Vendor";
			// 
			// label16
			// 
			this->label16->Location = System::Drawing::Point(160, 40);
			this->label16->Name = S"label16";
			this->label16->Size = System::Drawing::Size(152, 24);
			this->label16->TabIndex = 44;
			// 
			// label8
			// 
			this->label8->Location = System::Drawing::Point(120, 40);
			this->label8->Name = S"label8";
			this->label8->Size = System::Drawing::Size(72, 16);
			this->label8->TabIndex = 42;
			// 
			// label1
			// 
			this->label1->Location = System::Drawing::Point(8, 88);
			this->label1->Name = S"label1";
			this->label1->Size = System::Drawing::Size(48, 16);
			this->label1->TabIndex = 54;
			this->label1->Text = S"Created:";
			// 
			// label2
			// 
			this->label2->Location = System::Drawing::Point(248, 88);
			this->label2->Name = S"label2";
			this->label2->Size = System::Drawing::Size(88, 16);
			this->label2->TabIndex = 55;
			this->label2->Text = S"Last Updated:";
			// 
			// label9
			// 
			this->label9->Font = new System::Drawing::Font(S"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (System::Byte)0);
			this->label9->Location = System::Drawing::Point(56, 88);
			this->label9->Name = S"label9";
			this->label9->Size = System::Drawing::Size(200, 16);
			this->label9->TabIndex = 56;
			// 
			// label10
			// 
			this->label10->Font = new System::Drawing::Font(S"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (System::Byte)0);
			this->label10->Location = System::Drawing::Point(336, 88);
			this->label10->Name = S"label10";
			this->label10->Size = System::Drawing::Size(168, 16);
			this->label10->TabIndex = 57;
			// 
			// button1
			// 
			this->button1->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button1->Location = System::Drawing::Point(504, 88);
			this->button1->Name = S"button1";
			this->button1->Size = System::Drawing::Size(24, 16);
			this->button1->TabIndex = 58;
			this->button1->Text = S"...";
			this->toolTip_0->SetToolTip(this->button1, S"Click to view all date info");
			this->button1->Click += new System::EventHandler(this, button1_Click);
			// 
			// groupBox1
			// 
			this->groupBox1->Controls->Add(this->button4);
			this->groupBox1->Controls->Add(this->button3);
			this->groupBox1->Controls->Add(this->button2);
			this->groupBox1->Controls->Add(this->label40);
			this->groupBox1->Controls->Add(this->label41);
			this->groupBox1->Controls->Add(this->label44);
			this->groupBox1->Controls->Add(this->label11);
			this->groupBox1->Controls->Add(this->textBox9);
			this->groupBox1->Controls->Add(this->label16);
			this->groupBox1->Controls->Add(this->label8);
			this->groupBox1->Controls->Add(this->label7);
			this->groupBox1->Controls->Add(this->label1);
			this->groupBox1->Controls->Add(this->label2);
			this->groupBox1->Controls->Add(this->label9);
			this->groupBox1->Controls->Add(this->label10);
			this->groupBox1->Controls->Add(this->label3);
			this->groupBox1->Controls->Add(this->label4);
			this->groupBox1->Controls->Add(this->label5);
			this->groupBox1->Controls->Add(this->label6);
			this->groupBox1->Controls->Add(this->label15);
			this->groupBox1->Controls->Add(this->button1);
			this->groupBox1->Controls->Add(this->label19);
			this->groupBox1->Controls->Add(this->textBox15);
			this->groupBox1->Controls->Add(this->label37);
			this->groupBox1->Controls->Add(this->label43);
			this->groupBox1->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->groupBox1->Location = System::Drawing::Point(8, 328);
			this->groupBox1->Name = S"groupBox1";
			this->groupBox1->Size = System::Drawing::Size(536, 184);
			this->groupBox1->TabIndex = 59;
			this->groupBox1->TabStop = false;
			this->groupBox1->Text = S"Properties";
			// 
			// button4
			// 
			this->button4->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button4->Location = System::Drawing::Point(312, 152);
			this->button4->Name = S"button4";
			this->button4->Size = System::Drawing::Size(80, 24);
			this->button4->TabIndex = 62;
			this->button4->Text = S"Import";
			this->toolTip_0->SetToolTip(this->button4, S"Import KeyDB from CSV File");
			this->button4->Click += new System::EventHandler(this, button4_Click);
			// 
			// button3
			// 
			this->button3->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button3->Location = System::Drawing::Point(160, 152);
			this->button3->Name = S"button3";
			this->button3->Size = System::Drawing::Size(80, 24);
			this->button3->TabIndex = 61;
			this->button3->Text = S"Export";
			this->toolTip_0->SetToolTip(this->button3, S"Export KeyDB to CSV file");
			this->button3->Click += new System::EventHandler(this, button3_Click);
			// 
			// button2
			// 
			this->button2->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button2->Location = System::Drawing::Point(504, 120);
			this->button2->Name = S"button2";
			this->button2->Size = System::Drawing::Size(24, 20);
			this->button2->TabIndex = 60;
			this->button2->Text = S"...";
			this->toolTip_0->SetToolTip(this->button2, S"Open Job File");
			this->button2->Click += new System::EventHandler(this, button2_Click);
			// 
			// label11
			// 
			this->label11->Location = System::Drawing::Point(464, 16);
			this->label11->Name = S"label11";
			this->label11->Size = System::Drawing::Size(64, 16);
			this->label11->TabIndex = 59;
			this->label11->TextAlign = System::Drawing::ContentAlignment::TopRight;
			// 
			// textBox2
			// 
			this->textBox2->BackColor = System::Drawing::SystemColors::Window;
			this->textBox2->Location = System::Drawing::Point(272, 272);
			this->textBox2->Name = S"textBox2";
			this->textBox2->ReadOnly = true;
			this->textBox2->Size = System::Drawing::Size(88, 20);
			this->textBox2->TabIndex = 62;
			this->textBox2->Text = S"Jobname";
			// 
			// textBox1
			// 
			this->textBox1->BackColor = System::Drawing::SystemColors::Window;
			this->textBox1->Location = System::Drawing::Point(48, 16);
			this->textBox1->Name = S"textBox1";
			this->textBox1->Size = System::Drawing::Size(72, 20);
			this->textBox1->TabIndex = 61;
			this->textBox1->Text = S"";
			this->toolTip_0->SetToolTip(this->textBox1, S"Type Job Name search string and press enter");
			this->textBox1->KeyDown += new System::Windows::Forms::KeyEventHandler(this, textBox1_KeyDown);
			this->textBox1->TextChanged += new System::EventHandler(this, textBox1_TextChanged);
			// 
			// DataBaseView
			// 
			this->AutoScaleBaseSize = System::Drawing::Size(5, 13);
			this->ClientSize = System::Drawing::Size(554, 520);
			this->Controls->Add(this->textBox1);
			this->Controls->Add(this->groupBox1);
			this->Controls->Add(this->dataGrid1);
			this->Controls->Add(this->textBox2);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->Icon = (__try_cast<System::Drawing::Icon *  >(resources->GetObject(S"$this.Icon")));
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = S"DataBaseView";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = S"Key DataBase Viewer";
			this->Load += new System::EventHandler(this, DataBaseView_Load);
			(__try_cast<System::ComponentModel::ISupportInitialize *  >(this->dataGrid1))->EndInit();
			(__try_cast<System::ComponentModel::ISupportInitialize *  >(this->dataTable_0))->EndInit();
			(__try_cast<System::ComponentModel::ISupportInitialize *  >(this->dataSet_0))->EndInit();
			(__try_cast<System::ComponentModel::ISupportInitialize *  >(this->dataTable_1))->EndInit();
			this->groupBox1->ResumeLayout(false);
			this->ResumeLayout(false);

		}

	private: void method_0()
	{
		Microsoft::Win32::RegistryKey* dbKey;
		String* indexText;
		Microsoft::Win32::RegistryKey* key;
		String* keyText;
		String* keyLoc;
		String* vendor;
		String* model;
		String* rev;
		String* driveType;
		String* jobName;
		String* created;
		String* spoof;
		String* updated;
		String* osig;
		String* fileLoc;
		DataRow* row;
		int i;
		int count;
		dbKey = Microsoft::Win32::Registry::CurrentUser->CreateSubKey(S"JF_KeyDB");
		if (dbKey->GetValue(S"Index"))
		{
			indexText = dbKey->GetValue(S"Index")->ToString();
			count = Convert::ToInt32(indexText) + 1;
		}
		dbKey->Close();
		for (i = 1; i < count; i++)
		{
			key = Microsoft::Win32::Registry::CurrentUser->CreateSubKey(String::Concat(S"JF_KeyDB\\", Convert::ToString(i)));
			if (key->GetValue(S"Key"))
			{
				if (key->GetValue(S"Deleted"))
					continue;
				keyText = key->GetValue(S"Key")->ToString();
				keyLoc = key->GetValue(S"KeyLoc")->ToString();
				vendor = key->GetValue(S"Vendor")->ToString();
				model = key->GetValue("Model")->ToString();
				rev = key->GetValue(S"Rev")->ToString();
				driveType = key->GetValue(S"Type")->ToString();
				jobName = key->GetValue(S"JobName")->ToString();
				created = key->GetValue("Created")->ToString();
				if (key->GetValue(S"Spoof"))
					spoof = key->GetValue(S"Spoof")->ToString();
				else
					spoof = S"";
				if (key->GetValue(S"Updated"))
					updated = key->GetValue(S"Updated")->ToString();
				else
					updated = S"";
				osig = key->GetValue(S"Osig")->ToString();
				if (key->GetValue(S"LastFile"))
					fileLoc = key->GetValue(S"LastFile")->ToString();
				else
					fileLoc = String::Concat(key->GetValue(S"WorkingDir")->ToString(), S"\\");
				key->Close();
				row = dataTable_0->NewRow();
				row->Item[S"ID"] = Convert::ToString(i);
				row->Item[S"Job_Name"] = jobName;
				row->Item[S"Key"] = keyText;
				row->Item[S"Model"] = model;
				row->Item[S"Rev"] = rev;
				row->Item[S"Vendor"] = vendor;
				row->Item[S"FileLoc"] = fileLoc;
				row->Item[S"KeyLoc"] = keyLoc;
				row->Item[S"Type"] = driveType;
				row->Item[S"Spoof"] = spoof;
				row->Item[S"Osig"] = osig;
				row->Item[S"Created"] = created;
				row->Item[S"Updated"] = updated;
				dataTable_0->Rows->Add(row);
			}
		}
	}
	private: void DataBaseView_Load(System::Object* sender, System::EventArgs* e)
	{
		DataGridTableStyle* tableStyle;
		DataGridColumnStyle* colId;
		DataGridColumnStyle* colJobName;
		DataGridColumnStyle* colKey;
		DataGridColumnStyle* colVendor;
		DataGridColumnStyle* colModel;
		DataGridColumnStyle* colRev;
		method_0();
		dataGrid1->DataSource = dataSet_0->Tables->Item[S"Table1"];
		tableStyle = new DataGridTableStyle();
		tableStyle->MappingName = S"Table1";
		colId = new DataGridTextBoxColumn();
		colJobName = new DataGridTextBoxColumn();
		colKey = new DataGridTextBoxColumn();
		colVendor = new DataGridTextBoxColumn();
		colModel = new DataGridTextBoxColumn();
		colRev = new DataGridTextBoxColumn();
		colId->MappingName = "ID";
		colId->HeaderText = "ID";
		colId->Width = 30;
		tableStyle->GridColumnStyles->Add(colId);
		colJobName->MappingName = "Job_Name";
		colJobName->HeaderText = S"Job Name";
		colJobName->Width = 65;
		tableStyle->GridColumnStyles->Add(colJobName);
		colKey->MappingName = "Key";
		colKey->HeaderText = "Key";
		colKey->Width = 235;
		tableStyle->GridColumnStyles->Add(colKey);
		colVendor->MappingName = "Vendor";
		colVendor->HeaderText = "Vendor";
		colVendor->Width = 65;
		tableStyle->GridColumnStyles->Add(colVendor);
		colModel->MappingName = "Model";
		colModel->HeaderText = "Model";
		colModel->Width = 60;
		tableStyle->GridColumnStyles->Add(colModel);
		colRev->MappingName = "Rev";
		colRev->HeaderText = "Rev";
		colRev->Width = 44;
		tableStyle->RowHeadersVisible = false;
		tableStyle->GridColumnStyles->Add(colRev);
		dataGrid1->TableStyles->Add(tableStyle);
		label6->DataBindings->Add(S"Text", dataTable_0, S"Vendor");
		label7->DataBindings->Add(S"Text", dataTable_0, S"Model");
		label8->DataBindings->Add(S"Text", dataTable_0, S"Rev");
		label9->DataBindings->Add(S"Text", dataTable_0, S"Created");
		label10->DataBindings->Add(S"Text", dataTable_0, S"Updated");
		label11->DataBindings->Add(S"Text", dataTable_0, S"ID");
		label16->DataBindings->Add(S"Text", dataTable_0, S"Type");
		label37->DataBindings->Add(S"Text", dataTable_0, S"KeyLoc");
		label40->DataBindings->Add(S"Text", dataTable_0, S"Spoof");
		label44->DataBindings->Add(S"Text", dataTable_0, S"Osig");
		textBox2->DataBindings->Add(S"Text", dataTable_0, S"Job_Name");
		textBox9->DataBindings->Add(S"Text", dataTable_0, S"Key");
		textBox15->DataBindings->Add(S"Text", dataTable_0, S"FileLoc");
		if (int_0 > 0)
		{
			method_3(int_0);
			dataGrid1->CurrentRowIndex = 0;
			dataGrid1->Select(dataGrid1->CurrentRowIndex);
		}
	}
	private: void button1_Click(System::Object* sender, System::EventArgs* e)
	{
		Job_history* history = new Job_history();
		history->KeyNumber = Convert::ToInt32(label11->Text);
		history->ShowDialog(this);
	}
	private: void menuItem_0_Click(System::Object* sender, System::EventArgs* e)
	{
		Microsoft::Win32::RegistryKey* key = Microsoft::Win32::Registry::CurrentUser->CreateSubKey(String::Concat(S"JF_KeyDB\\",
			label11->Text));
		key->SetValue(S"Deleted", S"1");
		key->Close();
		dataTable_0->Clear();
		method_0();
	}
	private: void dataGrid1_MouseUp(System::Object* sender, System::Windows::Forms::MouseEventArgs* e)
	{
		if (e->Button == MouseButtons::Left)
			dataGrid1->Select(dataGrid1->CurrentRowIndex);
	}
	private: void dataGrid1_CurrentCellChanged(System::Object* sender, System::EventArgs* e)
	{
		dataGrid1->Select(dataGrid1->CurrentRowIndex);
	}
	private: void dataGrid1_MouseDown(System::Object* sender, System::Windows::Forms::MouseEventArgs* e)
	{
		System::Windows::Forms::DataGrid::HitTestInfo* hit;
		DataGridCell cell;
		if (e->Button == MouseButtons::Right)
		{
			dataGrid1->UnSelect(dataGrid1->CurrentRowIndex);
			hit = dataGrid1->HitTest(e->X, e->Y);
			cell.RowNumber = hit->Row;
			cell.ColumnNumber = hit->Column;
			dataGrid1->CurrentCell = cell;
			dataGrid1->CurrentRowIndex = hit->Row;
			dataGrid1->Select(dataGrid1->CurrentRowIndex);
		}
	}
	private: void method_1(System::Object* sender, System::EventArgs* e)
	{
		method_2();
	}
	private: void method_2()
	{
		dataSet_0->Tables->Item[S"Table1"]->DefaultView->RowFilter = String::Format(S"Job_Name like '{0}%'", textBox1->Text);
		if (dataSet_0->Tables->Item[S"Table1"]->DefaultView->Count == 0)
		{
			MessageBox::Show(S"No matching Jobs Found", S"Filter", MessageBoxButtons::OK, MessageBoxIcon::Asterisk);
			dataSet_0->Tables->Item[S"Table1"]->DefaultView->RowFilter = S"";
		}
	}
	private: void method_3(int int_1)
	{
		dataSet_0->Tables->Item[S"Table1"]->DefaultView->RowFilter = String::Format(S"ID = {0}", Convert::ToString(int_1));
		if (dataSet_0->Tables->Item[S"Table1"]->DefaultView->Count == 0)
		{
			MessageBox::Show(S"No matching Jobs Found", S"Filter", MessageBoxButtons::OK, MessageBoxIcon::Asterisk);
			dataSet_0->Tables->Item[S"Table1"]->DefaultView->RowFilter = S"";
		}
	}
	private: void textBox1_KeyDown(System::Object* sender, System::Windows::Forms::KeyEventArgs* e)
	{
		if (e->KeyCode == Keys::Enter)
			method_2();
	}
	private: void dataGrid1_DoubleClick(System::Object* sender, System::EventArgs* e)
	{
		Job_history* history = new Job_history();
		history->KeyNumber = Convert::ToInt32(label11->Text);
		history->ShowDialog(this);
	}
	private: void button2_Click(System::Object* sender, System::EventArgs* e)
	{
		OpenFileDialog* dlg;
		HWND hWnd;
		HWND hEdit;
		hWnd = FindWindowA(0, "JungleFlasher 0.1.96 Beta");
		if (!hWnd)
		{
			hWnd = FindWindowA("WindowsForms10.Window.8.app4", 0);
			if (!hWnd)
				hWnd = FindWindowA("WindowsForms10.Window.8.app.0.378734a", 0);
		}
		hEdit = FindWindowExA(hWnd, 0, 0, "EasyToFindSource");
		if (System::IO::File::Exists(textBox15->Text))
		{
			SendMessageA(hEdit, WM_SETTEXT, 0,
				(LPARAM)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(textBox15->Text));
			this->DialogResult = System::Windows::Forms::DialogResult::OK;
			Close();
		}
		else if (System::IO::Directory::Exists(System::IO::Path::GetDirectoryName(textBox15->Text)))
		{
			dlg = new OpenFileDialog();
			dlg->Filter = S"Firmware file (*.bin)|*.bin|All Files (*.*)|*.*";
			dlg->FileName = S"Orig.bin";
			dlg->DefaultExt = S".bin";
			dlg->CheckFileExists = true;
			dlg->CheckPathExists = true;
			dlg->RestoreDirectory = false;
			dlg->InitialDirectory = textBox15->Text;
			if (dlg->ShowDialog() == DialogResult::OK)
			{
				SendMessageA(hEdit, WM_SETTEXT, 0,
					(LPARAM)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(dlg->FileName));
				this->DialogResult = System::Windows::Forms::DialogResult::OK;
				Close();
			}
		}
	}
	private: void method_4()
	{
		Microsoft::Win32::RegistryKey* dbKey;
		String* indexText;
		Microsoft::Win32::RegistryKey* serList;
		String* serCount;
		String* serNames[];
		String* csv;
		Microsoft::Win32::RegistryKey* key;
		String* keyText;
		String* keyLoc;
		String* vendor;
		String* model;
		String* rev;
		String* driveType;
		String* jobName;
		String* created;
		String* spoof;
		String* updated;
		String* osig;
		String* workingDir;
		String* lastFile;
		String* serial;
		SaveFileDialog* dlg;
		String* path;
		FILE* file;
		char* name;
		char* text;
		time_t now;
		tm* local;
		int count;
		int i;
		int j;
		dbKey = Microsoft::Win32::Registry::CurrentUser->CreateSubKey(S"JF_KeyDB");
		if (dbKey->GetValue(S"Index"))
		{
			indexText = dbKey->GetValue(S"Index")->ToString();
			count = Convert::ToInt32(indexText) + 1;
		}
		dbKey->Close();
		serList = Microsoft::Win32::Registry::CurrentUser->CreateSubKey(S"JF_KeyDB\\SerList");
		serCount = serList->ValueCount.ToString();
		serNames = serList->GetValueNames();
		csv = S",,JungleFlasher Key Database,";
		time(&now);
		local = localtime(&now);
		csv = String::Concat(csv, Convert::ToString(new String(asctime(local)))->Substring(0, 24));
		csv = String::Concat(csv, S",", indexText, S" keys present!", S"\n");
		for (i = 1; i < count; i++)
		{
			key = Microsoft::Win32::Registry::CurrentUser->CreateSubKey(String::Concat(S"JF_KeyDB\\", Convert::ToString(i)));
			if (key->GetValue(S"Key"))
			{
				keyText = key->GetValue(S"Key")->ToString();
				keyLoc = key->GetValue(S"KeyLoc")->ToString();
				vendor = key->GetValue(S"Vendor")->ToString();
				model = key->GetValue("Model")->ToString();
				rev = key->GetValue(S"Rev")->ToString();
				driveType = key->GetValue(S"Type")->ToString();
				jobName = key->GetValue(S"JobName")->ToString();
				created = key->GetValue("Created")->ToString();
				if (key->GetValue(S"Spoof"))
					spoof = key->GetValue(S"Spoof")->ToString();
				else
					spoof = S"";
				if (key->GetValue(S"Updated"))
					updated = key->GetValue(S"Updated")->ToString();
				else
					updated = S"";
				osig = key->GetValue(S"Osig")->ToString();
				workingDir = key->GetValue(S"WorkingDir")->ToString();
				if (key->GetValue(S"LastFile"))
					lastFile = key->GetValue(S"LastFile")->ToString();
				else
					lastFile = S"";
				key->Close();
				serial = S"";
				for (j = 0; j < Convert::ToInt32(serCount); j++)
				{
					if (String::Compare(serList->GetValue(serNames[j])->ToString(), Convert::ToString(i)) == 0)
					{
						serial = serNames[j];
						break;
					}
				}
				csv = String::Concat(csv, Convert::ToString(i), S",");
				csv = String::Concat(csv, jobName, S",");
				csv = String::Concat(csv, created, S",");
				csv = String::Concat(csv, workingDir, S",");
				csv = String::Concat(csv, osig, S",");
				if (String::Compare(spoof, S"") != 0)
					csv = String::Concat(csv, spoof, S",");
				else
					csv = String::Concat(csv, S",");
				csv = String::Concat(csv, vendor, S",");
				csv = String::Concat(csv, model, S",");
				csv = String::Concat(csv, rev, S",");
				csv = String::Concat(csv, driveType, S",");
				csv = String::Concat(csv, keyText, S",");
				csv = String::Concat(csv, keyLoc, S",");
				if (String::Compare(updated, S"") != 0)
					csv = String::Concat(csv, updated, S",");
				else
					csv = String::Concat(csv, S"n/a,");
				if (String::Compare(lastFile, S"") != 0)
					csv = String::Concat(csv, lastFile, S",");
				else
					csv = String::Concat(csv, S"n/a,");
				if (String::Compare(serial, S"") != 0)
					csv = String::Concat(csv, serial, S"\n");
				else
					csv = String::Concat(csv, S"n/a\n");
			}
		}
		serList->Close();
		dlg = new SaveFileDialog();
		dlg->Filter = S"KeyDb Backup file (*.csv)|*.csv|All Files (*.*)|*.*";
		dlg->DefaultExt = S".csv";
		dlg->FileName = S"KeyDB.csv";
		dlg->OverwritePrompt = false;
		if (dlg->ShowDialog() == DialogResult::OK)
		{
			path = System::IO::Path::GetFullPath(dlg->FileName);
			name = (char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(path);
			file = fopen(name, "w+");
			if (!file)
			{
				MessageBox::Show(dlg->FileName->ToString(), S"Can't open file", MessageBoxButtons::OK);
				return;
			}
			text = (char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(csv);
			fputs(text, file);
			fclose(file);
		}
	}
	private: void method_5()
	{
		OpenFileDialog* dlg;
		String* path;
		String* countText;
		String* table[,];
		String* cell;
		Microsoft::Win32::RegistryKey* key;
		String* indexText;
		String* newIndex;
		FILE* file;
		char* name;
		char* token;
		char* countToken;
		char line[1024];
		int i;
		int j;
		dlg = new OpenFileDialog();
		dlg->Filter = S"KeyDB Backup file (*.csv)|*.csv|All Files (*.*)|*.*";
		dlg->FileName = S"KeyDB.csv";
		dlg->DefaultExt = S".csv";
		dlg->CheckFileExists = true;
		dlg->CheckPathExists = true;
		dlg->RestoreDirectory = false;
		if (dlg->ShowDialog() == DialogResult::OK)
		{
			Cursor = Cursors::AppStarting;
			path = System::IO::Path::GetFullPath(dlg->FileName);
			name = (char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(path);
			file = fopen(name, "r");
			if (!file)
			{
				MessageBox::Show(dlg->FileName->ToString(), S"Can't open file", MessageBoxButtons::OK);
				return;
			}
			fgets(line, 1024, file);
			token = strtok(line, ",");
			token = strtok(0, ",");
			token = strtok(0, ",");
			countToken = strtok(token, " ");
			countText = String::Concat(S"", new String(countToken));
			table = new String*[Convert::ToInt32(countText), 15];
			for (i = 0; i < Convert::ToInt32(countText); i++)
			{
				fgets(line, 1024, file);
				token = strtok(line, ",");
				cell = String::Concat(S"", new String(token));
				table[i, 0] = cell;
				for (j = 1; j < 15; j++)
				{
					token = strtok(0, ",\n");
					cell = String::Concat(S"", new String(token));
					table[i, j] = cell;
				}
			}
			key = Microsoft::Win32::Registry::CurrentUser->CreateSubKey(S"JF_KeyDB");
			if (key->GetValue(S"Index"))
				indexText = key->GetValue(S"Index")->ToString();
			else
				indexText = "0";
			newIndex = Convert::ToString(Convert::ToInt32(countText) + Convert::ToInt32(indexText));
			key->SetValue(S"Index", Convert::ToString(newIndex));
			key->Close();
			for (i = 0; i < Convert::ToInt32(countText); i++)
			{
				key = Microsoft::Win32::Registry::CurrentUser->CreateSubKey(String::Concat("JF_KeyDB\\",
					Convert::ToString(i + 1 + Convert::ToInt32(indexText))));
				key->SetValue(S"Index", Convert::ToString(i + 1 + Convert::ToInt32(indexText)));
				key->SetValue(S"JobName", table[i, 1]);
				key->SetValue(S"Created", table[i, 2]);
				key->SetValue(S"WorkingDir", table[i, 3]);
				key->SetValue(S"Osig", table[i, 4]);
				key->SetValue(S"Spoof", table[i, 5]);
				key->SetValue(S"Vendor", table[i, 6]);
				key->SetValue(S"Model", table[i, 7]);
				key->SetValue(S"Rev", table[i, 8]);
				key->SetValue(S"Type", table[i, 9]);
				key->SetValue(S"Key", table[i, 10]);
				key->SetValue(S"KeyLoc", table[i, 11]);
				key->SetValue(S"Updated", table[i, 12]);
				key->SetValue(S"Lastfile", table[i, 13]);
				key->Close();
			}
			for (i = 0; i < Convert::ToInt32(countText); i++)
			{
				key = Microsoft::Win32::Registry::CurrentUser->CreateSubKey("JF_KeyDB\\KeyList");
				key->SetValue(table[i, 10], Convert::ToString(i + 1 + Convert::ToInt32(indexText)));
				key->Close();
			}
			for (i = 0; i < Convert::ToInt32(countText); i++)
			{
				if (String::Compare(table[i, 14], S"n/a") != 0)
				{
					key = Microsoft::Win32::Registry::CurrentUser->CreateSubKey("JF_KeyDB\\SerList");
					key->SetValue(table[i, 14], Convert::ToString(i + 1 + Convert::ToInt32(indexText)));
					key->Close();
				}
			}
			Cursor = Cursors::Arrow;
		}
	}
	private: void button4_Click(System::Object* sender, System::EventArgs* e)
	{
		method_5();
		dataTable_0->Clear();
		method_0();
	}
	private: void button3_Click(System::Object* sender, System::EventArgs* e)
	{
		method_4();
	}
	private: void textBox1_TextChanged(System::Object* sender, System::EventArgs* e)
	{
	}
	};
}
