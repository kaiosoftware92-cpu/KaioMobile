//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "MiniMapControl.h"
#include "../../SpriteControl.h"
#include "../../LabelControl.h"
#include "../../../../Constants.h"
#include "../../../../MuGame.h"
#include "../../../WalkableWorldControl.h"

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

const std::vector<std::wstring> MiniMapControl::s_minimapUiTextures = {L"Interface/mini_map_ui_corner.tga", L"Interface/mini_map_ui_line.jpg", L"Interface/mini_map_ui_cha.tga", L"Interface/mini_map_ui_portal.tga", L"Interface/mini_map_ui_npc.tga", L"Interface/mini_map_ui_cancel.tga"};

	MiniMapControl::MiniMapControl(GameScene *scene)
	{
//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: _gameScene = scene ?? throw new ArgumentNullException(nameof(scene));
		_gameScene = (scene != nullptr) ? scene : throw std::invalid_argument("scene");

		// Basic setup
		setAlign(ControlAlign::HorizontalCenter | ControlAlign::VerticalCenter); // Set alignment to center
		setMargin(getMargin().Empty); // Reset margins for centering
		setAutoViewSize(false);
		setVisible(false);
		setInteractive(true);

		Point tempVar(MAP_DISPLAY_SIZE + 35 * 2, MAP_DISPLAY_SIZE + 35 * 2);
		setViewSize(&tempVar);
		setControlSize(getViewSize());
		CreateChildControls();
	}

	std::vector<std::wstring> MiniMapControl::GetPreloadTexturePaths()
	{
		return s_minimapUiTextures;
	}

	void MiniMapControl::CreateChildControls()
	{
		// Player Marker (fixed in the center)
		_playerMarker = new SpriteControl();
		_playerMarker->setName(L"PlayerMarker");
		_playerMarker->setTexturePath(L"Interface/mini_map_ui_cha.tga");
		_playerMarker->setTileWidth(12);
		_playerMarker->setTileHeight(12);
		_playerMarker->setBlendState(BlendState::AlphaBlend);
		_playerMarker->setInteractive(false);
		_playerMarker->setVisible(true);
		// We don't add player marker to Controls, drawn manually

		// Exit Button
		_exitButton = new SpriteControl();
		_exitButton->setName(L"ExitButton");
		_exitButton->setTexturePath(L"Interface/mini_map_ui_cancel.tga");
		_exitButton->setTileWidth(30);
		_exitButton->setTileHeight(25);
		_exitButton->setBlendState(BlendState::AlphaBlend);
		_exitButton->setInteractive(true);
		_exitButton->setVisible(true);
		_exitButton->Click->addListener([&] (s, e)
		{
			Hide();
		});
		getControls()->Add(_exitButton);

		// Tooltip Label
		_tooltipLabel = new LabelControl();
		_tooltipLabel->setName(L"Tooltip");
		_tooltipLabel->setVisible(false);
		_tooltipLabel->setBackgroundColor(Color::Black * 0.7f);
		_tooltipLabel->setTextColor(Color::White);
		_tooltipLabel->setFontSize(10.0f);
		_tooltipLabel->setPadding(Margin());
		_tooltipLabel->getPadding().Left = 3;
		_tooltipLabel->getPadding().Right = 3;
		_tooltipLabel->getPadding().Top = 1;
		_tooltipLabel->getPadding().Bottom = 1;
		_tooltipLabel->setBorderColor(Color::Gray);
		_tooltipLabel->setBorderThickness(1);
		_tooltipLabel->setUseManualPosition(true);
		getControls()->Add(_tooltipLabel); // Add so it gets drawn
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task LoadContentForWorld(short worldIndex)
	Task *MiniMapControl::LoadContentForWorld(short worldIndex)
	{
		try
		{
			// 1. Load Map Texture
			std::wstring worldFolder = StringHelper::formatSimple(L"World{0}", worldIndex);
			// C++ uses .ozt but loads .tga - check your TextureLoader logic
			std::wstring mapTexturePath = FileSystem::combine(worldFolder, L"mini_map.tga");
			if (!FileSystem::fileExists(FileSystem::combine(Constants::DataPath, mapTexturePath)))
			{
				mapTexturePath = FileSystem::combine(worldFolder, L"mini_map.ozj"); // Try OZJ as fallback
			}
			if (!FileSystem::fileExists(FileSystem::combine(Constants::DataPath, mapTexturePath)))
			{
				mapTexturePath = FileSystem::combine(worldFolder, L"mini_map.ozt"); // Try OZT as fallback
			}


			if (!FileSystem::fileExists(FileSystem::combine(Constants::DataPath, mapTexturePath)))
			{
				std::wcout << StringHelper::formatSimple(L"[MiniMap] Map texture not found for World {0} at '{1}'", worldIndex, mapTexturePath) << std::endl;
				_texMap = nullptr; // Indicate failure
				_mapTextureSize = Vector2::Zero;

			}
			else
			{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
				_texMap = await TextureLoader::getInstance()->PrepareAndGetTexture(mapTexturePath);
				_mapTextureSize = _texMap != nullptr ? new Vector2(_texMap->Width, _texMap->Height) : Vector2::Zero;
			}


			// 2. Load UI Textures (Load only once or check if already loaded)
			if (_texFrameCorner == nullptr)
			{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
				_texFrameCorner = await TextureLoader::getInstance()->PrepareAndGetTexture(L"Interface/mini_map_ui_corner.tga");
			}
			if (_texFrameLine == nullptr)
			{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
				_texFrameLine = await TextureLoader::getInstance()->PrepareAndGetTexture(L"Interface/mini_map_ui_line.jpg");
			}
			if (_texPlayerIcon == nullptr)
			{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
				_texPlayerIcon = await TextureLoader::getInstance()->PrepareAndGetTexture(L"Interface/mini_map_ui_cha.tga");
			}
			if (_texPortalIcon == nullptr)
			{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
				_texPortalIcon = await TextureLoader::getInstance()->PrepareAndGetTexture(L"Interface/mini_map_ui_portal.tga");
			}
			if (_texNpcIcon == nullptr)
			{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
				_texNpcIcon = await TextureLoader::getInstance()->PrepareAndGetTexture(L"Interface/mini_map_ui_npc.tga");
			}
			if (_texExitButton == nullptr)
			{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
				_texExitButton = await TextureLoader::getInstance()->PrepareAndGetTexture(L"Interface/mini_map_ui_cancel.tga");
			}

			// 3. Assign textures to controls
			_playerMarker->SetTexture(_texPlayerIcon);
			_exitButton->SetTexture(_texExitButton); // Use SetTexture helper

			// 4. Load Marker Data (Simulated)
			LoadSimulatedMarkerData(worldIndex);

			// 5. Update Layout
			UpdateLayout();
		}
		catch (const std::runtime_error &ex)
		{
			std::wcout << StringHelper::formatSimple(L"[MiniMap] Error loading content for World {0}: {1}", worldIndex, ex.what()) << std::endl;
			_texMap = nullptr; // Ensure map isn't rendered if loading failed
		}
	}

	void MiniMapControl::SetTexture(SpriteControl *control, Texture2D *texture)
	{
		control == nullptr ? nullptr : control->SetTexture(texture); // Assuming SpriteControl has such a method or handles it via TexturePath
		if (control != nullptr && texture != nullptr)
		{
			// Optionally resize based on texture if needed, but buttons have fixed TileWidth/Height
		}
	}

	void MiniMapControl::LoadSimulatedMarkerData(short worldIndex)
	{
		_markers.clear();
		int idCounter = 0;

		// Example Data (Add more worlds as needed)
		switch (worldIndex)
		{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
