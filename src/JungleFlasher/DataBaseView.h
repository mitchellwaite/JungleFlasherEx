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

#include "Job_history.h"                       // jobHistoryButton_Click and recordsDataGrid_DoubleClick open it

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

	private: System::Windows::Forms::DataGrid* recordsDataGrid;
	private: System::Data::DataSet* keyDatabaseDataSet;
	private: System::Data::DataTable* recordsDataTable;
	public: System::Data::DataColumn* idDataColumn;
	private: System::Data::DataColumn* jobNameDataColumn;
	private: System::Data::DataColumn* keyDataColumn;
	private: System::Data::DataColumn* vendorDataColumn;
	private: System::Data::DataColumn* modelDataColumn;
	private: System::Data::DataColumn* revDataColumn;
	private: System::Data::DataColumn* fileLocDataColumn;
	private: System::Data::DataColumn* keyLocDataColumn;
	private: System::Data::DataColumn* typeDataColumn;
	private: System::Data::DataColumn* spoofDataColumn;
	private: System::Data::DataColumn* osigDataColumn;
	private: System::Data::DataColumn* createdDataColumn;
	private: System::Data::DataColumn* updatedDataColumn;
	private: System::Windows::Forms::Label* spoofedAsLabel;
	private: System::Windows::Forms::Label* osigLabel;
	private: System::Windows::Forms::Label* osigCaptionLabel;
	private: System::Windows::Forms::Label* spoofedAsCaptionLabel;
	private: System::Windows::Forms::Label* keyLocationLabel;
	public: System::Windows::Forms::TextBox* fileLocationTextBox;
	private: System::Windows::Forms::Label* dvdKeyAtCaptionLabel;
	private: System::Windows::Forms::TextBox* dvdKeyTextBox;
	private: System::Windows::Forms::Label* firmwareTypeCaptionLabel;
	private: System::Windows::Forms::Label* modelLabel;
	private: System::Windows::Forms::Label* vendorLabel;
	private: System::Windows::Forms::Label* revCaptionLabel;
	private: System::Windows::Forms::Label* modelCaptionLabel;
	private: System::Windows::Forms::Label* vendorCaptionLabel;
	private: System::Windows::Forms::Label* firmwareTypeLabel;
	private: System::Windows::Forms::Label* revLabel;
	private: System::Windows::Forms::Label* createdCaptionLabel;
	private: System::Windows::Forms::Label* lastUpdatedCaptionLabel;
	private: System::Windows::Forms::Label* createdLabel;
	private: System::Windows::Forms::Label* lastUpdatedLabel;
	private: System::Windows::Forms::Button* jobHistoryButton;
	private: System::Windows::Forms::GroupBox* propertiesGroupBox;
	private: System::Windows::Forms::Label* recordIdLabel;
	private: System::Windows::Forms::ContextMenu* gridContextMenu;
	private: System::Windows::Forms::MenuItem* deleteRecordMenuItem;
	private: System::Windows::Forms::TextBox* jobSearchTextBox;
	private: System::Data::DataTable* vendorListDataTable;
	private: System::Data::DataColumn* vendorListDataColumn;
	private: System::Windows::Forms::ToolTip* toolTip;
	private: System::Windows::Forms::Button* openJobFileButton;
	public: System::Windows::Forms::TextBox* jobNameTextBox;
	private: System::Windows::Forms::Button* exportCsvButton;
	private: System::Windows::Forms::Button* importCsvButton;
	private: System::ComponentModel::IContainer* components;
	public: int initialRecordId;

	private:
		void InitializeComponent(void)
		{
			this->components = new System::ComponentModel::Container();
			System::Resources::ResourceManager *  resources = new System::Resources::ResourceManager(__typeof(JungleFlasher::DataBaseView));
			this->recordsDataGrid = new System::Windows::Forms::DataGrid();
			this->gridContextMenu = new System::Windows::Forms::ContextMenu();
			this->deleteRecordMenuItem = new System::Windows::Forms::MenuItem();
			this->recordsDataTable = new System::Data::DataTable();
			this->idDataColumn = new System::Data::DataColumn();
			this->jobNameDataColumn = new System::Data::DataColumn();
			this->keyDataColumn = new System::Data::DataColumn();
			this->vendorDataColumn = new System::Data::DataColumn();
			this->modelDataColumn = new System::Data::DataColumn();
			this->revDataColumn = new System::Data::DataColumn();
			this->fileLocDataColumn = new System::Data::DataColumn();
			this->keyLocDataColumn = new System::Data::DataColumn();
			this->typeDataColumn = new System::Data::DataColumn();
			this->spoofDataColumn = new System::Data::DataColumn();
			this->osigDataColumn = new System::Data::DataColumn();
			this->createdDataColumn = new System::Data::DataColumn();
			this->updatedDataColumn = new System::Data::DataColumn();
			this->keyDatabaseDataSet = new System::Data::DataSet();
			this->vendorListDataTable = new System::Data::DataTable();
			this->vendorListDataColumn = new System::Data::DataColumn();
			this->spoofedAsLabel = new System::Windows::Forms::Label();
			this->osigLabel = new System::Windows::Forms::Label();
			this->osigCaptionLabel = new System::Windows::Forms::Label();
			this->spoofedAsCaptionLabel = new System::Windows::Forms::Label();
			this->keyLocationLabel = new System::Windows::Forms::Label();
			this->fileLocationTextBox = new System::Windows::Forms::TextBox();
			this->dvdKeyAtCaptionLabel = new System::Windows::Forms::Label();
			this->dvdKeyTextBox = new System::Windows::Forms::TextBox();
			this->firmwareTypeCaptionLabel = new System::Windows::Forms::Label();
			this->modelLabel = new System::Windows::Forms::Label();
			this->vendorLabel = new System::Windows::Forms::Label();
			this->revCaptionLabel = new System::Windows::Forms::Label();
			this->modelCaptionLabel = new System::Windows::Forms::Label();
			this->vendorCaptionLabel = new System::Windows::Forms::Label();
			this->firmwareTypeLabel = new System::Windows::Forms::Label();
			this->revLabel = new System::Windows::Forms::Label();
			this->createdCaptionLabel = new System::Windows::Forms::Label();
			this->lastUpdatedCaptionLabel = new System::Windows::Forms::Label();
			this->createdLabel = new System::Windows::Forms::Label();
			this->lastUpdatedLabel = new System::Windows::Forms::Label();
			this->jobHistoryButton = new System::Windows::Forms::Button();
			this->propertiesGroupBox = new System::Windows::Forms::GroupBox();
			this->importCsvButton = new System::Windows::Forms::Button();
			this->exportCsvButton = new System::Windows::Forms::Button();
			this->openJobFileButton = new System::Windows::Forms::Button();
			this->recordIdLabel = new System::Windows::Forms::Label();
			this->jobNameTextBox = new System::Windows::Forms::TextBox();
			this->jobSearchTextBox = new System::Windows::Forms::TextBox();
			this->toolTip = new System::Windows::Forms::ToolTip(this->components);
			(__try_cast<System::ComponentModel::ISupportInitialize *  >(this->recordsDataGrid))->BeginInit();
			(__try_cast<System::ComponentModel::ISupportInitialize *  >(this->recordsDataTable))->BeginInit();
			(__try_cast<System::ComponentModel::ISupportInitialize *  >(this->keyDatabaseDataSet))->BeginInit();
			(__try_cast<System::ComponentModel::ISupportInitialize *  >(this->vendorListDataTable))->BeginInit();
			this->propertiesGroupBox->SuspendLayout();
			this->SuspendLayout();
			// 
			// recordsDataGrid
			// 
			this->recordsDataGrid->CaptionVisible = false;
			this->recordsDataGrid->ContextMenu = this->gridContextMenu;
			this->recordsDataGrid->DataMember = S"";
			this->recordsDataGrid->HeaderForeColor = System::Drawing::SystemColors::ControlText;
			this->recordsDataGrid->Location = System::Drawing::Point(16, 48);
			this->recordsDataGrid->Name = S"recordsDataGrid";
			this->recordsDataGrid->ParentRowsVisible = false;
			this->recordsDataGrid->ReadOnly = true;
			this->recordsDataGrid->Size = System::Drawing::Size(520, 278);
			this->recordsDataGrid->TabIndex = 0;
			this->recordsDataGrid->MouseDown += new System::Windows::Forms::MouseEventHandler(this, &DataBaseView::recordsDataGrid_MouseDown);
			this->recordsDataGrid->DoubleClick += new System::EventHandler(this, &DataBaseView::recordsDataGrid_DoubleClick);
			this->recordsDataGrid->MouseUp += new System::Windows::Forms::MouseEventHandler(this, &DataBaseView::recordsDataGrid_MouseUp);
			this->recordsDataGrid->CurrentCellChanged += new System::EventHandler(this, &DataBaseView::recordsDataGrid_CurrentCellChanged);
			// 
			// gridContextMenu
			// 
			System::Windows::Forms::MenuItem* __mcTemp__1[] = new System::Windows::Forms::MenuItem*[1];
			__mcTemp__1[0] = this->deleteRecordMenuItem;
			this->gridContextMenu->MenuItems->AddRange(__mcTemp__1);
			// 
			// deleteRecordMenuItem
			// 
			this->deleteRecordMenuItem->Index = 0;
			this->deleteRecordMenuItem->Text = S"Delete";
			this->deleteRecordMenuItem->Click += new System::EventHandler(this, &DataBaseView::deleteRecordMenuItem_Click);
			// 
			// recordsDataTable
			// 
			System::Data::DataColumn* __mcTemp__2[] = new System::Data::DataColumn*[13];
			__mcTemp__2[0] = this->idDataColumn;
			__mcTemp__2[1] = this->jobNameDataColumn;
			__mcTemp__2[2] = this->keyDataColumn;
			__mcTemp__2[3] = this->vendorDataColumn;
			__mcTemp__2[4] = this->modelDataColumn;
			__mcTemp__2[5] = this->revDataColumn;
			__mcTemp__2[6] = this->fileLocDataColumn;
			__mcTemp__2[7] = this->keyLocDataColumn;
			__mcTemp__2[8] = this->typeDataColumn;
			__mcTemp__2[9] = this->spoofDataColumn;
			__mcTemp__2[10] = this->osigDataColumn;
			__mcTemp__2[11] = this->createdDataColumn;
			__mcTemp__2[12] = this->updatedDataColumn;
			this->recordsDataTable->Columns->AddRange(__mcTemp__2);
			this->recordsDataTable->TableName = S"Table1";
			// 
			// idDataColumn
			// 
			this->idDataColumn->ColumnName = S"ID";
			this->idDataColumn->DataType = __typeof(System::Int32);
			// 
			// jobNameDataColumn
			// 
			this->jobNameDataColumn->ColumnName = S"Job_Name";
			// 
			// keyDataColumn
			// 
			this->keyDataColumn->ColumnName = S"Key";
			// 
			// vendorDataColumn
			// 
			this->vendorDataColumn->ColumnName = S"Vendor";
			// 
			// modelDataColumn
			// 
			this->modelDataColumn->ColumnName = S"Model";
			// 
			// revDataColumn
			// 
			this->revDataColumn->ColumnName = S"Rev";
			// 
			// fileLocDataColumn
			// 
			this->fileLocDataColumn->ColumnName = S"FileLoc";
			// 
			// keyLocDataColumn
			// 
			this->keyLocDataColumn->ColumnName = S"KeyLoc";
			// 
			// typeDataColumn
			// 
			this->typeDataColumn->ColumnName = S"Type";
			// 
			// spoofDataColumn
			// 
			this->spoofDataColumn->ColumnName = S"Spoof";
			// 
			// osigDataColumn
			// 
			this->osigDataColumn->ColumnName = S"Osig";
			// 
			// createdDataColumn
			// 
			this->createdDataColumn->ColumnName = S"Created";
			// 
			// updatedDataColumn
			// 
			this->updatedDataColumn->ColumnName = S"Updated";
			// 
			// keyDatabaseDataSet
			// 
			this->keyDatabaseDataSet->DataSetName = S"NewDataSet";
			this->keyDatabaseDataSet->Locale = new System::Globalization::CultureInfo(S"en-IE");
			System::Data::DataTable* __mcTemp__3[] = new System::Data::DataTable*[2];
			__mcTemp__3[0] = this->recordsDataTable;
			__mcTemp__3[1] = this->vendorListDataTable;
			this->keyDatabaseDataSet->Tables->AddRange(__mcTemp__3);
			// 
			// vendorListDataTable
			// 
			System::Data::DataColumn* __mcTemp__4[] = new System::Data::DataColumn*[1];
			__mcTemp__4[0] = this->vendorListDataColumn;
			this->vendorListDataTable->Columns->AddRange(__mcTemp__4);
			this->vendorListDataTable->TableName = S"Table2";
			// 
			// vendorListDataColumn
			// 
			this->vendorListDataColumn->ColumnName = S"Vendor";
			// 
			// spoofedAsLabel
			// 
			this->spoofedAsLabel->Font = new System::Drawing::Font(S"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point, (System::Byte)0);
			this->spoofedAsLabel->Location = System::Drawing::Point(312, 64);
			this->spoofedAsLabel->Name = S"spoofedAsLabel";
			this->spoofedAsLabel->Size = System::Drawing::Size(208, 16);
			this->spoofedAsLabel->TabIndex = 49;
			// 
			// osigLabel
			// 
			this->osigLabel->Font = new System::Drawing::Font(S"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (System::Byte)0);
			this->osigLabel->Location = System::Drawing::Point(40, 64);
			this->osigLabel->Name = S"osigLabel";
			this->osigLabel->Size = System::Drawing::Size(208, 16);
			this->osigLabel->TabIndex = 52;
			// 
			// osigCaptionLabel
			// 
			this->osigCaptionLabel->Location = System::Drawing::Point(8, 64);
			this->osigCaptionLabel->Name = S"osigCaptionLabel";
			this->osigCaptionLabel->Size = System::Drawing::Size(40, 16);
			this->osigCaptionLabel->TabIndex = 51;
			this->osigCaptionLabel->Text = S"OSIG:";
			// 
			// spoofedAsCaptionLabel
			// 
			this->spoofedAsCaptionLabel->Location = System::Drawing::Point(248, 64);
			this->spoofedAsCaptionLabel->Name = S"spoofedAsCaptionLabel";
			this->spoofedAsCaptionLabel->Size = System::Drawing::Size(88, 16);
			this->spoofedAsCaptionLabel->TabIndex = 50;
			this->spoofedAsCaptionLabel->Text = S"Spoofed As:";
			// 
			// keyLocationLabel
			// 
			this->keyLocationLabel->Location = System::Drawing::Point(384, 16);
			this->keyLocationLabel->Name = S"keyLocationLabel";
			this->keyLocationLabel->Size = System::Drawing::Size(60, 16);
			this->keyLocationLabel->TabIndex = 48;
			// 
			// fileLocationTextBox
			// 
			this->fileLocationTextBox->BackColor = System::Drawing::SystemColors::Window;
			this->fileLocationTextBox->Location = System::Drawing::Point(8, 120);
			this->fileLocationTextBox->Name = S"fileLocationTextBox";
			this->fileLocationTextBox->ReadOnly = true;
			this->fileLocationTextBox->Size = System::Drawing::Size(488, 20);
			this->fileLocationTextBox->TabIndex = 47;
			this->fileLocationTextBox->Text = S"";
			// 
			// dvdKeyAtCaptionLabel
			// 
			this->dvdKeyAtCaptionLabel->Location = System::Drawing::Point(312, 16);
			this->dvdKeyAtCaptionLabel->Name = S"dvdKeyAtCaptionLabel";
			this->dvdKeyAtCaptionLabel->Size = System::Drawing::Size(72, 16);
			this->dvdKeyAtCaptionLabel->TabIndex = 46;
			this->dvdKeyAtCaptionLabel->Text = S"DVD Key @";
			// 
			// dvdKeyTextBox
			// 
			this->dvdKeyTextBox->BackColor = System::Drawing::SystemColors::Window;
			this->dvdKeyTextBox->Location = System::Drawing::Point(304, 40);
			this->dvdKeyTextBox->Name = S"dvdKeyTextBox";
			this->dvdKeyTextBox->ReadOnly = true;
			this->dvdKeyTextBox->Size = System::Drawing::Size(224, 20);
			this->dvdKeyTextBox->TabIndex = 45;
			this->dvdKeyTextBox->Text = S"";
			// 
			// firmwareTypeCaptionLabel
			// 
			this->firmwareTypeCaptionLabel->Location = System::Drawing::Point(160, 16);
			this->firmwareTypeCaptionLabel->Name = S"firmwareTypeCaptionLabel";
			this->firmwareTypeCaptionLabel->Size = System::Drawing::Size(120, 16);
			this->firmwareTypeCaptionLabel->TabIndex = 43;
			this->firmwareTypeCaptionLabel->Text = S"Firmware Type";
			// 
			// modelLabel
			// 
			this->modelLabel->Location = System::Drawing::Point(56, 40);
			this->modelLabel->Name = S"modelLabel";
			this->modelLabel->Size = System::Drawing::Size(64, 16);
			this->modelLabel->TabIndex = 41;
			// 
			// vendorLabel
			// 
			this->vendorLabel->Location = System::Drawing::Point(8, 40);
			this->vendorLabel->Name = S"vendorLabel";
			this->vendorLabel->Size = System::Drawing::Size(72, 16);
			this->vendorLabel->TabIndex = 40;
			// 
			// revCaptionLabel
			// 
			this->revCaptionLabel->Location = System::Drawing::Point(120, 16);
			this->revCaptionLabel->Name = S"revCaptionLabel";
			this->revCaptionLabel->Size = System::Drawing::Size(32, 16);
			this->revCaptionLabel->TabIndex = 39;
			this->revCaptionLabel->Text = S"Rev";
			// 
			// modelCaptionLabel
			// 
			this->modelCaptionLabel->Location = System::Drawing::Point(56, 16);
			this->modelCaptionLabel->Name = S"modelCaptionLabel";
			this->modelCaptionLabel->Size = System::Drawing::Size(56, 16);
			this->modelCaptionLabel->TabIndex = 38;
			this->modelCaptionLabel->Text = S"Model ";
			// 
			// vendorCaptionLabel
			// 
			this->vendorCaptionLabel->Location = System::Drawing::Point(8, 16);
			this->vendorCaptionLabel->Name = S"vendorCaptionLabel";
			this->vendorCaptionLabel->Size = System::Drawing::Size(48, 16);
			this->vendorCaptionLabel->TabIndex = 37;
			this->vendorCaptionLabel->Text = S"Vendor";
			// 
			// firmwareTypeLabel
			// 
			this->firmwareTypeLabel->Location = System::Drawing::Point(160, 40);
			this->firmwareTypeLabel->Name = S"firmwareTypeLabel";
			this->firmwareTypeLabel->Size = System::Drawing::Size(152, 24);
			this->firmwareTypeLabel->TabIndex = 44;
			// 
			// revLabel
			// 
			this->revLabel->Location = System::Drawing::Point(120, 40);
			this->revLabel->Name = S"revLabel";
			this->revLabel->Size = System::Drawing::Size(72, 16);
			this->revLabel->TabIndex = 42;
			// 
			// createdCaptionLabel
			// 
			this->createdCaptionLabel->Location = System::Drawing::Point(8, 88);
			this->createdCaptionLabel->Name = S"createdCaptionLabel";
			this->createdCaptionLabel->Size = System::Drawing::Size(48, 16);
			this->createdCaptionLabel->TabIndex = 54;
			this->createdCaptionLabel->Text = S"Created:";
			// 
			// lastUpdatedCaptionLabel
			// 
			this->lastUpdatedCaptionLabel->Location = System::Drawing::Point(248, 88);
			this->lastUpdatedCaptionLabel->Name = S"lastUpdatedCaptionLabel";
			this->lastUpdatedCaptionLabel->Size = System::Drawing::Size(88, 16);
			this->lastUpdatedCaptionLabel->TabIndex = 55;
			this->lastUpdatedCaptionLabel->Text = S"Last Updated:";
			// 
			// createdLabel
			// 
			this->createdLabel->Font = new System::Drawing::Font(S"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (System::Byte)0);
			this->createdLabel->Location = System::Drawing::Point(56, 88);
			this->createdLabel->Name = S"createdLabel";
			this->createdLabel->Size = System::Drawing::Size(200, 16);
			this->createdLabel->TabIndex = 56;
			// 
			// lastUpdatedLabel
			// 
			this->lastUpdatedLabel->Font = new System::Drawing::Font(S"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (System::Byte)0);
			this->lastUpdatedLabel->Location = System::Drawing::Point(336, 88);
			this->lastUpdatedLabel->Name = S"lastUpdatedLabel";
			this->lastUpdatedLabel->Size = System::Drawing::Size(168, 16);
			this->lastUpdatedLabel->TabIndex = 57;
			// 
			// jobHistoryButton
			// 
			this->jobHistoryButton->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->jobHistoryButton->Location = System::Drawing::Point(504, 88);
			this->jobHistoryButton->Name = S"jobHistoryButton";
			this->jobHistoryButton->Size = System::Drawing::Size(24, 16);
			this->jobHistoryButton->TabIndex = 58;
			this->jobHistoryButton->Text = S"...";
			this->toolTip->SetToolTip(this->jobHistoryButton, S"Click to view all date info");
			this->jobHistoryButton->Click += new System::EventHandler(this, &DataBaseView::jobHistoryButton_Click);
			// 
			// propertiesGroupBox
			// 
			this->propertiesGroupBox->Controls->Add(this->importCsvButton);
			this->propertiesGroupBox->Controls->Add(this->exportCsvButton);
			this->propertiesGroupBox->Controls->Add(this->openJobFileButton);
			this->propertiesGroupBox->Controls->Add(this->spoofedAsLabel);
			this->propertiesGroupBox->Controls->Add(this->spoofedAsCaptionLabel);
			this->propertiesGroupBox->Controls->Add(this->osigLabel);
			this->propertiesGroupBox->Controls->Add(this->recordIdLabel);
			this->propertiesGroupBox->Controls->Add(this->dvdKeyTextBox);
			this->propertiesGroupBox->Controls->Add(this->firmwareTypeLabel);
			this->propertiesGroupBox->Controls->Add(this->revLabel);
			this->propertiesGroupBox->Controls->Add(this->modelLabel);
			this->propertiesGroupBox->Controls->Add(this->createdCaptionLabel);
			this->propertiesGroupBox->Controls->Add(this->lastUpdatedCaptionLabel);
			this->propertiesGroupBox->Controls->Add(this->createdLabel);
			this->propertiesGroupBox->Controls->Add(this->lastUpdatedLabel);
			this->propertiesGroupBox->Controls->Add(this->vendorCaptionLabel);
			this->propertiesGroupBox->Controls->Add(this->modelCaptionLabel);
			this->propertiesGroupBox->Controls->Add(this->revCaptionLabel);
			this->propertiesGroupBox->Controls->Add(this->vendorLabel);
			this->propertiesGroupBox->Controls->Add(this->firmwareTypeCaptionLabel);
			this->propertiesGroupBox->Controls->Add(this->jobHistoryButton);
			this->propertiesGroupBox->Controls->Add(this->dvdKeyAtCaptionLabel);
			this->propertiesGroupBox->Controls->Add(this->fileLocationTextBox);
			this->propertiesGroupBox->Controls->Add(this->keyLocationLabel);
			this->propertiesGroupBox->Controls->Add(this->osigCaptionLabel);
			this->propertiesGroupBox->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->propertiesGroupBox->Location = System::Drawing::Point(8, 328);
			this->propertiesGroupBox->Name = S"propertiesGroupBox";
			this->propertiesGroupBox->Size = System::Drawing::Size(536, 184);
			this->propertiesGroupBox->TabIndex = 59;
			this->propertiesGroupBox->TabStop = false;
			this->propertiesGroupBox->Text = S"Properties";
			// 
			// importCsvButton
			// 
			this->importCsvButton->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->importCsvButton->Location = System::Drawing::Point(312, 152);
			this->importCsvButton->Name = S"importCsvButton";
			this->importCsvButton->Size = System::Drawing::Size(80, 24);
			this->importCsvButton->TabIndex = 62;
			this->importCsvButton->Text = S"Import";
			this->toolTip->SetToolTip(this->importCsvButton, S"Import KeyDB from CSV File");
			this->importCsvButton->Click += new System::EventHandler(this, &DataBaseView::importCsvButton_Click);
			// 
			// exportCsvButton
			// 
			this->exportCsvButton->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->exportCsvButton->Location = System::Drawing::Point(160, 152);
			this->exportCsvButton->Name = S"exportCsvButton";
			this->exportCsvButton->Size = System::Drawing::Size(80, 24);
			this->exportCsvButton->TabIndex = 61;
			this->exportCsvButton->Text = S"Export";
			this->toolTip->SetToolTip(this->exportCsvButton, S"Export KeyDB to CSV file");
			this->exportCsvButton->Click += new System::EventHandler(this, &DataBaseView::exportCsvButton_Click);
			// 
			// openJobFileButton
			// 
			this->openJobFileButton->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->openJobFileButton->Location = System::Drawing::Point(504, 120);
			this->openJobFileButton->Name = S"openJobFileButton";
			this->openJobFileButton->Size = System::Drawing::Size(24, 20);
			this->openJobFileButton->TabIndex = 60;
			this->openJobFileButton->Text = S"...";
			this->toolTip->SetToolTip(this->openJobFileButton, S"Open Job File");
			this->openJobFileButton->Click += new System::EventHandler(this, &DataBaseView::openJobFileButton_Click);
			// 
			// recordIdLabel
			// 
			this->recordIdLabel->Location = System::Drawing::Point(464, 16);
			this->recordIdLabel->Name = S"recordIdLabel";
			this->recordIdLabel->Size = System::Drawing::Size(64, 16);
			this->recordIdLabel->TabIndex = 59;
			this->recordIdLabel->TextAlign = System::Drawing::ContentAlignment::TopRight;
			// 
			// jobNameTextBox
			// 
			this->jobNameTextBox->BackColor = System::Drawing::SystemColors::Window;
			this->jobNameTextBox->Location = System::Drawing::Point(272, 272);
			this->jobNameTextBox->Name = S"jobNameTextBox";
			this->jobNameTextBox->ReadOnly = true;
			this->jobNameTextBox->Size = System::Drawing::Size(88, 20);
			this->jobNameTextBox->TabIndex = 62;
			this->jobNameTextBox->Text = S"Jobname";
			// 
			// jobSearchTextBox
			// 
			this->jobSearchTextBox->BackColor = System::Drawing::SystemColors::Window;
			this->jobSearchTextBox->Location = System::Drawing::Point(48, 16);
			this->jobSearchTextBox->Name = S"jobSearchTextBox";
			this->jobSearchTextBox->Size = System::Drawing::Size(72, 20);
			this->jobSearchTextBox->TabIndex = 61;
			this->jobSearchTextBox->Text = S"";
			this->toolTip->SetToolTip(this->jobSearchTextBox, S"Type Job Name search string and press enter");
			this->jobSearchTextBox->KeyDown += new System::Windows::Forms::KeyEventHandler(this, &DataBaseView::jobSearchTextBox_KeyDown);
			this->jobSearchTextBox->TextChanged += new System::EventHandler(this, &DataBaseView::jobSearchTextBox_TextChanged);
			// 
			// DataBaseView
			// 
			this->AutoScaleBaseSize = System::Drawing::Size(5, 13);
			this->ClientSize = System::Drawing::Size(554, 520);
			this->Controls->Add(this->jobSearchTextBox);
			this->Controls->Add(this->propertiesGroupBox);
			this->Controls->Add(this->recordsDataGrid);
			this->Controls->Add(this->jobNameTextBox);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->Icon = (__try_cast<System::Drawing::Icon *  >(resources->GetObject(S"$this.Icon")));
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = S"DataBaseView";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = S"Key DataBase Viewer";
			this->Load += new System::EventHandler(this, &DataBaseView::DataBaseView_Load);
			(__try_cast<System::ComponentModel::ISupportInitialize *  >(this->recordsDataGrid))->EndInit();
			(__try_cast<System::ComponentModel::ISupportInitialize *  >(this->recordsDataTable))->EndInit();
			(__try_cast<System::ComponentModel::ISupportInitialize *  >(this->keyDatabaseDataSet))->EndInit();
			(__try_cast<System::ComponentModel::ISupportInitialize *  >(this->vendorListDataTable))->EndInit();
			this->propertiesGroupBox->ResumeLayout(false);
			this->ResumeLayout(false);

		}

	private: void LoadKeyDatabase()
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
				row = recordsDataTable->NewRow();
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
				recordsDataTable->Rows->Add(row);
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
		LoadKeyDatabase();
		recordsDataGrid->DataSource = keyDatabaseDataSet->Tables->Item[S"Table1"];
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
		recordsDataGrid->TableStyles->Add(tableStyle);
		vendorLabel->DataBindings->Add(S"Text", recordsDataTable, S"Vendor");
		modelLabel->DataBindings->Add(S"Text", recordsDataTable, S"Model");
		revLabel->DataBindings->Add(S"Text", recordsDataTable, S"Rev");
		createdLabel->DataBindings->Add(S"Text", recordsDataTable, S"Created");
		lastUpdatedLabel->DataBindings->Add(S"Text", recordsDataTable, S"Updated");
		recordIdLabel->DataBindings->Add(S"Text", recordsDataTable, S"ID");
		firmwareTypeLabel->DataBindings->Add(S"Text", recordsDataTable, S"Type");
		keyLocationLabel->DataBindings->Add(S"Text", recordsDataTable, S"KeyLoc");
		spoofedAsLabel->DataBindings->Add(S"Text", recordsDataTable, S"Spoof");
		osigLabel->DataBindings->Add(S"Text", recordsDataTable, S"Osig");
		jobNameTextBox->DataBindings->Add(S"Text", recordsDataTable, S"Job_Name");
		dvdKeyTextBox->DataBindings->Add(S"Text", recordsDataTable, S"Key");
		fileLocationTextBox->DataBindings->Add(S"Text", recordsDataTable, S"FileLoc");
		if (initialRecordId > 0)
		{
			FilterByRecordId(initialRecordId);
			recordsDataGrid->CurrentRowIndex = 0;
			recordsDataGrid->Select(recordsDataGrid->CurrentRowIndex);
		}
	}
	private: void jobHistoryButton_Click(System::Object* sender, System::EventArgs* e)
	{
		Job_history* history = new Job_history();
		history->KeyNumber = Convert::ToInt32(recordIdLabel->Text);
		history->ShowDialog(this);
	}
	private: void deleteRecordMenuItem_Click(System::Object* sender, System::EventArgs* e)
	{
		Microsoft::Win32::RegistryKey* key = Microsoft::Win32::Registry::CurrentUser->CreateSubKey(String::Concat(S"JF_KeyDB\\",
			recordIdLabel->Text));
		key->SetValue(S"Deleted", S"1");
		key->Close();
		recordsDataTable->Clear();
		LoadKeyDatabase();
	}
	private: void recordsDataGrid_MouseUp(System::Object* sender, System::Windows::Forms::MouseEventArgs* e)
	{
		if (e->Button == MouseButtons::Left)
			recordsDataGrid->Select(recordsDataGrid->CurrentRowIndex);
	}
	private: void recordsDataGrid_CurrentCellChanged(System::Object* sender, System::EventArgs* e)
	{
		recordsDataGrid->Select(recordsDataGrid->CurrentRowIndex);
	}
	private: void recordsDataGrid_MouseDown(System::Object* sender, System::Windows::Forms::MouseEventArgs* e)
	{
		System::Windows::Forms::DataGrid::HitTestInfo* hit;
		DataGridCell cell;
		if (e->Button == MouseButtons::Right)
		{
			recordsDataGrid->UnSelect(recordsDataGrid->CurrentRowIndex);
			hit = recordsDataGrid->HitTest(e->X, e->Y);
			cell.RowNumber = hit->Row;
			cell.ColumnNumber = hit->Column;
			recordsDataGrid->CurrentCell = cell;
			recordsDataGrid->CurrentRowIndex = hit->Row;
			recordsDataGrid->Select(recordsDataGrid->CurrentRowIndex);
		}
	}
	private: void HandleJobFilterEvent(System::Object* sender, System::EventArgs* e)
	{
		FilterByJobName();
	}
	private: void FilterByJobName()
	{
		keyDatabaseDataSet->Tables->Item[S"Table1"]->DefaultView->RowFilter = String::Format(S"Job_Name like '{0}%'", jobSearchTextBox->Text);
		if (keyDatabaseDataSet->Tables->Item[S"Table1"]->DefaultView->Count == 0)
		{
			MessageBox::Show(S"No matching Jobs Found", S"Filter", MessageBoxButtons::OK, MessageBoxIcon::Asterisk);
			keyDatabaseDataSet->Tables->Item[S"Table1"]->DefaultView->RowFilter = S"";
		}
	}
	private: void FilterByRecordId(int recordId)
	{
		keyDatabaseDataSet->Tables->Item[S"Table1"]->DefaultView->RowFilter = String::Format(S"ID = {0}", Convert::ToString(recordId));
		if (keyDatabaseDataSet->Tables->Item[S"Table1"]->DefaultView->Count == 0)
		{
			MessageBox::Show(S"No matching Jobs Found", S"Filter", MessageBoxButtons::OK, MessageBoxIcon::Asterisk);
			keyDatabaseDataSet->Tables->Item[S"Table1"]->DefaultView->RowFilter = S"";
		}
	}
	private: void jobSearchTextBox_KeyDown(System::Object* sender, System::Windows::Forms::KeyEventArgs* e)
	{
		if (e->KeyCode == Keys::Enter)
			FilterByJobName();
	}
	private: void recordsDataGrid_DoubleClick(System::Object* sender, System::EventArgs* e)
	{
		Job_history* history = new Job_history();
		history->KeyNumber = Convert::ToInt32(recordIdLabel->Text);
		history->ShowDialog(this);
	}
	private: void openJobFileButton_Click(System::Object* sender, System::EventArgs* e)
	{
		OpenFileDialog* dlg;
		HWND hWnd;
		HWND hEdit;
		hWnd = FindWindowA(0, "JungleFlasherEx 0.1.97 Beta");
		if (!hWnd)
		{
			hWnd = FindWindowA("WindowsForms10.Window.8.app4", 0);
			if (!hWnd)
				hWnd = FindWindowA("WindowsForms10.Window.8.app.0.378734a", 0);
		}
		hEdit = FindWindowExA(hWnd, 0, 0, "EasyToFindSource");
		if (System::IO::File::Exists(fileLocationTextBox->Text))
		{
			SendMessageA(hEdit, WM_SETTEXT, 0,
				(LPARAM)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(fileLocationTextBox->Text));
			this->DialogResult = System::Windows::Forms::DialogResult::OK;
			Close();
		}
		else if (System::IO::Directory::Exists(System::IO::Path::GetDirectoryName(fileLocationTextBox->Text)))
		{
			dlg = new OpenFileDialog();
			dlg->Filter = S"Firmware file (*.bin)|*.bin|All Files (*.*)|*.*";
			dlg->FileName = S"Orig.bin";
			dlg->DefaultExt = S".bin";
			dlg->CheckFileExists = true;
			dlg->CheckPathExists = true;
			dlg->RestoreDirectory = false;
			dlg->InitialDirectory = fileLocationTextBox->Text;
			if (dlg->ShowDialog() == DialogResult::OK)
			{
				SendMessageA(hEdit, WM_SETTEXT, 0,
					(LPARAM)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(dlg->FileName));
				this->DialogResult = System::Windows::Forms::DialogResult::OK;
				Close();
			}
		}
	}
	private: void ExportKeyDatabaseToCsv()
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
	private: void ImportKeyDatabaseFromCsv()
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
	private: void importCsvButton_Click(System::Object* sender, System::EventArgs* e)
	{
		ImportKeyDatabaseFromCsv();
		recordsDataTable->Clear();
		LoadKeyDatabase();
	}
	private: void exportCsvButton_Click(System::Object* sender, System::EventArgs* e)
	{
		ExportKeyDatabaseToCsv();
	}
	private: void jobSearchTextBox_TextChanged(System::Object* sender, System::EventArgs* e)
	{
	}
	};
}
