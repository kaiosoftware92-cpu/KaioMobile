#pragma once

#include <string>
#include <unordered_map>
#include <vector>
#include "stringhelper.h"
#include "tangible_filesystem.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls::Terrain { class TerrainData; }

using namespace Client::Data::ATT;
using namespace Client::Data::MAP;
using namespace Client::Data::OBJS;
using namespace Client::Data::OZB;
using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework;
using namespace Client::Main::Core::Utilities;
//C# TO C++ CONVERTER TODO TASK: The C# 'using static' statement  cannot be converted to C++:
//using static Client::Main::Core::Utilities::Utils;

namespace Client::Main::Controls::Terrain
{
	/// <summary>
	/// Handles loading of all terrain-related assets from files.
	/// </summary>
	class TerrainLoader
	{
	private:
		const short _worldIndex;
		TerrainData *const _terrainData;
		bool _replaceTextureMapping = false;

	public:
		virtual ~TerrainLoader()
		{
			delete _terrainData;
		}

		TerrainLoader(short worldIndex);

		void SetTextureMapping(std::unordered_map<int, std::wstring> &textureMapping, bool replaceDefaults);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task<TerrainData> LoadAsync()
		Task<TerrainData*> *LoadAsync();
	};
}
