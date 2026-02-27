//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "PartyMemberControl.h"
#include "../../LabelControl.h"
#include "../../../../MuGame.h"

using namespace Client::Main::Controls::UI::Common;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::UI::Game::Party
{

	PartyMemberInfo *PartyMemberControl::getMemberInfo() const
	{
		return MemberInfo;
	}

	void PartyMemberControl::setMemberInfo(PartyMemberInfo *value)
	{
		MemberInfo = value;
	}

	bool PartyMemberControl::getIsCurrentPlayer() const
	{
		return IsCurrentPlayer;
	}

	void PartyMemberControl::setIsCurrentPlayer(bool value)
	{
		IsCurrentPlayer = value;
	}

	PartyMemberControl::PartyMemberControl() : _nameLabel(new LabelControl();
		_nameLabel->setX(6);
		_nameLabel->setY(4);
		_nameLabel->setFontSize(11.0f);
		_nameLabel->setTextColor(Color::White);
		_nameLabel->setIsBold(true);
		_nameLabel->setHasShadow(true);
		_nameLabel->setShadowColor(Color::Black);
		Vector2 tempVar(1, 1);
		_nameLabel->setShadowOffset(&tempVar);
		_nameLabel->setShadowOpacity(0.8f)), _infoLabel(new LabelControl();
		_infoLabel->setX(6);
		_infoLabel->setY(28);
		_infoLabel->setFontSize(9.0f);
		_infoLabel->setTextColor(Color::LightBlue);
		_infoLabel->setHasShadow(true);
		_infoLabel->setShadowColor(Color::Black);
		Vector2 tempVar2(1, 1);
		_infoLabel->setShadowOffset(&tempVar2);
		_infoLabel->setShadowOpacity(0.7f)), _healthPercentLabel(new LabelControl();
		_healthPercentLabel->setX(4 * (segmentWidth + segmentSpacing) + 5);
		_healthPercentLabel->setY(18);
		_healthPercentLabel->setFontSize(8.0f);
		_healthPercentLabel->setTextColor(Color::Yellow);
		_healthPercentLabel->setIsBold(true);
		_healthPercentLabel->setHasShadow(true);
		_healthPercentLabel->setShadowColor(Color::Black);
		Vector2 tempVar3(1, 1);
		_healthPercentLabel->setShadowOffset(&tempVar3);
		_healthPercentLabel->setShadowOpacity(0.8f)), _leaveButton(new ButtonControl();
		_leaveButton->setX(getViewSize()->X - 18);
		_leaveButton->setY(3);
		Point tempVar4(15, 15);
		_leaveButton->setViewSize(&tempVar4);
		_leaveButton->setText(L"×");
		_leaveButton->setFontSize(12.0f);
		_leaveButton->setTextColor(Color::White);
		_leaveButton->setBackgroundColor(new Color(150, 50, 50) * 0.8f);
		Color tempVar5(200, 100, 100);
		_leaveButton->setBorderColor(&tempVar5);
		_leaveButton->setBorderThickness(1);
		_leaveButton->setVisible(false)), _healthSegments(std::vector<ColorBarControl*>(4))
		{
		setAutoViewSize(false);
		Point tempVar6(160, 48);
		setViewSize(&tempVar6);
		setBackgroundColor(new Color(15, 15, 25) * 0.9f);
		setBorderColor(new Color(100, 150, 200) * 0.8f);
		setBorderThickness(1);


		int segmentWidth = 30;
		int segmentSpacing = 2;

		for (int i = 0; i < 4; i++)
		{
			ColorBarControl *tempVar7 = new ColorBarControl();
			tempVar7->setX(6 + i * (segmentWidth + segmentSpacing));
			tempVar7->setY(20);
			Point tempVar8(segmentWidth, 7);
			tempVar7->setViewSize(&tempVar8);
			tempVar7->setBackgroundColor(new Color(60, 20, 20) * 0.8f);
			tempVar7->setFillColor(GetHealthSegmentColor(i));
			tempVar7->setBorderColor(Color::Black * 0.8f);
			tempVar7->setBorderThickness(1);
			_healthSegments[i] = tempVar7;
			getControls()->Add(_healthSegments[i]);

			delete tempVar7;
		}



		_leaveButton->Click->addListener(L"OnLeaveButtonClick", [&] (std::any sender, System::EventArgs e) {OnLeaveButtonClick(sender, e);});

		getControls()->Add(_nameLabel);
		getControls()->Add(_infoLabel);
		getControls()->Add(_healthPercentLabel);
		getControls()->Add(_leaveButton);
		}

	Color *PartyMemberControl::GetHealthSegmentColor(int segmentIndex)
	{
		switch (segmentIndex)
		{
			case 0:
				return new Color(220, 20, 20);
			case 1:
				return new Color(220, 20, 20);
			case 2:
				return new Color(220, 20, 20);
			case 3:
				return new Color(220, 20, 20);
			default:
				return Color::Red;
		}
	}

	void PartyMemberControl::UpdateData(PartyMemberInfo *memberInfo, bool isCurrentPlayer)
	{
		setMemberInfo(memberInfo);
		setIsCurrentPlayer(isCurrentPlayer);

		_nameLabel->setText(memberInfo->getName());

		_healthPercentLabel->setText(StringHelper::formatSimple(L"{0}%", static_cast<int>(memberInfo->getHealthPercentage() * 100)));

		if (memberInfo->getHealthPercentage() <= 0.25f)
		{
			_healthPercentLabel->setTextColor(Color::Red);
		}

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
