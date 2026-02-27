//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "DamageTextObject.h"
#include "../../MuGame.h"
#include "../../Controls/WorldControl.h"
#include "../WalkerObject.h"
#include "../../Constants.h"
#include "../Client.Main.Objects.ModelObject.h"

using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Client::Main::Controllers;
using namespace Client::Main::Graphics;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Scenes;
using namespace Client::Main::Controls;

namespace Client::Main::Objects::Effects
{

	std::wstring DamageTextObject::getText() const
	{
		return Text;
	}

	void DamageTextObject::setText(const std::wstring &value)
	{
		Text = value;
	}

	Color *DamageTextObject::getTextColor() const
	{
		return TextColor;
	}

	void DamageTextObject::setTextColor(Color *value)
	{
		TextColor = value;
	}

	unsigned short DamageTextObject::getTargetId() const
	{
		return TargetId;
	}

	void DamageTextObject::setTargetId(unsigned short value)
	{
		TargetId = value;
	}

System::Collections::Concurrent::ConcurrentBag<DamageTextObject*> *const DamageTextObject::_pool = new System::Collections::Concurrent::ConcurrentBag<DamageTextObject*>();

	DamageTextObject::DamageTextObject(const std::wstring &text, unsigned short targetId, Color *color)
	{
		Reset(text, targetId, color);
	}

	DamageTextObject *DamageTextObject::Rent(const std::wstring &text, unsigned short targetId, Color *color)
	{
		T obj;
		if (_pool->TryTake(obj))
		{
			obj->Reset(text, targetId, color);
			return obj;
		}
		return new DamageTextObject(text, targetId, color);
	}

	void DamageTextObject::Recycle()
	{
		try
		{
			delete this;
		}
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the exception 'finally' clause:
		finally
		{
			_pool->Add(this);
		}
	}

	void DamageTextObject::Reset(const std::wstring &text, unsigned short targetId, Color *color)
	{
		setText(text);
		setTargetId(targetId);
		setTextColor(color);
		_originalColor = color;

		setAlpha(1.0f);
		setScale(1.0f);
		setIsTransparent(true);
		setAffectedByTransparency(false);
		setStatus(GameControlStatus::Ready);
		setHidden(false);
		_currentVerticalOffset = 0.0f;
		_currentHorizontalOffset = 0.0f;
		_verticalVelocity = 0.0f;
		_horizontalVelocity = 0.0f;
		_currentScale = StartScale;
		_falling = false;
		_elapsedTime = 0.0f;
		_screenPosition = Vector2::Zero;

		// Critical hit detection - enhanced to detect more crit patterns
		int dmg;
		_isCritical = text.find(L"!") != std::wstring::npos || text.find(L"CRIT") != std::wstring::npos || text.find(L"CRITICAL") != std::wstring::npos || (int::TryParse(text, dmg) && dmg > 500) || StringHelper::endsWith(text, L"!!") || StringHelper::startsWith(text, L"*");

		// Randomised motion -------------------------------------------------
		float speedFactor = _isCritical ? 1.5f : 1.0f;
		_verticalVelocity = (InitialVerticalSpeed + MathHelper::Lerp(-30.0f, 30.0f, static_cast<float>(MuGame::getRandom()->NextDouble()))) * speedFactor;
		_horizontalVelocity = MathHelper::Lerp(-HorizontalSpeedRange, HorizontalSpeedRange, static_cast<float>(MuGame::getRandom()->NextDouble()));

		_wobbleAmplitude = MathHelper::Lerp(2.0f, 6.0f, static_cast<float>(MuGame::getRandom()->NextDouble()));
		_wobbleFrequency = MathHelper::Lerp(4.0f, 6.0f, static_cast<float>(MuGame::getRandom()->NextDouble()));
		_pulsePhase = static_cast<float>(MuGame::getRandom()->NextDouble()) * MathHelper::TwoPi;
		_shadowOffset = new Vector2(1.0f, 1.0f);
		_glowIntensity = _isCritical ? 0.2f : 0.05f; // halved
	}

	Task *DamageTextObject::Load()
	{
		setStatus(GameControlStatus::Ready);
		return Task::CompletedTask;
	}

	void DamageTextObject::Update(GameTime *gameTime)
	{
		if (getStatus() != GameControlStatus::Ready)
		{
			return;
		}

		float delta = static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);
		_elapsedTime += delta;

		if (_elapsedTime >= Lifetime || getAlpha() <= 0.01f)
		{
			setHidden(true);
			Controls::WorldControl *wc = dynamic_cast<Controls::WorldControl*>(getWorld());
			if (wc != nullptr)
			{
				wc->RemoveObject(this);
			}
			Recycle();
			return;
		}

	//			#region fade-out
		float fadeStart = Lifetime * 0.5f;
		if (_elapsedTime > fadeStart)
		{
			float p = (_elapsedTime - fadeStart) / (Lifetime - fadeStart);
			setAlpha(MathHelper::Clamp(1.0f - p * p, 0.0f, 1.0f)); // quadratic fade
		}
	//			#endregion

	//			#region motion
		if (!_falling)
		{
			_currentVerticalOffset += _verticalVelocity * delta;
			if (-_currentVerticalOffset >= MaxVerticalOffset)
			{
				_falling = true;
				_verticalVelocity = 0.0f;
			}
		}
		else
		{
			_verticalVelocity += Gravity * delta;
			_currentVerticalOffset += _verticalVelocity * delta;
		}

		_currentHorizontalOffset += _horizontalVelocity * delta;
		_horizontalVelocity *= 0.95f;
	//			#endregion

		_pulsePhase += delta * _wobbleFrequency;
		float wobble = static_cast<float>(std::sin(_pulsePhase)) * _wobbleAmplitude * (_currentScale / MaxScale);

	//			#region scaling
		float progress = _elapsedTime / Lifetime;
		if (!_falling)
		{
			float rise = MathHelper::Clamp(-_currentVerticalOffset / MaxVerticalOffset, 0.0f, 1.0f);
			_currentScale = MathHelper::SmoothStep(StartScale, MaxScale, rise);
		}

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
