#pragma once

#include "../../UIControl.h"
#include <string>
#include <cmath>
#include <optional>
#include "stringhelper.h"

#nullable enable
using namespace Client::Main::Controls::UI::Common;
using namespace Client::Main::Controllers;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::UI::Game::Hud
{
	class DuelHudControl final : public UIControl
	{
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

	private:
		static constexpr int WIDTH = 320;
		static constexpr int HEIGHT = 82;
		static constexpr int HEADER_HEIGHT = 26;
		static constexpr int PANEL_PADDING = 10;

		CharacterState *const _characterState;
		std::optional<SpriteFont*> _font;

		std::optional<RenderTarget2D*> _staticSurface;
		bool _staticSurfaceDirty = true;

	public:
//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public DuelHudControl(CharacterState characterState)
		DuelHudControl(CharacterState *characterState);

		virtual ~DuelHudControl();

	private:
		void OnDuelStateChanged();

	protected:
		void OnScreenSizeChanged() override;

	public:
		void Update(GameTime *gameTime) override;

		void Draw(GameTime *gameTime) override;

	private:
		void EnsureStaticSurface();

		void InvalidateStaticSurface();

		void DrawStatic(SpriteBatch *sb);

		void DrawDynamic(SpriteBatch *sb);

		void DrawNamesAndScore(SpriteBatch *sb, const std::wstring &p1, const std::wstring &p2, int s1, int s2, int x, int y, int width);

		void DrawBars(SpriteBatch *sb, int x, int y, int width, float hp1, float sd1, float hp2, float sd2);

		void DrawDualBar(SpriteBatch *sb, Rectangle *rect, float hp, float sd, bool mirror);

		static void DrawWindowBackground(SpriteBatch *sb, Rectangle *rect);

		static void DrawPanel(SpriteBatch *sb, Rectangle *rect, Color *bgColor, bool withGlow = false);

		static void DrawText(SpriteBatch *sb, const std::wstring &text, Vector2 *pos, Color *color, float scale);
	};
}
