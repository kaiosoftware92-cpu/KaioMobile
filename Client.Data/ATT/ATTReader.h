#pragma once

#include "../BaseReader.h"
#include <vector>
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Data::ATT { class TerrainAttribute; }

namespace Client::Data::ATT
{
	class ATTReader : public BaseReader<TerrainAttribute*>
	{
	private:
		static const std::vector<unsigned char> MASK;

	protected:
		TerrainAttribute *Read(std::vector<unsigned char> &buffer) override;
	};
}
