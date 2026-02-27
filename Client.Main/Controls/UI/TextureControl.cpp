#include "TextureControl.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls::UI::Game;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Extensions::Logging;

namespace Client::Main::Controls::UI
{

	Texture2D *TextureControl::getTexture() const
	{
		return Texture;
	}

	void TextureControl::setTexture(Texture2D *value)
	{
		Texture = value;
	}

	Rectangle *TextureControl::getTextureRectangle() const
	{
		return TextureRectangle;
	}

	void TextureControl::setTextureRectangle(Rectangle *value)
	{
		TextureRectangle = value;
	}

	Rectangle *TextureControl::getSourceRectangle() const
	{
		return getTextureRectangle();
	}

	float TextureControl::getAlpha() const
	{
		return Alpha;
	}

	void TextureControl::setAlpha(float value)
	{
		Alpha = value;
	}

	std::wstring TextureControl::getTexturePath() const
	{
		return _texturePath;
	}

	void TextureControl::setTexturePath(const std::wstring &value)
	{
		if (_texturePath != value)
		{
			_texturePath = value;
			OnChangeTexturePath();
		}
	}

	BlendState *TextureControl::getBlendState() const
	{
		return BlendState;
	}

	void TextureControl::setBlendState(BlendState *value)
	{
		BlendState = value;
	}

ILogger *const TextureControl::_logger = MuGame::getAppLoggerFactory() == nullptr ? nullptr : MuGame::getAppLoggerFactory()->CreateLogger<TextureControl*>();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Initialize()
	Task *TextureControl::Initialize()
	{
		// Prepare texture only if path is valid
		if (!getTexturePath().empty()) // Check added in SpriteControl, but good to have here too for direct TextureControl usage
		{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			await TextureLoader::getInstance()->Prepare(getTexturePath());
		}
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ExtendedUIControl::Initialize();
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *TextureControl::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await LoadTexture();
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ExtendedUIControl::Load();
	}

	void TextureControl::Draw(GameTime *gameTime)
	{
		if (getStatus() != GameControlStatus::Ready || !getVisible() || getTexture() == nullptr)
		{
			return;
		}

		GraphicsManager::getInstance()->getSprite()->Draw(getTexture(), getDisplayRectangle(), getSourceRectangle(), Color::White * getAlpha());

		ExtendedUIControl::Draw(gameTime);
	}

	void TextureControl::OnChangeTexturePath()
	{
		if (getStatus() == GameControlStatus::Ready || getStatus() == GameControlStatus::Initializing)
		{
			Task::Run(async[&] ()
			{
				await LoadTexture();
			});
		}
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: protected virtual async Task LoadTexture()
	Task *TextureControl::LoadTexture()
	{
		if (getTexturePath().empty())
		{
			setTexture(nullptr); // Explicitly ensure Texture is null
			if (getAutoViewSize())
			{
				setViewSize(Point::Zero); // Reset ViewSize if auto and no texture
			}
			return; // Do not attempt to load if path is invalid
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await TextureLoader::getInstance()->Prepare(getTexturePath());
		setTexture(TextureLoader::getInstance()->GetTexture2D(getTexturePath()));

		if (getTexture() == nullptr)
		{
			if (getAutoViewSize())
			{
				setViewSize(Point::Zero);
			}
			_logger == nullptr ? nullptr : _logger->LogDebug(StringHelper::formatSimple(L"Warning: Failed to load texture for TextureControl: {0}", getTexturePath()));
			return;
		}

		// If AutoViewSize is true, set ViewSize to texture dimensions.
		// If TextureRectangle is not set, default to full texture.
		if (getAutoViewSize())
		{
			Point tempVar(getTexture()->Width, getTexture()->Height);
			setViewSize(&tempVar);
		}

		if (getTextureRectangle() == Rectangle::Empty)
		{
			Rectangle tempVar2(0, 0, getTexture()->Width, getTexture()->Height);
			setTextureRectangle(&tempVar2);
		}
	}
}
