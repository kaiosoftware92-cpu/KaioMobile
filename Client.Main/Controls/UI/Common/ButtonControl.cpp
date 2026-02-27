//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ButtonControl.h"
#include "../../../Constants.h"

using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Client::Main::Controllers;

namespace Client::Main::Controls::UI::Common
{

	std::wstring ButtonControl::getText() const
	{
		return _text;
	}

	void ButtonControl::setText(const std::wstring &value)
	{
		if (_text != value)
		{
			_text = value;
			_truncatedText = L"";
		}
	}

	float ButtonControl::getFontSize() const
	{
		return FontSize;
	}

	void ButtonControl::setFontSize(float value)
	{
		FontSize = value;
	}

	Color *ButtonControl::getTextColor() const
	{
		return TextColor;
	}

	void ButtonControl::setTextColor(Color *value)
	{
		TextColor = value;
	}

	Color *ButtonControl::getHoverTextColor() const
	{
		return HoverTextColor;
	}

	void ButtonControl::setHoverTextColor(Color *value)
	{
		HoverTextColor = value;
	}

	Color *ButtonControl::getDisabledTextColor() const
	{
		return DisabledTextColor;
	}

	void ButtonControl::setDisabledTextColor(Color *value)
	{
		DisabledTextColor = value;
	}

	Color *ButtonControl::getHoverBackgroundColor() const
	{
		return HoverBackgroundColor;
	}

	void ButtonControl::setHoverBackgroundColor(Color *value)
	{
		HoverBackgroundColor = value;
	}

	Color *ButtonControl::getPressedBackgroundColor() const
	{
		return PressedBackgroundColor;
	}

	void ButtonControl::setPressedBackgroundColor(Color *value)
	{
		PressedBackgroundColor = value;
	}

	bool ButtonControl::getEnabled() const
	{
		return Enabled;
	}

	void ButtonControl::setEnabled(bool value)
	{
		Enabled = value;
	}

	int ButtonControl::getTextPaddingX() const
	{
		return TextPaddingX;
	}

	void ButtonControl::setTextPaddingX(int value)
	{
		TextPaddingX = value;
	}

	int ButtonControl::getTextPaddingY() const
	{
		return TextPaddingY;
	}

	void ButtonControl::setTextPaddingY(int value)
	{
		TextPaddingY = value;
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *ButtonControl::Load()
	{
		_font = GraphicsManager::getInstance()->getFont();
		setInteractive(true);

		// SpriteControl's Load will call LoadTexture. 
		// If TexturePath is null/empty, SpriteControl.Texture will remain null.
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await SpriteControl::Load();
	}

	std::wstring ButtonControl::TruncateTextToFit(const std::wstring &text, float maxWidth)
	{
		if (_font == nullptr || text.empty() || maxWidth <= 0)
		{
			return L"";
		}

		float scale = getFontSize() / Constants::BASE_FONT_SIZE;
		if (_font->MeasureString(text).X * scale <= maxWidth)
		{
			return text;
		}

		StringBuilder *sb = new StringBuilder();
		for (int i = 0; i < text.length(); i++)
		{
			sb->append(text[i]);
			if (_font->MeasureString(sb->toString() + L"...").X * scale > maxWidth)
			{
				sb->remove(sb->length() - 1, 1);
				break;
			}
		}

		delete sb;
		return sb->toString() + L"...";
	}

	void ButtonControl::Update(GameTime *gameTime)
	{
		SpriteControl::Update(gameTime); // This will call SpriteControl.Update

		// Update TileY only if a texture is present and TileHeight is valid
		if (this->getTexture() != nullptr && this->getTileHeight() > 0)
		{
			int baseTileY = 0;
			if (!this->getEnabled())
			{
				baseTileY = (this->getTexture()->Height / this->getTileHeight()) > 3 ? 3 : 0;
			}
			else if (getIsMousePressed())
			{
				baseTileY = 2;
			}
			else if (getIsMouseOver())
			{
				baseTileY = 1;
			}

			int maxTileY = (this->getTexture()->Height / this->getTileHeight()) - 1;
			if (maxTileY < 0)
			{
				maxTileY = 0;
			}

			this->setTileY(std::min(baseTileY, maxTileY));
		}
	}

	void ButtonControl::Draw(GameTime *gameTime)
	{
		if (!getVisible())
		{
			return;
		}

		// If Texture is null, it means SpriteControl didn't load a texture (e.g., TexturePath was empty).
		// In this case, draw the colored background.
		if (this->getTexture() == nullptr)
		{
			Color *currentBgColor = SpriteControl::getBackgroundColor(); // Use base.BackgroundColor to avoid recursion
			if (!getEnabled())
			{
				currentBgColor = Color::DarkSlateGray * 0.8f * getAlpha();
			}
			else if (getIsMousePressed())
			{
				currentBgColor = getPressedBackgroundColor() * getAlpha();
			}
			else if (getIsMouseOver())
			{
				currentBgColor = getHoverBackgroundColor() * getAlpha();
			}
			else
			{
				currentBgColor *= getAlpha();
			}

			if (currentBgColor->A > 0)
			{
				GraphicsManager::getInstance()->getSprite()->Draw(GraphicsManager::getInstance()->getPixel(), getDisplayRectangle(), currentBgColor);
			}
			// DrawBorder(); // Optional: if texture-less buttons need a border
		}
		else
		{
			// If Texture is not null, SpriteControl's base.Draw will handle drawing it.
		}

		// Call base.Draw() AFTER drawing custom background (if any), 
		// so it draws the sprite (if texture exists) and then children.
		SpriteControl::Draw(gameTime);

		// Draw text on top of everything (background or sprite)
		if (_font != nullptr && !getText().empty())
		{
			if (_truncatedText == L"")
			{
				_truncatedText = TruncateTextToFit(getText(), getDisplaySize()->X - (getTextPaddingX() * 2));
			}

			Color *currentTextColor = getEnabled() ? (getIsMouseOver() ? getHoverTextColor() : getTextColor()) : getDisabledTextColor();
			float scale = getFontSize() / Constants::BASE_FONT_SIZE; // Use defined constant

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
