#pragma once

#include <optional>

using namespace Client::Main::Controllers;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::UI::Common
{
	class UiDrawHelper final
	{
	public:
		static void DrawVerticalGradient(SpriteBatch *spriteBatch, Rectangle *rect, Color *top, Color *bottom);

		static void DrawHorizontalGradient(SpriteBatch *spriteBatch, Rectangle *rect, Color *left, Color *right);

		static void DrawCornerAccents(SpriteBatch *spriteBatch, Rectangle *rect, Color *color, int size = 12, int thickness = 2);

		static void DrawPanel(SpriteBatch *spriteBatch, Rectangle *rect, Color *bgColor, std::optional<Color*> &borderInner = std::nullopt, std::optional<Color*> &borderOuter = std::nullopt, std::optional<Color*> &borderHighlight = std::nullopt, bool withGlow = false, std::optional<Color*> &glowColor = std::nullopt);

		/// <summary>
		/// Gets a 1x1 white pixel texture for drawing primitives.
		/// </summary>
		static Texture2D *GetPixelTexture(GraphicsDevice *device);

		/// <summary>
		/// Draws a border around a rectangle.
		/// </summary>
		static void DrawBorder(SpriteBatch *spriteBatch, Rectangle *rect, Color *color, int thickness = 1);
	};
}
