#pragma once

#include "ICipher.h"
#include <vector>
#include <algorithm>
#include <stdexcept>

namespace Client::Data::ModulusCryptor
{
	class ThreeWayCipher : public ICipher
	{
	private:
		std::vector<unsigned int> m_k = std::vector<unsigned int>(3);
		int m_rounds = 11;
		static constexpr unsigned int START_E = 0x0b0b;
		static constexpr unsigned int START_D = 0xb1b1;
		static constexpr int BLOCK_SIZE = 12;

	public:
		ThreeWayCipher(std::vector<unsigned char> &key);

	private:
		static unsigned int ReverseBytes(unsigned int x);

		static unsigned int ReverseBits(unsigned int a);

		static unsigned int RotateLeft(unsigned int x, int n);

		static unsigned int RotlConstant(unsigned int x, int R);

		static void Theta(unsigned int &a0, unsigned int &a1, unsigned int &a2);

		static void Mu(unsigned int &a0, unsigned int &a1, unsigned int &a2);

		static void PiGammaPi(unsigned int &a0, unsigned int &a1, unsigned int &a2);

		static void Rho(unsigned int &a0, unsigned int &a1, unsigned int &a2);

		static unsigned int ReadUInt32LittleEndian(std::vector<unsigned char> &buffer, int offset);

		static void WriteUInt32LittleEndian(std::vector<unsigned char> &buffer, int offset, unsigned int value);

	public:
		void DecryptBlock(std::vector<unsigned char> &inBlock, std::vector<unsigned char> &outBlock);

		void BlockDecrypt(std::vector<unsigned char> &inBuf, int len, std::vector<unsigned char> &outBuf) override;

	private:
		void DecryptBlock(std::vector<unsigned char> &inBuf, int inOffset, std::vector<unsigned char> &outBuf, int outOffset);

	public:
		int GetBlockSize() override;

		void Init() override;
	};
}
