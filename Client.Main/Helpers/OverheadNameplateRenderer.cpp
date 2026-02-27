//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "OverheadNameplateRenderer.h"
#include "../MuGame.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Graphics;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Helpers
{

Color *const OverheadNameplateRenderer::Theme::BgDarkest = new Color(8, 10, 14, 252);
Color *const OverheadNameplateRenderer::Theme::BgDark = new Color(16, 20, 26, 250);
Color *const OverheadNameplateRenderer::Theme::BgMid = new Color(24, 30, 38, 248);
Color *const OverheadNameplateRenderer::Theme::BgLight = new Color(35, 42, 52, 245);
Color *const OverheadNameplateRenderer::Theme::BgLighter = new Color(48, 56, 68, 240);
Color *const OverheadNameplateRenderer::Theme::Accent = new Color(212, 175, 85);
Color *const OverheadNameplateRenderer::Theme::AccentBright = new Color(255, 215, 120);
Color *const OverheadNameplateRenderer::Theme::AccentDim = new Color(140, 115, 55);
Color *const OverheadNameplateRenderer::Theme::AccentGlow = new Color(255, 200, 80, 40);
Color *const OverheadNameplateRenderer::Theme::Secondary = new Color(90, 140, 200);
Color *const OverheadNameplateRenderer::Theme::SecondaryBright = new Color(130, 180, 240);
Color *const OverheadNameplateRenderer::Theme::SecondaryDim = new Color(50, 80, 120);
Color *const OverheadNameplateRenderer::Theme::BorderOuter = new Color(5, 6, 8, 255);
Color *const OverheadNameplateRenderer::Theme::BorderInner = new Color(60, 70, 85, 200);
Color *const OverheadNameplateRenderer::Theme::BorderHighlight = new Color(100, 110, 130, 120);
Color *const OverheadNameplateRenderer::Theme::SlotBg = new Color(12, 15, 20, 240);
Color *const OverheadNameplateRenderer::Theme::SlotBorder = new Color(45, 52, 65, 180);
Color *const OverheadNameplateRenderer::Theme::SlotHover = new Color(70, 85, 110, 150);
Color *const OverheadNameplateRenderer::Theme::SlotSelected = new Color(212, 175, 85, 100);
Color *const OverheadNameplateRenderer::Theme::TextWhite = new Color(240, 240, 245);
Color *const OverheadNameplateRenderer::Theme::TextGold = new Color(255, 220, 130);
Color *const OverheadNameplateRenderer::Theme::TextGray = new Color(160, 165, 175);
Color *const OverheadNameplateRenderer::Theme::TextDark = new Color(100, 105, 115);
Color *const OverheadNameplateRenderer::Theme::Success = new Color(80, 200, 120);
Color *const OverheadNameplateRenderer::Theme::Warning = new Color(240, 180, 60);
Color *const OverheadNameplateRenderer::Theme::Danger = new Color(220, 80, 80);

	bool OverheadNameplateRenderer::TryProject(BoundingBox *bounds, float zOffset, Vector3 *&screen)
	{
		Vector3 *anchor = new Vector3((bounds->Min.X + bounds->Max.X) * 0.5f, (bounds->Min.Y + bounds->Max.Y) * 0.5f, bounds->Max.Z + zOffset);

		screen = MuGame::getInstance()->GraphicsDevice.Viewport.Project(anchor, Camera::getInstance()->getProjection(), Camera::getInstance()->getView(), Matrix::Identity);

//C# TO C++ CONVERTER TODO TASK: A 'delete anchor' statement was not added since anchor was passed to a method or constructor. Handle memory management manually.
		return screen->Z >= 0.0f && screen->Z <= 1.0f;
	}

	void OverheadNameplateRenderer::DrawNameplate(SpriteBatch *spriteBatch, SpriteFont *font, Vector3 *screen, const std::wstring &name, std::optional<float> &healthFraction, float renderScale)
	{
		if (spriteBatch == nullptr || font == nullptr || name.empty())
		{
			return;
		}

		auto pixel = GraphicsManager::getInstance()->getPixel();
		if (pixel == nullptr)
		{
			return;
		}

		float scale = MathF::Max(renderScale, 0.1f);
		float nameScale = BaseNameScale * scale;
		Vector2 *nameSize = font->MeasureString(name) * nameScale;

		float padX = MathF::Max(1.0f, BaseNamePaddingX * scale);
		float padY = MathF::Max(1.0f, BaseNamePaddingY * scale);
		bool hasBar = healthFraction;
		float barWidth = MathF::Max(BaseBarWidth * scale, nameSize->X + padX * 2.0f);
		float barHeight = hasBar ? MathF::Max(1.0f, BaseBarHeight * scale) : 0.0f;
		float barOffset = MathF::Max(1.0f, BaseBarOffsetY * scale);
		float barPadding = MathF::Max(1.0f, BaseBarPadding * scale);
		float nameGap = MathF::Max(1.0f, BaseNameBarGap * scale);

		float barBottomY = screen->Y - barOffset;
		float barTopY = barBottomY - barHeight;

		float nameBgHeight = nameSize->Y + padY * 2.0f;
		float nameBgWidth = nameSize->X + padX * 2.0f;

		int barX = static_cast<int>(MathF::Round(screen->X - barWidth * 0.5f));
		int barY = static_cast<int>(MathF::Round(barTopY));
		int barW = std::max(1, static_cast<int>(MathF::Round(barWidth)));
		int barH = std::max(1, static_cast<int>(MathF::Round(barHeight)));

		int nameX = static_cast<int>(MathF::Round(screen->X - nameBgWidth * 0.5f));
		float nameBaseY = hasBar ? (barTopY - nameGap) : (screen->Y - barOffset);
		int nameY = static_cast<int>(MathF::Round(nameBaseY - nameBgHeight));
		int nameW = std::max(1, static_cast<int>(MathF::Round(nameBgWidth)));
		int nameH = std::max(1, static_cast<int>(MathF::Round(nameBgHeight)));

		Rectangle *nameRect = new Rectangle(nameX, nameY, nameW, nameH);
		Rectangle *barRect = new Rectangle(barX, barY, barW, barH);

		auto viewport = spriteBatch->GraphicsDevice.Viewport;
		int minX = std::min(nameRect->Left, barRect->Left);
		int maxX = std::max(nameRect->Right, barRect->Right);
		int minY = std::min(nameRect->Top, barRect->Top);
		int maxY = std::max(nameRect->Bottom, barRect->Bottom);
		if (maxX < 0 || minX > viewport->Width || maxY < 0 || minY > viewport->Height)
		{
			delete barRect;
			delete nameRect;
			return;
		}

		int pad = std::max(0, static_cast<int>(MathF::Round(barPadding)));
		int innerWidth = std::max(0, barRect->Width - pad * 2);
		int innerHeight = std::max(1, barRect->Height - pad * 2);
		float hpFill = Math::Clamp(healthFraction ? healthFraction : 0.0f, 0.0f, 1.0f);
		int fillWidth = std::max(0, static_cast<int>(MathF::Round(innerWidth * hpFill)));

		Rectangle *fillRect = new Rectangle(barRect->X + pad, barRect->Y + pad, fillWidth, innerHeight);

		float depth = MathHelper::Clamp(screen->Z, 0.0f, 1.0f);
		Vector2 *textPos = new Vector2(nameRect->X + padX, nameRect->Y + padY);

		spriteBatch->Draw(pixel, nameRect, nullptr, Theme::BgDarkest * 0.85f, 0.0f, Vector2::Zero, SpriteEffects::None, depth);
		DrawBorder(spriteBatch, pixel, nameRect, Theme::BorderOuter * 0.9f, depth);

		Vector2 tempVar(1.0f, 1.0f);
		spriteBatch->DrawString(font, name, textPos + &tempVar, Color::Black * 0.7f, 0.0f, Vector2::Zero, nameScale, SpriteEffects::None, depth);
		spriteBatch->DrawString(font, name, textPos, Theme::TextWhite, 0.0f, Vector2::Zero, nameScale, SpriteEffects::None, depth);

		if (hasBar)
		{
			spriteBatch->Draw(pixel, barRect, nullptr, Color::Black * 0.7f, 0.0f, Vector2::Zero, SpriteEffects::None, depth);
			if (fillRect->Width > 0)
			{
				spriteBatch->Draw(pixel, fillRect, nullptr, Theme::Danger, 0.0f, Vector2::Zero, SpriteEffects::None, depth);
			}

			if (innerWidth > 0 && BarSegments > 1)
			{
				float segmentWidth = innerWidth / static_cast<float>(BarSegments);
				for (int i = 1; i < BarSegments; i++)
				{
					int x = barRect->X + pad + static_cast<int>(MathF::Round(segmentWidth * i));
					Rectangle tempVar2(x, barRect->Y + pad, 1, innerHeight);
					spriteBatch->Draw(pixel, &tempVar2, nullptr, Color::Black * 0.35f, 0.0f, Vector2::Zero, SpriteEffects::None, depth);
				}
			}

			DrawBorder(spriteBatch, pixel, barRect, Color::Black * 0.8f, depth);

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
