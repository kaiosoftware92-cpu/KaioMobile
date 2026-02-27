#pragma once

#include <vector>
#include <algorithm>
#include <stdexcept>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Data::ModulusCryptor { class ICipher; }

namespace Client::Data::ModulusCryptor
{
	class ModulusCryptor final
	{
	public:
		static std::vector<unsigned char> Decrypt(std::vector<unsigned char> &source);

	private:
		static ICipher *InitModulusCrypto(int algorithm, std::vector<unsigned char> &key);
	};
}
