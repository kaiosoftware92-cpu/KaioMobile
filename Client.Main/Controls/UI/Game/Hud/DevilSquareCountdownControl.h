#pragma once

#include "../../UIControl.h"
#include <string>
#include <cmath>

using namespace Client::Main::Controllers;
using namespace Client::Main::Controls::UI::Common;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace MUnique::OpenMU::Network::Packets::ServerToClient;

namespace Client::Main::Controls::UI::Game::Hud
{
	/// <summary>
	/// Displays Devil Square countdown messages (start/close) for 30 seconds.
	/// </summary>
	class DevilSquareCountdownControl final : public UIControl
	{
	private:
		static constexpr int WIDTH = 520;
		static constexpr int HEIGHT = 64;
		static constexpr int HEADER_HEIGHT = 24;
		static constexpr int PANEL_PADDING = 10;
		static constexpr float FONT_SCALE = 0.45f;
		static constexpr float FONT_SCALE_SMALL = 0.36f;
		static constexpr float COUNTDOWN_SECONDS = 30.0f;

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
		static DevilSquareCountdownControl *_instance;

		RenderTarget2D *_staticSurface;
		bool _staticSurfaceDirty = true;
		SpriteFont *_font;

		UpdateMiniGameState::MiniGameTypeState *_state = UpdateMiniGameState::MiniGameTypeState::DevilSquareClosed;
		std::wstring _messageTemplate = std::wstring::Empty;
		float _startTimeSeconds = 0;
		float _latestTotalSeconds = 0;
		bool _active = false;

		Rectangle *_panelRect;
		Rectangle *_headerRect;

		DevilSquareCountdownControl();

	public:
		bool getNonDisposable() const override;
		static DevilSquareCountdownControl *getInstance();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async System.Threading.Tasks.Task Load()
		System::Threading::Tasks::Task *Load() override;

		void Update(GameTime *gameTime) override;

		void Draw(GameTime *gameTime) override;

		virtual ~DevilSquareCountdownControl();

		void StartCountdown(UpdateMiniGameState::MiniGameTypeState *state);

	protected:
		void OnScreenSizeChanged() override;

	private:
		void BuildLayoutMetrics();

		void EnsureStaticSurface();

		void InvalidateStaticSurface();

		void DrawStaticElements(SpriteBatch *sb);

		void DrawWindowBackground(SpriteBatch *sb, Rectangle *rect);

		void DrawHeader(SpriteBatch *sb);

		void DrawDynamicContent(SpriteBatch *sb);

		void DrawTextWithShadow(SpriteBatch *sb, const std::wstring &text, float x, float y, float scale, Color *color);

		Rectangle *Translate(Rectangle *rect);

		Vector2 *Translate(Vector2 *pos);
	};
}
