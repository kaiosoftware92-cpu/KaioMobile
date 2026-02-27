#pragma once

#include <cmath>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls::Terrain { class TerrainData; }
namespace Client::Main::Controls::Terrain { class TerrainLightManager; }

using namespace Client::Data::ATT;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::Terrain
{
	/// <summary>
	/// Provides methods to query terrain properties like height, flags, and lighting.
	/// </summary>
	class TerrainPhysics
	{
	private:
		static constexpr float SpecialHeight = 1200.0f;

		TerrainData *const _data;
		TerrainLightManager *const _lightManager;

	public:
		virtual ~TerrainPhysics()
		{
			delete _data;
			delete _lightManager;
		}

		TerrainPhysics(TerrainData *data, TerrainLightManager *lightManager);

		TWFlags RequestTerrainFlag(int x, int y);

		float RequestTerrainHeight(float xf, float yf);

		Vector3 *RequestTerrainLight(float xf, float yf, float ambientLight);

		unsigned char GetBaseTextureIndexAt(int x, int y);

	private:
		static unsigned char GetChannel(Color *c, int index);

	public:
		static int GetTerrainIndex(float xf, float yf);

		static int GetTerrainIndex(int x, int y);
	};
}
