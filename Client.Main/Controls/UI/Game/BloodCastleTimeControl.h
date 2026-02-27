#pragma once

#include "../UIControl.h"
#include <string>
#include "stringhelper.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Helpers;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Client::Main::Models;

namespace Client::Main::Controls::UI::Game
{
	/// <summary>
	/// Blood Castle time and statistics display (top-right HUD during event).
	/// Shows remaining time and monster kill count.
	/// </summary>
	class BloodCastleTimeControl final : public UIControl
	{
	private:
		static bool IsEventActive;

		static constexpr int WINDOW_WIDTH = 200;
		static constexpr int WINDOW_HEIGHT = 100;
		static constexpr int TIME_STATE_NORMAL = 1;
		static constexpr int TIME_STATE_URGENT = 2;

	private:
		class Theme final
		{
		public:
			static Color *const BgDark;
			static Color *const BorderOuter;
			static Color *const BorderInner;
			static Color *const Accent;
			static Color *const TextNormal; // Orange
			static Color *const TextUrgent; // Red
			static Color *const TextWhite;
		};

	private:
		static BloodCastleTimeControl *_instance;

		SpriteFont *_font;

		int _remainingTimeSeconds = 0;
		int _timeState = TIME_STATE_NORMAL;
		int _killedMonsters = 0;
		int _maxMonsters = 65535; // Default max (means not set)
		std::wstring _timeText = L"00:00:00";

		/// <summary>
		/// Indicates if Blood Castle event is currently active (bridge is open).
		/// When true, players can cross the normally-blocked bridge area.
		/// </summary>
	public:
		virtual ~BloodCastleTimeControl()
		{
			delete _font;
		}

		static bool getIsEventActive();
		static void setIsEventActive(bool value);

	private:
		BloodCastleTimeControl();

	public:
		bool getNonDisposable() const override;
		static BloodCastleTimeControl *getInstance();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void Draw(GameTime *gameTime) override;

		void SetTime(int remainingSeconds);

		void SetKillMonsterStatus(int killed, int maxKill);

		void ShowWindow();

		void HideWindow();

	private:
		void DrawTextWithShadow(SpriteBatch *sb, SpriteFont *font, const std::wstring &text, float x, float y, float scale, Color *color);
	};
}
