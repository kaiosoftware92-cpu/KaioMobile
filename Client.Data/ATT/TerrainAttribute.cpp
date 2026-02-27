#include "TerrainAttribute.h"

namespace Client::Data::ATT
{

	unsigned char TerrainAttribute::getIndex() const
	{
		return Index;
	}

	void TerrainAttribute::setIndex(unsigned char value)
	{
		Index = value;
	}

	unsigned char TerrainAttribute::getVersion() const
	{
		return Version;
	}

	void TerrainAttribute::setVersion(unsigned char value)
	{
		Version = value;
	}

	unsigned char TerrainAttribute::getWidth() const
	{
		return Width;
	}

	void TerrainAttribute::setWidth(unsigned char value)
	{
		Width = value;
	}

	unsigned char TerrainAttribute::getHeight() const
	{
		return Height;
	}

	void TerrainAttribute::setHeight(unsigned char value)
	{
		Height = value;
	}

	std::vector<TWFlags> TerrainAttribute::getTerrainWall() const
	{
		return TerrainWall;
	}
}
