//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ChatBubbleObject.h"
#include "../WalkerObject.h"
#include "../../Constants.h"

using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Graphics;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Models;

namespace Client::Main::Objects::Effects
{

	ChatBubbleObject::ChatBubbleObject(const std::wstring &text, unsigned short targetId, const std::wstring &playerName, float lifetime) : _playerName((playerName != nullptr) ? playerName : L""), _targetId(targetId)
	{
		_text = (text != nullptr) ? text : L"";
		_lifetime = lifetime;
		_originalLifetime = lifetime;

		setIsTransparent(true);
		setAffectedByTransparency(false);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *ChatBubbleObject::Load()
	{
		_font = GraphicsManager::getInstance()->getFont();

		_nameLabel = new LabelControl();
		_nameLabel->setText(_playerName);
		_nameLabel->setFontSize(10.0f);
		_nameLabel->setTextColor(Color::Yellow);
		_nameLabel->setHasShadow(true);
		_nameLabel->setShadowColor(Color::Black);
		_nameLabel->setShadowOpacity(0.8f);
		Color tempVar(20, 20, 60, 180);
		_nameLabel->setBackgroundColor(&tempVar);
		_nameLabel->setPadding(Margin());
		_nameLabel->getPadding().Left = 4;
		_nameLabel->getPadding().Right = 4;
		_nameLabel->getPadding().Top = 2;
		_nameLabel->getPadding().Bottom = 2;
		_nameLabel->setUseManualPosition(true);
		_nameLabel->setUseControlSizeBackground(true);
		_nameLabel->setVisible(false);

		_textLabel = new LabelControl();
		_textLabel->setText(_text);
		_textLabel->setFontSize(10.0f);
		_textLabel->setTextColor(Color::White);
		_textLabel->setHasShadow(true);
		_textLabel->setShadowColor(Color::Black);
		_textLabel->setShadowOpacity(0.8f);
		Color tempVar2(0, 0, 0, 160);
		_textLabel->setBackgroundColor(&tempVar2);
		_textLabel->setPadding(Margin());
		_textLabel->getPadding().Left = 4;
		_textLabel->getPadding().Right = 4;
		_textLabel->getPadding().Top = 2;
		_textLabel->getPadding().Bottom = 2;
		_textLabel->setUseManualPosition(true);
		_textLabel->setUseControlSizeBackground(true);
		_textLabel->setVisible(false);

		_textLabel->setText(WrapText(_textLabel->getText(), _textLabel->getFontSize(), MaxBubbleWidth));

		if (getWorld() == nullptr ? nullptr : getWorld()->getScene() != nullptr)
		{
			getWorld()->getScene()->getControls()->Add(_nameLabel);
			getWorld()->getScene()->getControls()->Add(_textLabel);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			await _nameLabel->Load();
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			await _textLabel->Load();
		}

		setStatus(GameControlStatus::Ready);
	}

	void ChatBubbleObject::Update(GameTime *gameTime)
	{
		EffectObject::Update(gameTime);
		if (getStatus() != GameControlStatus::Ready)
		{
			return;
		}

		_elapsed += static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);
		if (_elapsed >= _lifetime)
		{
			getWorld() == nullptr ? nullptr : (getWorld()->getScene() == nullptr ? nullptr : getWorld()->getScene()->getControls()->Remove(_nameLabel));
			getWorld() == nullptr ? nullptr : (getWorld()->getScene() == nullptr ? nullptr : getWorld()->getScene()->getControls()->Remove(_textLabel));
			delete _nameLabel;
			delete _textLabel;
			getWorld() == nullptr ? nullptr : getWorld()->RemoveObject(this);
			delete this;
			return;
		}

		auto target = ResolveTarget();
		if (target == nullptr || target->getHidden() || target->getStatus() != GameControlStatus::Ready)
		{
			_nameLabel->setVisible(false);
			_textLabel->setVisible(false);
			return;
		}

		UpdateLabelPosition(target);
	}

	void ChatBubbleObject::Draw(GameTime *gameTime)
	{
	}

	WalkerObject *ChatBubbleObject::ResolveTarget()
	{
		if (getWorld() == nullptr)
		{
			return nullptr;
		}
		WalkerObject walker;
		return getWorld()->TryGetWalkerById(_targetId, walker) ? walker : nullptr;
	}

	void ChatBubbleObject::UpdateLabelPosition(WalkerObject *target)
	{
		Vector3 *anchor = new Vector3((target->BoundingBoxWorld.Min.X + target->BoundingBoxWorld.Max.X) * 0.5f, (target->BoundingBoxWorld.Min.Y + target->BoundingBoxWorld.Max.Y) * 0.5f, target->BoundingBoxWorld.Max.Z + OffsetZ);

		Vector3 *screen = getGraphicsDevice()->Viewport.Project(anchor, Camera::getInstance()->getProjection(), Camera::getInstance()->getView(), Matrix::Identity);

		if (screen->Z < 0.0f || screen->Z > 1.0f)
		{
			_nameLabel->setVisible(false);
			_textLabel->setVisible(false);

//C# TO C++ CONVERTER TODO TASK: A 'delete anchor' statement was not added since anchor was passed to a method or constructor. Handle memory management manually.
			return;
		}

		// Convert screen coordinates to virtual coordinates for UI system
		Point tempVar(static_cast<int>(screen->X), static_cast<int>(screen->Y));
		auto virtualPos = UiScaler::ToVirtual(&tempVar);

		Vector2 *nameSize = MeasureLabelSize(_nameLabel);
		Vector2 *textSize = MeasureLabelSize(_textLabel);

		int nameWidth = static_cast<int>(nameSize->X) + _nameLabel->getPadding().Left + _nameLabel->getPadding().Right;
		int textWidth = static_cast<int>(textSize->X) + _textLabel->getPadding().Left + _textLabel->getPadding().Right;

		int nameHeight = static_cast<int>(nameSize->Y) + _nameLabel->getPadding().Top + _nameLabel->getPadding().Bottom;
		int textHeight = static_cast<int>(textSize->Y) + _textLabel->getPadding().Top + _textLabel->getPadding().Bottom;

		int maxWidth = std::max(nameWidth, textWidth);

		Point tempVar2(maxWidth - (_nameLabel->getPadding().Left + _nameLabel->getPadding().Right), static_cast<int>(nameSize->Y));

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
