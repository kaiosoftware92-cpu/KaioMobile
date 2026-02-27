#pragma once

#include <string>
#include <unordered_set>
#include <vector>
#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <mutex>
#include "stringhelper.h"
#include "tangible_filesystem.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls::Terrain { class TerrainData; }
namespace Client::Main::Controls::Terrain { class TerrainPhysics; }
namespace Client::Main::Controls::Terrain { class TerrainLightManager; }
namespace Client::Main::Controls::Terrain { class WindSimulator; }

using namespace Client::Main::Controllers;
using namespace Client::Main::Graphics;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Client::Main::Core::Utilities;
//C# TO C++ CONVERTER TODO TASK: The C# 'using static' statement  cannot be converted to C++:
//using static Client::Main::Core::Utilities::Utils;
using namespace Client::Main::Content;

namespace Client::Main::Controls::Terrain
{
	/// <summary>
	/// Renders grass tufts on the terrain.
	/// </summary>
	class GrassRenderer
	{
	private:
		float GrassBrightness = 2.0f;
		int Flushes = 0;
		int DrawnTriangles = 0;

		// Grass density distances (squared)
		static constexpr float GrassNearSq = 3000.0f * 3000.0f; // full density
		static constexpr float GrassMidSq = 4000.0f * 4000.0f; // two tufts
		static constexpr float GrassFarSq = 5000.0f * 5000.0f; // one tuft
		static constexpr int GrassBatchQuads = 16384;
		static constexpr int GrassBatchVerts = GrassBatchQuads * 6;
		static constexpr float GrassBladeBaseW = 130.0f;
		static constexpr float GrassBladeBaseH = 45.0f;
		static constexpr float GrassScaleMax = 3.0f;

		// Optimization constants
		static const float Cos45;
		static const float Sin45;
//C# TO C++ CONVERTER TODO TASK: 'volatile' has a different meaning in C++:
//ORIGINAL LINE: private volatile bool _texReady;
		bool _texReady = false;

		// Optimization: Direct pseudo-random calculation is faster than dictionary lookups

		GraphicsDevice *const _graphicsDevice;
		TerrainData *const _data;
		TerrainPhysics *const _physics;
		TerrainLightManager *const _lightManager;
		WindSimulator *const _wind;

		Texture2D *_grassSpriteTexture;
		AlphaTestEffect *_grassEffect;
		std::wstring _grassSpritePath;

		const std::vector<VertexPositionColorTexture*> _grassBatch = std::vector<VertexPositionColorTexture*>(GrassBatchVerts);
		int _grassBatchCount = 0;

	public:
		virtual ~GrassRenderer()
		{
			delete _graphicsDevice;
			delete _data;
			delete _physics;
			delete _lightManager;
			delete _wind;
			delete _grassSpriteTexture;
			delete _grassEffect;
		}

		float getGrassBrightness() const;
		void setGrassBrightness(float value);
		std::unordered_set<unsigned char> GrassTextureIndices {get;} = new()
		{
			0
		}
		int getFlushes() const;
		void setFlushes(int value);
		int getDrawnTriangles() const;
		void setDrawnTriangles(int value);

		GrassRenderer(GraphicsDevice *graphicsDevice, TerrainData *data, TerrainPhysics *physics, WindSimulator *wind, TerrainLightManager *lightManager);

		// Track which textures have already been premultiplied to avoid repeated darkening across warps
	private:
		static std::mutex _premulLock;
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private static readonly HashSet<string> _premultipliedOnce = new(StringComparer.OrdinalIgnoreCase);
		static std::unordered_set<std::wstring> _premultipliedOnce;

	public:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async void LoadContent(short worldIndex)
		void LoadContent(short worldIndex);

		/// <summary>
		/// Ensures grass content is loaded when DRAW_GRASS is enabled after initial load.
		/// Call this when toggling grass setting from false to true.
		/// </summary>
		void EnsureContentLoaded(short worldIndex);

		void ResetMetrics();

		void RenderGrassForTile(int xi, int yi, float xf, float yf, float lodFactor, short worldIndex);

	private:
		bool IsGrassAllowedForTile(int xi, int yi, float lodFactor);

		void RenderGrassQuad(Vector3 *position, float lodFactor, float windRotationZ, Color *lightColor, float u0, float u1);

	public:
		void Flush();

	private:
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [MethodImpl(MethodImplOptions.AggressiveInlining)] private static int GrassCount(float distSq, float lodFactor = 1.0f)
		static int GrassCount(float distSq, float lodFactor = 1.0f);

		int AdjustGrassCountForScreenSize(float distSq, float lodFactor, int grassPerTile);

		static void PremultiplyAlpha(Texture2D *tex);


		// 32-bit Xorshift* hash → float [0..1]
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [MethodImpl(MethodImplOptions.AggressiveInlining)] private static float PseudoRandom(int x, int y, int salt = 0)
		static float PseudoRandom(int x, int y, int salt = 0);
	};
}
