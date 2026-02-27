#pragma once

#include "../UIControl.h"
#include <vector>
#include "stringhelper.h"
#include "tangible_event.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls::UI { class LabelControl; }

using namespace Client::Main::Controls::UI::Common;
using namespace Client::Main::Data;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Input;
using namespace Microsoft::Extensions::Logging;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Networking;
using namespace MUnique::OpenMU::Network::Packets;
using namespace Client::Main::Scenes;

namespace Client::Main::Controls::UI::Game
{
	class MoveCommandWindow : public UIControl
	{
	private:
		static constexpr int WINDOW_TARGET_WIDTH = 250;
		static constexpr int WINDOW_TARGET_HEIGHT = 550;
		static constexpr int WINDOW_X_OFFSET = 10;
		static constexpr int WINDOW_Y_OFFSET_FROM_TOP = 20;

		static constexpr int TITLE_AREA_HEIGHT = 30;
		static constexpr int CLOSE_BUTTON_AREA_HEIGHT = 30;
		static constexpr int ITEM_HEIGHT = 16;
		static constexpr int SCROLLBAR_WIDTH = 17;

		static constexpr int PADDING_GENERAL = 5;
		static constexpr int PADDING_TITLE_TOP = 6;
		static constexpr int PADDING_LIST_TOP_FROM_TITLE = 2;
		static constexpr int PADDING_LIST_BOTTOM_TO_CLOSE = 5;
		static constexpr int PADDING_SCROLLBAR_RIGHT = 5;
		static constexpr int SCROLLBAR_VISUAL_WIDTH = 7;
		static constexpr int SCROLLBAR_THUMB_WIDTH = 15;

		static constexpr int COL_MAP_NAME_X = 0;
		static constexpr int COL_LEVEL_X = 105;
		static constexpr int COL_ZEN_X = 145;


		LabelControl *_titleLabel;
		std::vector<LabelControl*> _mapNameLabels;
		std::vector<LabelControl*> _mapLevelLabels;
		std::vector<LabelControl*> _mapZenLabels;
		std::vector<Rectangle*> _mapClickAreas;
		int _hoveredMapIndex = -1;

		ScrollBarControl *_scrollBar;
		ButtonControl *_closeButton;

		std::vector<MoveCommandInfo> _availableMapsFullList;
		std::vector<MoveCommandInfo> _currentlyDisplayableMaps;

		int _currentScrollOffset = 0;
		int _maxVisibleItems = 0;

		ILogger<MoveCommandWindow*> *const _logger;
		NetworkManager *const _networkManager;

		/// <summary>
		/// Raised when the player selects a map to warp to.
		/// Provides the target map index and its display name.
		/// </summary>
	public:
		TangibleEvent<System.Action<int, string>> *MapWarpRequested = new TangibleEvent<System.Action<int, string>>();

		virtual ~MoveCommandWindow()
		{
			delete _titleLabel;
			delete _scrollBar;
			delete _closeButton;
			delete _logger;
			delete _networkManager;
		}

//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public MoveCommandWindow(ILoggerFactory loggerFactory, NetworkManager networkManager)
		MoveCommandWindow(ILoggerFactory *loggerFactory, NetworkManager *networkManager);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

	private:
		void LoadMapData();

		void FilterAndSortMaps();

		bool CanPlayerMoveTo(MoveCommandInfo mapInfo, CharacterState *playerState);

		void ClearMapListUI();

		void RefreshMapListUI();

		void OnMapClicked(int visualIndex);


		void UpdateScrollbarState();

		void OnScrollChanged();

	public:
		void ToggleVisibility();

	private:
		CharacterState *getPlayerState() const;

	public:
		int PADDING_BOTTOM = 30;
		int PADDING_LEFT = 30;
		int PADDING_RIGHT = 30;
		int PADDING_TOP_CONTENT = 30;

		void Update(GameTime *gameTime) override;

		bool ProcessMouseScroll(int scrollDelta) override;

		void Draw(GameTime *gameTime) override;

		void ProcessKeyInput(Keys *key, bool isRepeated);
	};
}
