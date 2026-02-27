#include "ModulusCryptor.h"
#include "ICipher.h"

namespace Client::Data::ModulusCryptor
{

	std::vector<unsigned char> ModulusCryptor::Decrypt(std::vector<unsigned char> &source)
	{
		if (source.size() < 34)
		{
			throw std::invalid_argument("The source buffer is to short");
		}

		std::vector<unsigned char> buf = static_cast<std::vector<unsigned char>>(source.Clone());

		std::vector<unsigned char> key_1 = Encoding::ASCII->GetBytes(L"webzen#@!01webzen#@!01webzen#@!0");
		std::vector<unsigned char> key_2(32);

		int algorithm_1 = buf[1];
		int algorithm_2 = buf[0];

		int size = buf.size();
		unsigned int data_size = static_cast<unsigned int>(size - 34);

		ICipher *cipher = InitModulusCrypto(algorithm_1, key_1);

		unsigned int block_size = static_cast<unsigned int>(1024 - (1024 % cipher->GetBlockSize()));
		cipher->Init();

		if (data_size > (4 * block_size))
		{
			unsigned int index = 2 + (data_size >> 1);
			std::vector<unsigned char> block(block_size);
			std::copy_n(buf.begin() + index, block_size, block.begin());
			cipher->BlockDecrypt(block, block.size(), block);
			std::copy_n(block.begin(), block_size, buf.begin() + index);
		}

		if (data_size > block_size)
		{
			unsigned int index = static_cast<unsigned int>(size - block_size);
			std::vector<unsigned char> block(block_size);
			std::copy_n(buf.begin() + index, block_size, block.begin());
			cipher->BlockDecrypt(block, block.size(), block);
			std::copy_n(block.begin(), block_size, buf.begin() + index);
			index = 2;
			block = std::vector<unsigned char>(block_size);
			std::copy_n(buf.begin() + index, block_size, block.begin());
			cipher->BlockDecrypt(block, block.size(), block);
			std::copy_n(block.begin(), block_size, buf.begin() + index);
		}

		// Copiar key_2 desde buf[2] (32 bytes)
		std::copy_n(buf.begin() + 2, 32, key_2.begin());

		cipher = InitModulusCrypto(algorithm_2, key_2);
		cipher->Init();
		block_size = static_cast<unsigned int>(data_size - (data_size % cipher->GetBlockSize()));

		if (block_size > 0)
		{
			std::vector<unsigned char> finalBlock(block_size);
			std::copy_n(buf.begin() + 34, block_size, finalBlock.begin());
			cipher->BlockDecrypt(finalBlock, finalBlock.size(), finalBlock);
			std::copy_n(finalBlock.begin(), block_size, buf.begin() + 34);
		}

		// Crear un nuevo arreglo de bytes sin los primeros 34 bytes
		std::vector<unsigned char> result(buf.size() - 34);
		std::copy_n(buf.begin() + 34, result.size(), result.begin());

		return result;
	}

	ICipher *ModulusCryptor::InitModulusCrypto(int algorithm, std::vector<unsigned char> &key)
	{
	//C# TO C++ CONVERTER TODO TASK: 'switch expressions' are not converted by C# to C++ Converter:
	//			return (algorithm & 7) switch
	//			{
	//				0 => new TEACipher(key),
	//				1 => new ThreeWayCipher(key),
	//				2 => new CAST5Cipher(key),
	//				3 => new RC5Cipher(key),
	//				4 => new RC6Cipher(key),
	//				5 => new MARSCipher(key),
	//				6 => new IDEACipher(key),
	//				7 => new GOSTCipher(key),
	//				_ => throw new Exception("Unknown algorithm"),
	//			};
	}
}
