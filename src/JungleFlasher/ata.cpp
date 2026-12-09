// JungleFlasher's drive access (reference: <Module>::smethod_0 to 30), one unit in the release: its 31 IL
// bodies come first, then their 31 native entry thunks, and its globals (usbState, the error texts) follow
// both parts' literals in the field table.
//
// The ATA layer (smethod_0 to 21): drive register access through the X360USB PRO or the port I/O driver, ATA
// and ATAPI PIO commands with timeouts, and their error report. smethod_4 and 5 are a second copy of the block
// read below and of the block write that does copy its data.
//
// The libusb-win32 device layer (smethod_22 to 30, in that order), for the Xecuter X360USB PRO (Form1's
// WndProc logs "XECUTER X360USB PRO attached."): vendor ID 0x11D4, product ID 0x8333 or 0x8337, driven with
// 64-byte bulk packets on endpoints 0x01/0x81. The first byte of each packet is the command, and the reply
// echoes it.

#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>
#include <string.h>
#include "usb.h"
#include "structs.h"

#using <mscorlib.dll>

// The X360USB PRO's registers (below)
unsigned char UsbReadReg8(unsigned short reg);
unsigned short UsbReadReg16(unsigned short reg);
void UsbWriteReg8(unsigned short reg, unsigned char value);
void UsbWriteReg16(unsigned short reg, unsigned short value);
int UsbTransfer(char *out, int outLen, char *in, int inLen);
// portio.cpp: the port I/O driver
unsigned char InPortByte(unsigned short port);
unsigned short InPortWord(unsigned short port);
void OutPortByte(unsigned short port, unsigned char value);
void OutPortWord(unsigned short port, unsigned short value);

// The texts of AtaResult's codes (PrintAtaErrorCode), defined first: the release's first types are its
// literals'. The compiler orders a unit's globals (their fields, and their addresses in .bss) by a hash of
// their names: with this name the table follows usbState, as in the release.
char *ataErrorMsg[3] = {"ATA command error", "incomplete packet write", "timed out while polling device state"};

// A drive register: below 10 an X360USB PRO register number, else an I/O port of a PC's ATA controller.
unsigned char ReadReg8(unsigned short reg)                      // smethod_0
{
	unsigned char value = 0;
	if (reg < 10)
		value = UsbReadReg8(reg);
	else
		value = InPortByte(reg);
	return value;
}

unsigned short ReadReg16(unsigned short reg)                    // smethod_1
{
	unsigned short value = 0;
	if (reg < 10)
		value = UsbReadReg16(reg);
	else
		value = InPortWord(reg);
	return value;
}

void WriteReg8(unsigned short reg, unsigned char value)         // smethod_2
{
	if (reg < 10)
		UsbWriteReg8(reg, value);
	else
		OutPortByte(reg, value);
}

void WriteReg16(unsigned short reg, unsigned short value)       // smethod_3
{
	if (reg < 10)
		UsbWriteReg16(reg, value);
	else
		OutPortWord(reg, value);
}

void UsbReadBlock2(unsigned char *data, unsigned char length)   // smethod_4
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

void UsbWriteBlock(unsigned char *data, unsigned char length)   // smethod_5
{
	char out[64] = {0};
	char in[64] = {0};
	int outLen = length + 2;
	int inLen = 2;
	int ok;

	out[0] = 0x41;
	out[1] = length;
	memcpy(&out[2], data, length);
	if (UsbTransfer(out, outLen, in, inLen) == 1 && inLen == 2)
		ok = 1;
}

int GetTime()                                                   // smethod_6
{
	DWORD t = timeGetTime();
	return t;
}

// Polls register reg until (value & mask) == want; returns 1 (code 2) when ctx->timeout ms pass first.
// The last value read goes to *status.
int WaitReg(unsigned char *status, unsigned short reg, unsigned char mask, unsigned char want, AtaContext *ctx) // smethod_7
{
	unsigned char value;
	DWORD start;

	start = timeGetTime();
	while (((value = ReadReg8(reg)) & mask) != want)
	{
		if (timeGetTime() - start >= ctx->timeout)
		{
			if (status)
				*status = value;
			ctx->result.code = 2;
			return 1;
		}
	}
	if (status)
		*status = value;
	return 0;
}

