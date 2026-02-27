#pragma once

#include "ICipher.h"
#include <vector>

using namespace Org::BouncyCastle::Crypto;
using namespace Org::BouncyCastle::Crypto::Parameters;
using namespace Org::BouncyCastle::Crypto::Engines;

namespace Client::Data::ModulusCryptor
{
	class TEACipher : public ICipher
	{
	private:
		IBlockCipher *const cipher;
		KeyParameter *const keyParam;

	public:
		virtual ~TEACipher()
		{
			delete cipher;
			delete keyParam;
		}

		TEACipher(std::vector<unsigned char> &key);

		int GetBlockSize() override;

		void BlockDecrypt(std::vector<unsigned char> &inBuf, int len, std::vector<unsigned char> &outBuf) override;

		void Init() override;
	};

}
