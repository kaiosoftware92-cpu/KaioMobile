#include "MainHPControl.h"
#include "MainHPStatusControl.h"
#include "../../LabelControl.h"

using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::UI::Game::Hud
{

	int MainHPControl::getCurrentHP() const
	{
		return _currentHP;
	}

	void MainHPControl::setCurrentHP(int value)
	{
		if (_currentHP != value)
		{
			_currentHP = value;
			UpdatePercent();
		}
	}

	int MainHPControl::getMaxHP() const
	{
		return _maxHP;
	}

	void MainHPControl::setMaxHP(int value)
	{
		if (_maxHP != value)
		{
			_maxHP = value;
			UpdatePercent();
		}
	}

	MainHPControl::MainHPControl() : _label(new LabelControl();
		_label->setAlign(ControlAlign::VerticalCenter | ControlAlign::HorizontalCenter);
		_label->setFontSize(10);
		_label->setIsBold(true);
		_label->setShadowOpacity(0.3f);
		_label->setBoldStrength(0.5f))
		{
		setTexturePath(L"Interface/GFx/main_IE.ozd");
		Rectangle tempVar(427, 0, 86, 86);
		setTextureRectangle(&tempVar);
		setAutoViewSize(false);
		Point tempVar2(86, 86);
		setViewSize(&tempVar2);
		setBlendState(getBlendState()->AlphaBlend);

		// Add the progress bar as a child (drawn in the normal order)
		MainHPStatusControl *tempVar3 = new MainHPStatusControl();
		tempVar3->setAlign(ControlAlign::Bottom);
		tempVar3->setMargin(Margin());
		tempVar3->getMargin().Bottom = 2;
		getControls()->Add(_progress = tempVar3);

		// Create the label but do not add it to Controls so it can be drawn on top later

		_targetPercentage = _progress->getPercentage();

//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar3' statement was not added since tempVar3 was passed to a method or constructor. Handle memory management manually.
		}

	void MainHPControl::UpdatePercent()
	{
		_targetPercentage = getMaxHP() <= 0 ? 0 : static_cast<float>(getCurrentHP()) / getMaxHP();
		_label->setText(StringHelper::formatSimple(L"{0}/{1}", getCurrentHP(), getMaxHP()));
	}

	void MainHPControl::Update(GameTime *gameTime)
	{
		TextureControl::Update(gameTime);

		float deltaTime = static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);
		float lerpAmount = LerpSpeed * deltaTime;
		_progress->setPercentage(MathHelper::Lerp(_progress->getPercentage(), _targetPercentage, lerpAmount));
	}

	void MainHPControl::Draw(GameTime *gameTime)
	{
		// Draw the texture and the progress control (but NOT the label)
		TextureControl::Draw(gameTime);
	}

	void MainHPControl::CenterLabel()
	{
		auto rect = getDisplayRectangle();
		_label->setX(rect->X + (rect->Width - _label->getControlSize()->X) / 2);
		_label->setY(rect->Y + (rect->Height - _label->getControlSize()->Y) / 2);
	}

	void MainHPControl::SetValues(int current, int max)
	{
		if (_currentHP == current && _maxHP == max)
		{
			return;
		}

		_currentHP = current;
		_maxHP = max;
		UpdatePercent();
	}

	void MainHPControl::DrawLabel(GameTime *gameTime)
	{
		CenterLabel();
		_label->Draw(gameTime);
	}
}
