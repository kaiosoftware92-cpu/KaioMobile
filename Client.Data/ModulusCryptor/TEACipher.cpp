#include "TEACipher.h"

using namespace Org::BouncyCastle::Crypto;
using namespace Org::BouncyCastle::Crypto::Parameters;
using namespace Org::BouncyCastle::Crypto::Engines;

namespace Client::Data::ModulusCryptor
{

	TEACipher::TEACipher(std::vector<unsigned char> &key) : cipher(new TeaEngine()), keyParam(new KeyParameter(key[..16]))
	{
	}

	int TEACipher::GetBlockSize()
	{
		return cipher->GetBlockSize();
	}

	void TEACipher::BlockDecrypt(std::vector<unsigned char> &inBuf, int len, std::vector<unsigned char> &outBuf)
	{

		int blockSize = cipher->GetBlockSize();
		for (int i = 0; i < len; i += blockSize)
		{
			cipher->ProcessBlock(inBuf, i, outBuf, i);
		}
	}

	void TEACipher::Init()
	{
		cipher->Init(false, keyParam);
	}
}
