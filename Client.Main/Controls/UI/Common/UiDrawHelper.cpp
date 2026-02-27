#include "UiDrawHelper.h"

using namespace Client::Main::Controllers;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::UI::Common
{

	void UiDrawHelper::DrawVerticalGradient(SpriteBatch *spriteBatch, Rectangle *rect, Color *top, Color *bottom)
	{
		auto pixel = GraphicsManager::getInstance()->getPixel();
		if (pixel == nullptr)
		{
			return;
		}

		int steps = std::min(rect->Height, 64);
		int stepHeight = std::max(1, rect->Height / steps);

		if (steps <= 1 || rect->Height <= 1)
		{
			spriteBatch->Draw(pixel, rect, bottom);
			return;
		}

		for (int i = 0; i < steps; i++)
		{
			float t = static_cast<float>(i) / (steps - 1);
			Color *color = Color::Lerp(top, bottom, t);
			int y = rect->Y + i * stepHeight;
			int height = (i == steps - 1) ? rect->Bottom - y : stepHeight;
			Rectangle tempVar(rect->X, y, rect->Width, height);
			spriteBatch->Draw(pixel, &tempVar, color);
		}
	}

	void UiDrawHelper::DrawHorizontalGradient(SpriteBatch *spriteBatch, Rectangle *rect, Color *left, Color *right)
	{
		auto pixel = GraphicsManager::getInstance()->getPixel();
		if (pixel == nullptr)
		{
			return;
		}

		int steps = std::min(rect->Width, 64);
		int stepWidth = std::max(1, rect->Width / steps);

		if (steps <= 1 || rect->Width <= 1)
		{
			spriteBatch->Draw(pixel, rect, right);
			return;
		}

		for (int i = 0; i < steps; i++)
		{
			float t = static_cast<float>(i) / (steps - 1);
			Color *color = Color::Lerp(left, right, t);
			int x = rect->X + i * stepWidth;
			int width = (i == steps - 1) ? rect->Right - x : stepWidth;
			Rectangle tempVar(x, rect->Y, width, rect->Height);
			spriteBatch->Draw(pixel, &tempVar, color);
		}
	}

	void UiDrawHelper::DrawCornerAccents(SpriteBatch *spriteBatch, Rectangle *rect, Color *color, int size, int thickness)
	{
		auto pixel = GraphicsManager::getInstance()->getPixel();
		if (pixel == nullptr)
		{
			return;
		}

		Rectangle tempVar(rect->X, rect->Y, size, thickness);
		spriteBatch->Draw(pixel, &tempVar, color);
		Rectangle tempVar2(rect->X, rect->Y, thickness, size);
		spriteBatch->Draw(pixel, &tempVar2, color);

		Rectangle tempVar3(rect->Right - size, rect->Y, size, thickness);
		spriteBatch->Draw(pixel, &tempVar3, color);
		Rectangle tempVar4(rect->Right - thickness, rect->Y, thickness, size);
		spriteBatch->Draw(pixel, &tempVar4, color);

		Rectangle tempVar5(rect->X, rect->Bottom - thickness, size, thickness);
		spriteBatch->Draw(pixel, &tempVar5, color);
		Rectangle tempVar6(rect->X, rect->Bottom - size, thickness, size);
		spriteBatch->Draw(pixel, &tempVar6, color);

		Rectangle tempVar7(rect->Right - size, rect->Bottom - thickness, size, thickness);
		spriteBatch->Draw(pixel, &tempVar7, color);
		Rectangle tempVar8(rect->Right - thickness, rect->Bottom - size, thickness, size);
		spriteBatch->Draw(pixel, &tempVar8, color);
	}

	void UiDrawHelper::DrawPanel(SpriteBatch *spriteBatch, Rectangle *rect, Color *bgColor, std::optional<Color*> &borderInner, std::optional<Color*> &borderOuter, std::optional<Color*> &borderHighlight, bool withGlow, std::optional<Color*> &glowColor)
	{
		auto pixel = GraphicsManager::getInstance()->getPixel();
		if (pixel == nullptr)
		{
			return;
		}

		if (withGlow && glowColor)
		{
			auto glowRect = new Rectangle(rect->X - 1, rect->Y - 1, rect->Width + 2, rect->Height + 2);
			spriteBatch->Draw(pixel, glowRect, glowColor.value());

//C# TO C++ CONVERTER TODO TASK: A 'delete glowRect' statement was not added since glowRect was passed to a method or constructor. Handle memory management manually.
		}

		spriteBatch->Draw(pixel, rect, bgColor);

		if (borderInner || borderOuter)
		{
			auto inner = borderInner ? borderInner : Color::White;
			auto outer = borderOuter ? borderOuter : Color::White;

			Rectangle tempVar(rect->X, rect->Y, rect->Width, 1);
			spriteBatch->Draw(pixel, &tempVar, inner);
			Rectangle tempVar2(rect->X, rect->Bottom - 1, rect->Width, 1);
			spriteBatch->Draw(pixel, &tempVar2, outer);
			Rectangle tempVar3(rect->X, rect->Y, 1, rect->Height);
			spriteBatch->Draw(pixel, &tempVar3, inner * 0.7f);
			Rectangle tempVar4(rect->Right - 1, rect->Y, 1, rect->Height);
			spriteBatch->Draw(pixel, &tempVar4, outer);

			if (borderHighlight)
			{
				Rectangle tempVar5(rect->X + 1, rect->Y + 1, rect->Width - 2, 1);
				spriteBatch->Draw(pixel, &tempVar5, borderHighlight.value());
			}
		}
	}

	Texture2D *UiDrawHelper::GetPixelTexture(GraphicsDevice *device)
	{
		return GraphicsManager::getInstance()->getPixel();
	}

	void UiDrawHelper::DrawBorder(SpriteBatch *spriteBatch, Rectangle *rect, Color *color, int thickness)
	{
		auto pixel = GraphicsManager::getInstance()->getPixel();
		if (pixel == nullptr)
		{
			return;
		}

		// Top
		Rectangle tempVar(rect->X, rect->Y, rect->Width, thickness);
		spriteBatch->Draw(pixel, &tempVar, color);
		// Bottom
		Rectangle tempVar2(rect->X, rect->Bottom - thickness, rect->Width, thickness);
		spriteBatch->Draw(pixel, &tempVar2, color);
		// Left
		Rectangle tempVar3(rect->X, rect->Y, thickness, rect->Height);
		spriteBatch->Draw(pixel, &tempVar3, color);
		// Right
		Rectangle tempVar4(rect->Right - thickness, rect->Y, thickness, rect->Height);
		spriteBatch->Draw(pixel, &tempVar4, color);
	}
}
