#pragma once

#include "../BaseReader.h"
#include <vector>
#include <algorithm>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Data::MAP { class TerrainMapping; }

namespace Client::Data::MAP
{
	class MapReader : public BaseReader<TerrainMapping>
	{
	protected:
		TerrainMapping Read(std::vector<unsigned char> &buffer) override;
	};
}
