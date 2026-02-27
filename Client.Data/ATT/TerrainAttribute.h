#pragma once

#include "../Constants.h"
#include "TWFlags.h"
#include <vector>

namespace Client::Data::ATT
{
	class TerrainAttribute
	{
	private:
		unsigned char Index = 0;
		unsigned char Version = 0;
		unsigned char Width = 0;
		unsigned char Height = 0;
		std::vector<TWFlags> TerrainWall = std::vector<TWFlags>(Constants::TERRAIN_SIZE * Constants::TERRAIN_SIZE);

	public:
		unsigned char getIndex() const;
		void setIndex(unsigned char value);
		unsigned char getVersion() const;
		void setVersion(unsigned char value);
		unsigned char getWidth() const;
		void setWidth(unsigned char value);
		unsigned char getHeight() const;
		void setHeight(unsigned char value);

		std::vector<TWFlags> getTerrainWall() const;
	};
}
