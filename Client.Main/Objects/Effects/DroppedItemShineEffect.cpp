#include "DroppedItemShineEffect.h"
#include "../../MuGame.h"
#include "../WorldObject.h"

using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{

	std::wstring DroppedItemShineEffect::getTexturePath() const
	{
		return L"Effect/Shiny05.jpg";
	}

	DroppedItemShineEffect::DroppedItemShineEffect()
	{
		setBlendState(getBlendState()->Additive);
		setDepthState(DepthStencilState::DepthRead);
		setIsTransparent(true);
		setAffectedByTransparency(true);
		setLightEnabled(false);
		setAlpha(0.0f);
		setScale(BaseScale);
		BoundingBox tempVar(Vector3::Zero, Vector3::Zero);
		setBoundingBoxLocal(&tempVar);

		ScheduleNextFlash();
	}

	void DroppedItemShineEffect::Update(GameTime *gameTime)
	{
		SpriteObject::Update(gameTime);
		if (getStatus() != GameControlStatus::Ready)
		{
			return;
		}

		float dt = static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);
		if (dt <= 0.0f)
		{
			return;
		}

		if (!_isFlashing)
		{
			_timeUntilNextFlash -= dt;
			if (_timeUntilNextFlash <= 0.0f)
			{
				BeginFlash();
			}
			return;
		}

		_flashElapsed += dt;
		float t = _flashElapsed / FlashDuration;

		if (t >= 1.0f)
		{
			_isFlashing = false;
			setAlpha(0.0f);
			ScheduleNextFlash();
			return;
		}

		float fade = t < 0.5f ? t * 2.0f : (1.0f - t) * 2.0f;
		setAlpha(MathHelper::Clamp(fade, 0.0f, 1.0f));
		setScale(MathHelper::Lerp(BaseScale, MaxScale, fade));
		setPosition(_flashOffset);

		// Subtle rotation to avoid static-looking sprite.
		Vector3 tempVar(0.0f, 0.0f, static_cast<float>(_flashElapsed * 6.0f));
		setAngle(&tempVar);
	}

	void DroppedItemShineEffect::BeginFlash()
	{
		_isFlashing = true;
		_flashElapsed = 0.0f;
		_flashOffset = PickLocalOffset();
	}

	void DroppedItemShineEffect::ScheduleNextFlash()
	{
		float lerp = static_cast<float>(MuGame::getRandom()->NextDouble());
		_timeUntilNextFlash = MathHelper::Lerp(MinInterval, MaxInterval, lerp);
	}

	Vector3 *DroppedItemShineEffect::PickLocalOffset()
	{
		auto parent = dynamic_cast<WorldObject*>(getParent());
		BoundingBox tempVar = parent.getBoundingBoxLocal();
		Vector3 tempVar2(-15.0f, -15.0f, 0.0f);
		Vector3 tempVar3(15.0f, 15.0f, 20.0f);
		BoundingBox *bounds = parent == nullptr ? nullptr : (tempVar != nullptr) ? tempVar : new BoundingBox(&tempVar2, &tempVar3);

		float maxRadius = MathF::Max(MathF::Abs(bounds->Min.X), MathF::Abs(bounds->Max.X));
		maxRadius = MathF::Max(maxRadius, MathF::Max(MathF::Abs(bounds->Min.Y), MathF::Abs(bounds->Max.Y)));
		maxRadius = MathF::Max(8.0f, maxRadius * 0.7f);

		float radius = MathHelper::Lerp(maxRadius * 0.25f, maxRadius, static_cast<float>(MuGame::getRandom()->NextDouble()));
		float angle = static_cast<float>(MuGame::getRandom()->NextDouble() * MathHelper::TwoPi);
		float heightMin = MathF::Max(bounds->Max.Z * 0.5f, 8.0f);
		float heightMax = MathF::Max(bounds->Max.Z + 10.0f, heightMin + 4.0f);
		float height = MathHelper::Lerp(heightMin, heightMax, static_cast<float>(MuGame::getRandom()->NextDouble()));

		return new Vector3(MathF::Cos(angle) * radius, MathF::Sin(angle) * radius, height);
	}
}
