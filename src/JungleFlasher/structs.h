// JungleFlasher's own native structs that aren't identified yet: placeholders with the reference's names and
// sizes, so that the stubs' signatures are the reference's (match_il.py compares a native struct's size).
// Replace each with its real declaration when the functions that use it are written.

#pragma once

struct AtaRegisters                             // an ATA channel's registers (ata.cpp's SetAtaRegs): X360USB register
{                                               // numbers or I/O ports
	unsigned short data;                        // +0: base
	unsigned short error;                       // +2: base + 1
	unsigned short features;                    // +4: base + 1
	unsigned short count;                       // +6: base + 2
	unsigned short lbaLow;                      // +8: base + 3
	unsigned short lbaMid;                      // +10: base + 4
	unsigned short lbaHigh;                     // +12: base + 5
	unsigned short device;                      // +14: base + 6
	unsigned short status;                      // +16: base + 7
	unsigned short command;                     // +18: base + 7
	unsigned short altStatus;                   // +20: base + 7 too (SetAtaRegs ignores the control block's port)
};
struct AtaResult                                // an ATA command's result (ata.cpp's PrintAtaResult)
{
	int code;                                   // +0: 0 = the device reported an error, 1 = incomplete packet write,
	                                            // 2 = timed out (the index into ataErrorMsg)
	unsigned char status;                       // +4: the status register
	unsigned char error;                        // +5: the error register
};
struct AtaContext                               // an ATA channel and its last command (ata.cpp)
{
	AtaRegisters regs;                          // +0
	unsigned char mode;                         // +22: data transfers: 0 = 32-bit memory reads, 1 = 16-bit (or the
	                                            // X360USB's block transfer when regs.data is 0), else 8-bit
	AtaResult result;                           // +24
	unsigned char count;                        // +32: registers read back after an error or a diagnostic/reset
	unsigned char lbaHigh;                      // +33
	unsigned char lbaMid;                       // +34
	unsigned char lbaLow;                       // +35
	unsigned char device;                       // +36
	unsigned long timeout;                      // +40: ms
};
struct AtaTaskFile                              // the task file values of a command (ata.cpp's AtaCommand in and out)
{
	unsigned char flags;                        // +0: which registers: 1 features, 2 count, 4 lbaLow, 8 lbaMid,
	                                            // 16 lbaHigh, 32 device; 0x80: 48-bit, high bytes first
	unsigned short device;                      // +2
	unsigned short features;                    // +4
	unsigned short lbaHigh;                     // +6
	unsigned short lbaMid;                      // +8
	unsigned short lbaLow;                      // +10
	unsigned short count;                       // +12
};
struct AtaChannelInfo                           // an ATA channel found (setupdi.cpp)
{
	unsigned short port;                        // +0: the command block's base port (0x1F0, 0x170, a BAR)
	unsigned char portType;                     // +2
	unsigned char secondary;                    // +3: 1 for the secondary channel
	unsigned char drive;                        // +4: 0xA0 (master) or 0xB0 (slave)
	char description[63];                       // +5: the controller's SPDRP_DEVICEDESC (given 1024 bytes)
	unsigned long problem;                      // +68: its CM problem number
};
struct CommPortInfo                             // a serial port or USB device found (devinst.cpp)
{
	char portName[8];                           // +0: the port's PortName ("COMn")
	int type;                                   // +8: the kind (devinst.cpp's FindCommPorts, ReadUsbLocation)
	char description[60];                       // +12: SPDRP_DEVICEDESC
	unsigned char available;                    // +72
	char driverKey[60];                         // +73: SPDRP_DRIVER of the USB device (devinst.cpp's USB walk matches it)
	char manufacturer[60];                      // +133: the USB device's string descriptors
	char product[60];                           // +193
	char serial[60];                            // +253
	unsigned long parent;                       // +316: the parent DEVINST
	unsigned long port;                         // +320: the USB hub port
};
extern CommPortInfo usbDeviceList[20];             // devinst.cpp

