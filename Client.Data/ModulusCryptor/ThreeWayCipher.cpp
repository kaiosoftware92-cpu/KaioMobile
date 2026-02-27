//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ThreeWayCipher.h"

namespace Client::Data::ModulusCryptor
{

	ThreeWayCipher::ThreeWayCipher(std::vector<unsigned char> &key)
	{
		for (int i = 0; i < 3; i++)
		{
			m_k[i] = (static_cast<unsigned int>(key[4 * i + 3])) | (static_cast<unsigned int>(key[4 * i + 2]) << 8) | (static_cast<unsigned int>(key[4 * i + 1]) << 16) | (static_cast<unsigned int>(key[4 * i]) << 24);
		}

		// Apply key transformations for decryption
		Theta(m_k[0], m_k[1], m_k[2]);
		Mu(m_k[0], m_k[1], m_k[2]);
		m_k[0] = ReverseBytes(m_k[0]);
		m_k[1] = ReverseBytes(m_k[1]);
		m_k[2] = ReverseBytes(m_k[2]);
	}

	unsigned int ThreeWayCipher::ReverseBytes(unsigned int x)
	{
		return ((x & 0x000000FFU) << 24) | ((x & 0x0000FF00U) << 8) | ((x & 0x00FF0000U) >> 8) | ((x & 0xFF000000U) >> 24);
	}

	unsigned int ThreeWayCipher::ReverseBits(unsigned int a)
	{
		a = ((a & 0xAAAAAAAAU) >> 1) | ((a & 0x55555555U) << 1);
		a = ((a & 0xCCCCCCCCU) >> 2) | ((a & 0x33333333U) << 2);
		return ((a & 0xF0F0F0F0U) >> 4) | ((a & 0x0F0F0F0FU) << 4);
	}

	unsigned int ThreeWayCipher::RotateLeft(unsigned int x, int n)
	{
		return (x << n) | (x >> (32 - n));
	}

	unsigned int ThreeWayCipher::RotlConstant(unsigned int x, int R)
	{
		return RotateLeft(x, R);
	}

	void ThreeWayCipher::Theta(unsigned int &a0, unsigned int &a1, unsigned int &a2)
	{
		unsigned int c = a0 ^ a1 ^ a2;
		c = RotlConstant(c, 16) ^ RotlConstant(c, 8);
		unsigned int b0 = (a0 << 24) ^ (a2 >> 8) ^ (a1 << 8) ^ (a0 >> 24);
		unsigned int b1 = (a1 << 24) ^ (a0 >> 8) ^ (a2 << 8) ^ (a1 >> 24);
		a0 ^= c ^ b0;
		a1 ^= c ^ b1;
		a2 ^= c ^ (b0 >> 16) ^ (b1 << 16);
	}

	void ThreeWayCipher::Mu(unsigned int &a0, unsigned int &a1, unsigned int &a2)
	{
		a1 = ReverseBits(a1);
		unsigned int t = ReverseBits(a0);
		a0 = ReverseBits(a2);
		a2 = t;
	}

	void ThreeWayCipher::PiGammaPi(unsigned int &a0, unsigned int &a1, unsigned int &a2)
	{
		unsigned int b0, b2;
		b2 = RotlConstant(a2, 1);
		b0 = RotlConstant(a0, 22);
		a0 = RotlConstant(b0 ^ (a1 | (~b2)), 1);
		a2 = RotlConstant(b2 ^ (b0 | (~a1)), 22);
		a1 ^= (b2 | (~b0));
	}

	void ThreeWayCipher::Rho(unsigned int &a0, unsigned int &a1, unsigned int &a2)
	{
		Theta(a0, a1, a2);
		PiGammaPi(a0, a1, a2);
	}

	unsigned int ThreeWayCipher::ReadUInt32LittleEndian(std::vector<unsigned char> &buffer, int offset)
	{
		return BitConverter::ToUInt32(buffer, offset);
	}

	void ThreeWayCipher::WriteUInt32LittleEndian(std::vector<unsigned char> &buffer, int offset, unsigned int value)
	{
		std::vector<unsigned char> bytes = BitConverter::GetBytes(value);
		std::copy_n(bytes.begin(), 4, buffer.begin() + offset);
	}

	void ThreeWayCipher::DecryptBlock(std::vector<unsigned char> &inBlock, std::vector<unsigned char> &outBlock)
	{
		if (inBlock.size() != BLOCK_SIZE || outBlock.size() != BLOCK_SIZE)
		{
			throw std::invalid_argument("Block size must be 12 bytes.");
		}

		unsigned int a0 = ReadUInt32LittleEndian(inBlock, 0);
		unsigned int a1 = ReadUInt32LittleEndian(inBlock, 4);
		unsigned int a2 = ReadUInt32LittleEndian(inBlock, 8);

		unsigned int rc = START_D;

		Mu(a0, a1, a2);

		for (int i = 0; i < m_rounds; i++)
		{
			a0 ^= m_k[0] ^ (rc << 16);
			a1 ^= m_k[1];
			a2 ^= m_k[2] ^ rc;
			Rho(a0, a1, a2);

			rc <<= 1;
			if ((rc & 0x10000) != 0)
			{
				rc ^= 0x11011;
			}
		}

		a0 ^= m_k[0] ^ (rc << 16);
		a1 ^= m_k[1];
		a2 ^= m_k[2] ^ rc;
		Theta(a0, a1, a2);
		Mu(a0, a1, a2);

		WriteUInt32LittleEndian(outBlock, 0, a0);
		WriteUInt32LittleEndian(outBlock, 4, a1);
		WriteUInt32LittleEndian(outBlock, 8, a2);
	}

	void ThreeWayCipher::BlockDecrypt(std::vector<unsigned char> &inBuf, int len, std::vector<unsigned char> &outBuf)
	{
		if (inBuf.empty() || outBuf.empty() || len == 0)
		{
			throw std::invalid_argument("Invalid input or output buffer.");
		}

		if (len % BLOCK_SIZE != 0)
		{
			throw std::invalid_argument("Length must be multiple of block size.");
		}

		for (int i = 0; i < len; i += BLOCK_SIZE)
		{
			DecryptBlock(inBuf, i, outBuf, i);
		}
	}

	void ThreeWayCipher::DecryptBlock(std::vector<unsigned char> &inBuf, int inOffset, std::vector<unsigned char> &outBuf, int outOffset)
	{
		unsigned int a0 = ReadUInt32LittleEndian(inBuf, inOffset);
		unsigned int a1 = ReadUInt32LittleEndian(inBuf, inOffset + 4);
		unsigned int a2 = ReadUInt32LittleEndian(inBuf, inOffset + 8);

		unsigned int rc = START_D;

		Mu(a0, a1, a2);

		for (int i = 0; i < m_rounds; i++)
		{
			a0 ^= m_k[0] ^ (rc << 16);
			a1 ^= m_k[1];
			a2 ^= m_k[2] ^ rc;
			Rho(a0, a1, a2);

			rc <<= 1;
			if ((rc & 0x10000) != 0)
			{
				rc ^= 0x11011;
			}
		}

		a0 ^= m_k[0] ^ (rc << 16);
		a1 ^= m_k[1];
		a2 ^= m_k[2] ^ rc;
		Theta(a0, a1, a2);
		Mu(a0, a1, a2);

		WriteUInt32LittleEndian(outBuf, outOffset, a0);
		WriteUInt32LittleEndian(outBuf, outOffset + 4, a1);
		WriteUInt32LittleEndian(outBuf, outOffset + 8, a2);
	}


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
