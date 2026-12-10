#pragma once
// JungleFlasher's FreeKey (reference: ns0.FreeKey), laid out as the VS .NET 2003 designer writes a form: the whole
// class in this header, its methods defined in the class body in the reference's method order. Generated
// by tools/gen_class.py --all.

#using <mscorlib.dll>
#using <System.dll>
#using <System.Data.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>
#using <System.Xml.dll>

// The CBT hook procedure of its message boxes (hook_spoof.cpp) and their HHOOK. The HHOOK is static: each unit
// that includes this header has its own, pGstruct14_12 (Form1.cpp's copy) and pGstruct14_13 (FreeKey.cpp's, unused).
LRESULT CALLBACK CBTProcSpoof(int nCode, WPARAM wParam, LPARAM lParam);
static HHOOK hFreeKeyHook;

namespace JungleFlasher
{
	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	public ref class FreeKey : public System::Windows::Forms::Form
	{
	public:
		FreeKey(void)
		{
			InitializeComponent();
		}

	protected:
		~FreeKey()
		{
			if (components)
			{
				delete components;
			}
		}

	private: System::Windows::Forms::TextBox^ keyFileTextBox;
	private: System::Windows::Forms::Button^ loadKeyButton;
	private: System::Windows::Forms::Button^ cancelDialogButton;
	private: System::Windows::Forms::Button^ okButton;
	public: System::Windows::Forms::TextBox^ driveKeyTextBox;
	private: System::Windows::Forms::Button^ checkKeyButton;
	private: System::Windows::Forms::ComboBox^ spoofDriveComboBox;
	public: System::Windows::Forms::Label^ spoofedAsLabel;
	public: System::Windows::Forms::Label^ currentDriveLabel;
	public: System::Windows::Forms::GroupBox^ osigGroupBox;
	public: System::Windows::Forms::Label^ currentCaptionLabel;
	public: System::Windows::Forms::Label^ spoofedAsCaptionLabel;
	public: System::Windows::Forms::GroupBox^ driveKeyGroupBox;
	private: System::Windows::Forms::GroupBox^ liteonBarcodeGroupBox;
	public: System::Windows::Forms::TextBox^ liteonBarcodeTextBox;
	private: System::Windows::Forms::Button^ checkBarcodeButton;
	private: System::Windows::Forms::TextBox^ inquiryFileTextBox;
	private: System::Windows::Forms::Button^ loadInquiryButton;
	private: System::Windows::Forms::ToolTip^ toolTip;
	public: System::Windows::Forms::TextBox^ hwRevisionTextBox;
	private: System::ComponentModel::IContainer^ components;
	public: unsigned char* dvdKeyData;
	public: unsigned char* inquiryData;
	public: unsigned char* identifyData;
	public: unsigned char* unusedBuffer;
	public: unsigned char* liteonBarcode;
	public: unsigned char* hwRevision;
	public: unsigned short keyFamily;     // ushort_0: drive family of currentDriveLabel
	public: unsigned short keyModel;      // ushort_1
	public: unsigned short driveFamily;   // ushort_2: drive family of spoofedAsLabel and spoofDriveComboBox
	public: unsigned short driveModel;    // ushort_3
	public: bool ok0;                // bool_0
	public: bool ok1;                // bool_1
	public: bool ok2;                // bool_2
	public: bool ok3;                // bool_3
	public: bool useWorkingFolder;
	public: System::String^ workingFolder;
	public: System::String^ lastSourceName;
	public: System::String^ formattedText;

	private:
		void InitializeComponent(void)
		{
			this->components = gcnew System::ComponentModel::Container();
			System::Resources::ResourceManager^  resources = gcnew System::Resources::ResourceManager(JungleFlasher::FreeKey::typeid);
			this->keyFileTextBox = gcnew System::Windows::Forms::TextBox();
			this->loadKeyButton = gcnew System::Windows::Forms::Button();
			this->cancelDialogButton = gcnew System::Windows::Forms::Button();
			this->okButton = gcnew System::Windows::Forms::Button();
			this->driveKeyTextBox = gcnew System::Windows::Forms::TextBox();
			this->checkKeyButton = gcnew System::Windows::Forms::Button();
			this->spoofDriveComboBox = gcnew System::Windows::Forms::ComboBox();
			this->spoofedAsLabel = gcnew System::Windows::Forms::Label();
			this->currentDriveLabel = gcnew System::Windows::Forms::Label();
			this->osigGroupBox = gcnew System::Windows::Forms::GroupBox();
			this->spoofedAsCaptionLabel = gcnew System::Windows::Forms::Label();
			this->currentCaptionLabel = gcnew System::Windows::Forms::Label();
			this->driveKeyGroupBox = gcnew System::Windows::Forms::GroupBox();
			this->liteonBarcodeGroupBox = gcnew System::Windows::Forms::GroupBox();
			this->hwRevisionTextBox = gcnew System::Windows::Forms::TextBox();
			this->liteonBarcodeTextBox = gcnew System::Windows::Forms::TextBox();
			this->checkBarcodeButton = gcnew System::Windows::Forms::Button();
			this->inquiryFileTextBox = gcnew System::Windows::Forms::TextBox();
			this->loadInquiryButton = gcnew System::Windows::Forms::Button();
			this->toolTip = gcnew System::Windows::Forms::ToolTip(this->components);
			this->osigGroupBox->SuspendLayout();
			this->driveKeyGroupBox->SuspendLayout();
			this->liteonBarcodeGroupBox->SuspendLayout();
			this->SuspendLayout();
			// 
			// keyFileTextBox
			// 
			this->keyFileTextBox->Location = System::Drawing::Point(16, 64);
			this->keyFileTextBox->Name = "keyFileTextBox";
			this->keyFileTextBox->ReadOnly = true;
			this->keyFileTextBox->Size = System::Drawing::Size(432, 20);
			this->keyFileTextBox->TabIndex = 35;
			this->keyFileTextBox->Text = "";
			// 
			// loadKeyButton
			// 
			this->loadKeyButton->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->loadKeyButton->Location = System::Drawing::Point(16, 24);
			this->loadKeyButton->Name = "loadKeyButton";
			this->loadKeyButton->Size = System::Drawing::Size(80, 24);
			this->loadKeyButton->TabIndex = 34;
			this->loadKeyButton->Text = "Load key.bin";
			this->loadKeyButton->Click += gcnew System::EventHandler(this, &FreeKey::loadKeyButton_Click);
			// 
			// cancelDialogButton
			// 
			this->cancelDialogButton->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->cancelDialogButton->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->cancelDialogButton->Location = System::Drawing::Point(376, 288);
			this->cancelDialogButton->Name = "cancelDialogButton";
			this->cancelDialogButton->Size = System::Drawing::Size(104, 40);
			this->cancelDialogButton->TabIndex = 38;
			this->cancelDialogButton->Text = "Cancel";
			// 
			// okButton
			// 
			this->okButton->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->okButton->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->okButton->Location = System::Drawing::Point(376, 232);
			this->okButton->Name = "okButton";
			this->okButton->Size = System::Drawing::Size(104, 40);
			this->okButton->TabIndex = 37;
			this->okButton->Text = "OK";
			this->okButton->Click += gcnew System::EventHandler(this, &FreeKey::okButton_Click);
			// 
			// driveKeyTextBox
			// 
			this->driveKeyTextBox->Font = gcnew System::Drawing::Font("Courier New", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (System::Byte)0);
			this->driveKeyTextBox->Location = System::Drawing::Point(112, 24);
			this->driveKeyTextBox->MaxLength = 32;
			this->driveKeyTextBox->Name = "driveKeyTextBox";
			this->driveKeyTextBox->Size = System::Drawing::Size(264, 22);
			this->driveKeyTextBox->TabIndex = 39;
			this->driveKeyTextBox->Text = "55AA55AA55AA55AA55AA55AA55AA55AA";
			this->driveKeyTextBox->KeyPress += gcnew System::Windows::Forms::KeyPressEventHandler(this, &FreeKey::driveKeyTextBox_KeyPress);
			this->driveKeyTextBox->TextChanged += gcnew System::EventHandler(this, &FreeKey::driveKeyTextBox_TextChanged);
			this->driveKeyTextBox->Leave += gcnew System::EventHandler(this, &FreeKey::driveKeyTextBox_Leave);
			// 
			// checkKeyButton
			// 
			this->checkKeyButton->Enabled = false;
			this->checkKeyButton->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->checkKeyButton->Location = System::Drawing::Point(392, 24);
			this->checkKeyButton->Name = "checkKeyButton";
			this->checkKeyButton->Size = System::Drawing::Size(56, 22);
			this->checkKeyButton->TabIndex = 41;
			this->checkKeyButton->Text = "Check";
			this->checkKeyButton->Click += gcnew System::EventHandler(this, &FreeKey::checkKeyButton_Click);
			// 
			// spoofDriveComboBox
			// 
			this->spoofDriveComboBox->Font = gcnew System::Drawing::Font("Courier New", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (System::Byte)0);
			this->spoofDriveComboBox->Location = System::Drawing::Point(87, 72);
			this->spoofDriveComboBox->Name = "spoofDriveComboBox";
			this->spoofDriveComboBox->Size = System::Drawing::Size(248, 24);
			this->spoofDriveComboBox->TabIndex = 42;
			this->spoofDriveComboBox->SelectedIndexChanged += gcnew System::EventHandler(this, &FreeKey::spoofDriveComboBox_SelectedIndexChanged);
			// 
			// spoofedAsLabel
			// 
			this->spoofedAsLabel->Font = gcnew System::Drawing::Font("Courier New", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (System::Byte)0);
			this->spoofedAsLabel->Location = System::Drawing::Point(88, 46);
			this->spoofedAsLabel->Name = "spoofedAsLabel";
			this->spoofedAsLabel->Size = System::Drawing::Size(240, 16);
			this->spoofedAsLabel->TabIndex = 43;
			// 
			// currentDriveLabel
			// 
			this->currentDriveLabel->Font = gcnew System::Drawing::Font("Courier New", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (System::Byte)0);
			this->currentDriveLabel->Location = System::Drawing::Point(88, 22);
			this->currentDriveLabel->Name = "currentDriveLabel";
			this->currentDriveLabel->Size = System::Drawing::Size(240, 16);
			this->currentDriveLabel->TabIndex = 44;
			// 
			// osigGroupBox
			// 
			this->osigGroupBox->Controls->Add(this->spoofedAsLabel);
			this->osigGroupBox->Controls->Add(this->spoofedAsCaptionLabel);
			this->osigGroupBox->Controls->Add(this->spoofDriveComboBox);
			this->osigGroupBox->Controls->Add(this->currentDriveLabel);
			this->osigGroupBox->Controls->Add(this->currentCaptionLabel);
			this->osigGroupBox->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->osigGroupBox->Location = System::Drawing::Point(16, 224);
			this->osigGroupBox->Name = "osigGroupBox";
			this->osigGroupBox->Size = System::Drawing::Size(344, 112);
			this->osigGroupBox->TabIndex = 46;
			this->osigGroupBox->TabStop = false;
			this->osigGroupBox->Text = "OSIG:";
			this->toolTip->SetToolTip(this->osigGroupBox, "Select the desired drive type to Spoof as");
			// 
			// spoofedAsCaptionLabel
			// 
			this->spoofedAsCaptionLabel->Location = System::Drawing::Point(16, 46);
			this->spoofedAsCaptionLabel->Name = "spoofedAsCaptionLabel";
			this->spoofedAsCaptionLabel->Size = System::Drawing::Size(72, 16);
			this->spoofedAsCaptionLabel->TabIndex = 46;
			this->spoofedAsCaptionLabel->Text = "Spoofed As:";
			// 
			// currentCaptionLabel
			// 
			this->currentCaptionLabel->Location = System::Drawing::Point(16, 22);
			this->currentCaptionLabel->Name = "currentCaptionLabel";
			this->currentCaptionLabel->Size = System::Drawing::Size(56, 16);
			this->currentCaptionLabel->TabIndex = 45;
			this->currentCaptionLabel->Text = "Current:";
			// 
			// driveKeyGroupBox
			// 
			this->driveKeyGroupBox->Controls->Add(this->driveKeyTextBox);
			this->driveKeyGroupBox->Controls->Add(this->checkKeyButton);
			this->driveKeyGroupBox->Controls->Add(this->keyFileTextBox);
			this->driveKeyGroupBox->Controls->Add(this->loadKeyButton);
			this->driveKeyGroupBox->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->driveKeyGroupBox->Location = System::Drawing::Point(16, 8);
			this->driveKeyGroupBox->Name = "driveKeyGroupBox";
			this->driveKeyGroupBox->Size = System::Drawing::Size(464, 96);
			this->driveKeyGroupBox->TabIndex = 47;
			this->driveKeyGroupBox->TabStop = false;
			this->driveKeyGroupBox->Text = "Drive Key";
			this->toolTip->SetToolTip(this->driveKeyGroupBox, "Enter 16 bytes DVD key");
			// 
			// liteonBarcodeGroupBox
			// 
			this->liteonBarcodeGroupBox->Controls->Add(this->hwRevisionTextBox);
			this->liteonBarcodeGroupBox->Controls->Add(this->liteonBarcodeTextBox);
			this->liteonBarcodeGroupBox->Controls->Add(this->checkBarcodeButton);
			this->liteonBarcodeGroupBox->Controls->Add(this->inquiryFileTextBox);
			this->liteonBarcodeGroupBox->Controls->Add(this->loadInquiryButton);
			this->liteonBarcodeGroupBox->Enabled = false;
			this->liteonBarcodeGroupBox->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->liteonBarcodeGroupBox->Location = System::Drawing::Point(16, 112);
			this->liteonBarcodeGroupBox->Name = "liteonBarcodeGroupBox";
			this->liteonBarcodeGroupBox->Size = System::Drawing::Size(464, 104);
			this->liteonBarcodeGroupBox->TabIndex = 48;
			this->liteonBarcodeGroupBox->TabStop = false;
			this->liteonBarcodeGroupBox->Text = "Lite-On Barcode";
			this->toolTip->SetToolTip(this->liteonBarcodeGroupBox, "Enter 17 digit Drive Barcode from Lite-On drive Lid");
			// 
			// hwRevisionTextBox
			// 
			this->hwRevisionTextBox->Font = gcnew System::Drawing::Font("Courier New", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (System::Byte)0);
			this->hwRevisionTextBox->Location = System::Drawing::Point(336, 24);
			this->hwRevisionTextBox->MaxLength = 4;
			this->hwRevisionTextBox->Name = "hwRevisionTextBox";
			this->hwRevisionTextBox->Size = System::Drawing::Size(44, 22);
			this->hwRevisionTextBox->TabIndex = 42;
			this->hwRevisionTextBox->Text = "A0A1";
			this->hwRevisionTextBox->KeyPress += gcnew System::Windows::Forms::KeyPressEventHandler(this, &FreeKey::hwRevisionTextBox_KeyPress);
			this->hwRevisionTextBox->Leave += gcnew System::EventHandler(this, &FreeKey::hwRevisionTextBox_Leave);
			// 
			// liteonBarcodeTextBox
			// 
			this->liteonBarcodeTextBox->Font = gcnew System::Drawing::Font("Courier New", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (System::Byte)0);
			this->liteonBarcodeTextBox->Location = System::Drawing::Point(148, 24);
			this->liteonBarcodeTextBox->MaxLength = 20;
			this->liteonBarcodeTextBox->Name = "liteonBarcodeTextBox";
			this->liteonBarcodeTextBox->Size = System::Drawing::Size(168, 22);
			this->liteonBarcodeTextBox->TabIndex = 39;
			this->liteonBarcodeTextBox->Text = "D608CG833907010F0   ";
			this->toolTip->SetToolTip(this->liteonBarcodeTextBox, "Lite-On Barcode");
			this->liteonBarcodeTextBox->KeyPress += gcnew System::Windows::Forms::KeyPressEventHandler(this, &FreeKey::liteonBarcodeTextBox_KeyPress);
			this->liteonBarcodeTextBox->Leave += gcnew System::EventHandler(this, &FreeKey::liteonBarcodeTextBox_Leave);
			// 
			// checkBarcodeButton
			// 
			this->checkBarcodeButton->Enabled = false;
			this->checkBarcodeButton->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->checkBarcodeButton->Location = System::Drawing::Point(392, 24);
			this->checkBarcodeButton->Name = "checkBarcodeButton";
			this->checkBarcodeButton->Size = System::Drawing::Size(56, 22);
			this->checkBarcodeButton->TabIndex = 41;
			this->checkBarcodeButton->Text = "Check";
			this->checkBarcodeButton->Click += gcnew System::EventHandler(this, &FreeKey::checkBarcodeButton_Click);
			// 
			// inquiryFileTextBox
			// 
			this->inquiryFileTextBox->Location = System::Drawing::Point(16, 64);
			this->inquiryFileTextBox->Name = "inquiryFileTextBox";
			this->inquiryFileTextBox->ReadOnly = true;
			this->inquiryFileTextBox->Size = System::Drawing::Size(432, 20);
			this->inquiryFileTextBox->TabIndex = 35;
			this->inquiryFileTextBox->Text = "";
			// 
			// loadInquiryButton
			// 
			this->loadInquiryButton->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->loadInquiryButton->Location = System::Drawing::Point(16, 24);
			this->loadInquiryButton->Name = "loadInquiryButton";
			this->loadInquiryButton->Size = System::Drawing::Size(104, 24);
			this->loadInquiryButton->TabIndex = 34;
			this->loadInquiryButton->Text = "Load bin file";
			this->loadInquiryButton->Click += gcnew System::EventHandler(this, &FreeKey::loadInquiryButton_Click);
			// 
			// FreeKey
			// 
			this->AcceptButton = this->okButton;
			this->AutoScaleBaseSize = System::Drawing::Size(5, 13);
			this->CancelButton = this->cancelDialogButton;
			this->ClientSize = System::Drawing::Size(498, 352);
			this->ControlBox = false;
			this->Controls->Add(this->liteonBarcodeGroupBox);
			this->Controls->Add(this->driveKeyGroupBox);
			this->Controls->Add(this->osigGroupBox);
			this->Controls->Add(this->cancelDialogButton);
			this->Controls->Add(this->okButton);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->Icon = (safe_cast<System::Drawing::Icon^  >(resources->GetObject("$this.Icon")));
			this->Location = System::Drawing::Point(150, 150);
			this->Name = "FreeKey";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = "Manual Spoof";
			this->Load += gcnew System::EventHandler(this, &FreeKey::FreeKey_Load);
			this->osigGroupBox->ResumeLayout(false);
			this->driveKeyGroupBox->ResumeLayout(false);
			this->liteonBarcodeGroupBox->ResumeLayout(false);
			this->ResumeLayout(false);

		}

	private: System::Void FreeKey_Load(System::Object^  sender, System::EventArgs^  e)
			 {
#include "freekey_arrays.inc"

				 spoofDriveComboBox->Items->Add("TSSTcorpDVD-ROM TS-H943Ams25");
				 spoofDriveComboBox->Items->Add("TSSTcorpDVD-ROM TS-H943Ams28");
				 spoofDriveComboBox->Items->Add("HL-DT-STDVD-ROM GDR3120L0032");
				 spoofDriveComboBox->Items->Add("HL-DT-STDVD-ROM GDR3120L0036");
				 spoofDriveComboBox->Items->Add("HL-DT-STDVD-ROM GDR3120L0040");
				 spoofDriveComboBox->Items->Add("HL-DT-STDVD-ROM GDR3120L0046");
				 spoofDriveComboBox->Items->Add("HL-DT-STDVD-ROM GDR3120L0047");
				 spoofDriveComboBox->Items->Add("HL-DT-STDVD-ROM GDR3120L0058");
				 spoofDriveComboBox->Items->Add("HL-DT-STDVD-ROM GDR3120L0059");
				 spoofDriveComboBox->Items->Add("HL-DT-STDVD-ROM GDR3120L0078");
				 spoofDriveComboBox->Items->Add("HL-DT-STDVD-ROM GDR3120L0079");
				 spoofDriveComboBox->Items->Add("SATA    DVD-ROM         6243");
				 spoofDriveComboBox->Items->Add("PBDS    VAD6038-64930C      ");
				 spoofDriveComboBox->Items->Add("PLDS    DG-16D2S        7485");
				 spoofDriveComboBox->Items->Add("PLDS    DG-16D2S        8385");
				 spoofDriveComboBox->Items->Add("PLDS    DG-16D2S        9345");
				 spoofDriveComboBox->Items->Add(" ");
				 liteonBarcodeGroupBox->Enabled = false;

				 if (driveFamily == 1)
				 {
					 spoofDriveComboBox->SelectedIndex = driveModel - 1;
					 if (driveModel == 1)
						 spoofedAsLabel->Text = "TSSTcorpDVD-ROM TS-H943Ams25";
					 else if (driveModel == 2)
						 spoofedAsLabel->Text = "TSSTcorpDVD-ROM TS-H943Ams28";
				 }
				 else if (driveFamily == 2)
				 {
					 spoofDriveComboBox->SelectedIndex = driveModel + 1;
					 if (driveModel == 1)
						 spoofedAsLabel->Text = "HL-DT-STDVD-ROM GDR3120L0032";
					 else if (driveModel == 2)
						 spoofedAsLabel->Text = "HL-DT-STDVD-ROM GDR3120L0036";
					 else if (driveModel == 3)
						 spoofedAsLabel->Text = "HL-DT-STDVD-ROM GDR3120L0040";
					 else if (driveModel == 4)
						 spoofedAsLabel->Text = "HL-DT-STDVD-ROM GDR3120L0046";
					 else if (driveModel == 5)
						 spoofedAsLabel->Text = "HL-DT-STDVD-ROM GDR3120L0047";
					 else if (driveModel == 6)
						 spoofedAsLabel->Text = "HL-DT-STDVD-ROM GDR3120L0058";
					 else if (driveModel == 7)
						 spoofedAsLabel->Text = "HL-DT-STDVD-ROM GDR3120L0059";
					 else if (driveModel > 7 && driveModel < 12)
					 {
						 spoofedAsLabel->Text = "HL-DT-STDVD-ROM GDR3120L0078";
						 spoofDriveComboBox->SelectedIndex = 9;
					 }
					 else if (driveModel > 11)
					 {
						 spoofedAsLabel->Text = "HL-DT-STDVD-ROM GDR3120L0079";
						 spoofDriveComboBox->SelectedIndex = 10;
					 }
				 }
				 else if (driveFamily == 3)
				 {
					 spoofDriveComboBox->SelectedIndex = driveModel + 10;
					 if (driveModel == 1)
						 spoofedAsLabel->Text = "SATA    DVD-ROM         6243";
					 else if (driveModel == 2)
						 spoofedAsLabel->Text = "PBDS    VAD6038-64930C      ";
				 }
				 else if (driveFamily == 4)
				 {
					 liteonBarcodeGroupBox->Enabled = true;
					 if (driveModel < 3)
						 spoofDriveComboBox->SelectedIndex = driveModel + 12;
					 if (driveModel > 2)
						 spoofDriveComboBox->SelectedIndex = driveModel + 11;
					 if (driveModel == 1)
						 spoofedAsLabel->Text = "PLDS    DG-16D2S        7485";
					 else if (driveModel == 2)
						 spoofedAsLabel->Text = "PLDS    DG-16D2S        8385";
					 else if (driveModel == 3)
						 spoofedAsLabel->Text = "PLDS    DG-16D2S        8385";
					 else if (driveModel == 4)
						 spoofedAsLabel->Text = "PLDS    DG-16D2S        9345";
				 }

				 if (keyFamily == 1)
				 {
					 if (keyModel == 1)
						 currentDriveLabel->Text = "TSSTcorpDVD-ROM TS-H943Ams25";
					 else if (keyModel == 2)
						 currentDriveLabel->Text = "TSSTcorpDVD-ROM TS-H943Ams28";
				 }
				 else if (keyFamily == 2)
				 {
					 if (keyModel == 1)
						 currentDriveLabel->Text = "HL-DT-STDVD-ROM GDR3120L0032";
					 else if (keyModel == 2)
						 currentDriveLabel->Text = "HL-DT-STDVD-ROM GDR3120L0036";
					 else if (keyModel == 3)
						 currentDriveLabel->Text = "HL-DT-STDVD-ROM GDR3120L0040";
					 else if (keyModel == 4)
						 currentDriveLabel->Text = "HL-DT-STDVD-ROM GDR3120L0046";
					 else if (keyModel == 5)
						 currentDriveLabel->Text = "HL-DT-STDVD-ROM GDR3120L0047";
					 else if (keyModel == 6)
						 currentDriveLabel->Text = "HL-DT-STDVD-ROM GDR3120L0058";
					 else if (keyModel == 7)
						 currentDriveLabel->Text = "HL-DT-STDVD-ROM GDR3120L0059";
					 else if (keyModel == 8)
						 currentDriveLabel->Text = "HL-DT-STDVD-ROM GDR3120L0078";
					 else if (keyModel == 9)
						 currentDriveLabel->Text = "HL-DT-STDVD-ROM GDR3120L0078";
					 else if (keyModel == 10)
						 currentDriveLabel->Text = "HL-DT-STDVD-ROM GDR3120L0078";
					 else if (keyModel == 11)
						 currentDriveLabel->Text = "HL-DT-STDVD-ROM GDR3120L0078";
					 else if (keyModel == 12)
						 currentDriveLabel->Text = "HL-DT-STDVD-ROM GDR3120L0079";
					 else if (keyModel == 13)
						 currentDriveLabel->Text = "HL-DT-STDVD-ROM GDR3120L0079";
					 else if (keyModel == 14)
						 currentDriveLabel->Text = "HL-DT-STDVD-ROM GDR3120L0079";
					 else if (keyModel == 15)
						 currentDriveLabel->Text = "HL-DT-STDVD-ROM GDR3120L0079";
				 }
				 else if (keyFamily == 3)
				 {
					 if (keyModel == 1)
						 currentDriveLabel->Text = "SATA    DVD-ROM         6243";
					 else if (keyModel == 2)
						 currentDriveLabel->Text = "PBDS    VAD6038-64930C      ";
				 }
				 else if (keyFamily == 4)
				 {
					 liteonBarcodeGroupBox->Enabled = false;
					 if (keyModel == 1)
						 currentDriveLabel->Text = "PLDS    DG-16D2S        7485";
					 else if (keyModel == 2)
						 currentDriveLabel->Text = "PLDS    DG-16D2S        8385";
					 else if (keyModel == 3)
						 currentDriveLabel->Text = "PLDS    DG-16D2S        8385";
					 else if (keyModel == 4)
						 currentDriveLabel->Text = "PLDS    DG-16D2S        9345";
				 }

				 ok0 = true;
				 ok3 = true;
				 ok1 = true;
				 ok2 = true;
				 UpdateButton();
			 }
	private: void loadKeyButton_Click(System::Object^ sender, System::EventArgs^ e)
	{
		OpenFileDialog^ dlg;
		FILE* file;
		String^ path;
		int size;
		char* name;
		unsigned char key[16];
		ok0 = false;
		dlg = gcnew OpenFileDialog();
		dlg->Filter = "Key file (*.bin)|*.bin|All Files (*.*)|*.*";
		dlg->FileName = "Key.bin";
		dlg->DefaultExt = ".bin";
		dlg->CheckFileExists = true;
		dlg->CheckPathExists = true;
		dlg->RestoreDirectory = false;
		if (useWorkingFolder)
			dlg->InitialDirectory = workingFolder;
		if (dlg->ShowDialog() == System::Windows::Forms::DialogResult::OK)
		{
			path = System::IO::Path::GetFullPath(dlg->FileName);
			name = (char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(path);
			file = fopen(name, "rb");
			if (!file)
			{
				hFreeKeyHook = SetWindowsHookExA(WH_CBT, &CBTProcSpoof, 0, GetCurrentThreadId());
				MessageBox::Show(dlg->FileName->ToString(), "Can't open file", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hFreeKeyHook);
				keyFileTextBox->Text = "";
				ok0 = false;
				return;
			}
			fseek(file, 0, SEEK_END);
			size = ftell(file);
			rewind(file);
			if (size != 16)
			{
				hFreeKeyHook = SetWindowsHookExA(WH_CBT, &CBTProcSpoof, 0, GetCurrentThreadId());
				MessageBox::Show("Key file should be 16 bytes", "Loading File", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hFreeKeyHook);
				fclose(file);
				keyFileTextBox->Text = "";
				ok0 = false;
				return;
			}
			if (fread(key, 16, 1, file) != 1)
			{
				hFreeKeyHook = SetWindowsHookExA(WH_CBT, &CBTProcSpoof, 0, GetCurrentThreadId());
				MessageBox::Show("Key file should be 16 bytes", "Loading File", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hFreeKeyHook);
				fclose(file);
				keyFileTextBox->Text = "";
				ok0 = false;
				return;
			}
			okButton->Enabled = true;
			keyFileTextBox->Text = dlg->FileName;
			if (dvdKeyData)
				free(dvdKeyData);
			dvdKeyData = (unsigned char*)malloc(16);
			memcpy(dvdKeyData, key, 16);
			fclose(file);
			driveKeyTextBox->Clear();
			FormatHexText(dvdKeyData, 16, 0);
			driveKeyTextBox->Text = formattedText;
			lastSourceName = dlg->FileName;
			ok0 = true;
			UpdateButton();
		}
	}
	private: void UpdateButton()           // method_0
			 {
				 if (ok0 & ok3 & ok1 & ok2)
					 okButton->Enabled = true;
				 else
					 okButton->Enabled = false;
			 }
	private: int ParseHexString(void* dest, char* hex, int length)
	{
		int i;
		int n;
		unsigned char val;
		int last;
		memset(dest, 0, length);
		last = strlen(hex) - 1;
		for (i = last; i >= 0; i--)
		{
			if (hex[i] >= 48 && hex[i] <= 57)
				val = hex[i] - 48;
			else if (hex[i] >= 97 && hex[i] <= 102)
				val = hex[i] - 96 + 9;
			else if (hex[i] >= 65 && hex[i] <= 70)
				val = hex[i] - 64 + 9;
			else
				return 1;
			n = last - i;
			if (n & 1)
				val = val << 4;
			n = n >> 1;
			if (n >= length || n < 0)
				break;
			((unsigned char*)dest)[n] = ((unsigned char*)dest)[n] | val;
		}
		return 0;
	}
	private: void FormatAsciiText(unsigned char* data, unsigned int length)
	{
		String^ hex;
		String^ text;
		char buf[1];
		for (unsigned int i = 0; i < length; i++)
		{
			if (data[i] >= 32 && data[i] <= 126)
			{
				if (data[i] >= 97 && data[i] <= 122)
					data[i] = data[i] - 32;
				sprintf(buf, "%c", data[i]);
				hex = "";
				hex = String::Concat(hex, gcnew String(buf));
				text = String::Concat(text, hex);
			}
			else
				text = String::Concat(text, " ");
		}
		formattedText = text;
	}
	private: void FormatHexText(unsigned char* data, unsigned int length, unsigned int offset)
	{
		String^ hex;
		String^ text;
		char buf[2];
		for (unsigned int i = 0; i < length; i++)
		{
			sprintf(buf, "%02X", data[i]);
			hex = "";
			hex = String::Concat(hex, gcnew String(buf));
			text = String::Concat(text, hex);
		}
		formattedText = text;
	}
	private: void driveKeyTextBox_KeyPress(System::Object^ sender, System::Windows::Forms::KeyPressEventArgs^ e)
	{
		okButton->Enabled = false;
		checkKeyButton->Enabled = true;
	}
	private: void checkKeyButton_Click(System::Object^ sender, System::EventArgs^ e)
	{
		ApplyTypedDriveKey();
	}
	private: void ApplyTypedDriveKey()
	{
		String^ text;
		String^ hexByte;
		unsigned char val;
		char* p;
		unsigned char key[16];
		int i;
		ok0 = false;
		text = Convert::ToString(driveKeyTextBox->Text);
		if (driveKeyTextBox->TextLength != 32)
		{
			hFreeKeyHook = SetWindowsHookExA(WH_CBT, &CBTProcSpoof, 0, GetCurrentThreadId());
			MessageBox::Show("Key must be 16 Bytes (32 chars)", "Edit DVD key", MessageBoxButtons::OK, MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hFreeKeyHook);
			return;
		}
		for (i = 0; i < 32; i += 2)
		{
			hexByte = text->Substring(i, 2);
			p = (char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(hexByte);
			if (ParseHexString(&val, p, 2))
			{
				hFreeKeyHook = SetWindowsHookExA(WH_CBT, &CBTProcSpoof, 0, GetCurrentThreadId());
				MessageBox::Show(Parent, "Key must be Hexdecimal, [0 - 9, A - F]", "Edit DVD key", MessageBoxButtons::OK,
					MessageBoxIcon::Hand);
				UnhookWindowsHookEx(hFreeKeyHook);
				return;
			}
			key[i / 2] = val;
		}
		if (driveKeyTextBox->TextLength == 0)
		{
			driveKeyTextBox->Text = "Typed Key";
			lastSourceName = driveKeyTextBox->Text;
		}
		dvdKeyData = (unsigned char*)malloc(16);
		memcpy(dvdKeyData, key, 16);
		okButton->Enabled = true;
		checkKeyButton->Enabled = false;
		driveKeyTextBox->Clear();
		FormatHexText(dvdKeyData, 16, 0);
		driveKeyTextBox->Text = formattedText;
		ok0 = true;
		UpdateButton();
	}
	private: int HasInvalidChars(unsigned char* data, unsigned int length)
	{
		for (unsigned int i = 0; i < length; i++)
		{
			if (data[i] == 32)
				continue;
			if (data[i] >= 48 && data[i] <= 57)
				continue;
			if (data[i] >= 97 && data[i] <= 122)
				continue;
			if (data[i] >= 65 && data[i] <= 90)
				continue;
			return 1;
		}
		return 0;
	}
	private: System::Void spoofDriveComboBox_SelectedIndexChanged(System::Object^  sender, System::EventArgs^  e)
			 {
#include "freekey_arrays.inc"

				 if (!osigGroupBox->Enabled)
				 	this->Text = "Set Hitachi Drive Key";
				 if (!driveKeyGroupBox->Enabled)
				 	this->Text = "Set Hitachi ID-Strings";
				 ok3 = true;
				 ok1 = true;
				 ok2 = true;
				 UpdateButton();
				 liteonBarcodeGroupBox->Enabled = false;
				 if (spoofDriveComboBox->SelectedIndex == 0)
				 {
				 	memcpy(inquiryData, blk130, 96);
				 	memcpy(identifyData, blk131, 180);
				 	spoofedAsLabel->Text = "TSSTcorpDVD-ROM TS-H943Ams25";
				 	driveFamily = 1;
				 	driveModel = 1;
				 }
				 else if (spoofDriveComboBox->SelectedIndex == 1)
				 {
				 	memcpy(inquiryData, blk127, 96);
				 	memcpy(identifyData, blk128, 180);
				 	spoofedAsLabel->Text = "TSSTcorpDVD-ROM TS-H943Ams28";
				 	driveFamily = 1;
				 	driveModel = 2;
				 }
				 else if (spoofDriveComboBox->SelectedIndex == 2)
				 {
				 	memcpy(inquiryData, blk118, 96);
				 	memcpy(identifyData, blk119, 180);
				 	spoofedAsLabel->Text = "HL-DT-STDVD-ROM GDR3120L0032";
				 	driveFamily = 2;
				 	driveModel = 1;
				 }
				 else if (spoofDriveComboBox->SelectedIndex == 3)
				 {
				 	memcpy(inquiryData, blk115, 96);
				 	memcpy(identifyData, blk116, 180);
				 	spoofedAsLabel->Text = "HL-DT-STDVD-ROM GDR3120L0036";
				 	driveFamily = 2;
				 	driveModel = 2;
				 }
				 else if (spoofDriveComboBox->SelectedIndex == 4)
				 {
				 	memcpy(inquiryData, blk112, 96);
				 	memcpy(identifyData, blk113, 180);
				 	spoofedAsLabel->Text = "HL-DT-STDVD-ROM GDR3120L0040";
				 	driveFamily = 2;
				 	driveModel = 3;
				 }
				 else if (spoofDriveComboBox->SelectedIndex == 5)
				 {
				 	memcpy(inquiryData, blk109, 96);
				 	memcpy(identifyData, blk110, 180);
				 	spoofedAsLabel->Text = "HL-DT-STDVD-ROM GDR3120L0046";
				 	driveFamily = 2;
				 	driveModel = 4;
				 }
				 else if (spoofDriveComboBox->SelectedIndex == 6)
				 {
				 	memcpy(inquiryData, blk106, 96);
				 	memcpy(identifyData, blk107, 180);
				 	spoofedAsLabel->Text = "HL-DT-STDVD-ROM GDR3120L0047";
				 	driveFamily = 2;
				 	driveModel = 5;
				 }
				 else if (spoofDriveComboBox->SelectedIndex == 7)
				 {
				 	memcpy(inquiryData, blk103, 96);
				 	memcpy(identifyData, blk104, 180);
				 	spoofedAsLabel->Text = "HL-DT-STDVD-ROM GDR3120L0058"; // in MC++ a native literal, unlike the others
				 	driveFamily = 2;
				 	driveModel = 6;
				 }
				 else if (spoofDriveComboBox->SelectedIndex == 8)
				 {
				 	memcpy(inquiryData, blk100, 96);
				 	memcpy(identifyData, blk101, 180);
				 	spoofedAsLabel->Text = "HL-DT-STDVD-ROM GDR3120L0059";
				 	driveFamily = 2;
				 	driveModel = 7;
				 }
				 else if (spoofDriveComboBox->SelectedIndex == 9)
				 {
				 	memcpy(inquiryData, blk97, 96);
				 	memcpy(identifyData, blk98, 180);
				 	spoofedAsLabel->Text = "HL-DT-STDVD-ROM GDR3120L0078";
				 	driveFamily = 2;
				 	driveModel = 8;
				 }
				 else if (spoofDriveComboBox->SelectedIndex == 10)
				 {
				 	memcpy(inquiryData, blk94, 96);
				 	memcpy(identifyData, blk95, 180);
				 	spoofedAsLabel->Text = "HL-DT-STDVD-ROM GDR3120L0079";
				 	driveFamily = 2;
				 	driveModel = 12;
				 }
				 else if (spoofDriveComboBox->SelectedIndex == 11)
				 {
				 	memcpy(inquiryData, blk124, 96);
				 	memcpy(identifyData, blk125, 180);
				 	spoofedAsLabel->Text = "SATA    DVD-ROM         6243";
				 	driveFamily = 3;
				 	driveModel = 1;
				 }
				 else if (spoofDriveComboBox->SelectedIndex == 12)
				 {
				 	memcpy(inquiryData, blk121, 96);
				 	memcpy(identifyData, blk122, 180);
				 	spoofedAsLabel->Text = "PBDS    VAD6038-64930C      ";
				 	driveFamily = 3;
				 	driveModel = 2;
				 }
				 else if (spoofDriveComboBox->SelectedIndex == 13)
				 {
				 	memcpy(inquiryData, blk92, 96);
				 	memcpy(identifyData, blk91, 180);
				 	spoofedAsLabel->Text = "PLDS    DG-16D2S        7485";
				 	liteonBarcodeGroupBox->Enabled = true;
				 	ok1 = false;
				 	ok2 = false;
				 	ApplyLiteonBarcode();
				 	ApplyHardwareRevision();
				 	driveFamily = 4;
				 	driveModel = 1;
				 }
				 else if (spoofDriveComboBox->SelectedIndex == 14)
				 {
				 	memcpy(inquiryData, blk89, 96);
				 	memcpy(identifyData, blk88, 180);
				 	spoofedAsLabel->Text = "PLDS    DG-16D2S        8385";
				 	liteonBarcodeGroupBox->Enabled = true;
				 	ok1 = false;
				 	ok2 = false;
				 	ApplyLiteonBarcode();
				 	ApplyHardwareRevision();
				 	driveFamily = 4;
				 	driveModel = 2;
				 }
				 else if (spoofDriveComboBox->SelectedIndex == 15)
				 {
				 	memcpy(inquiryData, blk87, 96);
				 	memcpy(identifyData, blk86, 180);
				 	spoofedAsLabel->Text = "PLDS    DG-16D2S        9345";
				 	liteonBarcodeGroupBox->Enabled = true;
				 	ok1 = false;
				 	ok2 = false;
				 	ApplyLiteonBarcode();
				 	ApplyHardwareRevision();
				 	driveFamily = 4;
				 	driveModel = 4;
				 }
				 else if (spoofDriveComboBox->SelectedIndex == 16)
				 {
				 	spoofedAsLabel->Text = "";
				 	driveFamily = keyFamily;
				 	driveModel = keyModel;
				 }
				 else
				 {
				 	ok3 = false;
				 	ok2 = false;
				 }
				 UpdateButton();
				 if (keyFamily == 4)
				 	liteonBarcodeGroupBox->Enabled = false;
				 if (keyFamily == 4 && driveFamily == 4 && keyModel != driveModel)
				 {
				 	spoofDriveComboBox->SelectedIndex = 16;
				 	spoofedAsLabel->Text = "";
				 	hFreeKeyHook = SetWindowsHookExA(WH_CBT, &CBTProcSpoof, 0, GetCurrentThreadId());
				 	MessageBox::Show(String::Concat("Cross spoofing between versions of Lite-On encrypted", "\n",
				 		"iXtreme is not supported.", "\n\n", "Please load correct version."), "Spoofing iXtreme",
				 		MessageBoxButtons::OK, MessageBoxIcon::Error);
				 	UnhookWindowsHookEx(hFreeKeyHook);
				 }
				 if (keyFamily == driveFamily && keyModel == driveModel)
				 {
				 	spoofDriveComboBox->SelectedIndex = 16;
				 	spoofedAsLabel->Text = "";
				 }
			 }
	private: void driveKeyTextBox_TextChanged(System::Object^ sender, System::EventArgs^ e)
	{
		ok0 = false;
		UpdateButton();
	}
	private: void loadInquiryButton_Click(System::Object^ sender, System::EventArgs^ e)
	{
		OpenFileDialog^ dlg;
		FILE* file;
		String^ path;
		int size;
		char* name;
		unsigned char inquiry[96];
		ok1 = false;
		dlg = gcnew OpenFileDialog();
		dlg->Filter = "Inquiry file (*.bin)|*.bin|All Files (*.*)|*.*";
		dlg->FileName = "Inquiry.bin";
		dlg->DefaultExt = ".bin";
		dlg->CheckFileExists = true;
		dlg->CheckPathExists = true;
		dlg->RestoreDirectory = false;
		if (useWorkingFolder)
			dlg->InitialDirectory = workingFolder;
		if (dlg->ShowDialog() == System::Windows::Forms::DialogResult::OK)
		{
			path = System::IO::Path::GetFullPath(dlg->FileName);
			name = (char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(path);
			file = fopen(name, "rb");
			if (!file)
			{
				hFreeKeyHook = SetWindowsHookExA(WH_CBT, &CBTProcSpoof, 0, GetCurrentThreadId());
				MessageBox::Show(dlg->FileName->ToString(), "Can't open file", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hFreeKeyHook);
				keyFileTextBox->Text = "";
				ok0 = false;
				return;
			}
			fseek(file, 0, SEEK_END);
			size = ftell(file);
			rewind(file);
			if (size != 96)
			{
				hFreeKeyHook = SetWindowsHookExA(WH_CBT, &CBTProcSpoof, 0, GetCurrentThreadId());
				MessageBox::Show("Inquiry file should be 96 bytes", "Loading File", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hFreeKeyHook);
				fclose(file);
				inquiryFileTextBox->Text = "";
				ok1 = false;
				return;
			}
			if (fread(inquiry, 96, 1, file) != 1)
			{
				hFreeKeyHook = SetWindowsHookExA(WH_CBT, &CBTProcSpoof, 0, GetCurrentThreadId());
				MessageBox::Show("Inquiry file should be 96 bytes", "Loading File", MessageBoxButtons::OK);
				UnhookWindowsHookEx(hFreeKeyHook);
				fclose(file);
				inquiryFileTextBox->Text = "";
				ok1 = false;
				return;
			}
			inquiryFileTextBox->Text = dlg->FileName;
			if (liteonBarcode)
				free(liteonBarcode);
			liteonBarcode = (unsigned char*)malloc(20);
			memset(liteonBarcode, 32, 20);
			memcpy(liteonBarcode, inquiry + 42, 20);
			memcpy(inquiryData + 42, liteonBarcode, 20);
			memcpy(identifyData + 20, liteonBarcode, 20);
			if (hwRevision)
				free(hwRevision);
			hwRevision = (unsigned char*)malloc(4);
			memset(hwRevision, 32, 4);
			memcpy(hwRevision, inquiry + 38, 4);
			memcpy(inquiryData + 38, hwRevision, 4);
			fclose(file);
			liteonBarcodeTextBox->Clear();
			FormatAsciiText(liteonBarcode, 20);
			liteonBarcodeTextBox->Text = formattedText;
			hwRevisionTextBox->Clear();
			FormatAsciiText(hwRevision, 4);
			hwRevisionTextBox->Text = formattedText;
			lastSourceName = dlg->FileName;
			ok1 = true;
			ok2 = true;
			UpdateButton();
		}
	}
	private: void checkBarcodeButton_Click(System::Object^ sender, System::EventArgs^ e)
	{
		ApplyLiteonBarcode();
		ApplyHardwareRevision();
	}
	private: void ApplyLiteonBarcode()
	{
		String^ text;
		unsigned char* p;
		unsigned char barcode[20];
		ok1 = false;
		text = Convert::ToString(liteonBarcodeTextBox->Text);
		if (liteonBarcodeTextBox->TextLength != 20)
		{
			hFreeKeyHook = SetWindowsHookExA(WH_CBT, &CBTProcSpoof, 0, GetCurrentThreadId());
			MessageBox::Show(String::Concat("Cover Barcode must be 20 chars ( 17 alpha-numeric and 3 spaces)", "\n",
				"e.g. [D608CG833907010F0___]"), "Edit Drive Barcode", MessageBoxButtons::OK, MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hFreeKeyHook);
			return;
		}
		p = (unsigned char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(text);
		memcpy(barcode, p, 20);
		if (HasInvalidChars(barcode, 20))
		{
			hFreeKeyHook = SetWindowsHookExA(WH_CBT, &CBTProcSpoof, 0, GetCurrentThreadId());
			MessageBox::Show(String::Concat("Cover Barcode must be 20 chars.. ( 17 alpha-numeric and 3 spaces)", "\n",
				"e.g. [D608CG833907010F0___]"), "Edit Drive Barcode", MessageBoxButtons::OK, MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hFreeKeyHook);
			return;
		}
		if (liteonBarcodeTextBox->TextLength == 0)
		{
			liteonBarcodeTextBox->Text = "Typed Key";
			lastSourceName = liteonBarcodeTextBox->Text;
		}
		if (liteonBarcode)
			free(liteonBarcode);
		liteonBarcode = (unsigned char*)malloc(20);
		memcpy(liteonBarcode, barcode, 20);
		memcpy(inquiryData + 42, liteonBarcode, 20);
		memcpy(identifyData + 20, liteonBarcode, 20);
		checkBarcodeButton->Enabled = false;
		liteonBarcodeTextBox->Clear();
		FormatAsciiText(liteonBarcode, 20);
		liteonBarcodeTextBox->Text = formattedText;
		ok1 = true;
		UpdateButton();
	}
	private: void ApplyHardwareRevision()
	{
		String^ text;
		unsigned char* p;
		unsigned char rev[4];
		ok2 = false;
		text = Convert::ToString(hwRevisionTextBox->Text);
		if (hwRevisionTextBox->TextLength != 4)
		{
			hFreeKeyHook = SetWindowsHookExA(WH_CBT, &CBTProcSpoof, 0, GetCurrentThreadId());
			MessageBox::Show(String::Concat("H/W rev is 4 charachers", "\n", "e.g. [A0A1]"), "Edit Drive Barcode",
				MessageBoxButtons::OK, MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hFreeKeyHook);
			return;
		}
		p = (unsigned char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(text);
		memcpy(rev, p, 4);
		if (HasInvalidChars(rev, 4))
		{
			hFreeKeyHook = SetWindowsHookExA(WH_CBT, &CBTProcSpoof, 0, GetCurrentThreadId());
			MessageBox::Show(String::Concat("H/W rev is 4 charachers", "\n", "e.g. [A0A1]"), "Edit H/W Rev",
				MessageBoxButtons::OK, MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hFreeKeyHook);
			return;
		}
		if (hwRevisionTextBox->TextLength == 0)
		{
			hwRevisionTextBox->Text = "Typed Key";
			lastSourceName = hwRevisionTextBox->Text;
		}
		if (hwRevision)
			free(hwRevision);
		hwRevision = (unsigned char*)malloc(4);
		memcpy(hwRevision, rev, 4);
		memcpy(inquiryData + 38, rev, 4);
		checkBarcodeButton->Enabled = false;
		hwRevisionTextBox->Clear();
		FormatAsciiText(rev, 4);
		hwRevisionTextBox->Text = formattedText;
		ok2 = true;
		UpdateButton();
	}
	private: void liteonBarcodeTextBox_KeyPress(System::Object^ sender, System::Windows::Forms::KeyPressEventArgs^ e)
	{
		okButton->Enabled = false;
		checkBarcodeButton->Enabled = true;
	}
	private: void hwRevisionTextBox_KeyPress(System::Object^ sender, System::Windows::Forms::KeyPressEventArgs^ e)
	{
		okButton->Enabled = false;
		checkBarcodeButton->Enabled = true;
	}
	private: void driveKeyTextBox_Leave(System::Object^ sender, System::EventArgs^ e)
	{
		ApplyTypedDriveKey();
	}
	private: void liteonBarcodeTextBox_Leave(System::Object^ sender, System::EventArgs^ e)
	{
		ApplyLiteonBarcode();
	}
	private: void hwRevisionTextBox_Leave(System::Object^ sender, System::EventArgs^ e)
	{
		ApplyHardwareRevision();
	}
	private: void HandleDriveKeyMouseEvent(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e)
	{
		ApplyTypedDriveKey();
	}
	private: void okButton_Click(System::Object^ sender, System::EventArgs^ e)
	{
	}
	};
}
