#pragma once

#include <vector>

namespace Client::Data::ModulusCryptor
{
	class ICipher
	{
	public:
		virtual int GetBlockSize() = 0;
		virtual void BlockDecrypt(std::vector<unsigned char> &inBuf, int len, std::vector<unsigned char> &outBuf) = 0;

		virtual void Init() = 0;
	};

}