// Issues command cmd: waits for the device (BSY and DRQ clear, the ready bits set), selects device dev
// (0 or 16: master or slave; 1 = leave as is), writes the registers in names and waits until BSY clears.
// Returns 1 if the device reports an error (and reads the registers back for IDENTIFY DEVICE and READ
// SECTORS) or on a timeout; else reads the registers out names.
int AtaCommand(unsigned char cmd, unsigned char dev, AtaTaskFile *in, AtaTaskFile *out, unsigned char ready, AtaContext *ctx) // smethod_8
{
	if (WaitReg(NULL, ctx->regs.altStatus, ready | 0x88, ready, ctx))
	{
		ctx->result.code = 2;
		return 1;
	}
	if (in)
	{
		if (in->flags & 1)
		{
			if (in->flags & 0x80)
				WriteReg8(ctx->regs.features, in->features >> 8);
			WriteReg8(ctx->regs.features, in->features);
		}
		if (in->flags & 2)
		{
			if (in->flags & 0x80)
				WriteReg8(ctx->regs.count, in->count >> 8);
			WriteReg8(ctx->regs.count, in->count);
		}
		if (in->flags & 4)
		{
			if (in->flags & 0x80)
				WriteReg8(ctx->regs.lbaLow, in->lbaLow >> 8);
			WriteReg8(ctx->regs.lbaLow, in->lbaLow);
		}
		if (in->flags & 8)
		{
			if (in->flags & 0x80)
				WriteReg8(ctx->regs.lbaMid, in->lbaMid >> 8);
			WriteReg8(ctx->regs.lbaMid, in->lbaMid);
		}
		if (in->flags & 0x10)
		{
			if (in->flags & 0x80)
				WriteReg8(ctx->regs.lbaHigh, in->lbaHigh >> 8);
			WriteReg8(ctx->regs.lbaHigh, in->lbaHigh);
		}
	}
	if (in && (in->flags & 0x20))
	{
		if (in->flags & 0x80)
			WriteReg8(ctx->regs.device, in->device >> 8);
		if (dev == 0)
			WriteReg8(ctx->regs.device, in->device & ~0x10);
		else if (dev == 0x10)
			WriteReg8(ctx->regs.device, in->device | 0x10);
		else
			WriteReg8(ctx->regs.device, in->device);
		if (WaitReg(NULL, ctx->regs.altStatus, ready | 0x88, ready, ctx))
			return 1;
	}
	else if (dev != 1 && (ReadReg8(ctx->regs.device) & 0x10) != dev)
	{
		if (in && (in->flags & 0x80))
			WriteReg8(ctx->regs.device, 0);
		WriteReg8(ctx->regs.device, dev);
		if (WaitReg(NULL, ctx->regs.altStatus, ready | 0x88, ready, ctx))
			return 1;
	}
	WriteReg8(ctx->regs.command, cmd);
	if (cmd != 0x90)
		Sleep(1);
	else
		Sleep(2);
	if (WaitReg(&ctx->result.status, ctx->regs.altStatus, 0x80, 0, ctx))
		return 1;
	if (ctx->result.status & 0x21)
	{
		ctx->result.error = ReadReg8(ctx->regs.error);
		if (cmd == 0xEC || cmd == 0x20)
		{
			ctx->device = ReadReg8(ctx->regs.device);
			ctx->lbaHigh = ReadReg8(ctx->regs.lbaHigh);
			ctx->lbaMid = ReadReg8(ctx->regs.lbaMid);
			ctx->lbaLow = ReadReg8(ctx->regs.lbaLow);
			ctx->count = ReadReg8(ctx->regs.count);
		}
		ctx->result.code = 0;
		return 1;
	}
	if (cmd == 0x90 || cmd == 8)
	{
		ctx->result.error = ReadReg8(ctx->regs.error);
		ctx->device = ReadReg8(ctx->regs.device);
		ctx->lbaHigh = ReadReg8(ctx->regs.lbaHigh);
		ctx->lbaMid = ReadReg8(ctx->regs.lbaMid);
		ctx->lbaLow = ReadReg8(ctx->regs.lbaLow);
		ctx->count = ReadReg8(ctx->regs.count);
	}
	if (out)
	{
		if (out->flags & 0x20)
			out->device = ReadReg8(ctx->regs.device);
		if (out->flags & 1)
			out->features = ReadReg8(ctx->regs.features);
		if (out->flags & 0x10)
			out->lbaHigh = ReadReg8(ctx->regs.lbaHigh);
		if (out->flags & 8)
			out->lbaMid = ReadReg8(ctx->regs.lbaMid);
		if (out->flags & 4)
			out->lbaLow = ReadReg8(ctx->regs.lbaLow);
		if (out->flags & 2)
			out->count = ReadReg8(ctx->regs.count);
		if (out->flags & 0x80)
		{
			if (out->flags & 0x20)
				out->device = out->device | (ReadReg8(ctx->regs.device) << 8);
			if (out->flags & 1)
				out->features = out->features | (ReadReg8(ctx->regs.features) << 8);
			if (out->flags & 0x10)
				out->lbaHigh = out->lbaHigh | (ReadReg8(ctx->regs.lbaHigh) << 8);
			if (out->flags & 8)
				out->lbaMid = out->lbaMid | (ReadReg8(ctx->regs.lbaMid) << 8);
			if (out->flags & 4)
				out->lbaLow = out->lbaLow | (ReadReg8(ctx->regs.lbaLow) << 8);
			if (out->flags & 2)
				out->count = out->count | (ReadReg8(ctx->regs.count) << 8);
		}
	}
	return 0;
}

