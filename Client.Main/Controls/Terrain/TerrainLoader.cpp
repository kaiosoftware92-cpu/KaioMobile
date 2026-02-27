#include "TerrainLoader.h"
#include "TerrainData.h"
#include "../../Constants.h"

using namespace Client::Data::ATT;
using namespace Client::Data::MAP;
using namespace Client::Data::OBJS;
using namespace Client::Data::OZB;
using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::Terrain
{

	TerrainLoader::TerrainLoader(short worldIndex) : _worldIndex(worldIndex), _terrainData(new TerrainData())
	{
	}

	void TerrainLoader::SetTextureMapping(std::unordered_map<int, std::wstring> &textureMapping, bool replaceDefaults)
	{
		_replaceTextureMapping = replaceDefaults;
		if (textureMapping.empty())
		{
			return;
		}

		if (replaceDefaults)
		{
			_terrainData->getTextureMappingFiles().clear();
		}

		// Apply overrides (or replace defaults when requested)
		for (auto kvp : textureMapping)
		{
			_terrainData->getTextureMappingFiles()[kvp.Key] = kvp.Value;
		}
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task<TerrainData> LoadAsync()
	Task<TerrainData*> *TerrainLoader::LoadAsync()
	{
		auto terrainReader = new ATTReader();
		auto ozbReader = new OZBReader();
		auto mappingReader = new MapReader();

		auto tasks = std::vector<Task*>();
		auto worldFolder = StringHelper::formatSimple(L"World{0}", _worldIndex);
		auto fullPathWorldFolder = FileSystem::combine(Constants::DataPath, worldFolder);

		if (fullPathWorldFolder.empty() || !FileSystem::directoryExists(fullPathWorldFolder))
		{
			delete mappingReader;
			delete ozbReader;
			delete terrainReader;
			return nullptr;
		}

		// Load terrain .att
		std::wstring attPath = Utils::GetActualPath(FileSystem::combine(fullPathWorldFolder, StringHelper::formatSimple(L"EncTerrain{0}.att", _worldIndex)));
		if (!attPath.empty())
		{
			tasks.push_back(terrainReader->Load(attPath)->ContinueWith([&] (std::any t)
			{
				_terrainData->setAttributes(t::Result);
			}));
		}

		// Load base terrain height map
		std::wstring heightPath = Utils::GetActualPath(FileSystem::combine(fullPathWorldFolder, L"TerrainHeight.OZB"));
		if (!heightPath.empty())
		{
			tasks.push_back(ozbReader->Load(heightPath)->ContinueWith([&] (std::any t)
			{
				_terrainData->setHeightMap(t::Result->Data->Select([&] (std::any x)
				{
					new Color(x::R, x::G, x::B);
				})->ToArray());
			}));
		}

		// Load terrain mapping (.map)
		std::wstring mapPath = Utils::GetActualPath(FileSystem::combine(fullPathWorldFolder, StringHelper::formatSimple(L"EncTerrain{0}.map", _worldIndex)));
		if (!mapPath.empty())
		{
			tasks.push_back(mappingReader->Load(mapPath)->ContinueWith([&] (std::any t)
			{
				_terrainData->setMapping(t::Result);
			}));
		}

		// Prepare texture file list
		auto textureMapFiles = std::vector<std::wstring>(256);
		for (auto kvp : *_terrainData->getTextureMappingFiles())
		{
			textureMapFiles[kvp.Key] = Utils::GetActualPath(FileSystem::combine(fullPathWorldFolder, kvp.Value));
		}
		if (!_replaceTextureMapping)
		{
			for (int i = 1; i <= 16; i++)
			{
				auto extTilePath = Utils::GetActualPath(FileSystem::combine(fullPathWorldFolder, std::wstring::Format(L"ExtTile{0:00}.ozj", i)));
				textureMapFiles[13 + i] = extTilePath;
			}
		}

		_terrainData->setTextures(new array < Microsoft::Xna::Framework::Graphics->Texture2D*>(textureMapFiles.size()));
		for (int t = 0; t < textureMapFiles.size(); t++)
		{
			auto path = textureMapFiles[t];
			if (path.empty() || !FileSystem::fileExists(path))
			{
				continue;
			}

			int textureIndex = t;
			tasks.push_back(TextureLoader::getInstance()->Prepare(path)->ContinueWith([&] (std::any _)
			{
				_terrainData->getTextures()[textureIndex] = TextureLoader::getInstance()->GetTexture2D(path);
			}));
		}

		// Load lightmap or default to white
		std::wstring textureLightPath = Utils::GetActualPath(FileSystem::combine(fullPathWorldFolder, L"TerrainLight.OZB"));
		if (!textureLightPath.empty() && FileSystem::fileExists(textureLightPath))
		{
			tasks.push_back(ozbReader->Load(textureLightPath)->ContinueWith([&] (std::any ozb)
			{
				_terrainData->setLightData(ozb::Result->Data->Select([&] (std::any x)
				{
					new Color(x::R, x::G, x::B);
				})->ToArray());
			}));
		}
		else
		{
			_terrainData->setLightData(Enumerable::Repeat(Microsoft::Xna::Framework::Color::White, Constants::TERRAIN_SIZE * Constants::TERRAIN_SIZE).ToArray());
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await Task::WhenAll(tasks);

		_terrainData->setGrassWind(std::vector<float>(Constants::TERRAIN_SIZE * Constants::TERRAIN_SIZE));

		delete mappingReader;
		delete ozbReader;
		delete terrainReader;
		return _terrainData;
	}
}
