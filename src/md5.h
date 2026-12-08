#pragma once
// MD5 as JungleFlasher links it: the RSA Data Security, Inc. MD5 Message-Digest Algorithm reference
// code (RFC 1321) as members of a class, the layout the "md5wrapper" helper uses.
// Reference: ns0.GStruct102 (MD5, 1 byte), ns0.GStruct103 (MD5_CTX, 88 bytes).

typedef unsigned char *POINTER;
typedef unsigned short int UINT2;
typedef unsigned long int UINT4;

typedef struct
{
	UINT4 state[4];
	UINT4 count[2];
	unsigned char buffer[64];
} MD5_CTX;

class MD5
{
	private:
		void MD5Transform (UINT4 [4], unsigned char [64]);
		void Encode (unsigned char *, UINT4 *, unsigned int);
		void Decode (UINT4 *, unsigned char *, unsigned int);
		void MD5_memcpy (POINTER, POINTER, unsigned int);
		void MD5_memset (POINTER, int, unsigned int);
	public:
		void MD5Init (MD5_CTX *);
		void MD5Update (MD5_CTX *, unsigned char *, unsigned int);
		void MD5Final (unsigned char [16], MD5_CTX *);
	MD5(){};
};
