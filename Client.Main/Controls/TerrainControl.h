#pragma once

#include "GameControl.h"
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <iostream>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls { class TerrainFrameMetrics; }
namespace Client::Main::Controls { class DynamicLight; }
namespace Client::Main::Controls { class DynamicLightSnapshot; }

using namespace Client::Data::ATT;
using namespace Client::Data::MAP;
using namespace Client::Main::Controls::Terrain;
using namespace Client::Main::Graphics;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls
{
	/// <summary>
	/// Manages and coordinates all terrain-related systems, acting as a facade
	/// for loading, rendering, and querying terrain information.
	/// </summary>
	class TerrainControl : public GameControl
	{
	private:
		short WorldIndex = 0;
		Vector3 *LightDirection = Vector3::Normalize(-SunCycleManager::getBaseSunDirection());
		TerrainFrameMetrics *FrameMetrics = new TerrainFrameMetrics();

		// --- Sub-systems ---
		TerrainData *_data;
		TerrainLoader *_loader;
		TerrainPhysics *_physics;
		TerrainLightManager *_lightManager;
		WindSimulator *_wind;
		TerrainVisibilityManager *_visibility;
		TerrainRenderer *_renderer;
		GrassRenderer *_grassRenderer;

		// --- Public Properties (Facades) ---
	public:
		short getWorldIndex() const;
		void setWorldIndex(short value);
		// Use the opposite of SUN_DIRECTION because the lightmap expects a vector pointing toward the sun.
		Vector3 *getLightDirection() const;
		void setLightDirection(Vector3 *value);
		IReadOnlyList<DynamicLight*> *getDynamicLights() const;
		IReadOnlyList<DynamicLightSnapshot> *getActiveLights() const;
		int getActiveLightsVersion() const;
		Texture2D *getHeightMapTexture() const;
	private:
		std::unordered_map<int, std::wstring> _pendingTextureMap = std::unordered_map<int, std::wstring>();
		bool _replaceTextureMapping = false;

	public:
		std::unordered_map<int, std::wstring> getTextureMappingFiles() const;
		void setTextureMappingFiles(const std::unordered_map<int, std::wstring> &value);

		float getWaterSpeed() const;
		void setWaterSpeed(float value);
		float getDistortionAmplitude() const;
		void setDistortionAmplitude(float value);
		float getDistortionFrequency() const;
		void setDistortionFrequency(float value);
		float getAmbientLight() const;
		void setAmbientLight(float value);
		float getGrassBrightness() const;
		void setGrassBrightness(float value);
		Vector2 *getWaterFlowDirection() const;
		void setWaterFlowDirection(Vector2 *value);
		std::unordered_set<unsigned char> getGrassTextureIndices() const;
		bool getIsGpuTerrainLighting() const;
		bool getIsDynamicLightingShaderAvailable() const;

		/// <summary>
		/// Configures grass settings for specific world requirements.
		/// This should be called in world's AfterLoad() method.
		/// </summary>
		/// <param name="brightness">Grass brightness multiplier (default: 1.0f)</param>
		/// <param name="textureIndices">Valid texture indices for grass rendering (default: {0})</param>
		void ConfigureGrass(float brightness = 1.0f, std::vector<unsigned char> &textureIndices);

		/// <summary>
		/// Ensures grass textures are loaded when DRAW_GRASS setting is toggled on.
		/// Call this after changing Constants.DRAW_GRASS from false to true.
		/// </summary>
		void ReloadGrassIfNeeded();
		TerrainFrameMetrics *getFrameMetrics() const;

		TerrainControl();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void Update(GameTime *time) override;

		void Draw(GameTime *time) override;

		void DrawAfter(GameTime *gameTime) override;


		// --- Public Query Methods (Facade) ---
		int GetHeroTile(float xf, float yf);
		TWFlags RequestTerrainFlag(int x, int y);
		float RequestTerrainHeight(float xf, float yf);
		Vector3 *EvaluateTerrainLight(float xf, float yf);
		Vector3 *EvaluateDynamicLight(Vector2 *position);
		unsigned char GetBaseTextureIndexAt(int x, int y);
		float GetWindValue(int x, int y);

		/// <summary>
		/// Renders the terrain into the shared shadow map.
		/// </summary>
		void RenderShadowMap(Effect *shadowEffect, Matrix *lightViewProjection);

		// --- Light Management (Facade) ---
		void AddDynamicLight(DynamicLight *light);
		void RemoveDynamicLight(DynamicLight *light);

		virtual ~TerrainControl();
	};
}