// Reads a command's data into buf, DRQ block by DRQ block, until *done reaches total or the device stops
// asking (DRQ clear). len is the block size; 0 = the device's byte count (lbaHigh:lbaMid, ATAPI). The
// width comes from ctx->mode; the X360USB (register 0) reads 64-byte blocks. Keeps the release's slips:
// the 8-bit loop runs to n whatever len is, and the 32-bit mode reads memory at the port's address.
int PioDataIn(void *buf, unsigned int *done, unsigned int total, unsigned int len, AtaContext *ctx) // smethod_9
{
	unsigned char block[64] = {0};
	unsigned int i, j, n, rem, blocks;
	unsigned char byteCount;

	*done = 0;
	if (len == 0)
		byteCount = 1;
	else
		byteCount = 0;
	for (;;)
	{
		if (WaitReg(&ctx->result.status, ctx->regs.altStatus, 0x80, 0, ctx))
			return 1;
		if ((ctx->result.status & 8) == 0)
		{
			if (ctx->result.status & 0x21)
			{
				ctx->result.error = ReadReg8(ctx->regs.error);
				ctx->result.code = 0;
				return 1;
			}
			return 0;
		}
		if (byteCount)
			len = (ReadReg8(ctx->regs.lbaHigh) << 8) | ReadReg8(ctx->regs.lbaMid);
		if (total - *done < len)
			len = total - *done;
		if (ctx->mode == 0)
		{
			n = len >> 2;
			for (i = 0; i < n; i++)
				((unsigned int*)buf)[i] = *(unsigned int*)ctx->regs.data;
		}
		else if (ctx->mode == 1)
		{
			if (ctx->regs.data == 0)
			{
				blocks = len / 64;
				rem = len % 64;
				for (i = 0; i < blocks; i++)
				{
					UsbReadBlock2(block, 64);
					for (j = 0; j < 64; j++)
						((unsigned char*)buf)[j + i * 64] = block[j];
				}
				memset(block, 0, 64);
				if (rem)
				{
					UsbReadBlock2(block, rem);
					for (j = 0; j < rem; j++)
						((unsigned char*)buf)[j + blocks * 64] = block[j];
				}
			}
			else
			{
				n = len >> 1;
				for (i = 0; i < n; i++)
					((unsigned short*)buf)[i] = ReadReg16(ctx->regs.data);
			}
		}
		else
		{
			for (i = 0; i < n; i++)
				((unsigned char*)buf)[i] = ReadReg8(ctx->regs.data);
		}
		if (ctx->mode == 0)
		{
			n = len & 3;
			if (n)
			{
				if (n > 1)
				{
					*(unsigned short*)((unsigned int*)buf + i) = ReadReg16(ctx->regs.data);
					if (n > 2)
						*(unsigned char*)((unsigned int*)buf + i + 1) = ReadReg8(ctx->regs.data);
				}
				else
					*(unsigned char*)((unsigned int*)buf + i) = ReadReg8(ctx->regs.data);
			}
		}
		else if (ctx->mode == 1 && ctx->regs.data != 0 && n == (len & 1))
			*(unsigned char*)((unsigned short*)buf + i) = ReadReg8(ctx->regs.data);
		*done = *done + len;
		if (*done >= total)
			return 0;
		buf = (unsigned char*)buf + len;
		ReadReg8(ctx->regs.altStatus);
	}
}

