#pragma once

#include <string>
#include <unordered_map>
#include <vector>

using namespace Client::Data::ATT;
using namespace Client::Data::MAP;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::Terrain
{
	/// <summary>
	/// A data container for all terrain-related assets and properties.
	/// This object is typically populated by the TerrainLoader.
	/// </summary>
	class TerrainData
	{
	private:
		TerrainAttribute *Attributes;
		TerrainMapping Mapping;
		std::vector<Texture2D*> Textures;
		std::vector<Color*> HeightMap;
		std::vector<Color*> LightData;
		std::vector<Vector3*> Normals;
		std::vector<Color*> FinalLightMap;
		std::vector<float> GrassWind;
		Texture2D *HeightMapTexture;
		std::unordered_map<int, std::wstring> TextureMappingFiles = GetDefaultTextureMappings();

	public:
		TerrainAttribute *getAttributes() const;
		void setAttributes(TerrainAttribute *value);
		TerrainMapping getMapping() const;
		void setMapping(TerrainMapping value);
		std::vector<Texture2D*> getTextures() const;
		void setTextures(const std::vector<Texture2D*> &value);
		std::vector<Color*> getHeightMap() const;
		void setHeightMap(const std::vector<Color*> &value);
		std::vector<Color*> getLightData() const;
		void setLightData(const std::vector<Color*> &value);
		std::vector<Vector3*> getNormals() const;
		void setNormals(const std::vector<Vector3*> &value);
		std::vector<Color*> getFinalLightMap() const;
		void setFinalLightMap(const std::vector<Color*> &value);
		std::vector<float> getGrassWind() const;
		void setGrassWind(const std::vector<float> &value);
		Texture2D *getHeightMapTexture() const;
		void setHeightMapTexture(Texture2D *value);

		std::unordered_map<int, std::wstring> getTextureMappingFiles() const;
		void setTextureMappingFiles(const std::unordered_map<int, std::wstring> &value);

	private:
		static std::unordered_map<int, std::wstring> GetDefaultTextureMappings();
	};
}
