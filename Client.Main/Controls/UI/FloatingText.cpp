#include "FloatingText.h"

using namespace Client::Main::Controllers;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls::UI
{

	std::wstring FloatingText::getText() const
	{
		return Text;
	}

	Color *FloatingText::getTextColor() const
	{
		return TextColor;
	}

	float FloatingText::getCreationTime() const
	{
		return CreationTime;
	}

//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public FloatingText(string text, Color color, Vector2 spawnCenter, float creationTime)
	FloatingText::FloatingText(const std::wstring &text, Color *color, Vector2 *spawnCenter, float creationTime) : _font(GraphicsManager::getInstance()->getFont();
_font = (tempVar != nullptr) ? tempVar : throw InvalidOperationException("SpriteFont is missing.")), _rawSize(_font->MeasureString(getText()))
{
		Text = (text != nullptr) ? text : L"";
		TextColor = color;
		CreationTime = creationTime;

		setControlSize((_rawSize * FONT_SCALE)->ToPoint());
		setViewSize(getControlSize());

		_center = spawnCenter;
		UpdatePosition();

		setInteractive(false);
		setVisible(true);
}

	void FloatingText::SetCenterY(float newCenterY)
	{
		_center->Y = newCenterY;
		UpdatePosition();
	}

	void FloatingText::MoveUp(float deltaY)
	{
		_center->Y += deltaY;
		UpdatePosition();
	}

	void FloatingText::UpdatePosition()
	{
		setX(static_cast<int>(_center->X - getControlSize()->X * 0.5f));
		setY(static_cast<int>(_center->Y - getControlSize()->Y * 0.5f));
	}

	float FloatingText::getScaledHeight() const
	{
		return _rawSize->Y * FONT_SCALE;
	}

	void FloatingText::Update(GameTime *gameTime)
	{
		if (!getVisible())
		{
			return;
		}

		// Compute age in seconds
		float age = static_cast<float>(gameTime->TotalGameTime.TotalSeconds) - getCreationTime();

		// Hide and dispose after lifespan ends
		if (age >= LIFETIME_SECONDS)
		{
			setVisible(false);
			delete this;
			return;
		}

		// Perform periodic jump
		long long targetJumps = static_cast<long long>(age / JUMP_INTERVAL);
		if (targetJumps > _jumpsDone)
		{
			long long jumpsToDo = targetJumps - _jumpsDone;
			_center->Y += jumpsToDo * JUMP_PIXELS;
			_jumpsDone = targetJumps;
			UpdatePosition();
		}

		// Handle pulsing and fade-out
		float fadeStart = LIFETIME_SECONDS * FADE_START_RATIO;
		if (age < fadeStart)
		{
			// Pulsing alpha between min and 1.0
			float phase = age * PULSE_FREQ_HZ * MathHelper::TwoPi;
			_alpha = MathHelper::Lerp(PULSE_MIN_ALPHA, 1.0f, static_cast<float>(std::sin(phase) + 1.0f) * 0.5f);
		}
		else
		{
			// Fade out from alpha=1 to alpha=0
			float fadeFraction = (age - fadeStart) / (LIFETIME_SECONDS - fadeStart);
			_alpha = MathHelper::Lerp(1.0f, 0.0f, fadeFraction);
		}
	}

	void FloatingText::Draw(GameTime *gameTime)
	{
		if (!getVisible() || _alpha <= 0.01f)
		{
			return;
		}

		auto spriteBatch = GraphicsManager::getInstance()->getSprite();

		Vector2 *drawPos = new Vector2(_center->X - _rawSize->X * FONT_SCALE * 0.5f, _center->Y - _rawSize->Y * FONT_SCALE * 0.5f);

		spriteBatch->DrawString(_font, getText(), drawPos, getTextColor() * _alpha, 0.0f, Vector2::Zero, FONT_SCALE, SpriteEffects::None, 0.0f);

//C# TO C++ CONVERTER TODO TASK: A 'delete drawPos' statement was not added since drawPos was passed to a method or constructor. Handle memory management manually.
	}
}