// PioDataIn's counterpart: writes buf to the device; the X360USB (register 0) takes 56-byte blocks.
int PioDataOut(void *buf, unsigned int *done, unsigned int total, unsigned int len, AtaContext *ctx) // smethod_10
{
	unsigned char block[56] = {0};
	unsigned int i, j, n, rem, blocks;
	unsigned char byteCount;

	*done = 0;
	if (len == 0)
		byteCount = 1;
	else
		byteCount = 0;
	for (;;)
	{
		if (WaitReg(&ctx->result.status, ctx->regs.altStatus, 0x80, 0, ctx))
			return 1;
		if ((ctx->result.status & 8) == 0)
		{
			if (ctx->result.status & 0x21)
			{
				ctx->result.error = ReadReg8(ctx->regs.error);
				ctx->result.code = 0;
				return 1;
			}
			return 0;
		}
		if (byteCount)
			len = (ReadReg8(ctx->regs.lbaHigh) << 8) | ReadReg8(ctx->regs.lbaMid);
		if (total - *done < len)
			len = total - *done;
		if (ctx->mode == 0)
		{
			n = len >> 2;
			for (i = 0; i < n; i++)
				*(unsigned int*)ctx->regs.data = ((unsigned int*)buf)[i];
		}
		else if (ctx->mode == 1)
		{
			if (ctx->regs.data == 0)
			{
				blocks = len / 56;
				rem = len % 56;
				n = len >> 1;
				for (i = 0; i < blocks; i++)
				{
					for (j = 0; j < 56; j++)
						block[j] = ((unsigned char*)buf)[j + i * 56];
					UsbWriteBlock(block, 56);
				}
				memset(block, 0, 56);
				if (rem)
				{
					for (j = 0; j < rem; j++)
						block[j] = ((unsigned char*)buf)[j + blocks * 56];
					UsbWriteBlock(block, rem);
				}
			}
			else
			{
				n = len >> 1;
				for (i = 0; i < n; i++)
					WriteReg16(ctx->regs.data, ((unsigned short*)buf)[i]);
			}
		}
		else
		{
			for (i = 0; i < n; i++)
				WriteReg8(ctx->regs.data, ((unsigned char*)buf)[i]);
		}
		if (ctx->mode == 0)
		{
			n = len & 3;
			if (n)
			{
				if (n > 1)
				{
					WriteReg16(ctx->regs.data, *(unsigned short*)((unsigned int*)buf + i));
					if (n > 2)
						WriteReg8(ctx->regs.data, *(unsigned char*)((unsigned int*)buf + i + 1));
				}
				else
					WriteReg8(ctx->regs.data, *(unsigned char*)((unsigned int*)buf + i));
			}
		}
		else if (ctx->mode == 1 && ctx->regs.data != 0 && n == (len & 1))
			WriteReg8(ctx->regs.data, *(unsigned char*)((unsigned short*)buf + i));
		*done = *done + len;
		if (*done >= total)
			return 0;
		buf = (unsigned char*)buf + len;
		ReadReg8(ctx->regs.altStatus);
	}
}

// An ATA command without data (the second-last parameter is unused).
int AtaNonData(unsigned char cmd, unsigned char dev, AtaTaskFile *in, AtaTaskFile *out, unsigned char ready, unsigned char unused, AtaContext *ctx) // smethod_11
{
	int result;

	result = AtaCommand(cmd, dev, in, out, ready, ctx);
	return result;
}

// An ATA command that reads data (the second-last parameter is unused).
int AtaDataIn(unsigned char cmd, unsigned char dev, AtaTaskFile *in, AtaTaskFile *out, unsigned char ready, void *buf, unsigned int *done, unsigned int total, unsigned int len, unsigned char unused, AtaContext *ctx) // smethod_12
{
	int result;

	result = AtaCommand(cmd, dev, in, out, ready, ctx);
	if (result == 0)
		result = PioDataIn(buf, done, total, len, ctx);
	return result;
}

// An ATA command that writes data (the second-last parameter is unused).
int AtaDataOut(unsigned char cmd, unsigned char dev, AtaTaskFile *in, AtaTaskFile *out, unsigned char ready, void *buf, unsigned int *done, unsigned int total, unsigned int len, unsigned char unused, AtaContext *ctx) // smethod_13
{
	int result;

	result = AtaCommand(cmd, dev, in, out, ready, ctx);
	if (result == 0)
		result = PioDataOut(buf, done, total, len, ctx);
	return result;
}

