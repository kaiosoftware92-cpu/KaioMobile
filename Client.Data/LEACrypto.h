#pragma once

#include <vector>

namespace Client::Data
{
	class LEACrypto final
	{
	private:
		static std::vector<unsigned char> LEA_KEY;

	public:
		static std::vector<unsigned char> Decrypt(std::vector<unsigned char> &source);
	};
}
