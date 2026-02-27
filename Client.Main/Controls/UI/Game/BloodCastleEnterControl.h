#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "../UIControl.h"
#include <string>
#include <vector>
#include <optional>
#include "stringhelper.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Controls::UI::Common;
using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;
using namespace MUnique::OpenMU::Network::Packets;

namespace Client::Main::Controls::UI::Game
{
	/// <summary>
	/// Blood Castle entry window. Matches SourceMain5.2 logic and modern UI theme.
	/// </summary>
	class BloodCastleEnterControl final : public UIControl
	{
	private:
		static constexpr int ENTRY_COUNT = 8;
		static constexpr int ENTRY_ROW_HEIGHT = 34;
		static constexpr int ENTRY_ROW_GAP = 4;
		static constexpr int INSTRUCTION_HEIGHT = 78;
		static constexpr int HEADER_HEIGHT = 56;
		static constexpr int FOOTER_HEIGHT = 64;
		static constexpr int PANEL_PADDING = 14;
		static constexpr int WINDOW_WIDTH = 430;
		static constexpr int ENTRY_LIST_HEIGHT = ENTRY_COUNT * ENTRY_ROW_HEIGHT + (ENTRY_COUNT - 1) * ENTRY_ROW_GAP;
		static constexpr int WINDOW_HEIGHT = HEADER_HEIGHT + FOOTER_HEIGHT + (PANEL_PADDING * 3) + INSTRUCTION_HEIGHT + ENTRY_LIST_HEIGHT;

		static constexpr float FONT_SCALE_TITLE = 0.55f;
		static constexpr float FONT_SCALE_BODY = 0.40f;
		static constexpr float FONT_SCALE_SMALL = 0.34f;

	private:
		class Theme final
		{
		public:
			static Color *const BgDarkest;
			static Color *const BgDark;
			static Color *const BgMid;
			static Color *const BgLight;
			static Color *const BgLighter;

			static Color *const Accent;
			static Color *const AccentBright;
			static Color *const AccentDim;
			static Color *const AccentGlow;

			static Color *const Secondary;
			static Color *const SecondaryBright;
			static Color *const SecondaryDim;

			static Color *const BorderOuter;
			static Color *const BorderInner;
			static Color *const BorderHighlight;

			static Color *const SlotBg;
			static Color *const SlotBorder;
			static Color *const SlotHover;
			static Color *const SlotSelected;

			static Color *const TextWhite;
			static Color *const TextGold;
			static Color *const TextGray;
			static Color *const TextDark;

			static Color *const Success;
			static Color *const Warning;
			static Color *const Danger;
		};

		// Normal level ranges (for most classes)
	private:
		static readonly(int Min, int Max)[] NormalLevelRanges = {(15, 80), (81, 130), (131, 180), (181, 230), (231, 280), (281, 330), (331, 400), (0, 0)};

		// Dark Lord/Dark/Rage Fighter level ranges
		static readonly(int Min, int Max)[] SpecialLevelRanges = {(10, 60), (61, 110), (111, 160), (161, 210), (211, 260), (261, 310), (311, 400), (0, 0)};

		static BloodCastleEnterControl *_instance;

		RenderTarget2D *_staticSurface;
		bool _staticSurfaceDirty = true;
		SpriteFont *_font;

		Rectangle *_headerRect;
		Rectangle *_contentRect;
		Rectangle *_instructionRect;
		Rectangle *_entryListRect;
		Rectangle *_footerRect;
		Rectangle *_closeButtonRect;
		const std::vector<Rectangle*> _entryRowRects = std::vector<Rectangle*>(ENTRY_COUNT);

		const std::vector<std::wstring> _entryLabels = std::vector<std::wstring>(ENTRY_COUNT);
		const std::vector<std::wstring> _entryRanges = std::vector<std::wstring>(ENTRY_COUNT);

		int _activeIndex = 0;
		int _hoveredIndex = -1;
		int _pressedIndex = -1;
		bool _closeHovered = false;
		bool _closePressed = false;
		bool _mouseCaptured = false;
		bool _isDragging = false;
		Point *_dragOffset;

		CharacterState *_characterState;
		bool _hasMatchingTicket = false;
		bool _hasAnyTicket = false;
		unsigned char _matchingTicketSlot = 0xFF;
		unsigned char _expectedTicketLevel = 0;
		unsigned char _foundTicketLevel = 0;
		bool _useSpecialLevels = false;

		static const std::vector<std::wstring> InstructionLines;

		BloodCastleEnterControl();

	public:
		bool getNonDisposable() const override;

		static BloodCastleEnterControl *getInstance();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void Update(GameTime *gameTime) override;

		void Draw(GameTime *gameTime) override;

		virtual ~BloodCastleEnterControl();


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
