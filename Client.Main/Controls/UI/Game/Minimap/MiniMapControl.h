#pragma once

#include "../../IUiTexturePreloadable.h"
#include "../../UIControl.h"
#include <string>
#include <unordered_map>
#include <vector>
#include <iostream>
#include <cmath>
#include <stdexcept>
#include "stringhelper.h"
#include "tangible_filesystem.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls::UI { class SpriteControl; }
namespace Client::Main::Controls::UI { class LabelControl; }

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Scenes;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;

namespace Client::Main::Controls::UI::Game
{
	class MiniMapControl : public UIControl, public IUiTexturePreloadable
	{
		// --- Constants (Adjust as needed) ---
	private:
		static constexpr int MAP_DISPLAY_SIZE = 200; // On-screen size of the map view
		static constexpr float MAP_ROTATION_DEGREES = 0.0f; // C++ uses 45, set to 0 for simpler start
		static constexpr float PLAYER_ICON_ROTATION_OFFSET_DEGREES = -90.0f; // Adjust if player icon faces wrong way
		static constexpr float ZOOM_STEP = 200.0f;
		static constexpr float MIN_ZOOM = 600.0f;
		static constexpr float MAX_ZOOM = 3000.0f;
		static constexpr int TOOLTIP_HOVER_RADIUS_SQ = 10 * 10; // Squared radius for tooltip hover

		// --- Textures ---
		Texture2D *_texMap;
		Texture2D *_texFrameCorner;
		Texture2D *_texFrameLine;
		Texture2D *_texPlayerIcon;
		Texture2D *_texPortalIcon;
		Texture2D *_texNpcIcon;
		Texture2D *_texExitButton;
		static const std::vector<std::wstring> s_minimapUiTextures;

		// --- Child Controls ---
		SpriteControl *_playerMarker;
		SpriteControl *_exitButton;
		LabelControl *_tooltipLabel;

		// --- State ---
		std::vector<MiniMapMarker*> _markers = std::vector<MiniMapMarker*>();
		std::unordered_map<int, Vector2*> _markerScreenPositions = std::unordered_map<int, Vector2*>(); // Cache screen pos for tooltips
		float _currentZoom = 2500.0f; // Represents the size of the map area shown
		Vector2 *_mapTextureSize = Vector2::Zero; // Actual size of the loaded map texture

		// --- References ---
		GameScene *_gameScene; // Reference to the main game scene

	public:
		MiniMapControl(GameScene *scene);

		std::vector<std::wstring> GetPreloadTexturePaths() override;

	private:
		void CreateChildControls();

	public:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task LoadContentForWorld(short worldIndex)
		Task *LoadContentForWorld(short worldIndex);

		// Helper to set texture and update view size for SpriteControl
	private:
		void SetTexture(SpriteControl *control, Texture2D *texture);

		void LoadSimulatedMarkerData(short worldIndex);

		void UpdateLayout();

	public:
		void Show();

		void Hide();

		void Update(GameTime *gameTime) override;

	private:
		void HandleInput();

		void UpdateTooltips();

	public:
		void Draw(GameTime *gameTime) override;

	private:
		Rectangle *GetMapScreenRect();

		void DrawMap(SpriteBatch *spriteBatch);

		void DrawMarkers(SpriteBatch *spriteBatch, Vector2 *playerWorldPos, Rectangle *mapSourceRect, Rectangle *screenDestRect, float mapRotationRadians);

		void DrawPlayerMarker(SpriteBatch *spriteBatch);

		void DrawFrame(SpriteBatch *spriteBatch);


	public:
		virtual ~MiniMapControl();
	};
}
