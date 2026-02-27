#pragma once

#include "../../UIControl.h"
#include "../../../../Constants.h"
#include <string>
#include <any>
#include <type_traits>

using namespace Client::Main::Controllers;
using namespace Client::Main::Models;
using namespace Client::Main::Scenes;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::UI::Game::Map
{
	template<typename TWorld>
	class MapButton : public UIControl
	{
		static_assert(std::is_base_of<WalkableWorldControl, TWorld>::value && std::is_default_constructible<TWorld>::value, L"TWorld must inherit from WalkableWorldControl and requires default-constructible elements");

	private:
		std::wstring Name;
		Color *TextColor = Color::White;
		float FontSize = 10.0f;

	public:
		std::wstring getName() const
		{
			return Name;
		}
		void setName(const std::wstring &value)
		{
			Name = value;
		}
		Color *getTextColor() const
		{
			return TextColor;
		}
		void setTextColor(Color *value)
		{
			TextColor = value;
		}
		float getFontSize() const
		{
			return FontSize;
		}
		void setFontSize(float value)
		{
			FontSize = value;
		}

		MapButton()
		{
			Point tempVar(190, 20);
			setViewSize(&tempVar);
			setAutoViewSize(false);
			setInteractive(true);
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override
		{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			await UIControl::Load();

			Click->addListener(L"MapButton_Click", [&] (std::any sender, System::EventArgs e) {MapButton_Click(sender, e);});
		}

	private:
		void MapButton_Click(std::any sender, System::EventArgs *e)
		{
			GameScene *gameScene = dynamic_cast<GameScene*>(getRoot());
			if (gameScene != nullptr)
			{
				_ = gameScene->ChangeMap<TWorld>();
			}
		}

	public:
		void Draw(GameTime *gameTime) override
		{
			if (getStatus() != GameControlStatus::Ready || !getVisible())
			{
				return;
			}

			UIControl::Draw(gameTime);

			auto sb = GraphicsManager::getInstance()->getSprite();
			float scaleFactor = getFontSize() / Constants::BASE_FONT_SIZE;
			Vector2 *pos = new Vector2(getDisplayRectangle()->X + 5, getDisplayRectangle()->Y + 5);
			sb->DrawString(GraphicsManager::getInstance()->getFont(), getName(), pos, getTextColor(), 0.0f, Vector2::Zero, scaleFactor, SpriteEffects::None, 0.0f);

//C# TO C++ CONVERTER TODO TASK: A 'delete pos' statement was not added since pos was passed to a method or constructor. Handle memory management manually.
		}

		void Update(GameTime *gameTime) override
		{
			UIControl::Update(gameTime);

			if (getScene()->getMouseControl() == this)
			{
				setBackgroundColor(Color::Yellow);
				setTextColor(Color::Black);
			}
			else
			{
				setBackgroundColor(Color::Transparent);
				setTextColor(Color::White);
			}
		}
	};
}
