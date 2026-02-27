//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ProgressBarControl.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::UI
{

	float ProgressBarControl::getProgress() const
	{
		return Progress;
	}

	void ProgressBarControl::setProgress(float value)
	{
		Progress = value;
	}

	std::wstring ProgressBarControl::getStatusText() const
	{
		return StatusText;
	}

	void ProgressBarControl::setStatusText(const std::wstring &value)
	{
		StatusText = value;
	}

	std::wstring ProgressBarControl::getSizeText() const
	{
		return SizeText;
	}

	void ProgressBarControl::setSizeText(const std::wstring &value)
	{
		SizeText = value;
	}

	std::wstring ProgressBarControl::getSpeedText() const
	{
		return SpeedText;
	}

	void ProgressBarControl::setSpeedText(const std::wstring &value)
	{
		SpeedText = value;
	}

	std::wstring ProgressBarControl::getEtaText() const
	{
		return EtaText;
	}

	void ProgressBarControl::setEtaText(const std::wstring &value)
	{
		EtaText = value;
	}

	bool ProgressBarControl::getShowStats() const
	{
		return ShowStats;
	}

	void ProgressBarControl::setShowStats(bool value)
	{
		ShowStats = value;
	}

	float ProgressBarControl::getPercentage() const
	{
		return Percentage;
	}

	void ProgressBarControl::setPercentage(float value)
	{
		Percentage = value;
	}

	bool ProgressBarControl::getVertical() const
	{
		return Vertical;
	}

	void ProgressBarControl::setVertical(bool value)
	{
		Vertical = value;
	}

	bool ProgressBarControl::getInverse() const
	{
		return Inverse;
	}

	void ProgressBarControl::setInverse(bool value)
	{
		Inverse = value;
	}

	bool ProgressBarControl::getIsTextMode() const
	{
		return getTexturePath().empty();
	}

	ProgressBarControl::ProgressBarControl()
	{
		setAutoViewSize(false);
		setInteractive(false);
	}

	void ProgressBarControl::Update(GameTime *gameTime)
	{
		TextureControl::Update(gameTime);

		if (getIsTextMode())
		{
			return;
		}

		if (!getVisible() || getTexture() == nullptr || getTexture()->IsDisposed)
		{
			if (getViewSize() != Point::Zero)
			{
				setViewSize(Point::Zero);
			}
			if (getTextureRectangle() != Rectangle::Empty)
			{
				setTextureRectangle(Rectangle::Empty);
			}
			return;
		}

		float clampedPercentage = MathHelper::Clamp(getPercentage(), 0.0f, 1.0f);
		int sourceWidth = getTexture()->Width;
		int sourceHeight = getTexture()->Height;

		if (!getVertical())
		{
			int calculatedWidth = static_cast<int>(sourceWidth * clampedPercentage);
			auto currentTextureRect = getInverse() ? new Rectangle(sourceWidth - calculatedWidth, 0, calculatedWidth, sourceHeight) : new Rectangle(0, 0, calculatedWidth, sourceHeight);

			setTextureRectangle(Rectangle::Intersect(currentTextureRect, getTexture()->Bounds));
			Point tempVar(static_cast<int>(getTextureRectangle()->Width * getScale()), static_cast<int>(sourceHeight * getScale()));
			setViewSize(&tempVar);
		}
		else
		{
			int calculatedHeight = static_cast<int>(sourceHeight * clampedPercentage);
			auto currentTextureRect = getInverse() ? new Rectangle(0, sourceHeight - calculatedHeight, sourceWidth, calculatedHeight) : new Rectangle(0, 0, sourceWidth, calculatedHeight);

			setTextureRectangle(Rectangle::Intersect(currentTextureRect, getTexture()->Bounds));
			Point tempVar2(static_cast<int>(sourceWidth * getScale()), static_cast<int>(getTextureRectangle()->Height * getScale()));
			setViewSize(&tempVar2);
		}

		Point tempVar3(std::max(0, getViewSize()->X), std::max(0, getViewSize()->Y));
		setViewSize(&tempVar3);
	}

	void ProgressBarControl::Draw(GameTime *gameTime)
	{
		if (getStatus() != GameControlStatus::Ready || !getVisible())
		{
			return;
		}

		if (getIsTextMode())
		{
			DrawTextProgressBar();
			for (int i = 0; i < getControls()->getCount(); i++)
			{
				getControls()[i]->Draw(gameTime);
			}
			return;
		}

		TextureControl::Draw(gameTime);
	}

	void ProgressBarControl::DrawTextProgressBar()
	{
		auto sprite = GraphicsManager::getInstance()->getSprite();
		auto font = GraphicsManager::getInstance()->getFont();

		int screenW = UiScaler::getVirtualSize()->X;
		int screenH = UiScaler::getVirtualSize()->Y;

		int barW = screenW - ProgressBarMargin * 2;
		int barX = ProgressBarMargin;
		int barY = screenH - ProgressBarBottomOffset;

//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using var scope = new SpriteBatchScope(sprite, SpriteSortMode.Deferred, BlendState.AlphaBlend, SamplerState.PointClamp, DepthStencilState.None, null, null, UiScaler.SpriteTransform);
		{
			auto scope = SpriteBatchScope(sprite, SpriteSortMode::Deferred, getBlendState()->AlphaBlend, SamplerState::PointClamp, DepthStencilState::None, nullptr, nullptr, std::make_optional(UiScaler::getSpriteTransform()));;
        
			auto pixel = GraphicsManager::getInstance()->getPixel();
        
			// Background shadow
			Color tempVar(0, 0, 0, 120);
			DrawRect(sprite, pixel, barX - 3, barY - 3, barW + 6, ProgressBarHeight + 6, &tempVar);
        
			// Bar background
			Color tempVar2(30, 32, 40);
			DrawRect(sprite, pixel, barX, barY, barW, ProgressBarHeight, &tempVar2);
			Color tempVar3(38, 40, 50);
			DrawRect(sprite, pixel, barX, barY, barW, ProgressBarHeight / 2, &tempVar3);
        
			// Progress fill
			float clampedProgress = MathHelper::Clamp(getProgress(), 0.0f, 1.0f);

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
