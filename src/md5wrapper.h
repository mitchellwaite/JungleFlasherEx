#pragma once
// JungleFlasher's MD5 helper class (reference: ns0.GStruct93, 4 bytes; <Module>::smethod_109 to 116):
// the "md5wrapper" layout, with two methods the JungleFlasher author added.

#include <string>

class MD5;

class md5wrapper
{
	private:
		MD5 *md5;
		std::string hashit(std::string text);
		std::string convToString(unsigned char *bytes);
	public:
		md5wrapper();
		~md5wrapper();
		std::string getHashFromString(std::string text);
		std::string getHashFromFile(std::string filename);
		std::string getHashFromBuffer(unsigned char *data, unsigned int length);
		void getHashFromFile(std::string filename, unsigned char *digest);
};
