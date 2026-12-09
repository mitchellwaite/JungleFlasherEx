// The global functions the forms call: the ATA layer (ata.cpp), port I/O (portio.cpp), device enumeration
// (devinst.cpp, setupdi.cpp) and the AES (crypto.cpp). Their definitions are the declarations;
// a mismatch here is a link error.

#pragma once

#include "structs.h"

// ata.cpp
unsigned char ReadReg8(unsigned short reg);                                    // smethod_0
unsigned short ReadReg16(unsigned short reg);                                  // smethod_1
void WriteReg8(unsigned short reg, unsigned char value);                       // smethod_2
void WriteReg16(unsigned short reg, unsigned short value);                     // smethod_3
int GetTime();                                                                 // smethod_6
int PioDataIn(void *buf, unsigned int *done, unsigned int total, unsigned int len, AtaContext *ctx); // smethod_9
int AtaNonData(unsigned char cmd, unsigned char dev, AtaTaskFile *in, AtaTaskFile *out, unsigned char ready,
	unsigned char unused, AtaContext *ctx);                                    // smethod_11
int AtaDataIn(unsigned char cmd, unsigned char dev, AtaTaskFile *in, AtaTaskFile *out, unsigned char ready, void *buf,
	unsigned int *done, unsigned int total, unsigned int len, unsigned char unused, AtaContext *ctx); // smethod_12
int AtapiNonData(unsigned char *cdb, unsigned int cdbLen, unsigned char dev, unsigned char unused,
	AtaContext *ctx);                                                          // smethod_15
int AtapiDataIn(unsigned char *cdb, unsigned int cdbLen, unsigned char dev, unsigned short byteCount, void *buf,
	unsigned int *done, unsigned int total, unsigned char unused, AtaContext *ctx); // smethod_16
int AtapiDataOut(unsigned char *cdb, unsigned int cdbLen, unsigned char dev, unsigned short byteCount, void *buf,
	unsigned int *done, unsigned int total, unsigned char unused, AtaContext *ctx); // smethod_17
void InitAtaContext(AtaContext *ctx, unsigned short base, unsigned short control, unsigned char mode,
	unsigned int timeout);                                                     // smethod_21

// setupdi.cpp
int FindPciAtaChannels(AtaChannelInfo* channels, int count, unsigned short max); // smethod_85
int FindPciSataChannels(AtaChannelInfo* channels, int count, unsigned short max); // smethod_86

// devinst.cpp
int FindCommPorts(CommPortInfo *ports, int count, unsigned short max);         // smethod_118
int ReenumerateDevices();                                                      // smethod_121
int RemoveDriveByLetter(unsigned char *letter);                                // smethod_122
int DisableDriveByLetter(unsigned char *letter);                               // smethod_124
int EnableCdromDevices();                                                      // smethod_125

// devinst.cpp: the USB device walk
int EnumerateUsbDevices();                                                     // smethod_131

// portio.cpp, and devinst.cpp's portio IOCTLs (PortioWrite54 to PortioQuery98)
extern PortioDriver portDriver;                                                // gstruct101_0
int PortioWrite54(HANDLE h, int value);                                        // smethod_135
int PortioWrite5C(HANDLE h, unsigned char value);                              // smethod_137
int PortioWrite0C(HANDLE h, unsigned char value);                              // smethod_138
int PortioQuery98(HANDLE h, unsigned char* data);                              // smethod_139
int GetExeFolder(char* path);                                                  // smethod_146
int InstallDriver(char* path, char* name);                                     // smethod_147
int RemoveDriver(char* name);                                                  // smethod_148
int OpenPortio(HANDLE& h);                                                     // smethod_149
int ClosePortio(HANDLE h);                                                     // smethod_150
unsigned int LastPciBus();                                                     // smethod_157

// crypto.cpp
int rijndaelKeySetupEnc(unsigned int rk[], const unsigned char cipherKey[], int keyBits);   // smethod_142
int rijndaelKeySetupDec(unsigned int rk[], const unsigned char cipherKey[], int keyBits);   // smethod_143
void rijndaelEncrypt(const unsigned int rk[], int Nr, const unsigned char pt[16], unsigned char ct[16]);   // smethod_144
void rijndaelDecrypt(const unsigned int rk[], int Nr, const unsigned char ct[16], unsigned char pt[16]);   // smethod_145
