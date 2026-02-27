//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "BlendingEditorControl.h"
#include "../LabelControl.h"

using namespace Client::Main;
using namespace Client::Main::Controls::UI::Common;
using namespace Client::Main::Controllers;
using namespace Client::Main::Graphics;
using namespace Client::Main::Objects;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::UI::Game
{

ILogger *const BlendingEditorControl::_logger = MuGame::getAppLoggerFactory() == nullptr ? nullptr : MuGame::getAppLoggerFactory()->CreateLogger<BlendingEditorControl*>();

	BlendingEditorControl::BlendingEditorControl() : _titleLabel(new LabelControl();
		_titleLabel->setText(L"Blending Editor");
		_titleLabel->setX(10);
		_titleLabel->setY(10);
		_titleLabel->setFontSize(16.0f);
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
		Point tempVar6(400, 500);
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
		}

	void BlendingEditorControl::ShowForObject(ModelObject *targetObject)
	{
		if (targetObject == nullptr || targetObject->getModel() == nullptr ? nullptr : targetObject->getModel()->getMeshes().empty())
		{
			_logger == nullptr ? nullptr : _logger->LogWarning(L"Cannot show blending editor: invalid target object");
			return;
		}

		_targetObject = targetObject;
		auto idDisplay = dynamic_cast<WalkerObject*>(targetObject) != nullptr ? StringHelper::formatSimple(L"Network ID: {0}", targetObject->NetworkId) : StringHelper::formatSimple(L"Type ID: {0}", targetObject->getType());
		_titleLabel->setText(StringHelper::formatSimple(L"Blending Editor - {0} ({1})", targetObject->GetType()->Name, idDisplay));

		// Clear previous mesh buttons
		for (auto button : _meshButtons)
		{
			getControls()->Remove(button);
		}
		_meshButtons.clear();

		// Create buttons for each mesh (limit to first 10 for simplicity)
		auto meshes = targetObject->getModel()->getMeshes();
		int maxMeshes = std::min(meshes.size(), 10);
		int yOffset = 40;
		constexpr int buttonHeight = 35;
		constexpr int buttonSpacing = 5;

		for (int i = 0; i < maxMeshes; i++)
		{
			auto meshButton = CreateMeshButton(i, yOffset);
			_meshButtons.push_back(meshButton);
			getControls()->Add(meshButton);
			yOffset += buttonHeight + buttonSpacing;
		}

		// Position in center of screen
		setX((UiScaler::getVirtualSize()->X - getViewSize()->X) / 2);
		setY((UiScaler::getVirtualSize()->Y - getViewSize()->Y) / 2);

		setVisible(true);
		BringToFront();
	}

	ButtonControl *BlendingEditorControl::CreateMeshButton(int meshIndex, int yOffset)
	{
		// Get current blend state - simplified approach
		auto blendState = _targetObject->getBlendState(); // Use object's main blend state for now
		auto blendStateName = GetBlendStateName(blendState);

		auto button = new ButtonControl();
		button->setText(StringHelper::formatSimple(L"Mesh {0}: {1}", meshIndex, blendStateName));
		button->setX(10);
		button->setY(yOffset);
		Point tempVar(360, 30);
		button->setControlSize(&tempVar);
		Point tempVar2(360, 30);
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

		button->Click->addListener([&] (s, e)
		{
			ShowBlendStateSelector(meshIndex, button);
		});

//C# TO C++ CONVERTER TODO TASK: A 'delete button' statement was not added since button was passed to a method or constructor. Handle memory management manually.
		return button;
	}

	void BlendingEditorControl::ShowBlendStateSelector(int meshIndex, ButtonControl *meshButton)
	{
		// Create a simple popup with blend state options
		auto selector = new BlendStateSelectorPopup(meshIndex, meshButton);
		selector->BlendStateSelected->addListener(L"OnBlendStateSelected", [&] (int arg1, BlendState* arg2) {OnBlendStateSelected(arg1, arg2);});

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
