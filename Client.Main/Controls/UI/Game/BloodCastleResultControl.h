#pragma once

#include "../UIControl.h"
#include <string>
#include <optional>

using namespace Client::Main::Controllers;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Controls::UI::Common;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;

namespace Client::Main::Controls::UI::Game
{
	/// <summary>
	/// Blood Castle result window showing success/failure, exp, zen, and score.
	/// </summary>
	class BloodCastleResultControl final : public UIControl
	{
	private:
		static constexpr int WINDOW_WIDTH = 400;
		static constexpr int WINDOW_HEIGHT = 280;
		static constexpr float FONT_SCALE_TITLE = 0.50f;
		static constexpr float FONT_SCALE_BODY = 0.38f;

	private:
		class Theme final
		{
		public:
			static Color *const BgDarkest;
			static Color *const BgDark;
			static Color *const BgMid;
			static Color *const BorderOuter;
			static Color *const BorderInner;
			static Color *const Accent;
			static Color *const TextWhite;
			static Color *const Success;
			static Color *const Failure;
			static Color *const ExpColor;
			static Color *const ZenColor;
			static Color *const ScoreColor;
		};

	private:
		static BloodCastleResultControl *_instance;

		RenderTarget2D *_staticSurface;
		bool _staticSurfaceDirty = true;
		SpriteFont *_font;

		Rectangle *_closeButtonRect;
		bool _closeHovered = false;
		bool _closePressed = false;
		bool _mouseCaptured = false;

		bool _success = false;
		unsigned long long _experience = 0;
		int _zen = 0;
		int _score = 0;

		BloodCastleResultControl();

	public:
		bool getNonDisposable() const override;
		static BloodCastleResultControl *getInstance();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void Update(GameTime *gameTime) override;

		void Draw(GameTime *gameTime) override;

		virtual ~BloodCastleResultControl();

		void ShowResult(bool success, unsigned long long experience, int zen, int score);

		void CloseWindow();

	private:
		void EnsureStaticSurface();

		void InvalidateStaticSurface();

		void DrawStaticElements(SpriteBatch *sb);

		void DrawDynamicContent(SpriteBatch *sb);

		void DrawCloseButton(SpriteBatch *sb);

		void UpdateHoverStates(Point *mousePos);

		void HandleInput(Point *mousePos);

		void DrawTextWithShadow(SpriteBatch *sb, SpriteFont *font, const std::wstring &text, float x, float y, float scale, Color *color);
	};
}
