// JungleFlasher's MD5 helper (reference: <Module>::smethod_109 to 116), rebuilt from its IL for the
// VS .NET 2003 pilot (docs/PLAN.md phase 3).

// No <windows.h> and no #using: a fault clause's class token is the unit's own TypeRef index of
// System.ClassReferenceNull, which the linker leaves as it is, so the unit's count of TypeRefs shows
// (docs/DECOMPILATION.md, "Fault clauses"). The project's References, forced #usings (/FU), give this unit a
// TypeRef to System.Object, and with it the release's count (phase E). Without them it took <windows.h>'s
// _GUID (WIN32_LEAN_AND_MEAN) to make the count up.
#include <stdio.h>
#include <string.h>
#include "md5wrapper.h"
#include "md5.h"

std::string md5wrapper::hashit(std::string text)                // smethod_109
{
	MD5_CTX ctx;
	md5->MD5Init(&ctx);
	md5->MD5Update(&ctx, (unsigned char*)text.c_str(), text.length());
	unsigned char buff[16] = "";
	md5->MD5Final((unsigned char*)buff, &ctx);
	return convToString(buff);
}

std::string md5wrapper::convToString(unsigned char *bytes)       // smethod_110
{
	char asciihash[33];
	int p = 0;
	for (int i = 0; i < 16; i++)
	{
		::sprintf(&asciihash[p], "%02x", bytes[i]);
		p += 2;
	}
	asciihash[32] = '\0';
	return std::string(asciihash);
}

md5wrapper::md5wrapper()                                        // smethod_111
{
	md5 = new MD5();
}

md5wrapper::~md5wrapper()                                       // smethod_112
{
	delete md5;
}

std::string md5wrapper::getHashFromString(std::string text)     // smethod_113
{
	return this->hashit(text);
}

std::string md5wrapper::getHashFromFile(std::string filename)   // smethod_114
{
	FILE *file;
	MD5_CTX context;
	int len;
	unsigned char buffer[1024], digest[16];

	if ((file = fopen(filename.c_str(), "rb")) == NULL)
		return "-1";
	md5->MD5Init(&context);
	while (len = fread(buffer, 1, 1024, file))
		md5->MD5Update(&context, buffer, len);
	md5->MD5Final(digest, &context);
	fclose(file);
	return convToString(digest);
}

std::string md5wrapper::getHashFromBuffer(unsigned char *data, unsigned int length)  // smethod_115
{
	MD5_CTX context;
	unsigned char buffer[1024], digest[16];
	int blocks, rest, i;

	md5->MD5Init(&context);
	blocks = length / 1024;
	rest = length % 1024;
	for (i = 0; i < blocks; i++)
	{
		memcpy(buffer, data + i * 1024, 1024);
		md5->MD5Update(&context, buffer, 1024);
	}
	if (rest)
	{
		memcpy(buffer, data + blocks * 1024, rest);
		md5->MD5Update(&context, buffer, rest);
	}
	md5->MD5Final(digest, &context);
	return convToString(digest);
}

void md5wrapper::getHashFromFile(std::string filename, unsigned char *digest)  // smethod_116
{
	FILE *file;
	MD5_CTX context;
	int len;
	unsigned char buffer[1024];

	if ((file = fopen(filename.c_str(), "rb")) == NULL)
		return;
	md5->MD5Init(&context);
	while (len = fread(buffer, 1, 1024, file))
		md5->MD5Update(&context, buffer, len);
	md5->MD5Final(digest, &context);
	fclose(file);
}
