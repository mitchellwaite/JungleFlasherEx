#pragma once
// JungleFlasher's DataBaseView (reference: ns0.DataBaseView), laid out as the VS .NET 2003 designer writes a form: the whole
// class in this header, its methods defined in the class body in the reference's method order. Generated
// by tools/gen_class.py --all; a stub (calls PilotStub()) is replaced by the method when it is written.

#using <mscorlib.dll>
#using <System.dll>
#using <System.Data.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>
#using <System.Xml.dll>

void PilotStub();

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
			if (disposing && icontainer_0)
			{
				icontainer_0->Dispose();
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
	private: System::ComponentModel::IContainer* icontainer_0;
	public: int int_0;

	private:
		void InitializeComponent(void)
		{
			this->icontainer_0 = new System::ComponentModel::Container();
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
			this->toolTip_0 = new System::Windows::Forms::ToolTip(this->icontainer_0);
			(__try_cast<System::ComponentModel::ISupportInitialize*>(this->dataGrid1))->BeginInit();
			(__try_cast<System::ComponentModel::ISupportInitialize*>(this->dataTable_0))->BeginInit();
			(__try_cast<System::ComponentModel::ISupportInitialize*>(this->dataSet_0))->BeginInit();
			(__try_cast<System::ComponentModel::ISupportInitialize*>(this->dataTable_1))->BeginInit();
			this->groupBox1->SuspendLayout();
			this->SuspendLayout();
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
			this->dataGrid1->MouseDown += new System::Windows::Forms::MouseEventHandler(this, &DataBaseView::dataGrid1_MouseDown);
			this->dataGrid1->DoubleClick += new System::EventHandler(this, &DataBaseView::dataGrid1_DoubleClick);
			this->dataGrid1->MouseUp += new System::Windows::Forms::MouseEventHandler(this, &DataBaseView::dataGrid1_MouseUp);
			this->dataGrid1->CurrentCellChanged += new System::EventHandler(this, &DataBaseView::dataGrid1_CurrentCellChanged);
			System::Windows::Forms::MenuItem* __mcTemp__1[] = new System::Windows::Forms::MenuItem*[1];
			__mcTemp__1[0] = this->menuItem_0;
			this->contextMenu_0->MenuItems->AddRange(__mcTemp__1);
			this->menuItem_0->Index = 0;
			this->menuItem_0->Text = S"Delete";
			this->menuItem_0->Click += new System::EventHandler(this, &DataBaseView::menuItem_0_Click);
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
			this->dataColumn_0->ColumnName = S"ID";
			this->dataColumn_0->DataType = __typeof(int);
			this->dataColumn_1->ColumnName = S"Job_Name";
			this->dataColumn_2->ColumnName = S"Key";
			this->dataColumn_3->ColumnName = S"Vendor";
			this->dataColumn_4->ColumnName = S"Model";
			this->dataColumn_5->ColumnName = S"Rev";
			this->dataColumn_6->ColumnName = S"FileLoc";
			this->dataColumn_7->ColumnName = S"KeyLoc";
			this->dataColumn_8->ColumnName = S"Type";
			this->dataColumn_9->ColumnName = S"Spoof";
			this->dataColumn_10->ColumnName = S"Osig";
			this->dataColumn_11->ColumnName = S"Created";
			this->dataColumn_12->ColumnName = S"Updated";
			this->dataSet_0->DataSetName = S"NewDataSet";
			this->dataSet_0->Locale = new System::Globalization::CultureInfo(S"en-IE");
			System::Data::DataTable* __mcTemp__3[] = new System::Data::DataTable*[2];
			__mcTemp__3[0] = this->dataTable_0;
			__mcTemp__3[1] = this->dataTable_1;
			this->dataSet_0->Tables->AddRange(__mcTemp__3);
			System::Data::DataColumn* __mcTemp__4[] = new System::Data::DataColumn*[1];
			__mcTemp__4[0] = this->dataColumn_13;
			this->dataTable_1->Columns->AddRange(__mcTemp__4);
			this->dataTable_1->TableName = S"Table2";
			this->dataColumn_13->ColumnName = S"Vendor";
			this->label40->Font = new System::Drawing::Font(S"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point, 0);
			this->label40->Location = System::Drawing::Point(312, 64);
			this->label40->Name = S"label40";
			this->label40->Size = System::Drawing::Size(208, 16);
			this->label40->TabIndex = 49;
			this->label44->Font = new System::Drawing::Font(S"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, 0);
			this->label44->Location = System::Drawing::Point(40, 64);
			this->label44->Name = S"label44";
			this->label44->Size = System::Drawing::Size(208, 16);
			this->label44->TabIndex = 52;
			this->label43->Location = System::Drawing::Point(8, 64);
			this->label43->Name = S"label43";
			this->label43->Size = System::Drawing::Size(40, 16);
			this->label43->TabIndex = 51;
			this->label43->Text = S"OSIG:";
			this->label41->Location = System::Drawing::Point(248, 64);
			this->label41->Name = S"label41";
			this->label41->Size = System::Drawing::Size(88, 16);
			this->label41->TabIndex = 50;
			this->label41->Text = S"Spoofed As:";
			this->label37->Location = System::Drawing::Point(384, 16);
			this->label37->Name = S"label37";
			this->label37->Size = System::Drawing::Size(60, 16);
			this->label37->TabIndex = 48;
			this->textBox15->BackColor = System::Drawing::SystemColors::Window;
			this->textBox15->Location = System::Drawing::Point(8, 120);
			this->textBox15->Name = S"textBox15";
			this->textBox15->ReadOnly = true;
			this->textBox15->Size = System::Drawing::Size(488, 20);
			this->textBox15->TabIndex = 47;
			this->textBox15->Text = S"";
			this->label19->Location = System::Drawing::Point(312, 16);
			this->label19->Name = S"label19";
			this->label19->Size = System::Drawing::Size(72, 16);
			this->label19->TabIndex = 46;
			this->label19->Text = S"DVD Key @";
			this->textBox9->BackColor = System::Drawing::SystemColors::Window;
			this->textBox9->Location = System::Drawing::Point(304, 40);
			this->textBox9->Name = S"textBox9";
			this->textBox9->ReadOnly = true;
			this->textBox9->Size = System::Drawing::Size(224, 20);
			this->textBox9->TabIndex = 45;
			this->textBox9->Text = S"";
			this->label15->Location = System::Drawing::Point(160, 16);
			this->label15->Name = S"label15";
			this->label15->Size = System::Drawing::Size(120, 16);
			this->label15->TabIndex = 43;
			this->label15->Text = S"Firmware Type";
			this->label7->Location = System::Drawing::Point(56, 40);
			this->label7->Name = S"label7";
			this->label7->Size = System::Drawing::Size(64, 16);
			this->label7->TabIndex = 41;
			this->label6->Location = System::Drawing::Point(8, 40);
			this->label6->Name = S"label6";
			this->label6->Size = System::Drawing::Size(72, 16);
			this->label6->TabIndex = 40;
			this->label5->Location = System::Drawing::Point(120, 16);
			this->label5->Name = S"label5";
			this->label5->Size = System::Drawing::Size(32, 16);
			this->label5->TabIndex = 39;
			this->label5->Text = S"Rev";
			this->label4->Location = System::Drawing::Point(56, 16);
			this->label4->Name = S"label4";
			this->label4->Size = System::Drawing::Size(56, 16);
			this->label4->TabIndex = 38;
			this->label4->Text = S"Model ";
			this->label3->Location = System::Drawing::Point(8, 16);
			this->label3->Name = S"label3";
			this->label3->Size = System::Drawing::Size(48, 16);
			this->label3->TabIndex = 37;
			this->label3->Text = S"Vendor";
			this->label16->Location = System::Drawing::Point(160, 40);
			this->label16->Name = S"label16";
			this->label16->Size = System::Drawing::Size(152, 24);
			this->label16->TabIndex = 44;
			this->label8->Location = System::Drawing::Point(120, 40);
			this->label8->Name = S"label8";
			this->label8->Size = System::Drawing::Size(72, 16);
			this->label8->TabIndex = 42;
			this->label1->Location = System::Drawing::Point(8, 88);
			this->label1->Name = S"label1";
			this->label1->Size = System::Drawing::Size(48, 16);
			this->label1->TabIndex = 54;
			this->label1->Text = S"Created:";
			this->label2->Location = System::Drawing::Point(248, 88);
			this->label2->Name = S"label2";
			this->label2->Size = System::Drawing::Size(88, 16);
			this->label2->TabIndex = 55;
			this->label2->Text = S"Last Updated:";
			this->label9->Font = new System::Drawing::Font(S"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, 0);
			this->label9->Location = System::Drawing::Point(56, 88);
			this->label9->Name = S"label9";
			this->label9->Size = System::Drawing::Size(200, 16);
			this->label9->TabIndex = 56;
			this->label10->Font = new System::Drawing::Font(S"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, 0);
			this->label10->Location = System::Drawing::Point(336, 88);
			this->label10->Name = S"label10";
			this->label10->Size = System::Drawing::Size(168, 16);
			this->label10->TabIndex = 57;
			this->button1->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button1->Location = System::Drawing::Point(504, 88);
			this->button1->Name = S"button1";
			this->button1->Size = System::Drawing::Size(24, 16);
			this->button1->TabIndex = 58;
			this->button1->Text = S"...";
			this->toolTip_0->SetToolTip(this->button1, S"Click to view all date info");
			this->button1->Click += new System::EventHandler(this, &DataBaseView::button1_Click);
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
			this->button4->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button4->Location = System::Drawing::Point(312, 152);
			this->button4->Name = S"button4";
			this->button4->Size = System::Drawing::Size(80, 24);
			this->button4->TabIndex = 62;
			this->button4->Text = S"Import";
			this->toolTip_0->SetToolTip(this->button4, S"Import KeyDB from CSV File");
			this->button4->Click += new System::EventHandler(this, &DataBaseView::button4_Click);
			this->button3->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button3->Location = System::Drawing::Point(160, 152);
			this->button3->Name = S"button3";
			this->button3->Size = System::Drawing::Size(80, 24);
			this->button3->TabIndex = 61;
			this->button3->Text = S"Export";
			this->toolTip_0->SetToolTip(this->button3, S"Export KeyDB to CSV file");
			this->button3->Click += new System::EventHandler(this, &DataBaseView::button3_Click);
			this->button2->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->button2->Location = System::Drawing::Point(504, 120);
			this->button2->Name = S"button2";
			this->button2->Size = System::Drawing::Size(24, 20);
			this->button2->TabIndex = 60;
			this->button2->Text = S"...";
			this->toolTip_0->SetToolTip(this->button2, S"Open Job File");
			this->button2->Click += new System::EventHandler(this, &DataBaseView::button2_Click);
			this->label11->Location = System::Drawing::Point(464, 16);
			this->label11->Name = S"label11";
			this->label11->Size = System::Drawing::Size(64, 16);
			this->label11->TabIndex = 59;
			this->label11->TextAlign = System::Drawing::ContentAlignment::TopRight;
			this->textBox2->BackColor = System::Drawing::SystemColors::Window;
			this->textBox2->Location = System::Drawing::Point(272, 272);
			this->textBox2->Name = S"textBox2";
			this->textBox2->ReadOnly = true;
			this->textBox2->Size = System::Drawing::Size(88, 20);
			this->textBox2->TabIndex = 62;
			this->textBox2->Text = S"Jobname";
			this->textBox1->BackColor = System::Drawing::SystemColors::Window;
			this->textBox1->Location = System::Drawing::Point(48, 16);
			this->textBox1->Name = S"textBox1";
			this->textBox1->Size = System::Drawing::Size(72, 20);
			this->textBox1->TabIndex = 61;
			this->textBox1->Text = S"";
			this->toolTip_0->SetToolTip(this->textBox1, S"Type Job Name search string and press enter");
			this->textBox1->KeyDown += new System::Windows::Forms::KeyEventHandler(this, &DataBaseView::textBox1_KeyDown);
			this->textBox1->TextChanged += new System::EventHandler(this, &DataBaseView::textBox1_TextChanged);
			this->AutoScaleBaseSize = System::Drawing::Size(5, 13);
			this->ClientSize = System::Drawing::Size(554, 520);
			this->Controls->Add(this->textBox1);
			this->Controls->Add(this->groupBox1);
			this->Controls->Add(this->dataGrid1);
			this->Controls->Add(this->textBox2);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->Icon = __try_cast<System::Drawing::Icon*>(resources->GetObject(S"$this.Icon"));
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = S"DataBaseView";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = S"Key DataBase Viewer";
			this->Load += new System::EventHandler(this, &DataBaseView::DataBaseView_Load);
			(__try_cast<System::ComponentModel::ISupportInitialize*>(this->dataGrid1))->EndInit();
			(__try_cast<System::ComponentModel::ISupportInitialize*>(this->dataTable_0))->EndInit();
			(__try_cast<System::ComponentModel::ISupportInitialize*>(this->dataSet_0))->EndInit();
			(__try_cast<System::ComponentModel::ISupportInitialize*>(this->dataTable_1))->EndInit();
			this->groupBox1->ResumeLayout(false);
			this->ResumeLayout(false);
		}

	private: void method_0() { PilotStub(); }
	private: void DataBaseView_Load(System::Object* sender, System::EventArgs* e) { PilotStub(); }
	private: void button1_Click(System::Object* sender, System::EventArgs* e) { PilotStub(); }
	private: void menuItem_0_Click(System::Object* sender, System::EventArgs* e) { PilotStub(); }
	private: void dataGrid1_MouseUp(System::Object* sender, System::Windows::Forms::MouseEventArgs* e) { PilotStub(); }
	private: void dataGrid1_CurrentCellChanged(System::Object* sender, System::EventArgs* e) { PilotStub(); }
	private: void dataGrid1_MouseDown(System::Object* sender, System::Windows::Forms::MouseEventArgs* e) { PilotStub(); }
	private: void method_1(System::Object* sender, System::EventArgs* e) { PilotStub(); }
	private: void method_2() { PilotStub(); }
	private: void method_3(int int_1) { PilotStub(); }
	private: void textBox1_KeyDown(System::Object* sender, System::Windows::Forms::KeyEventArgs* e) { PilotStub(); }
	private: void dataGrid1_DoubleClick(System::Object* sender, System::EventArgs* e) { PilotStub(); }
	private: void button2_Click(System::Object* sender, System::EventArgs* e) { PilotStub(); }
	private: void method_4() { PilotStub(); }
	private: void method_5() { PilotStub(); }
	private: void button4_Click(System::Object* sender, System::EventArgs* e) { PilotStub(); }
	private: void button3_Click(System::Object* sender, System::EventArgs* e) { PilotStub(); }
	private: void textBox1_TextChanged(System::Object* sender, System::EventArgs* e) { PilotStub(); }
	};
}
