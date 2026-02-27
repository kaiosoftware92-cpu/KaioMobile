#pragma once

#include "DialogControl.h"
#include <string>
#include <cmath>
#include <functional>
#include <optional>
#include "stringhelper.h"
#include "stringbuilder.h"
#include "tangible_event.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls::UI { class LabelControl; }

using namespace Client::Main::Graphics;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Extensions::Logging;
using namespace Client::Main::Controls::UI::Common;
using namespace Client::Main::Controllers;

namespace Client::Main::Controls::UI
{
	class RequestDialog : public DialogControl
	{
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

			// Secondary accent - Cool Blue (optional)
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

	private:
		static constexpr int BASE_BG_WIDTH = 352;
		static constexpr int BASE_BG_HEIGHT = 113;
		static constexpr int SIDE_PAD = 20;
		static constexpr int TOP_PAD = 25;
		static constexpr int BTN_GAP = 10;

		LabelControl *const _label;
		ButtonControl *const _acceptButton;
		ButtonControl *const _rejectButton;

		bool _infoOnly = false; // single OK button mode

		RenderTarget2D *_staticSurface;
		bool _staticSurfaceDirty = true;

		static ILogger *const _logger;

	public:
		TangibleEvent<EventHandler> *Accepted = new TangibleEvent<EventHandler>();
		TangibleEvent<EventHandler> *Rejected = new TangibleEvent<EventHandler>();

	private:
		std::wstring _rawText = std::wstring::Empty;

	public:
		std::wstring getText() const;
		void setText(const std::wstring &value);

	private:
		RequestDialog();

		void SetButtonLabels(const std::wstring &acceptText, const std::wstring &rejectText);

		static void AdjustButtonSize(ButtonControl *button);

		void SetInfoMode();

		void AdjustSizeAndLayout();

		void UpdateWrappedText();

		static ButtonControl *MakeButton(const std::wstring &text, Color *bg, Color *bgH, Color *bgP, Color *border, Color *textColor, Color *hoverTextColor, Color *disabledTextColor);

	public:
		static RequestDialog *Show(const std::wstring &text, std::function<void()> onAccept = nullptr, std::function<void()> onReject = nullptr, const std::wstring &acceptText = L"", const std::wstring &rejectText = L"");

		/// <summary>
		/// Shows a simple informational dialog with a centered OK button.
		/// </summary>
		static RequestDialog *ShowInfo(const std::wstring &text);

		void Draw(GameTime *gameTime) override;

		virtual ~RequestDialog();

		// Consume clicks anywhere on the dialog (background or label), so they don't reach the world.
		bool OnClick() override;

	private:
		void EnsureStaticSurface();

		void InvalidateStaticSurface();

		void DrawStaticElements(SpriteBatch *sb);

		void DrawWindowBackground(SpriteBatch *sb, Rectangle *rect);

		static void DrawPanel(SpriteBatch *sb, Rectangle *rect, Color *bg, bool withGlow = false);
	};
}
