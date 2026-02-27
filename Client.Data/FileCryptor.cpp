#include "FileCryptor.h"

namespace Client::Data
{

std::vector<unsigned char> FileCryptor::MAP_XOR_KEY = {0xD1, 0x73, 0x52, 0xF6, 0xD2, 0x9A, 0xCB, 0x27, 0x3E, 0xAF, 0x59, 0x31, 0x37, 0xB3, 0xE7, 0xA2};

	std::vector<unsigned char> FileCryptor::Decrypt(std::vector<unsigned char> &src)
	{
		auto dst = std::vector<unsigned char>(src.size());
		unsigned short mapKey = 0x5E;
		for (int i = 0; i < src.size(); ++i)
		{
			dst[i] = static_cast<unsigned char>((src[i] ^ MAP_XOR_KEY[i % 16]) - mapKey);
			mapKey = static_cast<unsigned short>(src[i] + 0x3D & 0xFF);
		}
		return dst;
	}
}
