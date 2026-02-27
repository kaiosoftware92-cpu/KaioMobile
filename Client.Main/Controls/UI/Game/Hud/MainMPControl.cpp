#include "MainMPControl.h"
#include "MainMPStatusControl.h"
#include "../../LabelControl.h"

using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::UI::Game::Hud
{

	int MainMPControl::getCurrentMP() const
	{
		return _currentMP;
	}

	void MainMPControl::setCurrentMP(int value)
	{
		if (_currentMP != value)
		{
			_currentMP = value;
			UpdatePercent();
		}
	}

	int MainMPControl::getMaxMP() const
	{
		return _maxMP;
	}

	void MainMPControl::setMaxMP(int value)
	{
		if (_maxMP != value)
		{
			_maxMP = value;
			UpdatePercent();
		}
	}

	MainMPControl::MainMPControl() : _label(new LabelControl();
		_label->setAlign(ControlAlign::VerticalCenter | ControlAlign::HorizontalCenter);
		_label->setFontSize(10);
		_label->setIsBold(true);
		_label->setShadowOpacity(0.3f);
		_label->setBoldStrength(0.5f))
		{
		setTexturePath(L"Interface/GFx/main_IE.ozd");
		setAutoViewSize(false);
		Rectangle tempVar(336, 0, 86, 86);
		setTextureRectangle(&tempVar);
		Point tempVar2(86, 86);
		setViewSize(&tempVar2);
		setBlendState(getBlendState()->AlphaBlend);
		// Add the progress control as a normal child.
		MainMPStatusControl *tempVar3 = new MainMPStatusControl();
		tempVar3->setAlign(ControlAlign::Bottom);
		tempVar3->setMargin(Margin());
		tempVar3->getMargin().Bottom = 2;
		getControls()->Add(_progress = tempVar3);
		// Create the label (but do not add it as a child)

		_targetPercentage = _progress->getPercentage();

//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar3' statement was not added since tempVar3 was passed to a method or constructor. Handle memory management manually.
		}

	void MainMPControl::UpdatePercent()
	{
		_targetPercentage = getMaxMP() <= 0 ? 0 : static_cast<float>(_currentMP) / getMaxMP();
		_label->setText(StringHelper::formatSimple(L"{0}/{1}", getCurrentMP(), getMaxMP()));
	}

	void MainMPControl::Update(GameTime *gameTime)
	{
		TextureControl::Update(gameTime);

		float deltaTime = static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);
		float lerpAmount = LerpSpeed * deltaTime;
		_progress->setPercentage(MathHelper::Lerp(_progress->getPercentage(), _targetPercentage, lerpAmount));
	}

	void MainMPControl::Draw(GameTime *gameTime)
	{
		// Draw the texture and the progress control normally.
		TextureControl::Draw(gameTime);
	}

	void MainMPControl::CenterLabel()
	{
		auto rect = getDisplayRectangle();
		_label->setX(rect->X + (rect->Width - _label->getControlSize()->X) / 2);
		_label->setY(rect->Y + (rect->Height - _label->getControlSize()->Y) / 2);
	}

	void MainMPControl::SetValues(int current, int max)
	{
		if (_currentMP == current && _maxMP == max)
		{
			return;
		}

		_currentMP = current;
		_maxMP = max;
		UpdatePercent();
	}

	void MainMPControl::DrawLabel(GameTime *gameTime)
	{
		CenterLabel();
		_label->Draw(gameTime);
	}
}
