#pragma once

#include "../BaseReader.h"
#include <vector>

namespace Client::Data::Texture
{
	class OZGReader : public BaseReader<std::vector<unsigned char>>
	{
	protected:
		std::vector<unsigned char> Read(std::vector<unsigned char> &buffer) override;
	};
}
