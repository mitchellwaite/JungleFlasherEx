// The translation unit for Form1.h (the class is defined in the header, as the designer does), with
// JungleFlasher's entry point, WinMain, as the VS .NET 2003 Windows Forms template has it.

#include "Form1.h"

HHOOK hForm1Hook_cv;                             // pGstruct14_10
HHOOK hKeyHook_g;                                // pGstruct14_9
unsigned char uploadBufScsi_j[392];             // struct119_1
unsigned char uploadBufAta_g[392];              // struct119_0
unsigned char uploadChunk_bc[2048];             // struct120_0
unsigned char uploadChunkAta_x[2048];           // struct120_1

// Form1's initialized data (the GDR3120L code blobs and RAM pokes), generated from the reference as it is
// JungleFlasher's data: form1_data.inc (tools/gen_globals.py, tools/form1_data.txt).
#include "form1_data.inc"

// Form1's methods defined here, outside the class, are the reference's method_32 (PermuteWordBits) and method_391
// to method_424 (EncryptHitachiFirmware to SendX360UsbCommand): the release has their bodies after the class's,
// PermuteWordBits's first (between AutoUnlock79PortIo's and EncryptHitachiFirmware's), which is the order the compiler gives
// member functions defined outside the class body (in-class bodies first, in declaration order, then these in
// definition order). Their locals' signatures, literals and references follow the same order. They are inline,
// as the in-class ones are implicitly: a function that isn't has its own copy of each string literal (an
// unnamed global), where the release's share them (the ??_C@ literals).
namespace JungleFlasher
{
	inline unsigned int Form1::PermuteWordBits(unsigned int value, int* perm)
	{
		unsigned int result = 0;
		for (int i = 0; i < 32; i++)
		{
			unsigned int bit = (value & (1 << perm[i])) >> perm[i];
			result = (result << 1) | bit;
		}
		return result;
	}

	inline void Form1::EncryptHitachiFirmware(unsigned char* src, unsigned char* dest, int length)
	{
		int perm[32] = {22, 27, 3, 10, 14, 16, 1, 28, 26, 7, 15, 21, 5, 19, 29, 12,
			2, 11, 24, 20, 13, 18, 4, 30, 9, 17, 23, 0, 6, 31, 8, 25};
		int i;
		unsigned int word;
		for (i = 0; i < length; i += 4)
		{
			word = (src[i] << 24) | (src[i + 1] << 16) | (src[i + 2] << 8) | src[i + 3];
			word = word ^ 0x8B8B8B8B;
			word = PermuteWordBits(word, perm);
			dest[i] = word >> 24;
			dest[i + 1] = word >> 16;
			dest[i + 2] = word >> 8;
			dest[i + 3] = word;
		}
	}

	inline void Form1::DecryptHitachiFirmware(unsigned char* src, unsigned char* dest, int length)
	{
		int perm[32] = {2, 8, 17, 24, 30, 23, 0, 13, 5, 31, 20, 12, 18, 10, 6, 26,
			21, 27, 11, 16, 14, 28, 7, 1, 22, 3, 19, 9, 29, 15, 25, 4};
		int i;
		unsigned int word;
		for (i = 0; i < length; i += 4)
		{
			word = (src[i] << 24) | (src[i + 1] << 16) | (src[i + 2] << 8) | src[i + 3];
			word = PermuteWordBits(word, perm);
			word = word ^ 0x8B8B8B8B;
			dest[i] = word >> 24;
			dest[i + 1] = word >> 16;
			dest[i + 2] = word >> 8;
			dest[i + 3] = word;
		}
	}

	inline int Form1::DumpHitachiFlash(unsigned int start, unsigned int count, unsigned int size, unsigned int dotEvery)
	{
		if (hitachiTransferMethod == 1 && hitachiAccessMethod == 0)
		{
			if (DumpHitachiFlashRamUploadWinApi(start, count, size, dotEvery))
				return 1;
		}
		else if (hitachiTransferMethod == 2 && hitachiAccessMethod == 0)
		{
			if (DumpHitachiFlashModeSelectWinApi(start, count, size, dotEvery))
				return 1;
		}
		else if (hitachiTransferMethod == 3 && hitachiAccessMethod == 0)
		{
			if (DumpHitachiFlashRamPokeWinApi(start, count, size, dotEvery))
				return 1;
		}
		else if (hitachiTransferMethod == 1 && hitachiAccessMethod == 1)
		{
			if (DumpHitachiFlashRamUploadPortIo(start, count, size, dotEvery))
				return 1;
		}
		else if (hitachiTransferMethod == 2 && hitachiAccessMethod == 1)
		{
			if (DumpHitachiFlashModeSelectPortIo(start, count, size, dotEvery))
				return 1;
		}
		else if (hitachiTransferMethod == 3 && hitachiAccessMethod == 1)
		{
			if (DumpHitachiFlashRamPokePortIo(start, count, size, dotEvery))
				return 1;
		}
		else
			return 1;
		return 0;
	}

