//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ScrollBarControl.h"
#include "../../../MuGame.h"

using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;
using namespace Client::Main::Controllers;
using namespace Client::Main::Helpers;
using namespace Client::Main::Content;
using namespace Client::Main::Controls::UI;

namespace Client::Main::Controls::UI::Common
{

	float ScrollBarControl::getThumbHeightAdjustmentFactor() const
	{
		return ThumbHeightAdjustmentFactor;
	}

	void ScrollBarControl::setThumbHeightAdjustmentFactor(float value)
	{
		ThumbHeightAdjustmentFactor = value;
	}

const std::vector<std::wstring> ScrollBarControl::s_scrollTexturePaths = {L"Interface/newui_scrollbar_up.tga", L"Interface/newui_scrollbar_m.tga", L"Interface/newui_scrollbar_down.tga", L"Interface/newui_scroll_on.tga"};

	int ScrollBarControl::getValue() const
	{
		return _value;
	}

	void ScrollBarControl::setValue(int value)
	{
		int clamped = Math::Clamp(value, _min, _max);
		if (_value != clamped)
		{
			_value = clamped;
			UpdateThumbPosition();
			ValueChanged +== nullptr ? nullptr : ValueChanged::Invoke(this, EventArgs::Empty);
		}
	}

	int ScrollBarControl::getMax() const
	{
		return _max;
	}

	void ScrollBarControl::setMax(int value)
	{
		_max = std::max(_min, value); // Max nie może być mniejsze niż Min
		setValue(Math::Clamp(_value, _min, _max)); // Upewnij się, że Value jest w nowym zakresie
		UpdateThumbPosition();
	}

	int ScrollBarControl::getMin() const
	{
		return _min;
	}

	void ScrollBarControl::setMin(int value)
	{
		_min = value;
		setMax(std::max(_min, _max));
		setValue(Math::Clamp(_value, _min, _max));
		UpdateThumbPosition();
	}

	int ScrollBarControl::getWidth() const
	{
		return Width;
	}

	void ScrollBarControl::setWidth(int value)
	{
		Width = value;
	}

	int ScrollBarControl::getHeight() const
	{
		return Height;
	}

	void ScrollBarControl::setHeight(int value)
	{
		Height = value;
	}

	ScrollBarControl::ScrollBarControl()
	{
		_min = 0;
		_max = 0;
		_value = 0;
		setInteractive(true);
		setWidth(SCROLL_BUTTON_VISUAL_WIDTH); // Domyślna szerokość kontrolki to szerokość suwaka
		Point tempVar(getWidth(), getHeight());
		setViewSize(&tempVar);
	}

	ScrollBarControl::ScrollBarControl(int minThumbHeight) : ScrollBarControl()
	{
	}

