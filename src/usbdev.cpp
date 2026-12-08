// Pilot: JungleFlasher's libusb-win32 device layer (reference: <Module>::smethod_22 to 30, in that
// order), for the Xecuter X360USB PRO (Form1's WndProc logs "XECUTER X360USB PRO attached."): vendor
// ID 0x11D4, product ID 0x8333 or 0x8337, driven with 64-byte bulk packets on endpoints 0x01/0x81. The
// first byte of each packet is the command, and the reply echoes it. A second copy of the block read and the block write (smethod_4 and 5) is in pilot.cpp,
// next to smethod_6, as in the reference's method order.

#include <windows.h>
#include <string.h>
#include "usb.h"

#using <mscorlib.dll>

#pragma comment(lib, "libusb0.lib")

struct UsbState {                       // ns0.GStruct10, 16 bytes
	usb_dev_handle *handle;             // +0: the open device (smethod_29)
	usb_dev_handle *handle2;            // +4, +8: used by Form1
	usb_dev_handle *handle3;
	unsigned char flag12;               // +12, +13: used by Form1
	unsigned char flag13;
	unsigned char altProduct;           // +14: 1 = product ID 0x8337, else 0x8333
};

UsbState usbState;                      // gstruct10_0

int UsbCommand(unsigned char command);
int UsbOpenDevice();
int UsbTransfer(char *out, int outLen, char *in, int inLen);

unsigned char UsbReadReg8(unsigned short reg)               // smethod_22
{
	unsigned char value = 0;
	char out[64] = {0};
	char in[64] = {0};
	int outLen = 1;
	int inLen = 3;

	out[0] = reg + 32;
	if (UsbTransfer(out, outLen, in, inLen) == 1)
	{
		if (inLen == 3 && in[0] == reg + 32)
			value = in[1];
		else
			value = 0;
	}
	return value;
}

unsigned short UsbReadReg16(unsigned short reg)             // smethod_23
{
	unsigned short value = 0;
	char out[64] = {0};
	char in[64] = {0};
	int outLen = 1;
	int inLen = 3;
	unsigned short lo, hi;

	out[0] = reg + 32;
	if (UsbTransfer(out, outLen, in, inLen) == 1)
	{
		if (inLen == 3 && in[0] == reg + 32)
		{
			lo = in[1];
			hi = in[2] << 8;
			value = lo + hi;
		}
		else
			value = 0;
	}
	return value;
}

void UsbReadBlock(unsigned char *data, unsigned char length)    // smethod_24
{
	char out[64] = {0};
	char in[64] = {0};
	int outLen = 2;
	int inLen = length;

	out[0] = 0x40;
	out[1] = length;
	if (UsbTransfer(out, outLen, in, inLen) == 1)
		memcpy(data, in, length);
}

// Sends the write-block command without copying the data into the packet (smethod_5 does copy it).
void UsbWriteBlockEmpty(unsigned char *data, unsigned char length)  // smethod_25
{
	char out[64] = {0};
	char in[64] = {0};
	int outLen = length + 2;
	int inLen = 2;

	out[0] = 0x41;
	out[1] = length;
	UsbTransfer(out, outLen, in, inLen);
}

void UsbWriteReg8(unsigned short reg, unsigned char value)     // smethod_26
{
	char out[64] = {0};
	char in[64] = {0};
	int outLen = 3;
	int inLen = 1;

	out[0] = reg + 16;
	out[2] = 0;
	out[1] = value;
	UsbTransfer(out, outLen, in, inLen);
}

void UsbWriteReg16(unsigned short reg, unsigned short value)   // smethod_27
{
	char out[64] = {0};
	char in[64] = {0};
	int outLen = 3;
	int inLen = 1;

	out[0] = reg + 16;
	out[1] = value & 0xFF;
	out[2] = (value & 0xFF00) >> 8;
	UsbTransfer(out, outLen, in, inLen);
}

int UsbCommand(unsigned char command)                           // smethod_28
{
	char out[64] = {0};
	char in[64] = {0};
	int outLen = 1;
	int inLen = 1;

	if (command == 1)
		out[0] = 1;
	else if (command == 2)
		out[0] = 2;
	else if (command == 5)
		out[0] = 5;
	else if (command == 6)
		out[0] = 6;
	else if (command == 7)
		out[0] = 7;
	else if (command == 8)
		out[0] = 8;
	else if (command == 9)
		out[0] = 0xA8;
	else if (command == 10)
		out[0] = 0xFD;
	else
		return 0;
	if (UsbTransfer(out, outLen, in, inLen) == 1)
	{
		if (inLen == 1 && in[0] == out[0])
			return 1;
		else
			return 0;
	}
	return 0;
}

int UsbOpenDevice()                                             // smethod_29
{
	struct usb_bus *busses;
	struct usb_bus *bus;
	struct usb_device *dev;
	unsigned short product;

	if (usbState.altProduct == 1)
		product = 0x8337;
	else
		product = 0x8333;

	usb_init();
	usb_find_busses();
	usb_find_devices();
	busses = usb_get_busses();
	usb_set_debug(4);
	usbState.handle = 0;
	for (bus = busses; bus; bus = bus->next)
	{
		for (dev = bus->devices; dev; dev = dev->next)
		{
			if (dev->descriptor.idVendor == 0x11D4 && dev->descriptor.idProduct == product)
				usbState.handle = usb_open(dev);
		}
	}
	if (!usbState.handle)
		return 0;
	if (usb_set_configuration(usbState.handle, 1) < 0)
	{
		usb_close(usbState.handle);
		return 0;
	}
	if (usb_claim_interface(usbState.handle, 0) < 0)
	{
		usb_close(usbState.handle);
		return 0;
	}
	UsbCommand(2);
	return 1;
}

int UsbTransfer(char *out, int outLen, char *in, int inLen)    // smethod_30
{
	char reply[64];

	if (!usbState.handle)
		UsbOpenDevice();
	if (usb_bulk_write(usbState.handle, 1, out, outLen, 15000) == outLen)
	{
		if (inLen)
		{
			if (usb_bulk_read(usbState.handle, 0x81, in, inLen, 15000) == inLen)
			{
				if (inLen > 4)
					memcpy(reply, in, 64);
				return 1;
			}
			else
				return 0;
		}
		else
			return 1;
	}
	else
		return 0;
}
