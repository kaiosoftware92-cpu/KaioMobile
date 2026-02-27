#include "RC5Cipher.h"

using namespace Org::BouncyCastle::Crypto::Engines;
using namespace Org::BouncyCastle::Crypto::Parameters;
using namespace Org::BouncyCastle::Crypto;

namespace Client::Data::ModulusCryptor
{

	RC5Cipher::RC5Cipher(std::vector<unsigned char> &key) : cipher(new RC532Engine()), keyParam(new RC5Parameters(key[..16], 16))
	{
	}

	int RC5Cipher::GetBlockSize()
	{
		return cipher->GetBlockSize();
	}

	void RC5Cipher::BlockDecrypt(std::vector<unsigned char> &inBuf, int len, std::vector<unsigned char> &outBuf)
	{
		int blockSize = cipher->GetBlockSize();
		for (int i = 0; i < len; i += blockSize)
		{
			cipher->ProcessBlock(inBuf, i, outBuf, i);
		}
	}

	void RC5Cipher::Init()
	{
		cipher->Init(false, keyParam);
	}
}