// Sends an ATAPI command: PACKET (0xA0) with the byte count limit byteCount (0 = none given), then the
// cdbLen-byte CDB; waits until BSY clears. Returns 1 on an error (code 1: the CDB wasn't all taken).
int AtapiPacket(unsigned char *cdb, unsigned int cdbLen, unsigned char dev, unsigned short byteCount, AtaContext *ctx) // smethod_14
{
	unsigned int done;
	AtaTaskFile regs;

	regs.flags = 3;
	regs.features = 0;
	regs.count = 0;
	if (byteCount)
	{
		regs.flags = regs.flags | 0x18;
		regs.lbaMid = byteCount & 0xFF;
		regs.lbaHigh = byteCount >> 8;
	}
	if (AtaCommand(0xA0, dev, &regs, NULL, 0, ctx))
	{
		ctx->result.code = 0;
		return 1;
	}
	if (PioDataOut(cdb, &done, cdbLen, 0x200, ctx))
	{
		ctx->result.code = 0;
		return 1;
	}
	if (done != cdbLen)
	{
		ctx->result.code = 1;
		return 1;
	}
	ReadReg8(ctx->regs.altStatus);
	if (WaitReg(&ctx->result.status, ctx->regs.altStatus, 0x80, 0, ctx))
		return 1;
	if (ctx->result.status & 0x21)
	{
		ctx->result.error = ReadReg8(ctx->regs.error);
		ctx->result.code = 0;
		return 1;
	}
	return 0;
}

// An ATAPI command without data (the fourth parameter is unused).
int AtapiNonData(unsigned char *cdb, unsigned int cdbLen, unsigned char dev, unsigned char unused, AtaContext *ctx) // smethod_15
{
	int result;

	result = AtapiPacket(cdb, cdbLen, dev, 0, ctx);
	return result;
}

// An ATAPI command that reads data (the second-last parameter is unused).
int AtapiDataIn(unsigned char *cdb, unsigned int cdbLen, unsigned char dev, unsigned short byteCount, void *buf, unsigned int *done, unsigned int total, unsigned char unused, AtaContext *ctx) // smethod_16
{
	int result;

	result = AtapiPacket(cdb, cdbLen, dev, byteCount, ctx);
	if (result == 0)
	{
		Sleep(50);
		result = PioDataIn(buf, done, total, 0, ctx);
	}
	return result;
}

// An ATAPI command that writes data (the second-last parameter is unused).
int AtapiDataOut(unsigned char *cdb, unsigned int cdbLen, unsigned char dev, unsigned short byteCount, void *buf, unsigned int *done, unsigned int total, unsigned char unused, AtaContext *ctx) // smethod_17
{
	int result;

	result = AtapiPacket(cdb, cdbLen, dev, byteCount, ctx);
	if (result == 0)
	{
		Sleep(50);
		result = PioDataOut(buf, done, total, 0, ctx);
	}
	return result;
}

void PrintAtaErrorCode(FILE *file, int code)                    // smethod_18
{
	fprintf(file, ataErrorMsg[code]);
}

// Describes a command's result: its code, or the status and error registers.
void PrintAtaResult(FILE *file, AtaResult *result)             // smethod_19
{
	unsigned char bit;

	if (result->code)
	{
		PrintAtaErrorCode(file, result->code);
		fprintf(file, "\n");
	}
	else if ((result->status & 0x20) == 0 && (result->status & 1) == 0)
		fprintf(file, "no error\n");
	else
	{
		if (result->status & 0x20)
			fprintf(file, "a device fault occured\n");
		if ((result->status & 1) || (result->status & 0x20))
		{
			if (result->error & 4)
				fprintf(file, "the device aborted the command\n");
			fprintf(file, "error register: 0x%02X (MSB ", result->error);
			for (bit = 0; bit < 8; bit++)
			{
				if ((result->error & (0x80 >> bit)) == 0)
					fprintf(file, "0");
				else
					fprintf(file, "1");
			}
			fprintf(file, " LSB)\n");
		}
	}
}

// The registers of the channel at port base (the control block's port is unused: altStatus is base + 7).
void SetAtaRegs(AtaRegisters *regs, unsigned short base, unsigned short control) // smethod_20
{
	regs->altStatus = base + 7;
	regs->command = base + 7;
	regs->data = base;
	regs->device = base + 6;
	regs->error = base + 1;
	regs->features = base + 1;
	regs->lbaHigh = base + 5;
	regs->lbaLow = base + 3;
	regs->lbaMid = base + 4;
	regs->count = base + 2;
	regs->status = base + 7;
}

void InitAtaContext(AtaContext *ctx, unsigned short base, unsigned short control, unsigned char mode, unsigned int timeout) // smethod_21
{
	SetAtaRegs(&ctx->regs, base, control);
	ctx->mode = mode;
	memset(&ctx->result, 0, sizeof(AtaResult));
	memset(&ctx->count, 0, 5);
	ctx->timeout = timeout;
}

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
