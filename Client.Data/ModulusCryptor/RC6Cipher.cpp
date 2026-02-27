#include "RC6Cipher.h"

using namespace Org::BouncyCastle::Crypto::Engines;
using namespace Org::BouncyCastle::Crypto::Parameters;
using namespace Org::BouncyCastle::Crypto;

namespace Client::Data::ModulusCryptor
{

	RC6Cipher::RC6Cipher(std::vector<unsigned char> &key) : cipher(new RC6Engine()), keyParam(new KeyParameter(key[..16]))
	{
	}

	int RC6Cipher::GetBlockSize()
	{
		return cipher->GetBlockSize();
	}

	void RC6Cipher::Init()
	{
		cipher->Init(false, keyParam);
	}

	void RC6Cipher::BlockDecrypt(std::vector<unsigned char> &inBuf, int len, std::vector<unsigned char> &outBuf)
	{
		int blockSize = cipher->GetBlockSize();
		for (int i = 0; i < len; i += blockSize)
		{
			cipher->ProcessBlock(inBuf, i, outBuf, i);
		}
	}
}
