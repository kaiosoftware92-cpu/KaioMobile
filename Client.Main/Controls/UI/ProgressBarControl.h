#pragma once

#include "TextureControl.h"
#include <string>

using namespace Client::Main::Controllers;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::UI
{
	class ProgressBarControl : public TextureControl
	{
	private:
		float Progress = 0;
		std::wstring StatusText = std::wstring::Empty;
		std::wstring SizeText = std::wstring::Empty;
		std::wstring SpeedText = std::wstring::Empty;
		std::wstring EtaText = std::wstring::Empty;
		bool ShowStats = false;
		float Percentage = 1.0f;
		bool Vertical = false;
		bool Inverse = false;

		static constexpr int ProgressBarHeight = 24;
		static constexpr int ProgressBarMargin = 60;
		static constexpr int ProgressBarBottomOffset = 80;

		// Text-based progress (loading screens)
	public:
		float getProgress() const;
		void setProgress(float value);
		std::wstring getStatusText() const;
		void setStatusText(const std::wstring &value);
		std::wstring getSizeText() const;
		void setSizeText(const std::wstring &value);
		std::wstring getSpeedText() const;
		void setSpeedText(const std::wstring &value);
		std::wstring getEtaText() const;
		void setEtaText(const std::wstring &value);
		bool getShowStats() const;
		void setShowStats(bool value);

		// Texture-based progress (HUD bars)
		float getPercentage() const;
		void setPercentage(float value);
		bool getVertical() const;
		void setVertical(bool value);
		bool getInverse() const;
		void setInverse(bool value);

	private:
		bool getIsTextMode() const;

	public:
		ProgressBarControl();

		void Update(GameTime *gameTime) override;

		void Draw(GameTime *gameTime) override;

	private:
		void DrawTextProgressBar();

		static void DrawRect(SpriteBatch *sprite, Texture2D *pixel, int x, int y, int w, int h, Color *color);

		static void DrawBorder(SpriteBatch *sprite, Texture2D *pixel, int x, int y, int w, int h, Color *color, int t);

		static void DrawTextShadow(SpriteBatch *sprite, SpriteFont *font, const std::wstring &text, int x, int y, Color *color, float scale);

		static void DrawTextCentered(SpriteBatch *sprite, SpriteFont *font, const std::wstring &text, int cx, int cy, Color *color, float scale);
	};
}
