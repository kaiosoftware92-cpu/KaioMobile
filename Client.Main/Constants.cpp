//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "Constants.h"
#include "Scenes/LoadScene.h"

using namespace Microsoft::Xna::Framework;

namespace Client::Main
{

const float Constants::CAMERA_YAW = MathHelper::ToRadians(-41.99f);
const float Constants::CAMERA_PITCH = MathHelper::ToRadians(135.87f);
const float Constants::DEFAULT_CAMERA_PITCH = MathHelper::ToRadians(135.87f);
const float Constants::DEFAULT_CAMERA_YAW = MathHelper::ToRadians(-41.99f);
const float Constants::MAX_PITCH = MathHelper::ToRadians(160);
const float Constants::MIN_PITCH = MathHelper::ToRadians(110);
std::type_info Constants::ENTRY_SCENE;
bool Constants::BACKGROUND_MUSIC = false;
bool Constants::SOUND_EFFECTS = false;
float Constants::BACKGROUND_MUSIC_VOLUME = 0;
float Constants::SOUND_EFFECTS_VOLUME = 0;
bool Constants::SHOW_DEBUG_PANEL = false;
bool Constants::DRAW_BOUNDING_BOXES = false;
bool Constants::DRAW_BOUNDING_BOXES_INTERACTIVES = false;
bool Constants::ENABLE_LOW_QUALITY_SWITCH = false;
bool Constants::ENABLE_LOW_QUALITY_IN_LOGIN_SCENE = false;
bool Constants::DRAW_GRASS = false;
bool Constants::MSAA_ENABLED = false;
bool Constants::ENABLE_DYNAMIC_LIGHTS = false;
bool Constants::ENABLE_DYNAMIC_LIGHTING_SHADER = false;
bool Constants::ENABLE_TERRAIN_GPU_LIGHTING = false;
bool Constants::OPTIMIZE_FOR_INTEGRATED_GPU = false;
bool Constants::DEBUG_LIGHTING_AREAS = false;
bool Constants::ENABLE_ITEM_MATERIAL_SHADER = false;
bool Constants::ENABLE_MONSTER_MATERIAL_SHADER = false;
bool Constants::ENABLE_WEAPON_TRAIL = false;
bool Constants::ENABLE_BATCH_OPTIMIZED_SORTING = false;
bool Constants::ENABLE_STATIC_CHUNK_CACHING = false;
bool Constants::ENABLE_ITEM_MATERIAL_ANIMATION = false;
bool Constants::ENABLE_DYNAMIC_BUFFER_POOL = false;
float Constants::RENDER_SCALE = 0;
bool Constants::HIGH_QUALITY_TEXTURES = false;
bool Constants::DISABLE_VSYNC = false;
bool Constants::UNLIMITED_FPS = false;
bool Constants::SUN_ENABLED = true;
Vector3 *Constants::SUN_DIRECTION = new Vector3(-1.0f, 0.0f, -1.0f);
float Constants::SUN_STRENGTH = 0.35f;
float Constants::SUN_SHADOW_STRENGTH = 0.6f;
std::vector<short> Constants::SUN_WORLD_INDICES = {0, 2, 7, 1, 3};
bool Constants::ENABLE_SHADOW_MAPPING = false;
int Constants::SHADOW_MAP_SIZE = 0;
float Constants::SHADOW_DISTANCE = 0;
int Constants::DYNAMIC_LIGHT_UPDATE_FPS = 0;
bool Constants::ENABLE_DAY_NIGHT_CYCLE = false;
float Constants::DAY_NIGHT_SPEED_MULTIPLIER = 1.0f;
float Constants::SHADOW_NEAR_PLANE = 0;
float Constants::SHADOW_FAR_PLANE = 0;
float Constants::SHADOW_BIAS = 0;
float Constants::SHADOW_NORMAL_BIAS = 0;
int Constants::SHADOW_UPDATE_INTERVAL = 0;
int Constants::SHADOW_MAX_CASTERS = 0;
bool Constants::SHADOW_SKIP_SMALL_PARTS = false;

	void Constants::ApplyShadowQualityPreset(ShadowQuality quality)
	{
		switch (quality)
		{
			case ShadowQuality::Off:
				ENABLE_SHADOW_MAPPING = false;
				break;

			case ShadowQuality::Low:
				ENABLE_SHADOW_MAPPING = true;
				SHADOW_MAP_SIZE = 512;
				SHADOW_DISTANCE = 1500.0f;
				SHADOW_UPDATE_INTERVAL = 1;
				SHADOW_MAX_CASTERS = 10;
				SHADOW_SKIP_SMALL_PARTS = false;
				break;

			case ShadowQuality::Medium:
				ENABLE_SHADOW_MAPPING = true;
				SHADOW_MAP_SIZE = 1024;
				SHADOW_DISTANCE = 2000.0f;
				SHADOW_UPDATE_INTERVAL = 1;
				SHADOW_MAX_CASTERS = 15;
				SHADOW_SKIP_SMALL_PARTS = false;
				break;

			case ShadowQuality::High:
				ENABLE_SHADOW_MAPPING = true;
				SHADOW_MAP_SIZE = 1024;
				SHADOW_DISTANCE = 3000.0f;
				SHADOW_UPDATE_INTERVAL = 1;
				SHADOW_MAX_CASTERS = 35;
				SHADOW_SKIP_SMALL_PARTS = false;
				break;

			case ShadowQuality::Ultra:
				ENABLE_SHADOW_MAPPING = true;
				SHADOW_MAP_SIZE = 2048;
				SHADOW_DISTANCE = 4000.0f;
				SHADOW_UPDATE_INTERVAL = 1;
				SHADOW_MAX_CASTERS = 50;
				SHADOW_SKIP_SMALL_PARTS = false;
				break;
		}
	}

	Constants::ShadowQuality Constants::GetCurrentShadowQuality()
	{
		if (!ENABLE_SHADOW_MAPPING)
		{
			return ShadowQuality::Off;
		}

		// Match current settings to closest preset
		if (SHADOW_MAP_SIZE <= 512)
		{
			return ShadowQuality::Low;
		}
		if (SHADOW_MAP_SIZE <= 1024 && SHADOW_DISTANCE <= 2500.0f)
		{
			return ShadowQuality::Medium;
		}
		if (SHADOW_MAP_SIZE <= 1024)
		{
			return ShadowQuality::High;
		}

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
