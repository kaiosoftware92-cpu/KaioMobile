#include "MessageWindow.h"
#include "TextureControl.h"
#include "LabelControl.h"
#include "OkButton.h"
#include "../../MuGame.h"

using namespace Client::Main::Models;
using namespace Client::Main::Controllers;
using namespace Client::Main::Helpers;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Extensions::Logging;

namespace Client::Main::Controls::UI
{

ILogger *const MessageWindow::_logger = MuGame::getAppLoggerFactory() == nullptr ? nullptr : MuGame::getAppLoggerFactory()->CreateLogger<MessageWindow*>();

	std::wstring MessageWindow::getText() const
	{
		return _label->getText();
	}

	void MessageWindow::setText(const std::wstring &value)
	{
		_label->setText((value != nullptr) ? value : L"");
		AdjustSizeAndLayout();
	}

	MessageWindow::MessageWindow() : _background(new TextureControl();
		_background->setTexturePath(L"Interface/message_back.tga");
		_background->setAutoViewSize(false);
		Point tempVar(352, 113);
		_background->setViewSize(&tempVar);
		_background->setBlendState(BlendState::AlphaBlend)), _label(new LabelControl();
		_label->setFontSize(14.0f);
		_label->setTextColor(Color::White);
		_label->setTextAlign(HorizontalAlign::Center)), _okButton(new OkButton { })
		{
		setAlign(ControlAlign::HorizontalCenter | ControlAlign::VerticalCenter);
		setAutoViewSize(false);
		setBorderColor(Color::Gray * 0.7f);
		setBorderThickness(1);
		setBackgroundColor(Color::Black * 0.8f);

		getControls()->Add(_background);

		getControls()->Add(_label);

		_okButton->Click->addListener([&] (s, e)
		{
			Close();
		});
		getControls()->Add(_okButton);

		AdjustSizeAndLayout();
		}

	void MessageWindow::AdjustSizeAndLayout()
	{
		if (_label == nullptr || _okButton == nullptr)
		{
			return;
		}

		int minWidth = 200;
		int minHeight = 120;

		int textWidth = _label->getControlSize()->X;
		int textHeight = _label->getControlSize()->Y;
		int buttonWidth = _okButton->getViewSize()->X;
		int buttonHeight = _okButton->getViewSize()->Y;

		int requiredWidth = std::max(textWidth, buttonWidth) + 40;
		int finalWidth = std::max(minWidth, requiredWidth);

		int requiredHeight = textHeight + buttonHeight + 50;
		int finalHeight = std::max(minHeight, requiredHeight);

		Point tempVar(finalWidth, finalHeight);
		setControlSize(&tempVar);
		setViewSize(getControlSize());

		_label->setX((finalWidth - textWidth) / 2);
		_label->setY(25);

		_okButton->setX((finalWidth - buttonWidth) / 2);
		_okButton->setY(finalHeight - buttonHeight - 20);
	}

	MessageWindow *MessageWindow::Show(const std::wstring &text)
	{
		auto scene = MuGame::getInstance() == nullptr ? nullptr : MuGame::getInstance()->getActiveScene();
		if (scene == nullptr)
		{
			_logger == nullptr ? nullptr : _logger->LogDebug(L"[MessageWindow.Show] Error: ActiveScene is null.");
			return nullptr;
		}

		for (auto existingWindow : *scene->getControls()->OfType<MessageWindow*>().ToList())
		{
			existingWindow->Close();
		}

		auto window = new MessageWindow();
		window->setText(text);
		window->ShowDialog();
		window->BringToFront();

//C# TO C++ CONVERTER TODO TASK: A 'delete window' statement was not added since window was used in a 'return' or 'throw' statement.
		return window;
	}

	void MessageWindow::Draw(GameTime *gameTime)
	{
		if (getStatus() != GameControlStatus::Ready || !getVisible())
		{
			return;
		}

//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (new SpriteBatchScope(GraphicsManager.Instance.Sprite, SpriteSortMode.Deferred, BlendState.AlphaBlend, transform: UiScaler.SpriteTransform))
		{
			SpriteBatchScope tempVar = SpriteBatchScope(GraphicsManager::getInstance()->getSprite(), SpriteSortMode::Deferred, BlendState::AlphaBlend, nullptr, nullptr, nullptr, nullptr, std::make_optional(UiScaler::getSpriteTransform()));
			DrawBackground();
			DrawBorder();

			_label == nullptr ? nullptr : _label->Draw(gameTime);
			_okButton == nullptr ? nullptr : _okButton->Draw(gameTime);
		}
	}
}
