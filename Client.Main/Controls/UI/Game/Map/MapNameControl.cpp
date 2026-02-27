#include "MapNameControl.h"
#include "../../LabelControl.h"
#include "../DynamicLayoutControl.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::UI::Game::Map
{

	MapNameControl::MapNameControl()
	{
		auto layoutInfo = LoadLayoutInfo();
		auto texRectData = LoadTextureRectData();

		if (layoutInfo != nullptr)
		{
			setX(static_cast<int>(layoutInfo->getScreenX()));
			setY(static_cast<int>(layoutInfo->getScreenY()));
			Point tempVar(layoutInfo->getWidth(), layoutInfo->getHeight());
			setViewSize(&tempVar);
		}

		if (texRectData != nullptr)
		{
			Rectangle tempVar2(texRectData->getX(), texRectData->getY(), texRectData->getWidth(), texRectData->getHeight());
			setTextureRectangle(&tempVar2);
		}

		setTexturePath(L"Interface/GFx/MapName_I2.ozd");
		setAutoViewSize(false);
		setVisible(true);
		setAlpha(1.0f);

		_label = new LabelControl();
		_label->setFontSize(24);
		_label->setTextColor(Color::WhiteSmoke);
		_label->setUseManualPosition(true);
		_label->setIsBold(true);
		_label->setIsItalic(true);
		_label->setHasUnderline(false);

		setLabelText(L"Map Name"); // Default

		UpdateLabelPosition();
	}

	std::wstring MapNameControl::getLabelText() const
	{
		return _label->getText();
	}

	void MapNameControl::setLabelText(const std::wstring &value)
	{
		_label->setText(value);
		UpdateLabelPosition();
	}

	void MapNameControl::Update(GameTime *gameTime)
	{
		TextureControl::Update(gameTime);
		_displayTimer += static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);

		if (_displayTimer <= 5.0f)
		{
			setAlpha(1.0f);
		}
		else if (_displayTimer > 5.0f && _displayTimer <= 7.0f)
		{
			float fadeProgress = (_displayTimer - 5.0f) / 2.0f;
			setAlpha(MathHelper::SmoothStep(1.0f, 0.0f, fadeProgress));
		}
		else
		{
			setAlpha(0.0f);
		}

		if (getAlpha() < 0.4f)
		{
			_label->setVisible(false);
		}
		else
		{
			_label->setVisible(true);
			_label->setAlpha(getAlpha() / 2.0f);
		}

		UpdateLabelPosition();
	}

	void MapNameControl::Draw(GameTime *gameTime)
	{
		if (getStatus() != GameControlStatus::Ready || !getVisible() || getTexture() == nullptr)
		{
			return;
		}

		auto sb = GraphicsManager::getInstance()->getSprite();

//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (new SpriteBatchScope(sb, SpriteSortMode.Deferred, BlendState.NonPremultiplied, SamplerState.PointClamp, transform: UiScaler.SpriteTransform))
		{
			SpriteBatchScope tempVar = SpriteBatchScope(sb, SpriteSortMode::Deferred, getBlendState()->NonPremultiplied, SamplerState::PointClamp, nullptr, nullptr, nullptr, std::make_optional(UiScaler::getSpriteTransform()));
			sb->Draw(getTexture(), getDisplayRectangle(), getTextureRectangle(), Color::White * getAlpha());
		}

		_label->Draw(gameTime);
	}

	void MapNameControl::UpdateLabelPosition()
	{
		_label->setX(getX() + (getViewSize()->X - _label->getControlSize()->X) / 2 + 10);
		_label->setY(getY() + (getViewSize()->Y - _label->getControlSize()->Y) / 2);
	}

	LayoutInfo *MapNameControl::LoadLayoutInfo()
	{
		Assembly *assembly = Assembly::GetExecutingAssembly();
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (Stream stream = assembly.GetManifestResourceStream("Client.Main.Controls.UI.Game.Layouts.MapNameLayout.json"))
		{
			Stream stream = assembly->GetManifestResourceStream(L"Client.Main.Controls.UI.Game.Layouts.MapNameLayout.json");
			if (stream == nullptr)
			{
				return nullptr;
			}
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (StreamReader reader = new StreamReader(stream))
			{
				StreamReader reader = StreamReader(stream);
				std::wstring json = reader.ReadToEnd();
				auto list = JsonSerializer::Deserialize<std::vector<LayoutInfo*>>(json);
				return list->FirstOrDefault([&] (std::any item)
				{
					return item->Name == L"MapName";
				});
			}
		}
	}

	TextureRectData *MapNameControl::LoadTextureRectData()
	{
		Assembly *assembly = Assembly::GetExecutingAssembly();
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (Stream stream = assembly.GetManifestResourceStream("Client.Main.Controls.UI.Game.Layouts.MapNameRect.json"))
		{
			Stream stream = assembly->GetManifestResourceStream(L"Client.Main.Controls.UI.Game.Layouts.MapNameRect.json");
			if (stream == nullptr)
			{
				return nullptr;
			}
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (StreamReader reader = new StreamReader(stream))
			{
				StreamReader reader = StreamReader(stream);
				std::wstring json = reader.ReadToEnd();
				auto list = JsonSerializer::Deserialize<std::vector<TextureRectData*>>(json);
				return list->FirstOrDefault([&] (std::any item)
				{
					return item->Name == L"MapName";
				});
			}
		}
	}
}
