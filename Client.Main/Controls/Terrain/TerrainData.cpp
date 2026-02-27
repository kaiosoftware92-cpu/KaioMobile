#include "TerrainData.h"

using namespace Client::Data::ATT;
using namespace Client::Data::MAP;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::Terrain
{

	TerrainAttribute *TerrainData::getAttributes() const
	{
		return Attributes;
	}

	void TerrainData::setAttributes(TerrainAttribute *value)
	{
		Attributes = value;
	}

	TerrainMapping TerrainData::getMapping() const
	{
		return Mapping;
	}

	void TerrainData::setMapping(TerrainMapping value)
	{
		Mapping = value;
	}

	std::vector<Texture2D*> TerrainData::getTextures() const
	{
		return Textures;
	}

	void TerrainData::setTextures(const std::vector<Texture2D*> &value)
	{
		Textures = value;
	}

	std::vector<Color*> TerrainData::getHeightMap() const
	{
		return HeightMap;
	}

	void TerrainData::setHeightMap(const std::vector<Color*> &value)
	{
		HeightMap = value;
	}

	std::vector<Color*> TerrainData::getLightData() const
	{
		return LightData;
	}

	void TerrainData::setLightData(const std::vector<Color*> &value)
	{
		LightData = value;
	}

	std::vector<Vector3*> TerrainData::getNormals() const
	{
		return Normals;
	}

	void TerrainData::setNormals(const std::vector<Vector3*> &value)
	{
		Normals = value;
	}

	std::vector<Color*> TerrainData::getFinalLightMap() const
	{
		return FinalLightMap;
	}

	void TerrainData::setFinalLightMap(const std::vector<Color*> &value)
	{
		FinalLightMap = value;
	}

	std::vector<float> TerrainData::getGrassWind() const
	{
		return GrassWind;
	}

	void TerrainData::setGrassWind(const std::vector<float> &value)
	{
		GrassWind = value;
	}

	Texture2D *TerrainData::getHeightMapTexture() const
	{
		return HeightMapTexture;
	}

	void TerrainData::setHeightMapTexture(Texture2D *value)
	{
		HeightMapTexture = value;
	}

	std::unordered_map<int, std::wstring> TerrainData::getTextureMappingFiles() const
	{
		return TextureMappingFiles;
	}

	void TerrainData::setTextureMappingFiles(const std::unordered_map<int, std::wstring> &value)
	{
		TextureMappingFiles = value;
	}

	std::unordered_map<int, std::wstring> TerrainData::GetDefaultTextureMappings()
	{
		return std::unordered_map<int, std::wstring>
		{
			{0, L"TileGrass01.ozj"},
			{1, L"TileGrass02.ozj"},
			{2, L"TileGround01.ozj"},
			{3, L"TileGround02.ozj"},
			{4, L"TileGround03.ozj"},
			{5, L"TileWater01.ozj"},
			{6, L"TileWood01.ozj"},
			{7, L"TileRock01.ozj"},
			{8, L"TileRock02.ozj"},
			{9, L"TileRock03.ozj"},
			{10, L"TileRock04.ozj"},
			{11, L"TileRock05.ozj"},
			{12, L"TileRock06.ozj"},
			{13, L"TileRock07.ozj"},
			{30, L"TileGrass01.ozt"},
			{31, L"TileGrass02.ozt"},
			{32, L"TileGrass03.ozt"},
			{100, L"leaf01.ozt"},
			{101, L"leaf02.ozj"},
			{102, L"rain01.ozt"},
			{103, L"rain02.ozt"},
			{104, L"rain03.ozt"}
		};
	}
}