	inline int Form1::DumpHitachiFlashClassicWinApi(unsigned int start, unsigned int count, unsigned int size, unsigned int dotEvery)
	{
		SCSI_PASS_THROUGH_DIRECT* spt;
		unsigned int i;
		HANDLE hDrive;
		char* letter;
		unsigned int n;
		unsigned int dot;
		unsigned char* dest;
		unsigned char image[0x40000];
		DWORD returned;
		unsigned char data[0x8000];
		char path[7];
		unsigned char* sense;
		unsigned char buffer[62];

		if (driveLetterComboBox->Items->Count == 0)
		{
			hForm1Hook_cv = SetWindowsHookEx(WH_CBT, &CBTProcMain, (HINSTANCE)GetWindowLong(mainWindowHandle, GWL_HINSTANCE),
				GetCurrentThreadId());
			MessageBox::Show(S"No drive Selected", S"Warning", MessageBoxButtons::OK, MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hForm1Hook_cv);
			return 1;
		}
		n = 0;
		spt = (SCSI_PASS_THROUGH_DIRECT*)buffer;
		sense = buffer + sizeof(SCSI_PASS_THROUGH_DIRECT);
		letter = (char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(driveLetterComboBox->Text);
		if ((*letter < 'A') | (*letter > 'z'))
			return 1;
		sprintf(path, "\\\\.\\%c:", *letter);
		hDrive = CreateFile(path, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING,
			FILE_ATTRIBUTE_NORMAL, NULL);
		if (hDrive == INVALID_HANDLE_VALUE)
			return 1;
		Cursor = Cursors::WaitCursor;
		for (i = start; i < start + count; i++)
		{
			memset(data, '0', 0x8000);
			memset(spt, 0, 62);
			spt->Cdb[0] = 0xE7;         // E7 'HIT' 01: read drive memory
			spt->Cdb[1] = 'H';
			spt->Cdb[2] = 'I';
			spt->Cdb[3] = 'T';
			spt->Cdb[4] = 1;
			spt->Cdb[6] = ((i * size) & 0xFF000000) >> 24;
			spt->Cdb[7] = ((i * size) & 0xFF0000) >> 16;
			spt->Cdb[8] = ((i * size) & 0xFF00) >> 8;
			spt->Cdb[9] = (i * size) & 0xFF;
			spt->Cdb[10] = (size & 0xFF00) >> 8;
			spt->Cdb[11] = size & 0xFF;
			spt->Length = sizeof(SCSI_PASS_THROUGH_DIRECT);
			spt->CdbLength = 12;
			spt->SenseInfoLength = 18;
			spt->DataIn = SCSI_IOCTL_DATA_IN;
			spt->DataTransferLength = size;
			spt->TimeOutValue = 15;
			spt->DataBuffer = data;
			spt->SenseInfoOffset = sizeof(SCSI_PASS_THROUGH_DIRECT);
			if (!DeviceIoControl(hDrive, IOCTL_SCSI_PASS_THROUGH_DIRECT, spt, 62, spt, 62, &returned, NULL))
			{
				logTextBox->AppendText(String::Concat(S"Classic Dump Failed", S"\r\n"));
				Cursor = Cursors::Arrow;
				CloseHandle(hDrive);
				return 1;
			}
			dest = image + n * size;
			memcpy(dest, data, size);
			n++;
			dot = i % dotEvery;
			if (!dot)
			{
				logTextBox->AppendText(S".");
				Application::DoEvents();
			}
		}
		Cursor = Cursors::Arrow;
		memcpy(slotData[2].image, image, 0x40000);
		CloseHandle(hDrive);
		return 0;
	}

	inline int Form1::DumpHitachiFlashClassicPortIo(unsigned int start, unsigned int count, unsigned int size, unsigned int dotEvery)
	{
		unsigned int i;
		unsigned int n;
		unsigned int dev;
		unsigned int index;
		unsigned int dot;
		unsigned char* dest;
		unsigned short port;
		unsigned char image[0x40000];
		unsigned int done;
		unsigned char cdb[12];
		unsigned char data[0x8000];
		AtaContext ctx;

		if (ioPortComboBox->Items->Count == 0)
			return 0;
		index = ioPortComboBox->SelectedIndex;
		port = channelList[index].port;
		if (channelList[index].drive == 0xA0)
			dev = 0;
		else
			dev = 0x10;
		n = 0;
		Cursor = Cursors::WaitCursor;
		InitAtaContext(&ctx, port, 0, 1, 10000);
		for (i = start; i < start + count; i++)
		{
			memset(data, 0, 0x8000);
			memset(cdb, 0, 12);
			cdb[0] = 0xE7;              // E7 'HIT' 01: read drive memory
			cdb[1] = 'H';
			cdb[2] = 'I';
			cdb[3] = 'T';
			cdb[4] = 1;
			cdb[6] = ((i * size) & 0xFF000000) >> 24;
			cdb[7] = ((i * size) & 0xFF0000) >> 16;
			cdb[8] = ((i * size) & 0xFF00) >> 8;
			cdb[9] = (i * size) & 0xFF;
			cdb[10] = (size & 0xFF00) >> 8;
			cdb[11] = size & 0xFF;
			if (AtapiDataIn(cdb, 12, dev, 0x200, data, &done, size, 1, &ctx))
			{
				logTextBox->AppendText(String::Concat(S"Classic Dump Failed", S"\r\n"));
				Cursor = Cursors::Arrow;
				return 1;
			}
			dest = image + n * size;
			memcpy(dest, data, size);
			n++;
			dot = i % dotEvery;
			if (!dot)
			{
				logTextBox->AppendText(S".");
				Application::DoEvents();
			}
		}
		Cursor = Cursors::Arrow;
		memcpy(slotData[2].image, image, 0x40000);
		return 0;
	}

	inline int Form1::DumpHitachiFlashRamUploadWinApi(unsigned int start, unsigned int count, unsigned int size, unsigned int dotEvery)
	{
		SCSI_PASS_THROUGH_DIRECT* spt;
		unsigned int len;
		unsigned int sum;
		HANDLE hDrive;
		unsigned int i;
		unsigned int k;
		char* letter;
		unsigned int n;
		String* drive;
		unsigned int dot;
		unsigned char* dest;
		unsigned char image[0x40000];
		unsigned char data[0x8000];
		DWORD returned;
		char path[7];
		unsigned char* sense;
		unsigned char buffer[62];
		unsigned char code[0x180];

		if (driveLetterComboBox->Items->Count == 0)
		{
			hForm1Hook_cv = SetWindowsHookEx(WH_CBT, &CBTProcMain, (HINSTANCE)GetWindowLong(mainWindowHandle, GWL_HINSTANCE),
				GetCurrentThreadId());
			MessageBox::Show(S"No drive Selected", S"Warning", MessageBoxButtons::OK, MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hForm1Hook_cv);
			return 1;
		}
		if (hitachiRevision == 79)
			memcpy(code, hitachiRead79, 0x180);
		else if (hitachiRevision == 59)
			memcpy(code, hitachiRead59_w, 0x180);
		else if (hitachiRevision == 47)
			memcpy(code, hitachiRead47_p, 0x180);
		else if (hitachiRevision == 36)
			memcpy(code, hitachiRead36_i, 0x180);
		else if (hitachiRevision == 32)
			memcpy(code, hitachiRead32_n, 0x180);
		n = 0;
		spt = (SCSI_PASS_THROUGH_DIRECT*)buffer;
		sense = buffer + sizeof(SCSI_PASS_THROUGH_DIRECT);
		drive = driveLetterComboBox->Text->Substring(0, 1);
		letter = (char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(driveLetterComboBox->Text);
		if ((*letter < 'A') | (*letter > 'z'))
			return 1;
		sprintf(path, "\\\\.\\%c:", *letter);
		hDrive = CreateFile(path, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING,
			FILE_ATTRIBUTE_NORMAL, NULL);
		if (hDrive == INVALID_HANDLE_VALUE)
		{
			logTextBox->AppendText(String::Concat(S"Failed to open drive ", drive, S"\r\n"));
			return 1;
		}
		Cursor = Cursors::WaitCursor;
		len = 0x180;                    // the whole routine first, then only its first 20 bytes
		for (i = start; i < start + count; i++)
		{
			*(unsigned int*)(code + 2) = size;
			*(unsigned int*)(code + 11) = i * size;
			sum = 0;
			for (k = 0; k < len - 2; k++)
				sum += code[k];
			sum = 0x10000 - (sum & 0xFFFF);
			code[len - 2] = sum & 0xFF;
			code[len - 1] = (sum & 0xFF00) >> 8;
			memset(spt, 0, 62);
			spt->Cdb[0] = 0xE7;         // E7 'HIT' 3B 06: upload to RAM
			spt->Cdb[1] = 'H';
			spt->Cdb[2] = 'I';
			spt->Cdb[3] = 'T';
			spt->Cdb[4] = 0x3B;
			spt->Cdb[5] = 6;
			spt->Cdb[10] = (len & 0xFF00) >> 8;
			spt->Cdb[11] = len & 0xFF;
			spt->Length = sizeof(SCSI_PASS_THROUGH_DIRECT);
			spt->CdbLength = 12;
			spt->SenseInfoLength = 18;
			spt->DataIn = SCSI_IOCTL_DATA_OUT;
			spt->DataTransferLength = len;
			spt->TimeOutValue = 15;
			spt->DataBuffer = code;
			spt->SenseInfoOffset = sizeof(SCSI_PASS_THROUGH_DIRECT);
			if (!DeviceIoControl(hDrive, IOCTL_SCSI_PASS_THROUGH_DIRECT, spt, 62, spt, 62, &returned, NULL))
			{
				logTextBox->AppendText(String::Concat(S"Ram Upload - Upload Failed", S"\r\n"));
				CloseHandle(hDrive);
				return 1;
			}
			memset(data, '0', 0x8000);
			memset(spt, 0, 62);
			spt->Cdb[0] = 0xE7;         // E7 'HIT' 3B 07: execute it
			spt->Cdb[1] = 'H';
			spt->Cdb[2] = 'I';
			spt->Cdb[3] = 'T';
			spt->Cdb[4] = 0x3B;
			spt->Cdb[5] = 7;
			spt->Cdb[11] = 1;
			spt->Length = sizeof(SCSI_PASS_THROUGH_DIRECT);
			spt->CdbLength = 12;
			spt->SenseInfoLength = 18;
			spt->DataIn = SCSI_IOCTL_DATA_IN;
			spt->DataTransferLength = size;
			spt->TimeOutValue = 15;
			spt->DataBuffer = data;
			spt->SenseInfoOffset = sizeof(SCSI_PASS_THROUGH_DIRECT);
			if (!DeviceIoControl(hDrive, IOCTL_SCSI_PASS_THROUGH_DIRECT, spt, 62, spt, 62, &returned, NULL))
			{
				logTextBox->AppendText(String::Concat(S"Ram Upload - Execute Failed", S"\r\n"));
				CloseHandle(hDrive);
				return 1;
			}
			len = 20;
			dest = image + n * size;
			memcpy(dest, data, size);
			n++;
			dot = i % dotEvery;
			if (!dot)
			{
				logTextBox->AppendText(S".");
				Application::DoEvents();
			}
		}
		Cursor = Cursors::Arrow;
		memcpy(slotData[2].image, image, 0x40000);
		CloseHandle(hDrive);
		return 0;
	}

	inline int Form1::DumpHitachiMemoryToFile(unsigned int start, unsigned int count, unsigned int size, unsigned int dotEvery)
	{
		SCSI_PASS_THROUGH_DIRECT* spt;
		unsigned int len;
		unsigned int sum;
		HANDLE hDrive;
		unsigned int i;
		unsigned int k;
		char* letter;
		unsigned int n;
		FILE* file;
		String* drive;
		unsigned int dot;
		unsigned char* dest;
		unsigned char image[0x40000];
		unsigned char data[0x8000];
		DWORD returned;
		char path[7];
		unsigned char* sense;
		unsigned char buffer[62];
		unsigned char code[0x180];

		if (driveLetterComboBox->Items->Count == 0)
		{
			hForm1Hook_cv = SetWindowsHookEx(WH_CBT, &CBTProcMain, (HINSTANCE)GetWindowLong(mainWindowHandle, GWL_HINSTANCE),
				GetCurrentThreadId());
			MessageBox::Show(S"No drive Selected", S"Warning", MessageBoxButtons::OK, MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hForm1Hook_cv);
			return 1;
		}
		if (hitachiRevision == 79)
			memcpy(code, hitachiRead79, 0x180);
		else if (hitachiRevision == 59)
			memcpy(code, hitachiRead59_w, 0x180);
		else if (hitachiRevision == 47)
			memcpy(code, hitachiRead47_p, 0x180);
		else if (hitachiRevision == 36)
			memcpy(code, hitachiRead36_i, 0x180);
		else if (hitachiRevision == 32)
			memcpy(code, hitachiRead32_n, 0x180);
		n = 0;
		spt = (SCSI_PASS_THROUGH_DIRECT*)buffer;
		sense = buffer + sizeof(SCSI_PASS_THROUGH_DIRECT);
		drive = driveLetterComboBox->Text->Substring(0, 1);
		letter = (char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(driveLetterComboBox->Text);
		if ((*letter < 'A') | (*letter > 'z'))
			return 1;
		sprintf(path, "\\\\.\\%c:", *letter);
		hDrive = CreateFile(path, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING,
			FILE_ATTRIBUTE_NORMAL, NULL);
		if (hDrive == INVALID_HANDLE_VALUE)
		{
			logTextBox->AppendText(String::Concat(S"Failed to open drive ", drive, S"\r\n"));
			return 1;
		}
		Cursor = Cursors::WaitCursor;
		len = 0x180;                    // the whole routine first, then only its first 20 bytes
		for (i = start; i < start + count; i++)
		{
			*(unsigned int*)(code + 2) = size;
			*(unsigned int*)(code + 11) = start * size;
			sum = 0;
			for (k = 0; k < len - 2; k++)
				sum += code[k];
			sum = 0x10000 - (sum & 0xFFFF);
			code[len - 2] = sum & 0xFF;
			code[len - 1] = (sum & 0xFF00) >> 8;
			memset(spt, 0, 62);
			spt->Cdb[0] = 0xE7;         // E7 'HIT' 3B 06: upload to RAM
			spt->Cdb[1] = 'H';
			spt->Cdb[2] = 'I';
			spt->Cdb[3] = 'T';
			spt->Cdb[4] = 0x3B;
			spt->Cdb[5] = 6;
			spt->Cdb[10] = (len & 0xFF00) >> 8;
			spt->Cdb[11] = len & 0xFF;
			spt->Length = sizeof(SCSI_PASS_THROUGH_DIRECT);
			spt->CdbLength = 12;
			spt->SenseInfoLength = 18;
			spt->DataIn = SCSI_IOCTL_DATA_OUT;
			spt->DataTransferLength = len;
			spt->TimeOutValue = 15;
			spt->DataBuffer = code;
			spt->SenseInfoOffset = sizeof(SCSI_PASS_THROUGH_DIRECT);
			if (!DeviceIoControl(hDrive, IOCTL_SCSI_PASS_THROUGH_DIRECT, spt, 62, spt, 62, &returned, NULL))
			{
				logTextBox->AppendText(String::Concat(S"Ram Upload - Upload Failed", S"\r\n"));
				CloseHandle(hDrive);
				return 1;
			}
			memset(data, '0', 0x8000);
			memset(spt, 0, 62);
			spt->Cdb[0] = 0xE7;         // E7 'HIT' 3B 07: execute it
			spt->Cdb[1] = 'H';
			spt->Cdb[2] = 'I';
			spt->Cdb[3] = 'T';
			spt->Cdb[4] = 0x3B;
			spt->Cdb[5] = 7;
			spt->Cdb[11] = 1;
			spt->Length = sizeof(SCSI_PASS_THROUGH_DIRECT);
			spt->CdbLength = 12;
			spt->SenseInfoLength = 18;
			spt->DataIn = SCSI_IOCTL_DATA_IN;
			spt->DataTransferLength = size;
			spt->TimeOutValue = 15;
			spt->DataBuffer = data;
			spt->SenseInfoOffset = sizeof(SCSI_PASS_THROUGH_DIRECT);
			if (!DeviceIoControl(hDrive, IOCTL_SCSI_PASS_THROUGH_DIRECT, spt, 62, spt, 62, &returned, NULL))
			{
				logTextBox->AppendText(String::Concat(S"Ram Upload - Execute Failed", S"\r\n"));
				CloseHandle(hDrive);
				return 1;
			}
			len = 20;
			dest = image + n * size;
			memcpy(dest, data, size);
			n++;
			dot = i % dotEvery;
			if (!dot)
			{
				logTextBox->AppendText(S".");
				Application::DoEvents();
			}
		}
		Cursor = Cursors::Arrow;
		file = fopen("c:\\ram.bin", "wb");
		fwrite(image, size * count, 1, file);
		fclose(file);
		CloseHandle(hDrive);
		return 0;
	}

	inline int Form1::DumpHitachiFlashRamUploadPortIo(unsigned int start, unsigned int count, unsigned int size, unsigned int dotEvery)
	{
		unsigned int len;
		unsigned int sum;
		unsigned int i;
		unsigned int k;
		unsigned int n;
		unsigned int dev;
		unsigned int index;
		unsigned int dot;
		unsigned char* dest;
		unsigned short port;
		unsigned char image[0x40000];
		unsigned char data[0x8000];
		unsigned int done;
		unsigned char cdb[12];
		AtaContext ctx;
		unsigned char code[0x180];
		unsigned int cdbLen = 12;

		if (ioPortComboBox->Items->Count == 0)
			return 0;
		index = ioPortComboBox->SelectedIndex;
		port = channelList[index].port;
		if (channelList[index].drive == 0xA0)
			dev = 0;
		else
			dev = 0x10;
		if (hitachiRevision == 79)
			memcpy(code, hitachiRead79, 0x180);
		else if (hitachiRevision == 59)
			memcpy(code, hitachiRead59_w, 0x180);
		else if (hitachiRevision == 47)
			memcpy(code, hitachiRead47_p, 0x180);
		else if (hitachiRevision == 36)
			memcpy(code, hitachiRead36_i, 0x180);
		else if (hitachiRevision == 32)
			memcpy(code, hitachiRead32_n, 0x180);
		n = 0;
		Cursor = Cursors::WaitCursor;
		len = 0x180;                    // the whole routine first, then only its first 20 bytes
		InitAtaContext(&ctx, port, 0, 1, 10000);
		for (i = start; i < start + count; i++)
		{
			*(unsigned int*)(code + 2) = size;
			*(unsigned int*)(code + 11) = i * size;
			sum = 0;
			for (k = 0; k < len - 2; k++)
				sum += code[k];
			sum = 0x10000 - (sum & 0xFFFF);
			code[len - 2] = sum & 0xFF;
			code[len - 1] = (sum & 0xFF00) >> 8;
			memset(cdb, 0, 12);
			cdb[0] = 0xE7;              // E7 'HIT' 3B 06: upload to RAM
			cdb[1] = 'H';
			cdb[2] = 'I';
			cdb[3] = 'T';
			cdb[4] = 0x3B;
			cdb[5] = 6;
			cdb[10] = (len & 0xFF00) >> 8;
			cdb[11] = len & 0xFF;
			if (AtapiDataOut(cdb, 12, dev, 0x200, code, &done, len, 1, &ctx))
			{
				logTextBox->AppendText(String::Concat(S"Ram Upload - Upload Failed", S"\r\n"));
				Cursor = Cursors::Arrow;
				return 1;
			}
			memset(cdb, 0, 12);
			memset(data, 0, 0x8000);
			cdb[0] = 0xE7;              // E7 'HIT' 3B 07: execute it
			cdb[1] = 'H';
			cdb[2] = 'I';
			cdb[3] = 'T';
			cdb[4] = 0x3B;
			cdb[5] = 7;
			cdb[11] = 1;
			if (AtapiDataIn(cdb, 12, dev, 0x200, data, &done, size, 1, &ctx))
			{
				logTextBox->AppendText(String::Concat(S"Ram Upload - Execute Failed", S"\r\n"));
				Cursor = Cursors::Arrow;
				return 1;
			}
			len = 20;
			dest = image + n * size;
			memcpy(dest, data, size);
			n++;
			dot = i % dotEvery;
			if (!dot)
			{
				logTextBox->AppendText(S".");
				Application::DoEvents();
			}
		}
		Cursor = Cursors::Arrow;
		memcpy(slotData[2].image, image, 0x40000);
		return 0;
	}

	inline int Form1::DumpHitachiFlashRamPokeWinApi(unsigned int start, unsigned int count, unsigned int size, unsigned int dotEvery)
	{
		SCSI_PASS_THROUGH_DIRECT* spt;
		HANDLE hDrive;
		unsigned int j;
		unsigned int sum;
		unsigned int i;
		unsigned int k;
		char* letter;
		unsigned int n;
		unsigned int pokeLen;
		unsigned int dot;
		unsigned char* dest;
		unsigned char image[0x40000];
		unsigned char data[0x8000];
		unsigned char modeData[8];
		DWORD returned;
		char path[7];
		unsigned char* sense;
		unsigned char buffer[62];
		unsigned char code[0x180];

		if (driveLetterComboBox->Items->Count == 0)
		{
			hForm1Hook_cv = SetWindowsHookEx(WH_CBT, &CBTProcMain, (HINSTANCE)GetWindowLong(mainWindowHandle, GWL_HINSTANCE),
				GetCurrentThreadId());
			MessageBox::Show(S"No drive Selected", S"Warning", MessageBoxButtons::OK, MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hForm1Hook_cv);
			return 1;
		}
		if (hitachiRevision == 79)
			memcpy(code, hitachiRead79, 0x180);
		else if (hitachiRevision == 59)
			memcpy(code, hitachiRead59_w, 0x180);
		else if (hitachiRevision == 47)
			memcpy(code, hitachiRead47_p, 0x180);
		else if (hitachiRevision == 36)
			memcpy(code, hitachiRead36_i, 0x180);
		else if (hitachiRevision == 32)
			memcpy(code, hitachiRead32_n, 0x180);
		n = 0;
		spt = (SCSI_PASS_THROUGH_DIRECT*)buffer;
		sense = buffer + sizeof(SCSI_PASS_THROUGH_DIRECT);
		letter = (char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(driveLetterComboBox->Text);
		if ((*letter < 'A') | (*letter > 'z'))
			return 1;
		sprintf(path, "\\\\.\\%c:", *letter);
		hDrive = CreateFile(path, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING,
			FILE_ATTRIBUTE_NORMAL, NULL);
		if (hDrive == INVALID_HANDLE_VALUE)
			return 1;
		Cursor = Cursors::WaitCursor;
		pokeLen = 0x180;
		for (i = start; i < start + count; i++)
		{
			*(unsigned int*)(code + 2) = size;
			*(unsigned int*)(code + 11) = i * size;
			sum = 0;
			for (k = 0; k < 0x17E; k++)
				sum += code[k];
			sum = 0x10000 - (sum & 0xFFFF);
			code[0x17E] = sum & 0xFF;
			code[0x17F] = (sum & 0xFF00) >> 8;
			for (j = 0; j < pokeLen; j++)
			{
				memset(spt, 0, 62);
				spt->Cdb[0] = 0xE7;     // E7 'HIT' CC: poke a byte to 0x80000000 + j
				spt->Cdb[1] = 'H';
				spt->Cdb[2] = 'I';
				spt->Cdb[3] = 'T';
				spt->Cdb[4] = 0xCC;
				spt->Cdb[5] = code[j];
				spt->Cdb[8] = ((j + 0x80000000) & 0xFF000000) >> 24;
				spt->Cdb[9] = ((j + 0x80000000) & 0xFF0000) >> 16;
				spt->Cdb[10] = ((j + 0x80000000) & 0xFF00) >> 8;
				spt->Cdb[11] = (j + 0x80000000) & 0xFF;
				spt->Length = sizeof(SCSI_PASS_THROUGH_DIRECT);
				spt->CdbLength = 12;
				spt->SenseInfoLength = 18;
				spt->DataIn = SCSI_IOCTL_DATA_UNSPECIFIED;
				spt->TimeOutValue = 15;
				spt->SenseInfoOffset = sizeof(SCSI_PASS_THROUGH_DIRECT);
				if (!DeviceIoControl(hDrive, IOCTL_SCSI_PASS_THROUGH_DIRECT, spt, 62, spt, 62, &returned, NULL))
				{
					logTextBox->AppendText(String::Concat(S"Ram Poke Failed", S"\r\n"));
					CloseHandle(hDrive);
					return 1;
				}
			}
			memset(spt, 0, 62);
			spt->Cdb[0] = 0x55;         // MODE SELECT(10): execute mode on
			spt->Cdb[1] = 0x10;
			spt->Cdb[8] = 8;
			memset(modeData, 0, 8);
			modeData[1] = 6;
			spt->Length = sizeof(SCSI_PASS_THROUGH_DIRECT);
			spt->CdbLength = 12;
			spt->SenseInfoLength = 18;
			spt->DataIn = SCSI_IOCTL_DATA_OUT;
			spt->DataTransferLength = 8;
			spt->TimeOutValue = 15;
			spt->DataBuffer = modeData;
			spt->SenseInfoOffset = sizeof(SCSI_PASS_THROUGH_DIRECT);
			if (!DeviceIoControl(hDrive, IOCTL_SCSI_PASS_THROUGH_DIRECT, spt, 62, spt, 62, &returned, NULL) &&
				!DeviceIoControl(hDrive, IOCTL_SCSI_PASS_THROUGH_DIRECT, spt, 62, spt, 62, &returned, NULL) &&
				!DeviceIoControl(hDrive, IOCTL_SCSI_PASS_THROUGH_DIRECT, spt, 62, spt, 62, &returned, NULL))
			{
				logTextBox->AppendText(String::Concat(S"Set (59E) bit 3 via Mode Select(10) failed", S"\r\n"));
				CloseHandle(hDrive);
				return 1;
			}
			memset(data, '0', size);
			memset(spt, 0, 62);
			spt->Cdb[0] = 0x55;         // MODE SELECT(10) 'HL': run the code, read its output
			spt->Cdb[1] = 0x10;
			spt->Cdb[3] = 'H';
			spt->Cdb[4] = 'L';
			spt->Cdb[6] = 1;
			spt->Cdb[11] = 1;
			spt->Length = sizeof(SCSI_PASS_THROUGH_DIRECT);
			spt->CdbLength = 12;
			spt->SenseInfoLength = 18;
			spt->DataIn = SCSI_IOCTL_DATA_IN;
			spt->DataTransferLength = size;
			spt->TimeOutValue = 15;
			spt->DataBuffer = data;
			spt->SenseInfoOffset = sizeof(SCSI_PASS_THROUGH_DIRECT);
			if (!DeviceIoControl(hDrive, IOCTL_SCSI_PASS_THROUGH_DIRECT, spt, 62, spt, 62, &returned, NULL))
			{
				logTextBox->AppendText(String::Concat(S"Ram Poke Dump Failed", S"\r\n"));
				CloseHandle(hDrive);
				return 1;
			}
			dest = image + n * size;
			memcpy(dest, data, size);
			n++;
			dot = i % dotEvery;
			if (!dot)
			{
				logTextBox->AppendText(S".");
				Application::DoEvents();
			}
			memset(spt, 0, 62);
			spt->Cdb[0] = 0x55;         // bare MODE SELECT(10): execute mode off
			spt->Length = sizeof(SCSI_PASS_THROUGH_DIRECT);
			spt->CdbLength = 12;
			spt->SenseInfoLength = 18;
			spt->DataIn = SCSI_IOCTL_DATA_UNSPECIFIED;
			spt->TimeOutValue = 15;
			spt->SenseInfoOffset = sizeof(SCSI_PASS_THROUGH_DIRECT);
			if (!DeviceIoControl(hDrive, IOCTL_SCSI_PASS_THROUGH_DIRECT, spt, 62, spt, 62, &returned, NULL) &&
				!DeviceIoControl(hDrive, IOCTL_SCSI_PASS_THROUGH_DIRECT, spt, 62, spt, 62, &returned, NULL))
			{
				logTextBox->AppendText(String::Concat(S"Disable Execute Failed", S"\r\n"));
				Cursor = Cursors::Arrow;
				CloseHandle(hDrive);
				return 1;
			}
			pokeLen = 16;
		}
		Cursor = Cursors::Arrow;
		memcpy(slotData[2].image, image, 0x40000);
		CloseHandle(hDrive);
		return 0;
	}

	inline int Form1::DumpHitachiFlashRamPokePortIo(unsigned int start, unsigned int count, unsigned int size, unsigned int dotEvery)
	{
		unsigned int j;
		unsigned int dev;
		unsigned int sum;
		unsigned int i;
		unsigned int k;
		unsigned int n;
		unsigned int pokeLen;
		unsigned int index;
		unsigned int dot;
		unsigned char* dest;
		unsigned short port;
		unsigned char image[0x40000];
		unsigned char data[0x8000];
		unsigned int done;
		unsigned char modeData[8];
		unsigned char cdb[12];
		AtaContext ctx;
		unsigned char code[0x180];

		if (ioPortComboBox->Items->Count == 0)
			return 0;
		index = ioPortComboBox->SelectedIndex;
		port = channelList[index].port;
		if (channelList[index].drive == 0xA0)
			dev = 0;
		else
			dev = 0x10;
		if (hitachiRevision == 79)
			memcpy(code, hitachiRead79, 0x180);
		else if (hitachiRevision == 59)
			memcpy(code, hitachiRead59_w, 0x180);
		else if (hitachiRevision == 47)
			memcpy(code, hitachiRead47_p, 0x180);
		else if (hitachiRevision == 36)
			memcpy(code, hitachiRead36_i, 0x180);
		else if (hitachiRevision == 32)
			memcpy(code, hitachiRead32_n, 0x180);
		n = 0;
		InitAtaContext(&ctx, port, 0, 1, 10000);
		Cursor = Cursors::WaitCursor;
		pokeLen = 0x180;
		memset(cdb, 0, 12);
		cdb[0] = 0x55;                  // bare MODE SELECT(10): execute mode off
		if (AtapiNonData(cdb, 12, dev, 1, &ctx) && AtapiNonData(cdb, 12, dev, 1, &ctx))
		{
			logTextBox->AppendText(String::Concat(S"Disable Execute Failed", S"\r\n"));
			Cursor = Cursors::Arrow;
			return 1;
		}
		for (i = start; i < start + count; i++)
		{
			*(unsigned int*)(code + 2) = size;
			*(unsigned int*)(code + 11) = i * size;
			sum = 0;
			for (k = 0; k < 0x17E; k++)
				sum += code[k];
			sum = 0x10000 - (sum & 0xFFFF);
			code[0x17E] = sum & 0xFF;
			code[0x17F] = (sum & 0xFF00) >> 8;
			for (j = 0; j < pokeLen; j++)
			{
				memset(cdb, 0, 12);
				cdb[0] = 0xE7;          // E7 'HIT' CC: poke a byte to 0x80000000 + j
				cdb[1] = 'H';
				cdb[2] = 'I';
				cdb[3] = 'T';
				cdb[4] = 0xCC;
				cdb[5] = code[j];
				cdb[8] = ((j + 0x80000000) & 0xFF000000) >> 24;
				cdb[9] = ((j + 0x80000000) & 0xFF0000) >> 16;
				cdb[10] = ((j + 0x80000000) & 0xFF00) >> 8;
				cdb[11] = (j + 0x80000000) & 0xFF;
				if (AtapiNonData(cdb, 12, dev, 1, &ctx))
				{
					logTextBox->AppendText(String::Concat(S"Ram Poke Failed", S"\r\n"));
					Cursor = Cursors::Arrow;
					return 1;
				}
			}
			memset(cdb, 0, 12);
			memset(modeData, 0, 8);
			cdb[0] = 0x55;              // MODE SELECT(10): execute mode on
			cdb[1] = 0x10;
			cdb[8] = 8;
			modeData[1] = 6;
			if (AtapiDataOut(cdb, 12, dev, 0x200, modeData, &done, 8, 1, &ctx))
			{
				logTextBox->AppendText(String::Concat(S"Execute Enable Failed", S"\r\n"));
				Cursor = Cursors::Arrow;
				return 1;
			}
			memset(cdb, 0, 12);
			cdb[0] = 0x55;              // MODE SELECT(10) 'HL': run the code, read its output
			cdb[1] = 0x10;
			cdb[3] = 'H';
			cdb[4] = 'L';
			cdb[6] = 1;
			cdb[11] = 1;
			if (AtapiDataIn(cdb, 12, dev, 0x200, data, &done, size, 1, &ctx))
			{
				logTextBox->AppendText(String::Concat(S"Execute Failed", S"\r\n"));
				Cursor = Cursors::Arrow;
				return 1;
			}
			dest = image + n * size;
			memcpy(dest, data, size);
			n++;
			dot = i % dotEvery;
			if (!dot)
			{
				logTextBox->AppendText(S".");
				Application::DoEvents();
			}
			memset(cdb, 0, 12);
			memset(modeData, 0, 8);
			cdb[0] = 0x55;              // the same MODE SELECT(10) again
			cdb[1] = 0x10;
			cdb[8] = 8;
			modeData[1] = 6;
			if (AtapiDataOut(cdb, 12, dev, 0x200, modeData, &done, 8, 1, &ctx))
			{
				logTextBox->AppendText(String::Concat(S"Execute Disable Failed", S"\r\n"));
				Cursor = Cursors::Arrow;
				return 1;
			}
			pokeLen = 16;
		}
		Cursor = Cursors::Arrow;
		memcpy(slotData[2].image, image, 0x40000);
		return 0;
	}

	inline int Form1::DumpHitachiFlashModeSelectWinApi(unsigned int start, unsigned int count, unsigned int size, unsigned int dotEvery)
	{
		SCSI_PASS_THROUGH_DIRECT* spt;
		HANDLE hDrive;
		unsigned int sum;
		unsigned int i;
		unsigned int k;
		char* letter;
		unsigned int n;
		unsigned char* sense;
		unsigned int dot;
		unsigned char* dest;
		unsigned char image[0x40000];
		unsigned char data[0x8000];
		unsigned char param[16];
		DWORD returned;
		char path[7];
		unsigned char buffer[62];
		unsigned char code[0x180];

		if (driveLetterComboBox->Items->Count == 0)
		{
			hForm1Hook_cv = SetWindowsHookEx(WH_CBT, &CBTProcMain, (HINSTANCE)GetWindowLong(mainWindowHandle, GWL_HINSTANCE),
				GetCurrentThreadId());
			MessageBox::Show(S"No drive Selected", S"Warning", MessageBoxButtons::OK, MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hForm1Hook_cv);
			return 1;
		}
		if (hitachiRevision == 79)
			memcpy(code, hitachiRead79, 0x180);
		else if (hitachiRevision == 59)
			memcpy(code, hitachiRead59_w, 0x180);
		else if (hitachiRevision == 47)
			memcpy(code, hitachiRead47_p, 0x180);
		else if (hitachiRevision == 36)
			memcpy(code, hitachiRead36_i, 0x180);
		else if (hitachiRevision == 32)
			memcpy(code, hitachiRead32_n, 0x180);
		n = 0;
		spt = (SCSI_PASS_THROUGH_DIRECT*)buffer;
		sense = buffer + sizeof(SCSI_PASS_THROUGH_DIRECT);
		letter = (char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(driveLetterComboBox->Text);
		if ((*letter < 'A') | (*letter > 'z'))
			return 1;
		sprintf(path, "\\\\.\\%c:", *letter);
		hDrive = CreateFile(path, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING,
			FILE_ATTRIBUTE_NORMAL, NULL);
		if (hDrive == INVALID_HANDLE_VALUE)
			return 1;
		Cursor = Cursors::WaitCursor;
		for (i = start; i < start + count; i++)
		{
			*(unsigned int*)(code + 2) = size;
			*(unsigned int*)(code + 11) = i * size;
			sum = 0;
			for (k = 0; k < 0x17E; k++)
				sum += code[k];
			sum = 0x10000 - (sum & 0xFFFF);
			code[0x17E] = sum & 0xFF;
			code[0x17F] = (sum & 0xFF00) >> 8;
			memset(spt, 0, 62);
			spt->Cdb[0] = 0x55;         // bare MODE SELECT(10): execute mode off
			spt->Length = sizeof(SCSI_PASS_THROUGH_DIRECT);
			spt->CdbLength = 12;
			spt->SenseInfoLength = 18;
			spt->DataIn = SCSI_IOCTL_DATA_UNSPECIFIED;
			spt->TimeOutValue = 15;
			spt->SenseInfoOffset = sizeof(SCSI_PASS_THROUGH_DIRECT);
			if (!DeviceIoControl(hDrive, IOCTL_SCSI_PASS_THROUGH_DIRECT, spt, 62, spt, 62, &returned, NULL) &&
				!DeviceIoControl(hDrive, IOCTL_SCSI_PASS_THROUGH_DIRECT, spt, 62, spt, 62, &returned, NULL))
			{
				logTextBox->AppendText(String::Concat(S"Disable Execute Failed", S"\r\n"));
				Cursor = Cursors::Arrow;
				CloseHandle(hDrive);
				return 1;
			}
			memset(spt, 0, 62);
			spt->Cdb[0] = 0x55;         // MODE SELECT(10): configure the upload
			spt->Cdb[1] = 0x10;
			spt->Cdb[8] = 16;
			spt->Cdb[11] = 1;
			memset(param, 0, 16);
			param[9] = 6;
			param[10] = 'H';
			param[11] = 'L';
			param[12] = 0;
			param[13] = 0;
			param[14] = 1;
			param[15] = 0x80;
			spt->Length = sizeof(SCSI_PASS_THROUGH_DIRECT);
			spt->CdbLength = 12;
			spt->SenseInfoLength = 18;
			spt->DataIn = SCSI_IOCTL_DATA_OUT;
			spt->DataTransferLength = 16;
			spt->TimeOutValue = 15;
			spt->DataBuffer = param;
			spt->SenseInfoOffset = sizeof(SCSI_PASS_THROUGH_DIRECT);
			if (!DeviceIoControl(hDrive, IOCTL_SCSI_PASS_THROUGH_DIRECT, spt, 62, spt, 62, &returned, NULL) ||
				(sense[2] & 0x0F))
			{
				logTextBox->AppendText(String::Concat(S"Configure Upload Failed", S"\r\n"));
				Cursor = Cursors::Arrow;
				CloseHandle(hDrive);
				return 1;
			}
			memset(spt, 0, 62);
			memset(uploadBufScsi_j, 0, 0x188);
			spt->Cdb[0] = 0x55;         // MODE SELECT(10) 'HL' + the routine: upload it
			spt->Cdb[1] = 0x10;
			spt->Cdb[7] = 1;
			spt->Cdb[8] = 0x88;
			spt->Cdb[11] = 1;
			memset(uploadBufScsi_j, 0, 0x188);
			uploadBufScsi_j[4] = 'H';
			uploadBufScsi_j[5] = 'L';
			memcpy(uploadBufScsi_j + 8, code, 0x180);
			spt->Length = sizeof(SCSI_PASS_THROUGH_DIRECT);
			spt->CdbLength = 12;
			spt->SenseInfoLength = 18;
			spt->DataIn = SCSI_IOCTL_DATA_OUT;
			spt->DataTransferLength = 0x188;
			spt->TimeOutValue = 15;
			spt->DataBuffer = uploadBufScsi_j;
			spt->SenseInfoOffset = sizeof(SCSI_PASS_THROUGH_DIRECT);
			if (!DeviceIoControl(hDrive, IOCTL_SCSI_PASS_THROUGH_DIRECT, spt, 62, spt, 62, &returned, NULL) ||
				(sense[2] & 0x0F))
			{
				logTextBox->AppendText(String::Concat(S"Upload buffer failed", S"\r\n"));
				CloseHandle(hDrive);
				Cursor = Cursors::Arrow;
				return 1;
			}
			memset(data, 0, 0x8000);
			memset(spt, 0, 62);
			spt->Cdb[0] = 0x55;         // MODE SELECT(10) 'HL': run the code, read its output
			spt->Cdb[1] = 0x10;
			spt->Cdb[3] = 'H';
			spt->Cdb[4] = 'L';
			spt->Cdb[6] = 1;
			spt->Cdb[11] = 1;
			spt->Length = sizeof(SCSI_PASS_THROUGH_DIRECT);
			spt->CdbLength = 12;
			spt->SenseInfoLength = 18;
			spt->DataIn = SCSI_IOCTL_DATA_IN;
			spt->DataTransferLength = size;
			spt->TimeOutValue = 15;
			spt->DataBuffer = data;
			spt->SenseInfoOffset = sizeof(SCSI_PASS_THROUGH_DIRECT);
			if (!DeviceIoControl(hDrive, IOCTL_SCSI_PASS_THROUGH_DIRECT, spt, 62, spt, 62, &returned, NULL))
			{
				logTextBox->AppendText(String::Concat(S"Ram Execute Failed", S"\r\n"));
				Cursor = Cursors::Arrow;
				CloseHandle(hDrive);
				return 1;
			}
			dest = image + n * size;
			memcpy(dest, data, size);
			n++;
			dot = i % dotEvery;
			if (!dot)
			{
				logTextBox->AppendText(S".");
				Application::DoEvents();
			}
		}
		Cursor = Cursors::Arrow;
		memcpy(slotData[2].image, image, 0x40000);
		CloseHandle(hDrive);
		return 0;
	}

	inline int Form1::DumpHitachiFlashModeSelectPortIo(unsigned int start, unsigned int count, unsigned int size, unsigned int dotEvery)
	{
		unsigned int sum;
		unsigned int dev;
		unsigned int i;
		unsigned int k;
		unsigned int n;
		unsigned int index;
		unsigned int dot;
		unsigned char* dest;
		unsigned short port;
		unsigned int total = size * count;
		unsigned char image[0x40000];
		unsigned char data[0x8000];
		unsigned int done;
		unsigned char param[22];
		unsigned char cdb[12];
		AtaContext ctx;
		unsigned char code[0x180];

		if (ioPortComboBox->Items->Count == 0)
			return 0;
		index = ioPortComboBox->SelectedIndex;
		port = channelList[index].port;
		if (channelList[index].drive == 0xA0)
			dev = 0;
		else
			dev = 0x10;
		if (hitachiRevision == 79)
			memcpy(code, hitachiRead79, 0x180);
		else if (hitachiRevision == 59)
			memcpy(code, hitachiRead59_w, 0x180);
		else if (hitachiRevision == 47)
			memcpy(code, hitachiRead47_p, 0x180);
		else if (hitachiRevision == 36)
			memcpy(code, hitachiRead36_i, 0x180);
		else if (hitachiRevision == 32)
			memcpy(code, hitachiRead32_n, 0x180);
		n = 0;
		InitAtaContext(&ctx, port, 0, 1, 10000);
		Cursor = Cursors::WaitCursor;
		for (i = start; i < start + count; i++)
		{
			*(unsigned int*)(code + 2) = size;
			*(unsigned int*)(code + 11) = i * size;
			sum = 0;
			for (k = 0; k < 0x17E; k++)
				sum += code[k];
			sum = 0x10000 - (sum & 0xFFFF);
			code[0x17E] = sum & 0xFF;
			code[0x17F] = (sum & 0xFF00) >> 8;
			memset(cdb, 0, 12);
			cdb[0] = 0x55;              // bare MODE SELECT(10): execute mode off
			if (AtapiNonData(cdb, 12, dev, 1, &ctx) && AtapiNonData(cdb, 12, dev, 1, &ctx))
			{
				logTextBox->AppendText(String::Concat(S"Disable Execute Failed", S"\r\n"));
				Cursor = Cursors::Arrow;
				return 1;
			}
			memset(cdb, 0, 12);
			cdb[0] = 0x55;              // MODE SELECT(10): configure the upload
			cdb[1] = 0x10;
			cdb[8] = 16;
			cdb[11] = 1;
			memset(param, 0, 22);
			param[9] = 6;
			param[10] = 'H';
			param[11] = 'L';
			param[12] = 0;
			param[13] = 0;
			param[14] = 1;
			param[15] = 0x80;
			if (AtapiDataOut(cdb, 12, dev, 0x200, param, &done, 16, 1, &ctx))
			{
				logTextBox->AppendText(String::Concat(S"Configure Upload Failed", S"\r\n"));
				Cursor = Cursors::Arrow;
				return 1;
			}
			memset(cdb, 0, 12);
			cdb[0] = 0x55;              // MODE SELECT(10) 'HL' + the routine: upload it
			cdb[1] = 0x10;
			cdb[7] = 1;
			cdb[8] = 0x88;
			cdb[11] = 1;
			memset(uploadBufAta_g, 0, 0x188);
			uploadBufAta_g[4] = 'H';
			uploadBufAta_g[5] = 'L';
			memcpy(uploadBufAta_g + 8, code, 0x180);
			if (AtapiDataOut(cdb, 12, dev, 0x200, uploadBufAta_g, &done, 0x188, 1, &ctx))
			{
				logTextBox->AppendText(String::Concat(S"Upload buffer failed", S"\r\n"));
				Cursor = Cursors::Arrow;
				return 1;
			}
			memset(cdb, 0, 12);
			cdb[0] = 0x55;              // MODE SELECT(10) 'HL': run the code, read its output
			cdb[1] = 0x10;
			cdb[3] = 'H';
			cdb[4] = 'L';
			cdb[6] = 1;
			cdb[11] = 1;
			if (AtapiDataIn(cdb, 12, dev, 0x200, data, &done, size, 1, &ctx))
			{
				logTextBox->AppendText(String::Concat(S"Execute Failed", S"\r\n"));
				Cursor = Cursors::Arrow;
				return 1;
			}
			dest = image + n * size;
			memcpy(dest, data, size);
			n++;
			dot = i % dotEvery;
			if (!dot)
			{
				logTextBox->AppendText(S".");
				Application::DoEvents();
			}
		}
		Cursor = Cursors::Arrow;
		memcpy(slotData[2].image, image, total);
		return 0;
	}

	inline int Form1::FlashHitachiSector(unsigned char* image, unsigned int addr, unsigned int len)
	{
		if (hitachiTransferMethod == 1 && hitachiAccessMethod == 0)
		{
			if (FlashHitachiSectorRamUploadWinApi(image, addr, len))
				return 1;
		}
		else if (hitachiTransferMethod == 2 && hitachiAccessMethod == 0)
		{
			if (FlashHitachiSectorRamPokeWinApi(image, addr, len))
				return 1;
		}
		else if (hitachiTransferMethod == 3 && hitachiAccessMethod == 0)
		{
			if (FlashHitachiSectorModeSelectWinApi(image, addr, len))
				return 1;
		}
		else if (hitachiTransferMethod == 1 && hitachiAccessMethod == 1)
		{
			if (FlashHitachiSectorRamUploadPortIo(image, addr, len))
				return 1;
		}
		else if (hitachiTransferMethod == 2 && hitachiAccessMethod == 1)
		{
			if (FlashHitachiSectorRamPokePortIo(image, addr, len))
				return 1;
		}
		else if (hitachiTransferMethod == 3 && hitachiAccessMethod == 1)
		{
			if (FlashHitachiSectorModeSelectPortIo(image, addr, len))
				return 1;
		}
		else
			return 1;
		return 0;
	}

	inline int Form1::FlashHitachiSectorRamUploadWinApi(unsigned char* image, unsigned int addr, unsigned int len)
	{
		SCSI_PASS_THROUGH_DIRECT* spt;
		unsigned int total;
		unsigned char* buf;
		unsigned int i;
		HANDLE hDrive;
		unsigned int sum;
		unsigned char* p;
		char* letter;
		String* drive;
		unsigned char* src;
		unsigned char* sense;
		DWORD returned;
		unsigned char addrBytes[4];
		char path[7];
		unsigned char buffer[62];
		unsigned short test = 0xFF;

		if (driveLetterComboBox->Items->Count == 0)
		{
			MessageBox::Show(S"No drive Selected", S"Warning", MessageBoxButtons::OK, MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hForm1Hook_cv);     // JungleFlasher never set the hook here
			return 1;
		}
		spt = (SCSI_PASS_THROUGH_DIRECT*)buffer;
		sense = buffer + sizeof(SCSI_PASS_THROUGH_DIRECT);
		drive = driveLetterComboBox->Text->Substring(0, 1);
		letter = (char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(driveLetterComboBox->Text);
		if ((*letter < 'A') | (*letter > 'z'))
			return 1;
		sprintf(path, "\\\\.\\%c:", *letter);
		hDrive = CreateFile(path, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING,
			FILE_ATTRIBUTE_NORMAL, NULL);
		if (hDrive == INVALID_HANDLE_VALUE)
		{
			logTextBox->AppendText(String::Concat(S"Failed to open drive ", drive, S"\r\n"));
			return 1;
		}
		addrBytes[3] = addr & 0xFF;
		addrBytes[2] = (addr & 0xFF00) >> 8;
		addrBytes[1] = (addr & 0xFF0000) >> 16;
		addrBytes[0] = (addr & 0xFF000000) >> 24;
		FormatHexString(addrBytes, 4, 0);
		logTextBox->AppendText(String::Concat(S"Flashing Sector", S" ", formattedText, S"\r\n"));
		total = len + 0x888;            // header, two code blocks, the sector and a checksum, rounded up to 4
		if (total & 3)
			total = total + (4 - (total & 3));
		buf = (unsigned char*)malloc(total);
		if (!buf)
		{
			CloseHandle(hDrive);
			return 1;
		}
		memset(buf, 0, total);
		if (*(unsigned char*)&test == 0)    // a big-endian host: swap addr and len (never true on x86)
		{
			i = addr;
			((unsigned char*)&addr)[0] = ((unsigned char*)&i)[3];
			((unsigned char*)&addr)[1] = ((unsigned char*)&i)[2];
			((unsigned char*)&addr)[2] = ((unsigned char*)&i)[1];
			((unsigned char*)&addr)[3] = ((unsigned char*)&i)[0];
			((unsigned char*)&i)[0] = ((unsigned char*)&len)[3];
			((unsigned char*)&i)[1] = ((unsigned char*)&len)[2];
			((unsigned char*)&i)[2] = ((unsigned char*)&len)[1];
			((unsigned char*)&i)[3] = ((unsigned char*)&len)[0];
		}
		else
			i = len;
		*(unsigned int*)(hitachiFlashHeader_v + 8) = addr;
		*(unsigned int*)(hitachiFlashHeader_v + 30) = addr;
		*(unsigned int*)(hitachiFlashHeader_v + 48) = i;
		if (hitachiRevision == 79)
			hitachiFlashHeader_v[64] = 0xF1;
		else if (hitachiRevision == 59)
			hitachiFlashHeader_v[64] = 0xDD;
		else if (hitachiRevision == 47)
			hitachiFlashHeader_v[64] = 0xD9;
		else if (hitachiRevision == 36)
			hitachiFlashHeader_v[64] = 0xD1;
		else if (hitachiRevision == 32)
			hitachiFlashHeader_v[64] = 0xD5;
		memcpy(buf, hitachiFlashHeader_v, 74);
		p = buf + 74;
		memcpy(p, hitachiFlashCode1_y, 0x470);
		p = buf + 0x4BA;
		memcpy(p, hitachiFlashCode2_ei, 0x3CC);
		p = buf + 0x886;
		src = image + (addr - 0x90000000);
		memcpy(p, src, len);
		sum = 0;
		for (i = 0; i < total - 2; i++)
			sum += buf[i];
		sum = 0x10000 - (sum & 0xFFFF);
		buf[total - 2] = sum & 0xFF;
		buf[total - 1] = (sum & 0xFF00) >> 8;
		memset(spt, 0, 62);
		spt->Cdb[0] = 0xE7;             // E7 'HIT' 3B 06: upload to RAM
		spt->Cdb[1] = 'H';
		spt->Cdb[2] = 'I';
		spt->Cdb[3] = 'T';
		spt->Cdb[4] = 0x3B;
		spt->Cdb[5] = 6;
		spt->Cdb[10] = (total & 0xFF00) >> 8;
		spt->Cdb[11] = total & 0xFF;
		spt->Length = sizeof(SCSI_PASS_THROUGH_DIRECT);
		spt->CdbLength = 12;
		spt->SenseInfoLength = 18;
		spt->DataIn = SCSI_IOCTL_DATA_OUT;
		spt->DataTransferLength = total;
		spt->TimeOutValue = 15;
		spt->DataBuffer = buf;
		spt->SenseInfoOffset = sizeof(SCSI_PASS_THROUGH_DIRECT);
		if (!DeviceIoControl(hDrive, IOCTL_SCSI_PASS_THROUGH_DIRECT, spt, 62, spt, 62, &returned, NULL))
		{
			logTextBox->AppendText(String::Concat(S"\r\n", S"Sector Upload Failed", S"\r\n"));
			CloseHandle(hDrive);
			return 1;
		}
		memset(spt, 0, 62);
		spt->Cdb[0] = 0xE7;             // E7 'HIT' 3B 07: execute it
		spt->Cdb[1] = 'H';
		spt->Cdb[2] = 'I';
		spt->Cdb[3] = 'T';
		spt->Cdb[4] = 0x3B;
		spt->Cdb[5] = 7;
		spt->Cdb[11] = 1;
		spt->Length = sizeof(SCSI_PASS_THROUGH_DIRECT);
		spt->CdbLength = 12;
		spt->SenseInfoLength = 18;
		spt->DataIn = SCSI_IOCTL_DATA_UNSPECIFIED;
		spt->TimeOutValue = 15;
		spt->SenseInfoOffset = sizeof(SCSI_PASS_THROUGH_DIRECT);
		if (!DeviceIoControl(hDrive, IOCTL_SCSI_PASS_THROUGH, spt, 62, spt, 62, &returned, NULL) ||
			(sense[2] & 0x0F))
		{
			logTextBox->AppendText(String::Concat(S"Flash Code Execute Failed!", S"\r\n"));
			CloseHandle(hDrive);
			return 1;
		}
		CloseHandle(hDrive);
		free(buf);
		return 0;
	}

	inline int Form1::FlashHitachiSectorRamUploadPortIo(unsigned char* image, unsigned int addr, unsigned int len)
	{
		unsigned char* buf;
		unsigned int total;
		unsigned int i;
		unsigned int sum;
		unsigned char* p;
		unsigned int dev;
		unsigned int index;
		unsigned char* src;
		unsigned short port;
		unsigned int done;
		unsigned char cdb[12];
		AtaContext ctx;
		unsigned char addrBytes[4];
		unsigned short test = 0xFF;

		if (ioPortComboBox->Items->Count == 0)
			return 0;
		index = ioPortComboBox->SelectedIndex;
		port = channelList[index].port;
		if (channelList[index].drive == 0xA0)
			dev = 0;
		else
			dev = 0x10;
		addrBytes[3] = addr & 0xFF;
		addrBytes[2] = (addr & 0xFF00) >> 8;
		addrBytes[1] = (addr & 0xFF0000) >> 16;
		addrBytes[0] = (addr & 0xFF000000) >> 24;
		FormatHexString(addrBytes, 4, 0);
		logTextBox->AppendText(String::Concat(S"Flashing Sector", S" ", formattedText, S"\r\n"));
		total = len + 0x888;            // header, two code blocks, the sector and a checksum, rounded up to 4
		if (total & 3)
			total = total + (4 - (total & 3));
		buf = (unsigned char*)malloc(total);
		if (!buf)
			return 1;
		memset(buf, 0, total);
		if (*(unsigned char*)&test == 0)    // a big-endian host: swap addr and len (never true on x86)
		{
			i = addr;
			((unsigned char*)&addr)[0] = ((unsigned char*)&i)[3];
			((unsigned char*)&addr)[1] = ((unsigned char*)&i)[2];
			((unsigned char*)&addr)[2] = ((unsigned char*)&i)[1];
			((unsigned char*)&addr)[3] = ((unsigned char*)&i)[0];
			((unsigned char*)&i)[0] = ((unsigned char*)&len)[3];
			((unsigned char*)&i)[1] = ((unsigned char*)&len)[2];
			((unsigned char*)&i)[2] = ((unsigned char*)&len)[1];
			((unsigned char*)&i)[3] = ((unsigned char*)&len)[0];
		}
		else
			i = len;
		*(unsigned int*)(hitachiFlashHeader_v + 8) = addr;
		*(unsigned int*)(hitachiFlashHeader_v + 30) = addr;
		*(unsigned int*)(hitachiFlashHeader_v + 48) = i;
		if (hitachiRevision == 79)
			hitachiFlashHeader_v[64] = 0xF1;
		else if (hitachiRevision == 59)
			hitachiFlashHeader_v[64] = 0xDD;
		else if (hitachiRevision == 47)
			hitachiFlashHeader_v[64] = 0xD9;
		else if (hitachiRevision == 36)
			hitachiFlashHeader_v[64] = 0xD1;
		else if (hitachiRevision == 32)
			hitachiFlashHeader_v[64] = 0xD5;
		memcpy(buf, hitachiFlashHeader_v, 74);
		p = buf + 74;
		memcpy(p, hitachiFlashCode1_y, 0x470);
		p = buf + 0x4BA;
		memcpy(p, hitachiFlashCode2_ei, 0x3CC);
		p = buf + 0x886;
		src = image + (addr - 0x90000000);
		memcpy(p, src, len);
		sum = 0;
		for (i = 0; i < total - 2; i++)
			sum += buf[i];
		sum = 0x10000 - (sum & 0xFFFF);
		buf[total - 2] = sum & 0xFF;
		buf[total - 1] = (sum & 0xFF00) >> 8;
		Cursor = Cursors::WaitCursor;
		InitAtaContext(&ctx, port, 0, 1, 10000);
		memset(cdb, 0, 12);
		cdb[0] = 0xE7;                  // E7 'HIT' 3B 06: upload to RAM
		cdb[1] = 'H';
		cdb[2] = 'I';
		cdb[3] = 'T';
		cdb[4] = 0x3B;
		cdb[5] = 6;
		cdb[10] = (total & 0xFF00) >> 8;
		cdb[11] = total & 0xFF;
		if (AtapiDataOut(cdb, 12, dev, 0x200, buf, &done, total, 1, &ctx))
		{
			logTextBox->AppendText(String::Concat(S"Ram Upload Dump Failed", S"\r\n"));
			Cursor = Cursors::Arrow;
			return 1;
		}
		memset(cdb, 0, 12);
		cdb[0] = 0xE7;                  // E7 'HIT' 3B 07: execute it
		cdb[1] = 'H';
		cdb[2] = 'I';
		cdb[3] = 'T';
		cdb[4] = 0x3B;
		cdb[5] = 7;
		cdb[11] = 1;
		if (AtapiNonData(cdb, 12, dev, 1, &ctx))
		{
			logTextBox->AppendText(String::Concat(S"Flash Code Execute Failed!", S"\r\n"));
			Cursor = Cursors::Arrow;
			free(buf);
			return 1;
		}
		Cursor = Cursors::Arrow;
		free(buf);
		return 0;
	}

	inline int Form1::FlashHitachiSectorRamPokeWinApi(unsigned char* image, unsigned int addr, unsigned int len)
	{
		SCSI_PASS_THROUGH_DIRECT* spt;
		unsigned char* buf;
		unsigned int total;
		unsigned int j;
		HANDLE hDrive;
		unsigned int i;
		unsigned int sum;
		unsigned char* p;
		char* letter;
		String* drive;
		unsigned int dot;
		unsigned char* src;
		unsigned char modeData[8];
		DWORD returned;
		unsigned char addrBytes[4];
		char path[7];
		unsigned char* sense;
		unsigned char buffer[62];
		unsigned short test = 0xFF;

		if (driveLetterComboBox->Items->Count == 0)
		{
			hForm1Hook_cv = SetWindowsHookEx(WH_CBT, &CBTProcMain, (HINSTANCE)GetWindowLong(mainWindowHandle, GWL_HINSTANCE),
				GetCurrentThreadId());
			MessageBox::Show(S"No drive Selected", S"Warning", MessageBoxButtons::OK, MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hForm1Hook_cv);
			return 1;
		}
		spt = (SCSI_PASS_THROUGH_DIRECT*)buffer;
		sense = buffer + sizeof(SCSI_PASS_THROUGH_DIRECT);
		drive = driveLetterComboBox->Text->Substring(0, 1);
		letter = (char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(driveLetterComboBox->Text);
		if ((*letter < 'A') | (*letter > 'z'))
			return 1;
		sprintf(path, "\\\\.\\%c:", *letter);
		hDrive = CreateFile(path, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING,
			FILE_ATTRIBUTE_NORMAL, NULL);
		if (hDrive == INVALID_HANDLE_VALUE)
		{
			logTextBox->AppendText(String::Concat(S"Failed to open drive ", drive, S"\r\n"));
			return 1;
		}
		Cursor = Cursors::WaitCursor;
		addrBytes[3] = addr & 0xFF;
		addrBytes[2] = (addr & 0xFF00) >> 8;
		addrBytes[1] = (addr & 0xFF0000) >> 16;
		addrBytes[0] = (addr & 0xFF000000) >> 24;
		FormatHexString(addrBytes, 4, 0);
		logTextBox->AppendText(String::Concat(S"Flashing Sector", S" ", formattedText, S"\r\n"));
		total = len + 0x888;            // header, two code blocks, the sector and a checksum, rounded up to 4
		if (total & 3)
			total = total + (4 - (total & 3));
		buf = (unsigned char*)malloc(total);
		if (!buf)
		{
			logTextBox->AppendText(String::Concat(S"Malloc failed!", S"\r\n"));
			CloseHandle(hDrive);
			Cursor = Cursors::Arrow;
			return 1;
		}
		memset(buf, 0, total);
		if (*(unsigned char*)&test == 0)    // a big-endian host: swap addr and len (never true on x86)
		{
			i = addr;
			((unsigned char*)&addr)[0] = ((unsigned char*)&i)[3];
			((unsigned char*)&addr)[1] = ((unsigned char*)&i)[2];
			((unsigned char*)&addr)[2] = ((unsigned char*)&i)[1];
			((unsigned char*)&addr)[3] = ((unsigned char*)&i)[0];
			((unsigned char*)&i)[0] = ((unsigned char*)&len)[3];
			((unsigned char*)&i)[1] = ((unsigned char*)&len)[2];
			((unsigned char*)&i)[2] = ((unsigned char*)&len)[1];
			((unsigned char*)&i)[3] = ((unsigned char*)&len)[0];
		}
		else
			i = len;
		*(unsigned int*)(hitachiFlashHeader_v + 8) = addr;
		*(unsigned int*)(hitachiFlashHeader_v + 30) = addr;
		*(unsigned int*)(hitachiFlashHeader_v + 48) = i;
		if (hitachiRevision == 79)
			hitachiFlashHeader_v[64] = 0xF1;
		else if (hitachiRevision == 59)
			hitachiFlashHeader_v[64] = 0xDD;
		else if (hitachiRevision == 47)
			hitachiFlashHeader_v[64] = 0xD9;
		else if (hitachiRevision == 36)
			hitachiFlashHeader_v[64] = 0xD1;
		else if (hitachiRevision == 32)
			hitachiFlashHeader_v[64] = 0xD5;
		memcpy(buf, hitachiFlashHeader_v, 74);
		p = buf + 74;
		memcpy(p, hitachiFlashCode1_y, 0x470);
		p = buf + 0x4BA;
		memcpy(p, hitachiFlashCode2_ei, 0x3CC);
		p = buf + 0x886;
		src = image + (addr - 0x90000000);
		memcpy(p, src, len);
		sum = 0;
		for (i = 0; i < total - 2; i++)
			sum += buf[i];
		sum = 0x10000 - (sum & 0xFFFF);
		buf[total - 2] = sum & 0xFF;
		buf[total - 1] = (sum & 0xFF00) >> 8;
		for (j = 0; j < total; j++)
		{
			memset(spt, 0, 62);
			spt->Cdb[0] = 0xE7;         // E7 'HIT' CC: poke a byte to 0x80000000 + j
			spt->Cdb[1] = 'H';
			spt->Cdb[2] = 'I';
			spt->Cdb[3] = 'T';
			spt->Cdb[4] = 0xCC;
			spt->Cdb[5] = buf[j];
			spt->Cdb[8] = ((j + 0x80000000) & 0xFF000000) >> 24;
			spt->Cdb[9] = ((j + 0x80000000) & 0xFF0000) >> 16;
			spt->Cdb[10] = ((j + 0x80000000) & 0xFF00) >> 8;
			spt->Cdb[11] = (j + 0x80000000) & 0xFF;
			spt->Length = sizeof(SCSI_PASS_THROUGH_DIRECT);
			spt->CdbLength = 12;
			spt->SenseInfoLength = 18;
			spt->DataIn = SCSI_IOCTL_DATA_UNSPECIFIED;
			spt->TimeOutValue = 15;
			spt->SenseInfoOffset = sizeof(SCSI_PASS_THROUGH_DIRECT);
			if (!DeviceIoControl(hDrive, IOCTL_SCSI_PASS_THROUGH_DIRECT, spt, 62, spt, 62, &returned, NULL))
			{
				logTextBox->AppendText(String::Concat(S"Ram Poke Upload Failed", S"\r\n"));
				CloseHandle(hDrive);
				Cursor = Cursors::Arrow;
				free(buf);
				return 1;
			}
			dot = j % 0x100;
			if (!dot)
			{
				logTextBox->AppendText(S".");
				Application::DoEvents();
			}
		}
		memset(spt, 0, 62);
		spt->Cdb[0] = 0x55;             // MODE SELECT(10): execute mode on
		spt->Cdb[1] = 0x10;
		spt->Cdb[8] = 8;
		memset(modeData, 0, 8);
		modeData[1] = 6;
		spt->Length = sizeof(SCSI_PASS_THROUGH_DIRECT);
		spt->CdbLength = 12;
		spt->SenseInfoLength = 18;
		spt->DataIn = SCSI_IOCTL_DATA_OUT;
		spt->DataTransferLength = 8;
		spt->TimeOutValue = 15;
		spt->DataBuffer = modeData;
		spt->SenseInfoOffset = sizeof(SCSI_PASS_THROUGH_DIRECT);
		if (!DeviceIoControl(hDrive, IOCTL_SCSI_PASS_THROUGH_DIRECT, spt, 62, spt, 62, &returned, NULL))
		{
			logTextBox->AppendText(String::Concat(S"Set (59E) bit 3 via Mode Select(10) failed", S"\r\n"));
			CloseHandle(hDrive);
			Cursor = Cursors::Arrow;
			free(buf);
			return 1;
		}
		memset(spt, 0, 62);
		spt->Cdb[0] = 0x55;             // MODE SELECT(10) 'HL': run the code
		spt->Cdb[1] = 0x10;
		spt->Cdb[3] = 'H';
		spt->Cdb[4] = 'L';
		spt->Cdb[6] = 1;
		spt->Cdb[11] = 1;
		spt->Length = sizeof(SCSI_PASS_THROUGH_DIRECT);
		spt->CdbLength = 12;
		spt->SenseInfoLength = 18;
		spt->DataIn = SCSI_IOCTL_DATA_UNSPECIFIED;
		spt->TimeOutValue = 15;
		spt->SenseInfoOffset = sizeof(SCSI_PASS_THROUGH_DIRECT);
		if (!DeviceIoControl(hDrive, IOCTL_SCSI_PASS_THROUGH_DIRECT, spt, 62, spt, 62, &returned, NULL))
		{
			logTextBox->AppendText(String::Concat(S"Flash Code Execute Failed!", S"\r\n"));
			CloseHandle(hDrive);
			Cursor = Cursors::Arrow;
			free(buf);
			return 1;
		}
		CloseHandle(hDrive);
		Cursor = Cursors::Arrow;
		free(buf);
		return 0;
	}

	inline int Form1::FlashHitachiSectorRamPokePortIo(unsigned char* image, unsigned int addr, unsigned int len)
	{
		unsigned char* buf;
		unsigned int total;
		unsigned int j;
		unsigned int i;
		unsigned int sum;
		unsigned int dev;
		unsigned char* p;
		unsigned int index;
		unsigned int dot;
		unsigned char* src;
		unsigned short port;
		unsigned int done;
		unsigned char modeData[8];
		unsigned char cdb[12];
		AtaContext ctx;
		unsigned char addrBytes[4];
		unsigned short test = 0xFF;

		if (ioPortComboBox->Items->Count == 0)
			return 0;
		index = ioPortComboBox->SelectedIndex;
		port = channelList[index].port;
		if (channelList[index].drive == 0xA0)
			dev = 0;
		else
			dev = 0x10;
		addrBytes[3] = addr & 0xFF;
		addrBytes[2] = (addr & 0xFF00) >> 8;
		addrBytes[1] = (addr & 0xFF0000) >> 16;
		addrBytes[0] = (addr & 0xFF000000) >> 24;
		FormatHexString(addrBytes, 4, 0);
		logTextBox->AppendText(String::Concat(S"Flashing Sector", S" ", formattedText, S"\r\n"));
		total = len + 0x888;            // header, two code blocks, the sector and a checksum, rounded up to 4
		if (total & 3)
			total = total + (4 - (total & 3));
		buf = (unsigned char*)malloc(total);
		if (!buf)
			return 1;
		memset(buf, 0, total);
		if (*(unsigned char*)&test == 0)    // a big-endian host: swap addr and len (never true on x86)
		{
			i = addr;
			((unsigned char*)&addr)[0] = ((unsigned char*)&i)[3];
			((unsigned char*)&addr)[1] = ((unsigned char*)&i)[2];
			((unsigned char*)&addr)[2] = ((unsigned char*)&i)[1];
			((unsigned char*)&addr)[3] = ((unsigned char*)&i)[0];
			((unsigned char*)&i)[0] = ((unsigned char*)&len)[3];
			((unsigned char*)&i)[1] = ((unsigned char*)&len)[2];
			((unsigned char*)&i)[2] = ((unsigned char*)&len)[1];
			((unsigned char*)&i)[3] = ((unsigned char*)&len)[0];
		}
		else
			i = len;
		*(unsigned int*)(hitachiFlashHeader_v + 8) = addr;
		*(unsigned int*)(hitachiFlashHeader_v + 30) = addr;
		*(unsigned int*)(hitachiFlashHeader_v + 48) = i;
		if (hitachiRevision == 79)
			hitachiFlashHeader_v[64] = 0xF1;
		else if (hitachiRevision == 59)
			hitachiFlashHeader_v[64] = 0xDD;
		else if (hitachiRevision == 47)
			hitachiFlashHeader_v[64] = 0xD9;
		else if (hitachiRevision == 36)
			hitachiFlashHeader_v[64] = 0xD1;
		else if (hitachiRevision == 32)
			hitachiFlashHeader_v[64] = 0xD5;
		memcpy(buf, hitachiFlashHeader_v, 74);
		p = buf + 74;
		memcpy(p, hitachiFlashCode1_y, 0x470);
		p = buf + 0x4BA;
		memcpy(p, hitachiFlashCode2_ei, 0x3CC);
		p = buf + 0x886;
		src = image + (addr - 0x90000000);
		memcpy(p, src, len);
		sum = 0;
		for (i = 0; i < total - 2; i++)
			sum += buf[i];
		sum = 0x10000 - (sum & 0xFFFF);
		buf[total - 2] = sum & 0xFF;
		buf[total - 1] = (sum & 0xFF00) >> 8;
		Cursor = Cursors::WaitCursor;
		InitAtaContext(&ctx, port, 0, 1, 10000);
		memset(cdb, 0, 12);
		cdb[0] = 0x55;                  // bare MODE SELECT(10): execute mode off
		if (AtapiNonData(cdb, 12, dev, 1, &ctx) && AtapiNonData(cdb, 12, dev, 1, &ctx))
		{
			logTextBox->AppendText(String::Concat(S"Disable Execute Failed", S"\r\n"));
			Cursor = Cursors::Arrow;
			return 1;
		}
		for (j = 0; j < total; j++)
		{
			memset(cdb, 0, 12);
			cdb[0] = 0xE7;              // E7 'HIT' CC: poke a byte to 0x80000000 + j
			cdb[1] = 'H';
			cdb[2] = 'I';
			cdb[3] = 'T';
			cdb[4] = 0xCC;
			cdb[5] = buf[j];
			cdb[8] = ((j + 0x80000000) & 0xFF000000) >> 24;
			cdb[9] = ((j + 0x80000000) & 0xFF0000) >> 16;
			cdb[10] = ((j + 0x80000000) & 0xFF00) >> 8;
			cdb[11] = (j + 0x80000000) & 0xFF;
			if (AtapiNonData(cdb, 12, dev, 1, &ctx))
			{
				logTextBox->AppendText(String::Concat(S"Ram Poke Failed", S"\r\n"));
				Cursor = Cursors::Arrow;
				return 1;
			}
			dot = j % 0x100;
			if (!dot)
			{
				logTextBox->AppendText(S".");
				Application::DoEvents();
			}
		}
		memset(cdb, 0, 12);
		memset(modeData, 0, 8);
		cdb[0] = 0x55;                  // MODE SELECT(10): execute mode on
		cdb[1] = 0x10;
		cdb[8] = 8;
		modeData[1] = 6;
		if (AtapiDataOut(cdb, 12, dev, 0x200, modeData, &done, 8, 1, &ctx))
		{
			logTextBox->AppendText(String::Concat(S"Execute Enable Failed", S"\r\n"));
			Cursor = Cursors::Arrow;
			return 1;
		}
		memset(cdb, 0, 12);
		cdb[0] = 0x55;                  // MODE SELECT(10) 'HL': run the code
		cdb[1] = 0x10;
		cdb[3] = 'H';
		cdb[4] = 'L';
		cdb[6] = 1;
		cdb[11] = 1;
		if (AtapiNonData(cdb, 12, dev, 1, &ctx))
		{
			logTextBox->AppendText(String::Concat(S"Execute Failed..", S"\r\n"));
			Cursor = Cursors::Arrow;
			return 1;
		}
		free(buf);
		Cursor = Cursors::Arrow;
		return 0;
	}

	inline int Form1::FlashHitachiSectorModeSelectWinApi(unsigned char* image, unsigned int addr, unsigned int len)
	{
		SCSI_PASS_THROUGH_DIRECT* spt;
		unsigned int total;
		unsigned char* buf;
		unsigned int i;
		HANDLE hDrive;
		unsigned int sum;
		unsigned int chunk;
		unsigned char* p;
		unsigned int chunks;
		char* letter;
		unsigned char* sense;
		String* drive;
		unsigned char* src;
		unsigned char param[16];
		DWORD returned;
		unsigned char addrBytes[4];
		char path[7];
		unsigned char buffer[62];
		unsigned short test = 0xFF;

		if (driveLetterComboBox->Items->Count == 0)
		{
			hForm1Hook_cv = SetWindowsHookEx(WH_CBT, &CBTProcMain, (HINSTANCE)GetWindowLong(mainWindowHandle, GWL_HINSTANCE),
				GetCurrentThreadId());
			MessageBox::Show(S"No drive Selected", S"Warning", MessageBoxButtons::OK, MessageBoxIcon::Hand);
			UnhookWindowsHookEx(hForm1Hook_cv);
			return 1;
		}
		spt = (SCSI_PASS_THROUGH_DIRECT*)buffer;
		sense = buffer + sizeof(SCSI_PASS_THROUGH_DIRECT);
		drive = driveLetterComboBox->Text->Substring(0, 1);
		letter = (char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(driveLetterComboBox->Text);
		if ((*letter < 'A') | (*letter > 'z'))
			return 1;
		sprintf(path, "\\\\.\\%c:", *letter);
		hDrive = CreateFile(path, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING,
			FILE_ATTRIBUTE_NORMAL, NULL);
		if (hDrive == INVALID_HANDLE_VALUE)
		{
			logTextBox->AppendText(String::Concat(S"Failed to open drive ", drive, S"\r\n"));
			return 1;
		}
		Cursor = Cursors::WaitCursor;
		addrBytes[3] = addr & 0xFF;
		addrBytes[2] = (addr & 0xFF00) >> 8;
		addrBytes[1] = (addr & 0xFF0000) >> 16;
		addrBytes[0] = (addr & 0xFF000000) >> 24;
		FormatHexString(addrBytes, 4, 0);
		logTextBox->AppendText(String::Concat(S"Flashing Sector", S" ", formattedText, S"\r\n"));
		total = len + 0x888;            // header, two code blocks, the sector and a checksum, rounded up to 4
		if (total & 3)
			total = total + (4 - (total & 3));
		buf = (unsigned char*)malloc(total);
		if (!buf)
		{
			CloseHandle(hDrive);
			return 1;
		}
		memset(buf, 0, total);
		if (*(unsigned char*)&test == 0)    // a big-endian host: swap addr and len (never true on x86)
		{
			i = addr;
			((unsigned char*)&addr)[0] = ((unsigned char*)&i)[3];
			((unsigned char*)&addr)[1] = ((unsigned char*)&i)[2];
			((unsigned char*)&addr)[2] = ((unsigned char*)&i)[1];
			((unsigned char*)&addr)[3] = ((unsigned char*)&i)[0];
			((unsigned char*)&i)[0] = ((unsigned char*)&len)[3];
			((unsigned char*)&i)[1] = ((unsigned char*)&len)[2];
			((unsigned char*)&i)[2] = ((unsigned char*)&len)[1];
			((unsigned char*)&i)[3] = ((unsigned char*)&len)[0];
		}
		else
			i = len;
		*(unsigned int*)(hitachiFlashHeader_v + 8) = addr;
		*(unsigned int*)(hitachiFlashHeader_v + 30) = addr;
		*(unsigned int*)(hitachiFlashHeader_v + 48) = i;
		if (hitachiRevision == 79)
			hitachiFlashHeader_v[64] = 0xF1;
		else if (hitachiRevision == 59)
			hitachiFlashHeader_v[64] = 0xDD;
		else if (hitachiRevision == 47)
			hitachiFlashHeader_v[64] = 0xD9;
		else if (hitachiRevision == 36)
			hitachiFlashHeader_v[64] = 0xD1;
		else if (hitachiRevision == 32)
			hitachiFlashHeader_v[64] = 0xD5;
		memcpy(buf, hitachiFlashHeader_v, 74);
		p = buf + 74;
		memcpy(p, hitachiFlashCode1_y, 0x470);
		p = buf + 0x4BA;
		memcpy(p, hitachiFlashCode2_ei, 0x3CC);
		p = buf + 0x886;
		src = image + (addr - 0x90000000);
		memcpy(p, src, len);
		sum = 0;
		for (i = 0; i < total - 2; i++)
			sum += buf[i];
		sum = 0x10000 - (sum & 0xFFFF);
		buf[total - 2] = sum & 0xFF;
		buf[total - 1] = (sum & 0xFF00) >> 8;
		memset(spt, 0, 62);
		spt->Cdb[0] = 0x55;             // bare MODE SELECT(10): execute mode off
		spt->Length = sizeof(SCSI_PASS_THROUGH_DIRECT);
		spt->CdbLength = 12;
		spt->SenseInfoLength = 18;
		spt->DataIn = SCSI_IOCTL_DATA_UNSPECIFIED;
		spt->TimeOutValue = 15;
		spt->SenseInfoOffset = sizeof(SCSI_PASS_THROUGH_DIRECT);
		if (!DeviceIoControl(hDrive, IOCTL_SCSI_PASS_THROUGH_DIRECT, spt, 62, spt, 62, &returned, NULL) &&
			!DeviceIoControl(hDrive, IOCTL_SCSI_PASS_THROUGH_DIRECT, spt, 62, spt, 62, &returned, NULL))
		{
			logTextBox->AppendText(String::Concat(S"Disable Execute Failed", S"\r\n"));
			Cursor = Cursors::Arrow;
			CloseHandle(hDrive);
			free(buf);
			return 1;
		}
		memset(spt, 0, 62);
		spt->Cdb[0] = 0x55;             // MODE SELECT(10): configure the upload
		spt->Cdb[1] = 0x10;
		spt->Cdb[8] = 16;
		spt->Cdb[11] = 1;
		memset(param, 0, 16);
		param[9] = 6;
		param[10] = 'H';
		param[11] = 'L';
		param[12] = (total & 0xFF000000) >> 24;
		param[13] = (total & 0xFF0000) >> 16;
		param[14] = (total & 0xFF00) >> 8;
		param[15] = total & 0xFF;
		spt->Length = sizeof(SCSI_PASS_THROUGH_DIRECT);
		spt->CdbLength = 12;
		spt->SenseInfoLength = 18;
		spt->DataIn = SCSI_IOCTL_DATA_OUT;
		spt->DataTransferLength = 16;
		spt->TimeOutValue = 15;
		spt->DataBuffer = param;
		spt->SenseInfoOffset = sizeof(SCSI_PASS_THROUGH_DIRECT);
		if (!DeviceIoControl(hDrive, IOCTL_SCSI_PASS_THROUGH_DIRECT, spt, 62, spt, 62, &returned, NULL) ||
			(sense[2] & 0x0F))
		{
			logTextBox->AppendText(String::Concat(S"Configure Upload Failed", S"\r\n"));
			Cursor = Cursors::Arrow;
			CloseHandle(hDrive);
			free(buf);
			return 1;
		}
		chunks = total / 0x7F8;
		if (total % 0x7F8)
			chunks++;
		sum = 0;
		for (i = 0; i < chunks; i++)
		{
			if (i != chunks - 1)
				chunk = 0x800;
			else
				chunk = total % 0x7F8 + 8;
			memset(spt, 0, 62);
			spt->Cdb[0] = 0x55;         // MODE SELECT(10) 'HL' + a chunk: upload it
			spt->Cdb[1] = 0x10;
			spt->Cdb[7] = (chunk & 0xFF00) >> 8;
			spt->Cdb[8] = chunk & 0xFF;
			spt->Cdb[11] = 1;
			memset(uploadChunk_bc, 0, 0x800);
			uploadChunk_bc[4] = 'H';
			uploadChunk_bc[5] = 'L';
			memcpy(uploadChunk_bc + 8, buf + i * 0x7F8, chunk - 8);
			spt->Length = sizeof(SCSI_PASS_THROUGH_DIRECT);
			spt->CdbLength = 12;
			spt->SenseInfoLength = 18;
			spt->DataIn = SCSI_IOCTL_DATA_OUT;
			spt->DataTransferLength = chunk;
			spt->TimeOutValue = 15;
			spt->DataBuffer = uploadChunk_bc;
			spt->SenseInfoOffset = sizeof(SCSI_PASS_THROUGH_DIRECT);
			if (!DeviceIoControl(hDrive, IOCTL_SCSI_PASS_THROUGH_DIRECT, spt, 62, spt, 62, &returned, NULL) ||
				(sense[2] & 0x0F))
			{
				logTextBox->AppendText(String::Concat(S"Upload buffer failed", S"\r\n"));
				CloseHandle(hDrive);
				Cursor = Cursors::Arrow;
				free(buf);
				return 1;
			}
		}
		memset(spt, 0, 62);
		spt->Cdb[0] = 0x55;             // MODE SELECT(10) 'HL': run the code
		spt->Cdb[1] = 0x10;
		spt->Cdb[3] = 'H';
		spt->Cdb[4] = 'L';
		spt->Cdb[6] = 1;
		spt->Cdb[11] = 1;
		spt->Length = sizeof(SCSI_PASS_THROUGH_DIRECT);
		spt->CdbLength = 12;
		spt->SenseInfoLength = 18;
		spt->DataIn = SCSI_IOCTL_DATA_UNSPECIFIED;
		spt->TimeOutValue = 15;
		spt->SenseInfoOffset = sizeof(SCSI_PASS_THROUGH_DIRECT);
		if (!DeviceIoControl(hDrive, IOCTL_SCSI_PASS_THROUGH_DIRECT, spt, 62, spt, 62, &returned, NULL))
		{
			logTextBox->AppendText(String::Concat(S"Ram Execute Failed", S"\r\n"));
			Cursor = Cursors::Arrow;
			CloseHandle(hDrive);
			free(buf);
			return 1;
		}
		Cursor = Cursors::Arrow;
		CloseHandle(hDrive);
		free(buf);
		return 0;
	}

	inline int Form1::FlashHitachiSectorModeSelectPortIo(unsigned char* image, unsigned int addr, unsigned int len)
	{
		unsigned int total;
		unsigned char* buf;
		unsigned int i;
		unsigned int sum;
		unsigned int dev;
		unsigned int chunk;
		unsigned char* p;
		unsigned int chunks;
		unsigned int index;
		unsigned char* src;
		unsigned short port;
		unsigned int done;
		unsigned char param[16];
		unsigned char cdb[12];
		AtaContext ctx;
		unsigned char addrBytes[4];
		unsigned short test = 0xFF;

		if (ioPortComboBox->Items->Count == 0)
			return 0;
		index = ioPortComboBox->SelectedIndex;
		port = channelList[index].port;
		if (channelList[index].drive == 0xA0)
			dev = 0;
		else
			dev = 0x10;
		addrBytes[3] = addr & 0xFF;
		addrBytes[2] = (addr & 0xFF00) >> 8;
		addrBytes[1] = (addr & 0xFF0000) >> 16;
		addrBytes[0] = (addr & 0xFF000000) >> 24;
		FormatHexString(addrBytes, 4, 0);
		logTextBox->AppendText(String::Concat(S"Flashing Sector", S" ", formattedText, S"\r\n"));
		total = len + 0x888;            // header, two code blocks, the sector and a checksum, rounded up to 4
		if (total & 3)
			total = total + (4 - (total & 3));
		buf = (unsigned char*)malloc(total);
		if (!buf)
			return 1;
		memset(buf, 0, total);
		if (*(unsigned char*)&test == 0)    // a big-endian host: swap addr and len (never true on x86)
		{
			i = addr;
			((unsigned char*)&addr)[0] = ((unsigned char*)&i)[3];
			((unsigned char*)&addr)[1] = ((unsigned char*)&i)[2];
			((unsigned char*)&addr)[2] = ((unsigned char*)&i)[1];
			((unsigned char*)&addr)[3] = ((unsigned char*)&i)[0];
			((unsigned char*)&i)[0] = ((unsigned char*)&len)[3];
			((unsigned char*)&i)[1] = ((unsigned char*)&len)[2];
			((unsigned char*)&i)[2] = ((unsigned char*)&len)[1];
			((unsigned char*)&i)[3] = ((unsigned char*)&len)[0];
		}
		else
			i = len;
		*(unsigned int*)(hitachiFlashHeader_v + 8) = addr;
		*(unsigned int*)(hitachiFlashHeader_v + 30) = addr;
		*(unsigned int*)(hitachiFlashHeader_v + 48) = i;
		if (hitachiRevision == 79)
			hitachiFlashHeader_v[64] = 0xF1;
		else if (hitachiRevision == 59)
			hitachiFlashHeader_v[64] = 0xDD;
		else if (hitachiRevision == 47)
			hitachiFlashHeader_v[64] = 0xD9;
		else if (hitachiRevision == 36)
			hitachiFlashHeader_v[64] = 0xD1;
		else if (hitachiRevision == 32)
			hitachiFlashHeader_v[64] = 0xD5;
		memcpy(buf, hitachiFlashHeader_v, 74);
		p = buf + 74;
		memcpy(p, hitachiFlashCode1_y, 0x470);
		p = buf + 0x4BA;
		memcpy(p, hitachiFlashCode2_ei, 0x3CC);
		p = buf + 0x886;
		src = image + (addr - 0x90000000);
		memcpy(p, src, len);
		sum = 0;
		for (i = 0; i < total - 2; i++)
			sum += buf[i];
		sum = 0x10000 - (sum & 0xFFFF);
		buf[total - 2] = sum & 0xFF;
		buf[total - 1] = (sum & 0xFF00) >> 8;
		Cursor = Cursors::WaitCursor;
		InitAtaContext(&ctx, port, 0, 1, 10000);
		memset(cdb, 0, 12);
		cdb[0] = 0x55;                  // bare MODE SELECT(10): execute mode off
		if (AtapiNonData(cdb, 12, dev, 1, &ctx) && AtapiNonData(cdb, 12, dev, 1, &ctx))
		{
			logTextBox->AppendText(String::Concat(S"Disable Execute Failed", S"\r\n"));
			Cursor = Cursors::Arrow;
			return 1;
		}
		memset(cdb, 0, 12);
		cdb[0] = 0x55;                  // MODE SELECT(10): configure the upload
		cdb[1] = 0x10;
		cdb[8] = 16;
		cdb[11] = 1;
		memset(param, 0, 16);
		param[9] = 6;
		param[10] = 'H';
		param[11] = 'L';
		param[12] = (total & 0xFF000000) >> 24;
		param[13] = (total & 0xFF0000) >> 16;
		param[14] = (total & 0xFF00) >> 8;
		param[15] = total & 0xFF;
		if (AtapiDataOut(cdb, 12, dev, 0x200, param, &done, 16, 1, &ctx))
		{
			logTextBox->AppendText(String::Concat(S"Configure Upload Failed", S"\r\n"));
			Cursor = Cursors::Arrow;
			free(buf);
			return 1;
		}
		chunks = total / 0x7F8;
		if (total % 0x7F8)
			chunks++;
		sum = 0;
		for (i = 0; i < chunks; i++)
		{
			if (i != chunks - 1)
				chunk = 0x800;
			else
				chunk = total % 0x7F8 + 8;
			memset(cdb, 0, 12);
			cdb[0] = 0x55;              // MODE SELECT(10) 'HL' + a chunk: upload it
			cdb[1] = 0x10;
			cdb[7] = (chunk & 0xFF00) >> 8;
			cdb[8] = chunk & 0xFF;
			cdb[11] = 1;
			memset(uploadChunkAta_x, 0, 0x800);
			uploadChunkAta_x[4] = 'H';
			uploadChunkAta_x[5] = 'L';
			memcpy(uploadChunkAta_x + 8, buf + i * 0x7F8, chunk - 8);
			if (AtapiDataOut(cdb, 12, dev, 0x200, uploadChunkAta_x, &done, chunk, 1, &ctx))
			{
				logTextBox->AppendText(String::Concat(S"Upload buffer failed", S"\r\n"));
				Cursor = Cursors::Arrow;
				free(buf);
				return 1;
			}
		}
		memset(cdb, 0, 12);
		memset(param, 0, 16);
		cdb[0] = 0x55;                  // MODE SELECT(10) 'HL': run the code
		cdb[1] = 0x10;
		cdb[3] = 'H';
		cdb[4] = 'L';
		cdb[6] = 1;
		cdb[11] = 1;
		if (AtapiNonData(cdb, 12, dev, 1, &ctx))
		{
			logTextBox->AppendText(String::Concat(S"Mode Select Execute Failed!", S"\r\n"));
			Cursor = Cursors::Arrow;
			free(buf);
			return 1;
		}
		Cursor = Cursors::Arrow;
		free(buf);
		return 0;
	}

	inline int Form1::DetectX360UsbPro()
	{
		struct usb_device* dev;
		struct usb_bus* bus;
		struct usb_bus* busses;

		usb_init();
		usb_find_busses();
		usb_find_devices();
		busses = usb_get_busses();
		usb_set_debug(4);
		for (bus = busses; bus; bus = bus->next)
		{
			for (dev = bus->devices; dev; dev = dev->next)
			{
				if (dev->descriptor.idVendor == 0x11D4 && dev->descriptor.idProduct == 0x8333)
				{
					isUsbProAttached = true;
					usbState.proFound = 1;
					keyX360UsbFoundPictureBox->Visible = true;
					mtkX360UsbFoundPictureBox->Visible = true;
					keyX360UsbMissingPictureBox->Visible = false;
					mtkX360UsbMissingPictureBox->Visible = false;
					return 1;
				}
			}
		}
		isUsbProAttached = false;
		usbState.proFound = 0;
		usbState.proHandle = 0;
		keyX360UsbFoundPictureBox->Visible = false;
		mtkX360UsbFoundPictureBox->Visible = false;
		keyX360UsbMissingPictureBox->Visible = true;
		mtkX360UsbMissingPictureBox->Visible = true;
		return 0;
	}

	inline int Form1::DetectX360UsbBadAss()
	{
		struct usb_device* dev;
		struct usb_bus* bus;
		struct usb_bus* busses;

		usb_init();
		usb_find_busses();
		usb_find_devices();
		busses = usb_get_busses();
		usb_set_debug(4);
		for (bus = busses; bus; bus = bus->next)
		{
			for (dev = bus->devices; dev; dev = dev->next)
			{
				if (dev->descriptor.idVendor == 0x11D4 && dev->descriptor.idProduct == 0x8337)
				{
					isUsbBadAssAttached = true;
					usbState.badAssFound = 1;
					if (!usbState.proFound)
					{
						keyX360UsbFoundPictureBox->Visible = true;
						mtkX360UsbFoundPictureBox->Visible = true;
						keyX360UsbMissingPictureBox->Visible = false;
						mtkX360UsbMissingPictureBox->Visible = false;
					}
					return 1;
				}
			}
		}
		isUsbBadAssAttached = false;
		usbState.badAssFound = 0;
		usbState.badAssHandle = 0;
		if (!usbState.proFound)
		{
			keyX360UsbFoundPictureBox->Visible = false;
			mtkX360UsbFoundPictureBox->Visible = false;
			keyX360UsbMissingPictureBox->Visible = true;
			mtkX360UsbMissingPictureBox->Visible = true;
		}
		return 0;
	}

	inline void Form1::LogX360UsbProVersion()
	{
		char cmd[64] = {0};
		char reply[64] = {0};
		int cmdLen = 1;
		int replyLen = 4;
		cmd[0] = 0;
		if (TransferX360UsbPacket(cmd, cmdLen, reply, replyLen) == 1)
		{
			logTextBox->AppendText(String::Concat(S"Version ", Convert::ToString(reply[2]), S"."));
			logTextBox->AppendText(String::Concat(Convert::ToString(reply[3]), S"\r\n"));
			usbProVersion = String::Concat(Convert::ToString(reply[2]), S".", Convert::ToString(reply[3]));
		}
	}

	inline void Form1::LogX360UsbBadAssVersion()
	{
		char cmd[64] = {0};
		char reply[64] = {0};
		int cmdLen = 1;
		int replyLen = 4;
		cmd[0] = 0;
		if (TransferX360UsbBadAssPacket(cmd, cmdLen, reply, replyLen) == 1)
		{
			logTextBox->AppendText(String::Concat(S"Version ", Convert::ToString(reply[2]), S"."));
			logTextBox->AppendText(String::Concat(Convert::ToString(reply[3]), S"\r\n"));
			usbBadAssVersion = String::Concat(Convert::ToString(reply[2]), S".", Convert::ToString(reply[3]));
		}
	}

	inline void Form1::ReadX360UsbProVersion()
	{
		char cmd[64] = {0};
		char reply[64] = {0};
		int cmdLen = 1;
		int replyLen = 4;
		cmd[0] = 0;
		if (TransferX360UsbPacket(cmd, cmdLen, reply, replyLen) == 1)
			usbProVersion = String::Concat(Convert::ToString(reply[2]), S".", Convert::ToString(reply[3]));
	}

	inline void Form1::ReadX360UsbBadAssVersion()
	{
		char cmd[64] = {0};
		char reply[64] = {0};
		int cmdLen = 1;
		int replyLen = 4;
		cmd[0] = 0;
		if (TransferX360UsbBadAssPacket(cmd, cmdLen, reply, replyLen) == 1)
			usbBadAssVersion = String::Concat(Convert::ToString(reply[2]), S".", Convert::ToString(reply[3]));
	}

	inline int Form1::TransferX360UsbPacket(char* out, int outLen, char* in, int inLen)
	{
		if (!usbState.altProduct)
		{
			if (!usbState.proHandle)
			{
				OpenX360UsbPro();
				usbState.handle = usbState.proHandle;
			}
		}
		else if (!usbState.handle)
		{
			OpenX360UsbBadAss();
			usbState.handle = usbState.badAssHandle;
		}
		if (usb_bulk_write(usbState.handle, 1, out, outLen, 10000) == outLen)
		{
			if (inLen)
			{
				if (usb_bulk_read(usbState.handle, 0x81, in, inLen, 5000) == inLen)
					return 1;
				return 0;
			}
			return 1;
		}
		return 0;
	}

	inline int Form1::TransferX360UsbBadAssPacket(char* out, int outLen, char* in, int inLen)
	{
		if (!usbState.badAssHandle)
			OpenX360UsbBadAss();
		if (usb_bulk_write(usbState.badAssHandle, 1, out, outLen, 10000) == outLen)
		{
			if (inLen)
			{
				if (usb_bulk_read(usbState.badAssHandle, 0x81, in, inLen, 5000) == inLen)
					return 1;
				return 0;
			}
			return 1;
		}
		return 0;
	}

	inline int Form1::WriteX360UsbReg16(char reg, unsigned short value)
	{
		char cmd[64] = {0};
		char reply[64] = {0};
		int cmdLen = 3;
		int replyLen = 1;
		cmd[0] = reg + 16;
		cmd[2] = (value & 0xFF00) >> 8;
		cmd[1] = value & 0xFF;
		if (TransferX360UsbPacket(cmd, cmdLen, reply, replyLen) == 1)
		{
			if (replyLen == 1 && reply[0] == reg + 16)
				return 1;
			printf("write Partial\r\n");
			return 0;
		}
		printf("write Failed\r\n");
		return 0;
	}

	inline void Form1::ReadX360UsbReg16(char reg, unsigned char* value)
	{
		char cmd[64] = {0};
		char reply[64] = {0};
		int cmdLen = 1;
		int replyLen = 3;
		cmd[0] = reg + 32;
		if (TransferX360UsbPacket(cmd, cmdLen, reply, replyLen) == 1)
		{
			if (replyLen == 3 && reply[0] == reg + 32)
			{
				value[0] = reply[1];
				value[1] = reply[2];
				return;
			}
			printf("read Partial\r\n");
		}
		else
			printf("read Failed\r\n");
	}

	inline int Form1::OpenX360UsbPro()
	{
		struct usb_device* dev;
		struct usb_bus* bus;
		struct usb_bus* busses;

		if (!usbState.proFound)
			return 0;
		usb_init();
		usb_find_busses();
		usb_find_devices();
		busses = usb_get_busses();
		usb_set_debug(4);
		for (bus = busses; bus; bus = bus->next)
		{
			for (dev = bus->devices; dev; dev = dev->next)
			{
				if (dev->descriptor.idVendor == 0x11D4 && dev->descriptor.idProduct == 0x8333)
				{
					usbState.proHandle = usb_open(dev);
					usbState.handle = usbState.proHandle;
				}
			}
		}
		if (!usbState.proHandle)
		{
			hForm1Hook_cv = SetWindowsHookEx(WH_CBT, &CBTProcMain, (HINSTANCE)GetWindowLong(mainWindowHandle, GWL_HINSTANCE),
				GetCurrentThreadId());
			MessageBox::Show(S"error: device not found!", S"LibUSB", MessageBoxButtons::OK, MessageBoxIcon::Exclamation);
			UnhookWindowsHookEx(hForm1Hook_cv);
			return 0;
		}
		if (usb_set_configuration(usbState.proHandle, 1) < 0)
		{
			hForm1Hook_cv = SetWindowsHookEx(WH_CBT, &CBTProcMain, (HINSTANCE)GetWindowLong(mainWindowHandle, GWL_HINSTANCE),
				GetCurrentThreadId());
			MessageBox::Show(S"error: setting config failed", S"LibUSB", MessageBoxButtons::OK, MessageBoxIcon::Exclamation);
			UnhookWindowsHookEx(hForm1Hook_cv);
			usb_close(usbState.handle);
			usbState.proHandle = 0;
			return 0;
		}
		if (usb_claim_interface(usbState.proHandle, 0) < 0)
		{
			hForm1Hook_cv = SetWindowsHookEx(WH_CBT, &CBTProcMain, (HINSTANCE)GetWindowLong(mainWindowHandle, GWL_HINSTANCE),
				GetCurrentThreadId());
			MessageBox::Show(S"error: claiming interface failed", S"LibUSB", MessageBoxButtons::OK,
				MessageBoxIcon::Exclamation);
			UnhookWindowsHookEx(hForm1Hook_cv);
			usb_close(usbState.proHandle);
			usbState.proHandle = 0;
			return 0;
		}
		ReadX360UsbProVersion();
		SendX360UsbCommand(2);
		isUsbProReleased = false;
		return 1;
	}

	inline int Form1::OpenX360UsbBadAss()
	{
		struct usb_device* dev;
		struct usb_bus* bus;
		struct usb_bus* busses;

		if (!usbState.badAssFound)
			return 0;
		usb_init();
		usb_find_busses();
		usb_find_devices();
		busses = usb_get_busses();
		usb_set_debug(4);
		for (bus = busses; bus; bus = bus->next)
		{
			for (dev = bus->devices; dev; dev = dev->next)
			{
				if (dev->descriptor.idVendor == 0x11D4 && dev->descriptor.idProduct == 0x8337)
				{
					usbState.badAssHandle = usb_open(dev);
					usbState.handle = usbState.badAssHandle;
				}
			}
		}
		if (!usbState.badAssHandle)
		{
			hForm1Hook_cv = SetWindowsHookEx(WH_CBT, &CBTProcMain, (HINSTANCE)GetWindowLong(mainWindowHandle, GWL_HINSTANCE),
				GetCurrentThreadId());
			MessageBox::Show(S"error: device not found!", S"LibUSB", MessageBoxButtons::OK, MessageBoxIcon::Exclamation);
			UnhookWindowsHookEx(hForm1Hook_cv);
			return 0;
		}
		if (usb_set_configuration(usbState.badAssHandle, 1) < 0)
		{
			hForm1Hook_cv = SetWindowsHookEx(WH_CBT, &CBTProcMain, (HINSTANCE)GetWindowLong(mainWindowHandle, GWL_HINSTANCE),
				GetCurrentThreadId());
			MessageBox::Show(S"error: setting config failed", S"LibUSB", MessageBoxButtons::OK, MessageBoxIcon::Exclamation);
			UnhookWindowsHookEx(hForm1Hook_cv);
			usb_close(usbState.badAssHandle);
			usbState.badAssHandle = 0;
			return 0;
		}
		if (usb_claim_interface(usbState.badAssHandle, 0) < 0)
		{
			hForm1Hook_cv = SetWindowsHookEx(WH_CBT, &CBTProcMain, (HINSTANCE)GetWindowLong(mainWindowHandle, GWL_HINSTANCE),
				GetCurrentThreadId());
			MessageBox::Show(S"error: claiming interface failed", S"LibUSB", MessageBoxButtons::OK,
				MessageBoxIcon::Exclamation);
			UnhookWindowsHookEx(hForm1Hook_cv);
			usb_close(usbState.badAssHandle);
			usbState.badAssHandle = 0;
			return 0;
		}
		ReadX360UsbBadAssVersion();
		return 1;
	}

	inline int Form1::CloseX360UsbPro()
	{
		if (!usbState.proFound)
			return 1;
		if (!usbState.proHandle)
		{
			usbState.handle = 0;
			return 1;
		}
		if (!usbState.proHandle)
		{
			usbState.handle = 0;
			return 1;
		}
		if (usb_release_interface(usbState.proHandle, 0) < 0)
			return 0;
		if (usb_close(usbState.proHandle) < 0)
			return 0;
		usbState.proHandle = 0;
		usbState.handle = 0;
		return 1;
	}

	inline int Form1::CloseX360UsbBadAss()
	{
		if (!usbState.badAssFound)
			return 1;
		if (!usbState.badAssHandle)
		{
			usbState.handle = 0;
			return 1;
		}
		if (!usbState.badAssHandle)
		{
			usbState.handle = 0;
			return 1;
		}
		if (usb_release_interface(usbState.badAssHandle, 0) < 0)
			return 0;
		if (usb_close(usbState.badAssHandle) < 0)
			return 0;
		usbState.badAssHandle = 0;
		usbState.handle = 0;
		return 1;
	}

	inline int Form1::SendX360UsbCommand(unsigned char command)
	{
		char cmd[64] = {0};
		char reply[64] = {0};
		int cmdLen = 1;
		int replyLen = 1;
		if (command == 1)
			cmd[0] = 1;
		else if (command == 2)
			cmd[0] = 2;
		else if (command == 5)
			cmd[0] = 5;
		else if (command == 6)
			cmd[0] = 6;
		else if (command == 7)
			cmd[0] = 7;
		else if (command == 8)
			cmd[0] = 8;
		else if (command == 88)
			cmd[0] = 9;
		else if (command == 9)
			cmd[0] = 0xA8;
		else if (command == 10)
			cmd[0] = 0xFD;
		else if (command == 11)
			cmd[0] = 0xFE;
		else
			return 0;
		if (TransferX360UsbPacket(cmd, cmdLen, reply, replyLen) == 1)
		{
			if (replyLen == 1 && reply[0] == cmd[0])
				return 1;
			return 0;
		}
		return 0;
	}
}


namespace JungleFlasher
{
	using namespace System;

	// A named mutex: ResolveEmbeddedAssembly is true when another instance holds it. The destructor compiles to Finalize,
	// and the compiler adds __dtor (the reference's ConfirmExit: GC::SuppressFinalize, then Finalize).
	__gc class SingleInstanceMutex
	{
	private:
		System::Threading::Mutex* instanceMutex;

	public:
		SingleInstanceMutex(String* name)
		{
			instanceMutex = new System::Threading::Mutex(false, name);
		}

		~SingleInstanceMutex()
		{
			try
			{
				instanceMutex->ReleaseMutex();
			}
			catch (Exception* e)
			{
				e = 0;
			}
		}

		bool IsAnotherInstanceRunning()
		{
			return !instanceMutex->WaitOne(10, true);
		}
	};
}

using namespace JungleFlasher;

// Only one JungleFlasher runs: a second instance hands its command line (a file to load into the Source or
// Target buffer, or into the key database, from the Explorer verbs RegisterBinFileVerbs registers) to the first one's
// hidden "EasyToFind..." text boxes with WM_SETTEXT, brings it to the front and exits.
int APIENTRY WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)   // smethod_89
{
	SingleInstanceMutex* mutex = new SingleInstanceMutex("{94374E65-3574-4fde-ABBD-4E943E70E8E8}");
	if (mutex->IsAnotherInstanceRunning())
	{
		HWND hwnd = FindWindow(NULL, "JungleFlasherEx 0.1.97 Beta");
		if (!hwnd)
		{
			hwnd = FindWindow("WindowsForms10.Window.8.app4", NULL);
			if (!hwnd)
				hwnd = FindWindow("WindowsForms10.Window.8.app.0.378734a", NULL);
		}
		HWND hSource = FindWindowEx(hwnd, NULL, NULL, "EasyToFindSource");
		HWND hTarget = FindWindowEx(hwnd, NULL, NULL, "EasyToFindTarget");
		HWND hUpdate = FindWindowEx(hwnd, NULL, NULL, "EasyToFindUpdate");
		String* args[] = Environment::GetCommandLineArgs();
		if (args->Length == 3)
		{
			LPARAM path = (LPARAM)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(args[1]);
			if (String::Compare(args[2], S"Source") == 0)
				SendMessage(hSource, WM_SETTEXT, 0, path);
			else if (String::Compare(args[2], S"Target") == 0)
				SendMessage(hTarget, WM_SETTEXT, 0, path);
			else if (String::Compare(args[2], S"DBupdate") == 0)
				SendMessage(hUpdate, WM_SETTEXT, 0, path);
		}
		else if (args->Length == 2)
		{
			LPARAM path = (LPARAM)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(args[1]);
			SendMessage(hSource, WM_SETTEXT, 0, path);
		}
		ShowWindow(hwnd, SW_RESTORE);
		return 0;
	}
	System::Threading::Thread::CurrentThread->ApartmentState = System::Threading::ApartmentState::STA;
#if _MSC_VER >= 1400   // VS 2005 and later (.NET 2.0+): worker threads set control text, which .NET 1.1 never checked
	Control::CheckForIllegalCrossThreadCalls = false;
#endif
	Application::Run(new Form1());
	return 0;
}
