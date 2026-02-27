#pragma once

#include "ICipher.h"
#include <vector>

using namespace Org::BouncyCastle::Crypto::Engines;
using namespace Org::BouncyCastle::Crypto::Parameters;
using namespace Org::BouncyCastle::Crypto;

namespace Client::Data::ModulusCryptor
{
	class GOSTCipher : public ICipher
	{
	private:
		IBlockCipher *const cipher;
		ICipherParameters *const keyParam;

	public:
		virtual ~GOSTCipher()
		{
			delete cipher;
			delete keyParam;
		}

		GOSTCipher(std::vector<unsigned char> &key);

		int GetBlockSize() override;

		void BlockDecrypt(std::vector<unsigned char> &inBuf, int len, std::vector<unsigned char> &outBuf) override;

		void Init() override;
	};

}
