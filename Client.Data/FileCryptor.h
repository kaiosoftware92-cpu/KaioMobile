#pragma once

#include <vector>

namespace Client::Data
{
	class FileCryptor final
	{
	private:
		static std::vector<unsigned char> MAP_XOR_KEY;

	public:
		static std::vector<unsigned char> Decrypt(std::vector<unsigned char> &src);

	};
}