	std::vector<std::wstring> ScrollBarControl::GetPreloadTexturePaths()
	{
		return s_scrollTexturePaths;
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *ScrollBarControl::Load()
	{
		TextureLoader *tl = TextureLoader::getInstance();
		Task<Texture2D*> tempVar = tl.PrepareAndGetTexture(L"Interface/newui_scrollbar_up.tga");
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_texScrollTop = await (tempVar != nullptr) ? tempVar : GraphicsManager::getInstance()->getPixel();
		Task<Texture2D*> tempVar2 = tl.PrepareAndGetTexture(L"Interface/newui_scrollbar_m.tga");
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_texScrollMiddle = await (tempVar2 != nullptr) ? tempVar2 : GraphicsManager::getInstance()->getPixel();
		Task<Texture2D*> tempVar3 = tl.PrepareAndGetTexture(L"Interface/newui_scrollbar_down.tga");
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_texScrollBottom = await (tempVar3 != nullptr) ? tempVar3 : GraphicsManager::getInstance()->getPixel();
		Task<Texture2D*> tempVar4 = tl.PrepareAndGetTexture(L"Interface/newui_scroll_on.tga");
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_texScrollThumb = await (tempVar4 != nullptr) ? tempVar4 : GraphicsManager::getInstance()->getPixel();

		// Ustaw szerokość kontrolki na podstawie najszerszego elementu (suwaka)
		setWidth(_texScrollThumb == nullptr ? nullptr : (_texScrollThumb->Width != nullptr) ? _texScrollThumb->Width : SCROLL_BUTTON_VISUAL_WIDTH);
		UpdateThumbPosition();
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await UIControl::Load();
	}

	void ScrollBarControl::Draw(GameTime *gameTime)
	{
		if (!getVisible())
		{
			return; // Nie rysuj, jeśli nie ma co przewijać lub jest niewidoczny
		}

		auto spriteBatch = GraphicsManager::getInstance()->getSprite();
		Rectangle *displayRect = getDisplayRectangle();

		int topHeight = _texScrollTop == nullptr ? nullptr : (_texScrollTop->Height != nullptr) ? _texScrollTop->Height : 3;
		int bottomHeight = _texScrollBottom == nullptr ? nullptr : (_texScrollBottom->Height != nullptr) ? _texScrollBottom->Height : 3;
		int middleTextureHeight = _texScrollMiddle == nullptr ? nullptr : (_texScrollMiddle->Height != nullptr) ? _texScrollMiddle->Height : 1;

		// Szerokość wizualna tła scrollbara
		int trackVisualWidth = _texScrollTop == nullptr ? nullptr : (_texScrollTop->Width != nullptr) ? _texScrollTop->Width : SCROLL_TRACK_VISUAL_WIDTH;
		// Pozycja X tła scrollbara (może być wyśrodkowana w kontrolce lub wyrównana)
		int trackX = displayRect->X + (getWidth() - trackVisualWidth) / 2;


		// Rysowanie tła scrollbara
		if (_texScrollTop != nullptr)
		{
			Rectangle tempVar(trackX, displayRect->Y, trackVisualWidth, topHeight);
			spriteBatch->Draw(_texScrollTop, &tempVar, Color::White);
		}

		if (_texScrollMiddle != nullptr && middleTextureHeight > 0)
		{
			int middlePartY = displayRect->Y + topHeight;
			int middlePartHeight = displayRect->Height - topHeight - bottomHeight;
			if (middlePartHeight > 0)
			{
				for (int yOffset = 0; yOffset < middlePartHeight; yOffset += middleTextureHeight)
				{
					int currentPartHeight = std::min(middleTextureHeight, middlePartHeight - yOffset);
					Rectangle *destRect = new Rectangle(trackX, middlePartY + yOffset, trackVisualWidth, currentPartHeight);
					Rectangle *sourceRect = new Rectangle(0, 0, _texScrollMiddle->Width, currentPartHeight);
					spriteBatch->Draw(_texScrollMiddle, destRect, sourceRect, Color::White);

//C# TO C++ CONVERTER TODO TASK: A 'delete sourceRect' statement was not added since sourceRect was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete destRect' statement was not added since destRect was passed to a method or constructor. Handle memory management manually.
				}
			}
		}

		if (_texScrollBottom != nullptr)
		{
			Rectangle tempVar2(trackX, displayRect->Y + displayRect->Height - bottomHeight, trackVisualWidth, bottomHeight);
			spriteBatch->Draw(_texScrollBottom, &tempVar2, Color::White);
		}

		// Rysowanie suwaka (thumb)
		if (_texScrollThumb != nullptr && getMax() > getMin())
		{
			int thumbActualHeight = static_cast<int>(std::max(MIN_THUMB_HEIGHT, _thumbHeight));
			int thumbVisualWidth = _texScrollThumb == nullptr ? nullptr : (_texScrollThumb->Width != nullptr) ? _texScrollThumb->Width : SCROLL_BUTTON_VISUAL_WIDTH;
			Rectangle *thumbRect = new Rectangle(displayRect->X + (getWidth() - thumbVisualWidth) / 2, displayRect->Y + static_cast<int>(_thumbY), thumbVisualWidth, thumbActualHeight);

			spriteBatch->Draw(_texScrollThumb, thumbRect, _isDragging ? Color::LightSlateGray : Color::White);

//C# TO C++ CONVERTER TODO TASK: A 'delete thumbRect' statement was not added since thumbRect was passed to a method or constructor. Handle memory management manually.
		}
	}

	void ScrollBarControl::UpdateThumbPosition()
	{
		Point tempVar(getWidth(), getHeight());
		setViewSize(&tempVar);

		int topTexH = _texScrollTop == nullptr ? nullptr : (_texScrollTop->Height != nullptr) ? _texScrollTop->Height : 0;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
