//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "DebugPanel.h"
#include "LabelControl.h"
#include "../../MuGame.h"
#include "../WalkableWorldControl.h"
#include "../../Constants.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Content;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::UI
{

	DebugPanel::DebugPanel()
	{
		setAlign(ControlAlign::Top | ControlAlign::Right);
		setMargin(Margin());
		getMargin().Top = 10;
		getMargin().Right = 10;
		setPadding(Margin());
		getPadding().Top = 15;
		getPadding().Left = 15;
		Point tempVar(400, 300);
		setControlSize(&tempVar); // Increased size for lighting + pooling metrics
		setBackgroundColor(Color::Black * 0.6f);
		setBorderColor(Color::White * 0.3f);
		setBorderThickness(2);

		auto posX = getPadding().Left;
		auto posY = getPadding().Top;
		auto labelHeight = 20;

		LabelControl *tempVar2 = new LabelControl();
		tempVar2->setText(L"FPS: {0}");
		tempVar2->setTextColor(Color::LightGreen);
		tempVar2->setX(posX);
		tempVar2->setY(posY);
		getControls()->Add(_fpsLabel = tempVar2);
		LabelControl *tempVar3 = new LabelControl();
		tempVar3->setText(L"Mouse Position - X: {0}, Y:{1}");
		tempVar3->setTextColor(Color::LightBlue);
		tempVar3->setX(posX);
		tempVar3->setY(posY += labelHeight);
		getControls()->Add(_mousePosLabel = tempVar3);
		LabelControl *tempVar4 = new LabelControl();
		tempVar4->setText(L"Player Cords - X: {0}, Y:{1}");
		tempVar4->setTextColor(Color::LightCoral);
		tempVar4->setX(posX);
		tempVar4->setY(posY += labelHeight);
		getControls()->Add(_playerCordsLabel = tempVar4);
		LabelControl *tempVar5 = new LabelControl();
		tempVar5->setText(L"MAP Tile - X: {0}, Y:{1}");
		tempVar5->setTextColor(Color::LightYellow);
		tempVar5->setX(posX);
		tempVar5->setY(posY += labelHeight);
		getControls()->Add(_mapTileLabel = tempVar5);
		LabelControl *tempVar6 = new LabelControl();
		tempVar6->setText(L"FXAA: {0} - AlphaRGB:{1}");
		tempVar6->setTextColor(Color::Yellow);
		tempVar6->setX(posX);
		tempVar6->setY(posY += labelHeight);
		getControls()->Add(_effectsStatusLabel = tempVar6);
		LabelControl *tempVar7 = new LabelControl();
		tempVar7->setText(L"Cursor Object: {0}");
		tempVar7->setTextColor(Color::CadetBlue);
		tempVar7->setX(posX);
		tempVar7->setY(posY += labelHeight);
		getControls()->Add(_objectCursorLabel = tempVar7);
		LabelControl *tempVar8 = new LabelControl();
		tempVar8->setText(L"Tile Flags: {0}");
		tempVar8->setTextColor(Color::Lime);
		tempVar8->setX(posX);
		tempVar8->setY(posY += labelHeight);
		getControls()->Add(_tileFlagsLabel = tempVar8);
		LabelControl *tempVar9 = new LabelControl();
		tempVar9->setText(L"Lighting: {0}");
		tempVar9->setTextColor(Color::White);
		tempVar9->setX(posX);
		tempVar9->setY(posY += labelHeight);
		getControls()->Add(_lightingStatusLabel = tempVar9);
		LabelControl *tempVar10 = new LabelControl();
		tempVar10->setText(L"Perf: {0}");
		tempVar10->setTextColor(Color::OrangeRed);
		tempVar10->setX(posX);
		tempVar10->setY(posY += labelHeight);
		getControls()->Add(_performanceMetricsLabel = tempVar10);
		LabelControl *tempVar11 = new LabelControl();
		tempVar11->setText(L"BMD: {0}");
		tempVar11->setTextColor(Color::LightSkyBlue);
		tempVar11->setX(posX);
		tempVar11->setY(posY += labelHeight);
		getControls()->Add(_bmdMetricsLabel = tempVar11);
		LabelControl *tempVar12 = new LabelControl();
		tempVar12->setText(L"Batch: {0}");
		tempVar12->setTextColor(Color::Magenta);
		tempVar12->setX(posX);
		tempVar12->setY(posY += labelHeight);
		getControls()->Add(_batchSortingLabel = tempVar12);

//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar12' statement was not added since tempVar12 was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar11' statement was not added since tempVar11 was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar10' statement was not added since tempVar10 was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar9' statement was not added since tempVar9 was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar8' statement was not added since tempVar8 was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar7' statement was not added since tempVar7 was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar6' statement was not added since tempVar6 was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar5' statement was not added since tempVar5 was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar4' statement was not added since tempVar4 was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar3' statement was not added since tempVar3 was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar2' statement was not added since tempVar2 was passed to a method or constructor. Handle memory management manually.
	}

	void DebugPanel::Update(GameTime *gameTime)
	{
		UIControl::Update(gameTime);

		if (!getVisible())
		{
			return;
		}

		_updateTimer += gameTime->ElapsedGameTime.TotalMilliseconds;

		if (_updateTimer >= UPDATE_INTERVAL_MS)
		{
			_updateTimer = 0;

			_fpsLabel->setText(StringHelper::formatSimple(L"FPS: {0}, UPS: {1}", static_cast<int>(FPSCounter::getInstance()->getFpsAvg()), static_cast<int>(UPSCounter::getInstance()->getUpsAvg())));

			Point *screenMouse = MuGame::getInstance()->getMouse()->Position;
			Point *uiMouse = MuGame::getInstance()->getUiMouseState()->Position;

			_mousePosLabel->setText(std::wstring::Format(L"Mouse Screen (X:{0}, Y:{1}) UI (X:{2}, Y:{3})", screenMouse->X, screenMouse->Y, uiMouse->X, uiMouse->Y));

			auto fxaa = GraphicsManager::getInstance()->getIsFXAAEnabled() ? L"ON" : L"OFF";
			auto alphargb = GraphicsManager::getInstance()->getIsFXAAEnabled() ? L"ON" : L"OFF";
			;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
