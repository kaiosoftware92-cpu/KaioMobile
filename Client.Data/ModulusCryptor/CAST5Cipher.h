#pragma once

#include "ICipher.h"
#include <vector>

using namespace Org::BouncyCastle::Crypto::Engines;
using namespace Org::BouncyCastle::Crypto::Parameters;
using namespace Org::BouncyCastle::Crypto;

namespace Client::Data::ModulusCryptor
{
	class CAST5Cipher : public ICipher
	{
	private:
		IBlockCipher *const cipher;
		KeyParameter *const keyParam;

	public:
		virtual ~CAST5Cipher()
		{
			delete cipher;
			delete keyParam;
		}

		CAST5Cipher(std::vector<unsigned char> &key);

		int GetBlockSize() override;

		void BlockDecrypt(std::vector<unsigned char> &inBuf, int len, std::vector<unsigned char> &outBuf) override;

		void Init() override;
	};

}
