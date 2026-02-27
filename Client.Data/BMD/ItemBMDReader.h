#pragma once

#include "../BaseReader.h"
#include <vector>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Data::BMD { class ItemBMD; }

using namespace NVorbis::Contracts;

namespace Client::Data::BMD
{
	class ItemBMDReader : public BaseReader<std::vector<ItemBMD>>
	{
	protected:
		std::vector<ItemBMD> Read(std::vector<unsigned char> &buffer) override;


	private:
		void XOR3(std::vector<unsigned char> &data);
	};
}