struct FirmwareSlot                             // a firmware slot's information, 2392 bytes (Form1's slotPointers[3] point
{                                               // to malloc'd ones; struct121_0 is an array of them)
	unsigned short type;                        // +0
	unsigned short subtype;                     // +2
	char fileName[260];                         // +4: the firmware file's name (Path::GetFileName, method_48)
	unsigned char fileMd5[16];                  // +0x108: the firmware file's MD5 digest (method_36)
	unsigned char key[16];                      // +0x118: the drive key
	unsigned long keyOffset;                    // +0x128: where the key is in the image (method_31 prints it with
	                                            // "%04X")
	char filePath[260];                         // +0x12C: the file's full path (GetLongPathNameA, method_44)
	int inquiryOffset;                          // +0x230: where the INQUIRY template is in the image (method_31)
	int identifyOffset;                         // +0x234: the same for IDENTIFY (method_31)
	unsigned char inquiry[116];                 // +0x238: ATAPI INQUIRY, 116 bytes with byte 5 = 0xC0 (method_82)
	unsigned char liteonInquiry[96];            // +0x2AC: Lite-On's INQUIRY with 'PLDS' in the CDB (method_65)
	unsigned char identify[0xB4];               // +0x30C: the start of IDENTIFY PACKET DEVICE (method_84)
	unsigned char field3C0[4];                  // +0x3C0
	unsigned char liteonKeys[80];               // +0x3C4: five AES keys, picked by inquiry[57] (method_105)
	unsigned char liteonIv[16];                 // +0x414: the IV the decrypted block is XORed with (method_105)
	unsigned char liteonKeyEnc[16];             // +0x424: the encrypted drive key (method_105)
	unsigned char lo83Inquiry[96];              // +0x434: LO83info's INQUIRY (method_120)
	unsigned char lo83Serial[80];               // +0x494: LO83info's serial block (method_120)
	unsigned char lo83Key[16];                  // +0x4E4: LO83info's key (method_120)
	unsigned char field4F4[0x2F0];              // +0x4F4
	unsigned long fwChecksum;                   // +0x7E4: the image's checksum (printed with an IsLong "%08X")
	unsigned long serialOffset;                 // +0x7E8: where the serial block is in the image (method_31)
	union
	{
		unsigned char serial[0x100];            // +0x7EC: the serial block saved as Serial.bin (method_67 builds it
		                                        // from BenQ reads), 20, 80, 0x90, 0xE0 or 0x100 bytes of it by drive
		                                        // (method_46); its first 20 bytes: bytes 96-115 of the 116-byte
		                                        // INQUIRY (method_64) or 42-61 of the 96-byte one (method_69)
		struct
		{
			unsigned char serialHead[0x80];
			unsigned char serialInquiry[96]; // +0x86C: the 96-byte INQUIRY kept with the serial block (method_70)
			unsigned char serialTail[0x20];
		};
	};
	char osig[32];                              // +0x8EC: the firmware's OSIG text, a sprintf format (method_31)
	char spoofOsig[32];                         // +0x90C: the OSIG the spoof writes (method_31)
	unsigned char firmwareVersion[32];          // +0x92C: method_99 puts the 18 bytes after iXtreme's key here
	unsigned char field94C[2];                  // +0x94C
	unsigned short spoofType;                   // +0x94E: the type and subtype of the drive spoofed (method_31)
	unsigned short spoofSubtype;                // +0x950
	unsigned char field952[2];                  // +0x952
	unsigned char* image;                       // +0x954: the firmware image (256 KB, malloc'd)
};

typedef void* usb_dev_handle;                   // libusb's handle (usb.h)
struct UsbState                                 // ns0.GStruct10: the X360USB PRO's libusb handles (ata.cpp, Form1)
{
	usb_dev_handle *handle;                     // +0: the device in use (ata.cpp's smethod_29 opens it)
	usb_dev_handle *proHandle;                  // +4: Form1's method_420 opens it (product ID 0x8333)
	usb_dev_handle *badAssHandle;               // +8: method_421's
	unsigned char proFound;                     // +12: a device with product ID 0x8333 was found (method_410)
	unsigned char badAssFound;                  // +13: the same for badAssHandle (product ID 0x8337)
	unsigned char altProduct;                   // +14: 1 = product ID 0x8337, else 0x8333
};
extern UsbState usbState;                       // ata.cpp

struct PortioDriver                             // the port I/O driver (portio.cpp's portDriver)
{
	int reserved;
	void* handle;                               // +4
};

struct AtaCommandBlockPorts                     // an ATA channel's command block register ports (SetAtaPorts; signed, as its base parameter)
{
	short          data;                        // +0: base
	short          error;                       // +2: base + 1
	short          features;                    // +4: base + 1
	short          count;                       // +6
	short          lbaLow;                      // +8
	short          lbaMid;                      // +10
	short          lbaHigh;                     // +12
	short          device;                      // +14
	short          status;                      // +16: base + 7
	short          command;                     // +18: base + 7
};
