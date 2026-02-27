#pragma once

#include <string>
#include <cmath>
#include <optional>

using namespace Client::Main::Controllers;
using namespace Client::Main::Graphics;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Helpers
{
	class OverheadNameplateRenderer final
	{
	private:
		static constexpr float BaseNameScale = 0.42f;
		static constexpr float BaseBarWidth = 70.0f;
		static constexpr float BaseBarHeight = 6.0f;
		static constexpr float BaseBarOffsetY = 2.0f;
		static constexpr float BaseBarPadding = 1.0f;
		static constexpr float BaseNamePaddingX = 4.0f;
		static constexpr float BaseNamePaddingY = 2.0f;
		static constexpr float BaseNameBarGap = 2.0f;
		static constexpr int BarSegments = 8;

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

	public:
		static bool TryProject(BoundingBox *bounds, float zOffset, Vector3 *&screen);

		static void DrawNameplate(SpriteBatch *spriteBatch, SpriteFont *font, Vector3 *screen, const std::wstring &name, std::optional<float> &healthFraction, float renderScale);

	private:
		static void DrawBorder(SpriteBatch *spriteBatch, Texture2D *pixel, Rectangle *rect, Color *color, float depth);
	};
}
