#include "CAST5Cipher.h"

using namespace Org::BouncyCastle::Crypto::Engines;
using namespace Org::BouncyCastle::Crypto::Parameters;
using namespace Org::BouncyCastle::Crypto;

namespace Client::Data::ModulusCryptor
{

	CAST5Cipher::CAST5Cipher(std::vector<unsigned char> &key) : cipher(new Cast5Engine()), keyParam(new KeyParameter(key.Take(16)->ToArray())) / * CAST5 utiliza una clave de hasta 128 bits */
	{

	}

	int CAST5Cipher::GetBlockSize()
	{
		return cipher->GetBlockSize(); // Generalmente 8 bytes para CAST5
	}

	void CAST5Cipher::BlockDecrypt(std::vector<unsigned char> &inBuf, int len, std::vector<unsigned char> &outBuf)
	{

		int blockSize = cipher->GetBlockSize();
		for (int i = 0; i < len; i += blockSize)
		{
			cipher->ProcessBlock(inBuf, i, outBuf, i);
		}
	}

	void CAST5Cipher::Init()
	{
		cipher->Init(false, keyParam);
	}
}
