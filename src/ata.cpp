// JungleFlasher's drive register access (through the X360USB or the portio driver), ATA command helpers
// with timeouts, and logging (reference: <Module>::smethod_0 to 21). smethod_4 and 5 are a second copy of
// usbdev.cpp's block read and the block write that does copy its data.
// A stub (its body calls PilotStub()) has the reference's signature and is replaced by the function
// when it is written; reference names (smethod_N) until then, paired by name (src/pairs.txt).

#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>
#include <string.h>
#include "structs.h"

#using <mscorlib.dll>

#pragma comment(lib, "winmm.lib")

void PilotStub();
int UsbTransfer(char *out, int outLen, char *in, int inLen);   // usbdev.cpp

unsigned char smethod_0(unsigned short ushort_0)
{
	PilotStub();
	return 0;
}

unsigned short smethod_1(unsigned short ushort_0)
{
	PilotStub();
	return 0;
}

void smethod_2(unsigned short ushort_0, unsigned char byte_0)
{
	PilotStub();
}

void smethod_3(unsigned short ushort_0, unsigned short ushort_1)
{
	PilotStub();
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

int smethod_7(unsigned char* pByte_0, unsigned short ushort_0, unsigned char byte_0, unsigned char byte_1, GStruct3* pGstruct3_0)
{
	PilotStub();
	return 0;
}

int smethod_8(unsigned char byte_0, unsigned char byte_1, GStruct4* pGstruct4_0, GStruct4* pGstruct4_1, unsigned char byte_2, GStruct3* pGstruct3_0)
{
	PilotStub();
	return 0;
}

int smethod_9(void* pVoid_0, unsigned int* pUint_0, unsigned int uint_2, unsigned int uint_3, GStruct3* pGstruct3_0)
{
	PilotStub();
	return 0;
}

int smethod_10(void* pVoid_0, unsigned int* pUint_0, unsigned int uint_2, unsigned int uint_3, GStruct3* pGstruct3_0)
{
	PilotStub();
	return 0;
}

int smethod_11(unsigned char byte_0, unsigned char byte_1, GStruct4* pGstruct4_0, GStruct4* pGstruct4_1, unsigned char byte_2, unsigned char byte_3, GStruct3* pGstruct3_0)
{
	PilotStub();
	return 0;
}

int smethod_12(unsigned char byte_0, unsigned char byte_1, GStruct4* pGstruct4_0, GStruct4* pGstruct4_1, unsigned char byte_2, void* pVoid_0, unsigned int* pUint_0, unsigned int uint_2, unsigned int uint_3, unsigned char byte_3, GStruct3* pGstruct3_0)
{
	PilotStub();
	return 0;
}

int smethod_13(unsigned char byte_0, unsigned char byte_1, GStruct4* pGstruct4_0, GStruct4* pGstruct4_1, unsigned char byte_2, void* pVoid_0, unsigned int* pUint_0, unsigned int uint_2, unsigned int uint_3, unsigned char byte_3, GStruct3* pGstruct3_0)
{
	PilotStub();
	return 0;
}

int smethod_14(unsigned char* pByte_0, unsigned int uint_2, unsigned char byte_0, unsigned short ushort_0, GStruct3* pGstruct3_0)
{
	PilotStub();
	return 0;
}

int smethod_15(unsigned char* pByte_0, unsigned int uint_2, unsigned char byte_0, unsigned char byte_1, GStruct3* pGstruct3_0)
{
	PilotStub();
	return 0;
}

int smethod_16(unsigned char* pByte_0, unsigned int uint_2, unsigned char byte_0, unsigned short ushort_0, void* pVoid_0, unsigned int* pUint_0, unsigned int uint_3, unsigned char byte_1, GStruct3* pGstruct3_0)
{
	PilotStub();
	return 0;
}

int smethod_17(unsigned char* pByte_0, unsigned int uint_2, unsigned char byte_0, unsigned short ushort_0, void* pVoid_0, unsigned int* pUint_0, unsigned int uint_3, unsigned char byte_1, GStruct3* pGstruct3_0)
{
	PilotStub();
	return 0;
}

void smethod_18(FILE* pGstruct5_0, int int_43)
{
	PilotStub();
}

void smethod_19(FILE* pGstruct5_0, GStruct6* pGstruct6_0)
{
	PilotStub();
}

void smethod_20(GStruct7* pGstruct7_0, unsigned short ushort_0, unsigned short ushort_1)
{
	PilotStub();
}

void smethod_21(GStruct3* pGstruct3_0, unsigned short ushort_0, unsigned short ushort_1, unsigned char byte_0, unsigned int uint_2)
{
	PilotStub();
}
