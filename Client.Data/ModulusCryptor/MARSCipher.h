#pragma once

#include "ICipher.h"
#include <vector>
#include <algorithm>
#include <stdexcept>

namespace Client::Data::ModulusCryptor
{
	class MARSCipher : public ICipher
	{
	private:
		static constexpr int BLOCK_SIZE = 16; // 128 bits
		static constexpr int ROUNDS = 40;

		static const std::vector<unsigned int> s_box;

		std::vector<unsigned int> l_key = std::vector<unsigned int>(40);

	public:
		MARSCipher(std::vector<unsigned char> &key);

		int GetBlockSize() override;

		void BlockDecrypt(std::vector<unsigned char> &inBuf, int len, std::vector<unsigned char> &outBuf) override;

		void SetKey(std::vector<unsigned char> &in_key);

		static unsigned int Rotl(unsigned int x, int y);

		static unsigned int Rotr(unsigned int x, int y);

	private:
		unsigned int GenMask(unsigned int x);

		void DecryptBlock(std::vector<unsigned char> &in_blk, std::vector<unsigned char> &out_blk);

	public:
		static unsigned int ToUInt32LittleEndian(std::vector<unsigned char> &buffer, int offset);

		static void WriteUInt32LittleEndian(unsigned int value, std::vector<unsigned char> &buffer, int offset);

	private:
		void F_Mix(unsigned int &a, unsigned int &b, unsigned int &c, unsigned int &d);

		void B_Mix(unsigned int &a, unsigned int &b, unsigned int &c, unsigned int &d);

		void F_Ktr(unsigned int &a, unsigned int &b, unsigned int &c, unsigned int &d, int i);

		void R_Ktr(unsigned int &a, unsigned int &b, unsigned int &c, unsigned int &d, int i);

	public:
		void Init() override;
	};

}
