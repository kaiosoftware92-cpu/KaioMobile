#include "ExperienceBarControl.h"
#include "../../LabelControl.h"

using namespace Client::Main::Core::Client;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controls::UI::Game::Hud
{

	ExperienceBarControl::ExperienceBarControl(CharacterState *characterState) : _characterState(characterState), _expLabel(new LabelControl();
		_expLabel->setText(L"EXP: 0.0%");
		_expLabel->setTextColor(Color::Cyan);
		_expLabel->setX(0);
		_expLabel->setY(0);
		Point tempVar(120, 20);
		_expLabel->setViewSize(&tempVar);
		_expLabel->setScale(0.75f);
		_expLabel->setTextAlign(HorizontalAlign::Center))
		{

		// Position at bottom-center, below skill slot
		setAlign(ControlAlign::HorizontalCenter | ControlAlign::Bottom);
		setMargin(Margin()); // Just above bottom edge, below skill slot
		getMargin().Bottom = 5;

		Point tempVar2(120, 20);
		setViewSize(&tempVar2);
		setInteractive(false);
		setBackgroundColor(Color::Transparent);
		setBorderColor(Color::Transparent);

		// Experience percentage label
		getControls()->Add(_expLabel);
		}

	void ExperienceBarControl::Update(GameTime *gameTime)
	{
		UIControl::Update(gameTime);
		UpdateExpLabel();
	}

	void ExperienceBarControl::UpdateExpLabel()
	{
		// Calculate experience requirement for previous level
		unsigned short currentLevel = _characterState->getLevel();
		unsigned long long prevLevelExp = currentLevel > 1 ? static_cast<unsigned long long>((currentLevel - 1 + 9) * (currentLevel - 1) * (currentLevel - 1) * 10): 0;

		// Calculate experience range for current level
		unsigned long long expInCurrentLevel = _characterState->getExperience() - prevLevelExp;
		unsigned long long expNeededForLevel = _characterState->getExperienceForNextLevel() - prevLevelExp;

		// Calculate percentage (0-100%)
		double expPercent = expNeededForLevel > 0 ? (expInCurrentLevel / static_cast<double>(expNeededForLevel)) * 100.0 : 0.0;

		_expLabel->setText(std::wstring::Format(L"EXP: {0:F1}%", expPercent));
	}
}
