#include "IDEACipher.h"

using namespace Org::BouncyCastle::Crypto::Engines;
using namespace Org::BouncyCastle::Crypto::Parameters;
using namespace Org::BouncyCastle::Crypto;

namespace Client::Data::ModulusCryptor
{

	IDEACipher::IDEACipher(std::vector<unsigned char> &key) : cipher(new IdeaEngine()), keyParam(new KeyParameter(key.Take(16)->ToArray())) / * IDEA utiliza una clave de 128 bits */
	{
	}

	int IDEACipher::GetBlockSize()
	{
		return cipher->GetBlockSize(); // Generalmente 8 bytes para IDEA
	}

	void IDEACipher::BlockDecrypt(std::vector<unsigned char> &inBuf, int len, std::vector<unsigned char> &outBuf)
	{

		int blockSize = cipher->GetBlockSize();
		for (int i = 0; i < len; i += blockSize)
		{
			cipher->ProcessBlock(inBuf, i, outBuf, i);
		}
	}

	void IDEACipher::Init()
	{
		cipher->Init(false, keyParam);
	}
}
