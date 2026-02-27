#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "../../UIControl.h"
#include <string>
#include <vector>
#include <cmath>
#include <stdexcept>
#include <functional>
#include <optional>
#include "stringhelper.h"
#include "stringbuilder.h"
#include "tangible_event.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls::UI::Game::Quest { class QuestData; }
namespace Client::Main::Controls::UI::Game::Quest { class QuestItem; }

using namespace Client::Main::Controllers;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Controls::UI::Common;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;
using namespace MUnique::OpenMU::Network::Packets;

namespace Client::Main::Controls::UI::Game::Quest
{
	/// <summary>
	/// Modern quest dialog control with visual requirement indicators.
	/// Matches the dark theme style of InventoryControl and ChaosMixControl.
	/// </summary>
	class QuestDialogControl : public UIControl
	{
		// ═══════════════════════════════════════════════════════════════
		// WINDOW DIMENSIONS
		// ═══════════════════════════════════════════════════════════════
	private:
		static constexpr int WINDOW_WIDTH = 480;
		static constexpr int MIN_WINDOW_HEIGHT = 440;
		static constexpr int MAX_WINDOW_HEIGHT = 680;
		static constexpr int HEADER_HEIGHT = 58;
		static constexpr int SECTION_SPACING = 12;
		static constexpr int PANEL_PADDING = 14;
		static constexpr int BUTTON_HEIGHT = 42;
		static constexpr int BUTTON_WIDTH = 110;
		static constexpr int BUTTON_GAP = 18;

		// Font scales (larger for better readability)
		static constexpr float FONT_SCALE_BODY = 0.40f;
		static constexpr float FONT_SCALE_HEADER = 0.38f;
		static constexpr float FONT_SCALE_TITLE = 0.55f;
		static constexpr float FONT_SCALE_BUTTON = 0.42f;

		// ═══════════════════════════════════════════════════════════════
		// MODERN DARK THEME (muonline-ui-design skill)
		// ═══════════════════════════════════════════════════════════════
	private:
		class Theme final
		{
			// Background layers (5 levels for depth)
		public:
			static Color *const BgDarkest;
			static Color *const BgDark;
			static Color *const BgMid;
			static Color *const BgLight;
			static Color *const BgLighter;

			// Primary Accent - Warm Gold (MU signature color)
			static Color *const Accent;
			static Color *const AccentBright;
			static Color *const AccentDim;
			static Color *const AccentGlow;

			// Secondary accent - Cool Blue
			static Color *const Secondary;
			static Color *const SecondaryBright;
			static Color *const SecondaryDim;

			// Borders (3 levels)
			static Color *const BorderOuter;
			static Color *const BorderInner;
			static Color *const BorderHighlight;

			// Interactive Elements
			static Color *const SlotBg;
			static Color *const SlotBorder;
			static Color *const SlotHover;
			static Color *const SlotSelected;

			// Text (4 levels)
			static Color *const TextWhite;
			static Color *const TextGold;
			static Color *const TextGray;
			static Color *const TextDark;

			// Status colors
			static Color *const Success;
			static Color *const Warning;
			static Color *const Danger;
		};

		// ═══════════════════════════════════════════════════════════════
		// QUEST DATA STRUCTURES
		// ═══════════════════════════════════════════════════════════════

	public:
		class QuestRequirement final
		{
		public:
			std::wstring getLabel() const;

	public:
		bool getNonDisposable() const override;
		static QuestDialogControl *getInstance();

		// ═══════════════════════════════════════════════════════════════
		// LIFECYCLE
		// ═══════════════════════════════════════════════════════════════

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void Update(GameTime *gameTime) override;

		void Draw(GameTime *gameTime) override;

		virtual ~QuestData();

		// ═══════════════════════════════════════════════════════════════
		// PUBLIC API
		// ═══════════════════════════════════════════════════════════════

		void ShowQuest(QuestData *data, bool canProceed, std::function<void()> onAccept = nullptr, std::function<void()> onReject = nullptr);

		void ShowInfo(QuestData *data);

		void Close();

		// ═══════════════════════════════════════════════════════════════
		// LAYOUT
		// ═══════════════════════════════════════════════════════════════

	private:
		void RecalculateLayout();

		void BuildLayoutMetrics();

		void ForceAlignNow();

		// ═══════════════════════════════════════════════════════════════
		// STATIC SURFACE RENDERING
		// ═══════════════════════════════════════════════════════════════

		void EnsureStaticSurface();

		void InvalidateStaticSurface();

		void DrawStaticElements(SpriteBatch *sb);

		void DrawWindowBackground(SpriteBatch *sb, Rectangle *rect);

		void DrawPanel(SpriteBatch *sb, Rectangle *rect, Color *bg, bool withGlow = false);

		void DrawSectionHeader(SpriteBatch *sb, const std::wstring &title, int x, int y, int width);

		void DrawHeader(SpriteBatch *sb);

		void DrawContentSection(SpriteBatch *sb);

		void DrawRequirementsSection(SpriteBatch *sb);

		void DrawRequirementLine(SpriteBatch *sb, QuestRequirement *req, int x, int y, int width, float scale);

		void DrawItemsSection(SpriteBatch *sb);

		void DrawItemLine(SpriteBatch *sb, QuestItem *item, int x, int y, int width, float scale);

		void DrawFooterSection(SpriteBatch *sb);

		// ═══════════════════════════════════════════════════════════════
		// DYNAMIC CONTENT (buttons with hover states)
		// ═══════════════════════════════════════════════════════════════

		void DrawDynamicContent(SpriteBatch *sb);

		void DrawButton(SpriteBatch *sb, Rectangle *rect, const std::wstring &text, bool hovered, Color *accentColor);

		Rectangle *Translate(Rectangle *rect);

		// ═══════════════════════════════════════════════════════════════
		// INTERACTION
		// ═══════════════════════════════════════════════════════════════

		void UpdateHoverStates(Point *mousePos);

		void HandleWindowDrag(Point *mousePos);

		bool IsMouseOverDragArea(Point *mousePos);

		void HandleButtonClicks(Point *mousePos);

		// ═══════════════════════════════════════════════════════════════
		// HELPERS
		// ═══════════════════════════════════════════════════════════════


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
