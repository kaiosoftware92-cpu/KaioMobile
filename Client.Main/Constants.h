#pragma once

#include <string>
#include <vector>
#include <typeinfo>
#include "tangible_filesystem.h"

using namespace Microsoft::Xna::Framework;

namespace Client::Main
{
	class Constants final
	{
		// Terrain
	public:
		static constexpr int TERRAIN_SIZE = 256;
		static constexpr int TERRAIN_SIZE_MASK = 255;
		static constexpr float TERRAIN_SCALE = 100.0f;

		// Camera control
		static constexpr float MIN_CAMERA_DISTANCE = 800.0f;
		static constexpr float MAX_CAMERA_DISTANCE = 1800.0f;
		static constexpr float ZOOM_SPEED = 4.0f;

		// Camera rotation
		static const float CAMERA_YAW;
		static const float CAMERA_PITCH;
		static constexpr float ROTATION_SENSITIVITY = 0.003f;

		// Default camera values
		static constexpr float DEFAULT_CAMERA_DISTANCE = 1700.0f;
		static const float DEFAULT_CAMERA_PITCH;
		static const float DEFAULT_CAMERA_YAW;

		// Rotation limits
		static const float MAX_PITCH;
		static const float MIN_PITCH;

		// Player movement
		static constexpr float MOVE_SPEED = 300.0f; // 12 * 25 FPS

		// UI base
		static constexpr float BASE_FONT_SIZE = 25.0f;
		static constexpr int BASE_UI_WIDTH = 1280;
		static constexpr int BASE_UI_HEIGHT = 720;
		static constexpr bool SHOW_NAMES_ON_HOVER = true;

		// Distance thresholds
		static constexpr float LOW_QUALITY_DISTANCE = 3500.0f;

		// Scene / audio
		static std::type_info ENTRY_SCENE;
		static bool BACKGROUND_MUSIC;
		static bool SOUND_EFFECTS;
		static float BACKGROUND_MUSIC_VOLUME;
		static float SOUND_EFFECTS_VOLUME;

		// Debug / UI flags
		static bool SHOW_DEBUG_PANEL;
		static bool DRAW_BOUNDING_BOXES;
		static bool DRAW_BOUNDING_BOXES_INTERACTIVES;
		static bool ENABLE_LOW_QUALITY_SWITCH;
		static bool ENABLE_LOW_QUALITY_IN_LOGIN_SCENE;

		// World visuals
		static bool DRAW_GRASS;

		// Rendering
		static bool MSAA_ENABLED;
		static bool ENABLE_DYNAMIC_LIGHTS;
		static bool ENABLE_DYNAMIC_LIGHTING_SHADER;
		static bool ENABLE_TERRAIN_GPU_LIGHTING;
		static bool OPTIMIZE_FOR_INTEGRATED_GPU;
		static bool DEBUG_LIGHTING_AREAS;
		static bool ENABLE_ITEM_MATERIAL_SHADER;
		static bool ENABLE_MONSTER_MATERIAL_SHADER;
		static bool ENABLE_WEAPON_TRAIL;
		static bool ENABLE_BATCH_OPTIMIZED_SORTING;
		static bool ENABLE_STATIC_CHUNK_CACHING;
		static bool ENABLE_ITEM_MATERIAL_ANIMATION;
		static bool ENABLE_DYNAMIC_BUFFER_POOL;
		static float RENDER_SCALE;
		static bool HIGH_QUALITY_TEXTURES;
		static bool DISABLE_VSYNC;
		static bool UNLIMITED_FPS;

		// Lighting
		static bool SUN_ENABLED;
		static Vector3 *SUN_DIRECTION;
		static float SUN_STRENGTH;
		static float SUN_SHADOW_STRENGTH;
		static std::vector<short> SUN_WORLD_INDICES;
		static bool ENABLE_SHADOW_MAPPING;
		static int SHADOW_MAP_SIZE;
		static float SHADOW_DISTANCE;
		static int DYNAMIC_LIGHT_UPDATE_FPS;

		// Day-Night Cycle (real-time sun movement)
		static bool ENABLE_DAY_NIGHT_CYCLE;
		static float DAY_NIGHT_SPEED_MULTIPLIER; // 1 = real-time, 60 = 1 game day per real minute
		static float SHADOW_NEAR_PLANE;
		static float SHADOW_FAR_PLANE;
		static float SHADOW_BIAS;
		static float SHADOW_NORMAL_BIAS;
		static int SHADOW_UPDATE_INTERVAL; // Frames between shadow map updates (1 = every frame)
		static int SHADOW_MAX_CASTERS; // Max objects to render as shadow casters per frame
		static bool SHADOW_SKIP_SMALL_PARTS; // Skip weapons/gloves/boots for shadow casting

		// Shadow quality presets
	public:
		enum class ShadowQuality
		{
			Off,
			Low,
			Medium,
			High,
			Ultra
		};

	public:
		static void ApplyShadowQualityPreset(ShadowQuality quality);

		static ShadowQuality GetCurrentShadowQuality();

		// Paths
		static std::wstring DataPath;
		static std::wstring DataPathUrl;
		static std::wstring DefaultDataPathUrl;
		static std::wstring SETTINGS_PATH;

		static float FOV_SCALE;

		// Supported fonts: Arial & NotoKR 
		static std::wstring FONT_NAME;
		static Encoding *DATA_TEXT_ENCODING;

	private:
		class StaticConstructor
		{
		public:
			StaticConstructor();
		};

	private:
		static Constants::StaticConstructor staticConstructor;


		static void ApplyBaseDefaults();

#if defined(DEBUG)
		static void ApplyDebugDefaults();
#endif
	};
}
