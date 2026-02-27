#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "BaseScene.h"
#include <string>
#include <vector>
#include <stdexcept>
#include <any>
#include <functional>
#include "stringhelper.h"

using namespace Client::Main::Controls::UI;
using namespace Client::Main::Controls::UI::Common;
using namespace Client::Main::Controls::UI::Game;
using namespace Client::Main::Controls::UI::SelectCharacter;
using namespace Client::Main::Controllers;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Graphics;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Client::Main::Networking;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Worlds;
using namespace Client::Main::Scenes::SelectCharacter;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace MUnique::OpenMU::Network::Packets;

namespace Client::Main::Scenes
{
	class SelectCharacterScene : public BaseScene
	{
	private:
		class Theme final
		{
			// Background layers
		public:
			static Color *const BgDarkest;
			static Color *const BgDark;
			static Color *const BgMid;
			static Color *const BgLight;
			static Color *const BgLighter;

			// Accent - Warm Gold
			static Color *const Accent;
			static Color *const AccentBright;
			static Color *const AccentDim;
			static Color *const AccentGlow;

			// Secondary accent - Cool Blue
			static Color *const Secondary;
			static Color *const SecondaryBright;
			static Color *const SecondaryDim;

			// Borders
			static Color *const BorderOuter;
			static Color *const BorderInner;
			static Color *const BorderHighlight;

			// Text
			static Color *const TextWhite;
			static Color *const TextGold;
			static Color *const TextGray;
			static Color *const TextDark;

			// Status colors
			static Color *const Success;
			static Color *const Warning;
			static Color *const Danger;
		};

	private:
		static constexpr int PANEL_WIDTH = 340;
		static constexpr int PANEL_MARGIN = 30;
		static constexpr int HEADER_HEIGHT = 45;
		static constexpr int BUTTON_HEIGHT = 36;
		static constexpr int BUTTON_SPACING = 8;
		static constexpr int INNER_PADDING = 12;
		static constexpr int CHAR_CARD_HEIGHT = 65;
		static constexpr int CHAR_CARD_SPACING = 6;

		// Fields
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly List<(string Name, CharacterClassNumber Class, ushort Level, byte[] Appearance)> _characters;
		std::vector<(std::wstring Name, CharacterClassNumber Class, unsigned short Level, unsigned char[] Appearance)*> _characters;
		SelectWorld *_selectWorld;
		CharacterSelectionController *_characterController;
		NetworkManager *const _networkManager;
		ILogger<SelectCharacterScene*> *_logger;
		(std::wstring getName(), CharacterClassNumber Class, unsigned short Level, unsigned char[] Appearance)? _selectedCharacterInfo = nullptr;
		LoadingScreenControl *_loadingScreen;
		bool _initialLoadComplete = false;
		ButtonControl *_previousCharacterButton;
		ButtonControl *_nextCharacterButton;
		int _currentCharacterIndex = -1;
		bool _isSelectionInProgress = false;
		Texture2D *_backgroundTexture;
		ProgressBarControl *_progressBar;
		bool _previousDayNightEnabled = false;
		Vector3 *_previousSunDirection;
		bool _dayNightPatched = false;
		ButtonControl *_createCharacterButton;
		ButtonControl *_deleteCharacterButton;
		ButtonControl *_enterGameButton;
		ButtonControl *_exitButton;
		CharacterCreationDialog *_characterCreationDialog;
		std::wstring _currentlySelectedCharacterName = L"";
		bool _isIntentionalLogout = false;

		// UI Panel rendering
		Rectangle *_characterPanelRect;
		Rectangle *_buttonSectionRect;
		Rectangle *_characterListRect;
		std::vector<Rectangle*> _characterCardRects = std::vector<Rectangle*>();
		int _hoveredCardIndex = -1;
		bool _previousMousePressed = false;

		// Constructors
	public:
//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: _characters = characters ? characters : new List<(string getName(), CharacterClassNumber Class, ushort Level, byte[] Appearance)*>();
		SelectCharacterScene(std::vector<(std::wstring Name, CharacterClassNumber Class, unsigned short Level, unsigned char[] Appearance)*> &characters, NetworkManager *networkManager);

	private:
		void DisableDayNightCycleForScene();

		void RestoreDayNightCycle();

		void UpdateLoadProgress(const std::wstring &message, float progress);

		void InitializeModernUI();

		ButtonControl *CreateModernNavigationButton(const std::wstring &arrow);

		ButtonControl *CreateModernButton(const std::wstring &text, Color *baseColor);

		void CalculatePanelLayout();

		void PositionNavigationButtons();

		void UpdateNavigationButtonState();

		void MoveSelection(int direction);

	protected:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: protected override async Task LoadSceneContentWithProgress(System.Action<string, float> progressCallback)
		Task *LoadSceneContentWithProgress(std::function<void(const std::wstring&, float)> progressCallback) override;

	public:

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
