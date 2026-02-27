#include "ObjectSelectionDialog.h"
#include "../LabelControl.h"

using namespace Client::Main;
using namespace Client::Main::Controls::UI::Common;
using namespace Client::Main::Controllers;
using namespace Client::Main::Objects;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::UI::Game
{

ILogger *const ObjectSelectionDialog::_logger = MuGame::getAppLoggerFactory() == nullptr ? nullptr : MuGame::getAppLoggerFactory()->CreateLogger<ObjectSelectionDialog*>();

	ObjectSelectionDialog::ObjectSelectionDialog(std::vector<WorldObject*> &objects) : _objects(objects ? objects : std::vector<WorldObject*>()), _titleLabel(new LabelControl();
		_titleLabel->setText(StringHelper::formatSimple(L"Select Object ({0} found)", _objects.size()));
		_titleLabel->setX(10);
		_titleLabel->setY(10);
		_titleLabel->setFontSize(14.0f);
		_titleLabel->setTextColor(Color::White);
		_titleLabel->setHasShadow(true)), _closeButton(new ButtonControl();
		_closeButton->setText(L"X");
		_closeButton->setX(getControlSize()->X - 40);
		_closeButton->setY(5);
		Point tempVar(35, 25);
		_closeButton->setControlSize(&tempVar);
		Point tempVar2(35, 25);
		_closeButton->setViewSize(&tempVar2);
		_closeButton->setAutoViewSize(false);
		Color tempVar3(150, 50, 50, 200);
		_closeButton->setBackgroundColor(&tempVar3);
		Color tempVar4(200, 80, 80, 220);
		_closeButton->setHoverBackgroundColor(&tempVar4);
		Color tempVar5(120, 40, 40, 220);
		_closeButton->setPressedBackgroundColor(&tempVar5);
		_closeButton->setFontSize(12.0f);
		_closeButton->setTextColor(Color::White))
		{

		setAutoViewSize(false);
		Point tempVar6(300, 200 + _objects.size() * 35);
		setControlSize(&tempVar6);
		setViewSize(getControlSize());
		Color tempVar7(20, 20, 40, 240);
		setBackgroundColor(&tempVar7);
		Color tempVar8(100, 100, 150, 255);
		setBorderColor(&tempVar8);
		setBorderThickness(2);
		setInteractive(true);
		setVisible(false);

		// Title
		getControls()->Add(_titleLabel);

		// Close button
		_closeButton->Click->addListener([&] (s, e)
		{
			Hide();
		});
		getControls()->Add(_closeButton);

		// Create buttons for each object
		CreateObjectButtons();
		}

	void ObjectSelectionDialog::CreateObjectButtons()
	{
		int yOffset = 40;
		constexpr int buttonHeight = 30;
		constexpr int buttonSpacing = 5;

		for (int i = 0; i < _objects.size(); i++)
		{
			auto obj = _objects[i];
			ModelObject *mo = dynamic_cast<ModelObject*>(obj);
			auto displayName = mo != nullptr ? mo->GetType()->Name : obj->GetType()->Name;
			auto idDisplay = dynamic_cast<WalkerObject*>(obj) != nullptr ? StringHelper::formatSimple(L"Network ID: {0}", obj->NetworkId) : StringHelper::formatSimple(L"Type ID: {0}", obj->getType());
			auto button = new ButtonControl();
			button->setText(StringHelper::formatSimple(L"{0} ({1})", displayName, idDisplay));
			button->setX(10);
			button->setY(yOffset);
			Point tempVar(280, buttonHeight);
			button->setControlSize(&tempVar);
			Point tempVar2(280, buttonHeight);
			button->setViewSize(&tempVar2);
			button->setAutoViewSize(false);
			Color tempVar3(50, 50, 80, 200);
			button->setBackgroundColor(&tempVar3);
			Color tempVar4(80, 80, 120, 220);
			button->setHoverBackgroundColor(&tempVar4);
			Color tempVar5(40, 40, 70, 220);
			button->setPressedBackgroundColor(&tempVar5);
			button->setFontSize(11.0f);
			button->setTextColor(Color::White);

			int index = i; // Capture for closure
			button->Click->addListener([&] (s, e)
			{
				ObjectSelected +== nullptr ? nullptr : ObjectSelected::Invoke(_objects[index]);
				Hide();
			});

			_objectButtons.push_back(button);
			getControls()->Add(button);
			yOffset += buttonHeight + buttonSpacing;

//C# TO C++ CONVERTER TODO TASK: A 'delete button' statement was not added since button was passed to a method or constructor. Handle memory management manually.
		}
	}

	void ObjectSelectionDialog::ShowAt(int x, int y)
	{
		setX(x);
		setY(y);

		// Clamp to screen bounds
		int maxX = UiScaler::getVirtualSize()->X - getViewSize()->X;
		int maxY = UiScaler::getVirtualSize()->Y - getViewSize()->Y;
		setX(Math::Clamp(getX(), 0, maxX));
		setY(Math::Clamp(getY(), 0, maxY));

		setVisible(true);
		BringToFront();
	}

	void ObjectSelectionDialog::Hide()
	{
		setVisible(false);
	}
}
