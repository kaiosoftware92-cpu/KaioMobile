//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "MapListControl.h"
#include "MapButton.h"

using namespace Client::Main::Models;
using namespace Client::Main::Worlds;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::UI::Game::Map
{

	MapListControl::MapListControl()
	{
		// Set the control alignment.
		setAlign(ControlAlign::Top | ControlAlign::Left);
		setMargin(Margin());
		getMargin().Top = 10;
		getMargin().Left = 10;

		// Set a semi-transparent background and border.
		setBackgroundColor(Color::Black * 0.6f);
		setBorderColor(Color::Gray);
		setBorderThickness(1);

		// Set a fixed size for the container.
		Point tempVar(220, 650);
		setControlSize(&tempVar);
		// Explicitly set ViewSize so the background is drawn correctly.
		Point tempVar2(220, 650);
		setViewSize(&tempVar2);
		setAutoViewSize(false);

		// Add map buttons.
		AddButtons();
	}

	void MapListControl::AddButtons()
	{
		int buttonWidth = getControlSize()->X - 2 * InnerPadding;
		int buttonHeight = 20;

		MapButton<LorenciaWorld*> *tempVar = new MapButton<LorenciaWorld*>();
		tempVar->setName(L"Lorencia");
		Point tempVar2(buttonWidth, buttonHeight);
		tempVar->setControlSize(&tempVar2);
		tempVar->setFontSize(ButtonFontSize);
		getControls()->Add(tempVar);
		MapButton<NoriaWorld*> *tempVar3 = new MapButton<NoriaWorld*>();
		tempVar3->setName(L"Noria");
		Point tempVar4(buttonWidth, buttonHeight);
		tempVar3->setControlSize(&tempVar4);
		tempVar3->setFontSize(ButtonFontSize);
		getControls()->Add(tempVar3);
		MapButton<ElvelandWorld*> *tempVar5 = new MapButton<ElvelandWorld*>();
		tempVar5->setName(L"Elveland");
		Point tempVar6(buttonWidth, buttonHeight);
		tempVar5->setControlSize(&tempVar6);
		tempVar5->setFontSize(ButtonFontSize);
		getControls()->Add(tempVar5);
		MapButton<DeviasWorld*> *tempVar7 = new MapButton<DeviasWorld*>();
		tempVar7->setName(L"Devias");
		Point tempVar8(buttonWidth, buttonHeight);
		tempVar7->setControlSize(&tempVar8);
		tempVar7->setFontSize(ButtonFontSize);
		getControls()->Add(tempVar7);
		MapButton<DungeonWorld*> *tempVar9 = new MapButton<DungeonWorld*>();
		tempVar9->setName(L"Dungeon");
		Point tempVar10(buttonWidth, buttonHeight);
		tempVar9->setControlSize(&tempVar10);
		tempVar9->setFontSize(ButtonFontSize);
		getControls()->Add(tempVar9);
		MapButton<AtlansWorld*> *tempVar11 = new MapButton<AtlansWorld*>();
		tempVar11->setName(L"Atlans");
		Point tempVar12(buttonWidth, buttonHeight);
		tempVar11->setControlSize(&tempVar12);
		tempVar11->setFontSize(ButtonFontSize);
		getControls()->Add(tempVar11);
		MapButton<LostTowerWorld*> *tempVar13 = new MapButton<LostTowerWorld*>();
		tempVar13->setName(L"Lost Tower");
		Point tempVar14(buttonWidth, buttonHeight);
		tempVar13->setControlSize(&tempVar14);
		tempVar13->setFontSize(ButtonFontSize);
		getControls()->Add(tempVar13);
		MapButton<IcarusWorld*> *tempVar15 = new MapButton<IcarusWorld*>();
		tempVar15->setName(L"Icarus");
		Point tempVar16(buttonWidth, buttonHeight);
		tempVar15->setControlSize(&tempVar16);
		tempVar15->setFontSize(ButtonFontSize);
		getControls()->Add(tempVar15);
		MapButton<UrukMountainWorld*> *tempVar17 = new MapButton<UrukMountainWorld*>();
		tempVar17->setName(L"Uruk Mountain");
		Point tempVar18(buttonWidth, buttonHeight);
		tempVar17->setControlSize(&tempVar18);
		tempVar17->setFontSize(ButtonFontSize);
		getControls()->Add(tempVar17);
		MapButton<StadiumWorld*> *tempVar19 = new MapButton<StadiumWorld*>();
		tempVar19->setName(L"Arena");
		Point tempVar20(buttonWidth, buttonHeight);
		tempVar19->setControlSize(&tempVar20);
		tempVar19->setFontSize(ButtonFontSize);
		getControls()->Add(tempVar19);
		MapButton<TarkanWorld*> *tempVar21 = new MapButton<TarkanWorld*>();
		tempVar21->setName(L"Tarkan");
		Point tempVar22(buttonWidth, buttonHeight);
		tempVar21->setControlSize(&tempVar22);
		tempVar21->setFontSize(ButtonFontSize);
		getControls()->Add(tempVar21);
		MapButton<DevilSquareWorld*> *tempVar23 = new MapButton<DevilSquareWorld*>();
		tempVar23->setName(L"Devil Square");
		Point tempVar24(buttonWidth, buttonHeight);
		tempVar23->setControlSize(&tempVar24);
		tempVar23->setFontSize(ButtonFontSize);
		getControls()->Add(tempVar23);
		MapButton<ValleyOfLorenWorld*> *tempVar25 = new MapButton<ValleyOfLorenWorld*>();
		tempVar25->setName(L"Valley Of Loren");
		Point tempVar26(buttonWidth, buttonHeight);
		tempVar25->setControlSize(&tempVar26);
		tempVar25->setFontSize(ButtonFontSize);
		getControls()->Add(tempVar25);
		MapButton<LandOfTrialsWorld*> *tempVar27 = new MapButton<LandOfTrialsWorld*>();

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
