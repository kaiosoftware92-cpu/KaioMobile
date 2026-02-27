//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ExperienceOrbEffect.h"
#include "WeaponTrailEffect.h"
#include "../../MuGame.h"

using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{

ConcurrentBag<ExperienceOrbEffect*> *const ExperienceOrbEffect::_pool = new ConcurrentBag<ExperienceOrbEffect*>();

	std::wstring ExperienceOrbEffect::getTexturePath() const
	{
		return L"Effect/Shiny05.jpg";
	}

	ExperienceOrbEffect::ExperienceOrbEffect(Vector3 *startPosition, std::function<Vector3*()> targetProvider) : _trail(new WeaponTrailEffect();
		_trail->setAlpha(0.9f))
		{
		_trail->setSamplePoint([&] ()
		{
			getWorldPosition()->Translation;
		});
		Color tempVar(1.0f, 0.85f, 0.35f);
		_trail->SetTrailColor(&tempVar);

		Reset(startPosition, targetProvider);
		}

	ExperienceOrbEffect *ExperienceOrbEffect::Rent(Vector3 *startPosition, std::function<Vector3*()> targetProvider)
	{
		T orb;
		if (_pool->TryTake(orb))
		{
			orb->Reset(startPosition, targetProvider);
			return orb;
		}

		return new ExperienceOrbEffect(startPosition, targetProvider);
	}

	void ExperienceOrbEffect::Reset(Vector3 *startPosition, std::function<Vector3*()> targetProvider)
	{
		setPosition(startPosition);
		setAngle(Vector3::Zero);
		setHidden(false);

//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: _targetProvider = targetProvider ?? throw new ArgumentNullException(nameof(targetProvider));
		_targetProvider = (targetProvider != nullptr) ? targetProvider : throw std::invalid_argument("targetProvider");
		_age = 0.0f;

		setBlendState(getBlendState()->Additive);
		setDepthState(DepthStencilState::DepthRead);
		setIsTransparent(true);
		setAffectedByTransparency(true);
		setLightEnabled(false);
		BoundingBox tempVar(new Vector3(-22.0f, -22.0f, -22.0f), new Vector3(22.0f, 22.0f, 22.0f));
		setBoundingBoxLocal(&tempVar);

		float randomScale = MathHelper::Lerp(1.05f, 1.35f, static_cast<float>(MuGame::getRandom()->NextDouble()));
		setScale(randomScale);
		setAlpha(1.0f);

		auto initialTarget = _targetProvider->Invoke();
		Vector3 *toward = initialTarget - startPosition;
		if (toward->LengthSquared() < 0.001f)
		{
			toward = Vector3::UnitZ;
		}
		toward->Normalize();

		Vector3 *side = Vector3::Cross(toward, Vector3::UnitZ);
		if (side->LengthSquared() < 0.0001f)
		{
			side = Vector3::UnitX;
		}
		side->Normalize();

		float sideSign = MuGame::getRandom()->Next(2) == 0 ? -1.0f : 1.0f;
		float sideKick = MathHelper::Lerp(120.0f, 260.0f, static_cast<float>(MuGame::getRandom()->NextDouble())) * sideSign;
		float forwardKick = MathHelper::Lerp(120.0f, 260.0f, static_cast<float>(MuGame::getRandom()->NextDouble()));
		float upKick = MathHelper::Lerp(180.0f, 280.0f, static_cast<float>(MuGame::getRandom()->NextDouble()));

		_velocity = toward * forwardKick + side * sideKick + Vector3::UnitZ * upKick;

		_hoverPhase = static_cast<float>(MuGame::getRandom()->NextDouble()) * MathHelper::TwoPi;
		_swirlStrength = MathHelper::Lerp(26.0f, 52.0f, static_cast<float>(MuGame::getRandom()->NextDouble()));
		_sideDrift = MathHelper::Lerp(65.0f, 140.0f, static_cast<float>(MuGame::getRandom()->NextDouble())) * sideSign;
		_sideAxis = side;
		_speedJitter = MathHelper::Lerp(0.05f, 0.35f, static_cast<float>(MuGame::getRandom()->NextDouble()));

		_trail == nullptr ? nullptr : _trail->ResetTrail();
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *ExperienceOrbEffect::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await SpriteObject::Load();
		if (!getChildren()->Contains(_trail))
		{
			getChildren()->Add(_trail);
		}

		if (_trail->getStatus() == GameControlStatus::NonInitialized)
		{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			await _trail->Load();
		}
	}

	void ExperienceOrbEffect::Update(GameTime *gameTime)
	{
		SpriteObject::Update(gameTime);
		if (getStatus() != GameControlStatus::Ready)
		{
			return;
		}

		float dt = static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);
		_age += dt;

		auto target = _targetProvider == nullptr ? nullptr : (_targetProvider->Invoke() != nullptr) ? _targetProvider->Invoke() : getWorldPosition()->Translation;
		Vector3 *toTarget = target - getWorldPosition()->Translation;
		float distSq = toTarget->LengthSquared();

		if (distSq <= CatchDistanceSq || _age >= MaxLifetime)
		{
			Recycle();
			return;
		}

		float distance = MathF::Sqrt(distSq);
		Vector3 *dir = distance > 0.001f ? toTarget / distance : Vector3::Zero;

		float chaseSpeed = MathHelper::Lerp(220.0f, 640.0f, MathHelper::Clamp(_age / 1.2f, 0.0f, 1.0f)) * (1.0f + _speedJitter);
		float accel = MathHelper::Lerp(320.0f, 740.0f, MathHelper::Clamp(1.0f - distance / 1200.0f, 0.0f, 1.0f));

		_velocity = Vector3::Lerp(_velocity, dir * chaseSpeed, dt * 4.0f);
		_velocity += dir * accel * dt;
		_velocity += _sideAxis * (_sideDrift * dt);

		float swirl = static_cast<float>(std::sin((_age + _hoverPhase) * 8.0f)) * _swirlStrength;
		Vector3 *sideways = Vector3::Cross(dir, Vector3::UnitZ);
		if (sideways->LengthSquared() < 0.001f)
		{
			sideways = Vector3::UnitX;
		}
		else
		{
			sideways->Normalize();
		}
		_velocity += sideways * swirl * dt * 0.35f;
		_velocity->Z += static_cast<float>(std::sin((_age + _hoverPhase) * 6.0f)) * 28.0f * dt;

		float maxSpeed = MathHelper::Lerp(260.0f, 720.0f, MathHelper::Clamp(1.0f - distance / 1400.0f, 0.0f, 1.0f)) * (1.0f + _speedJitter);
		float velSq = _velocity->LengthSquared();
		if (velSq > maxSpeed * maxSpeed && velSq > 0.0001f)
		{
			_velocity = Vector3::Normalize(_velocity) * maxSpeed;
		}

		setPosition(getPosition() + _velocity * dt);

		setAlpha(MathHelper::Clamp(1.0f - (_age / MaxLifetime), 0.25f, 1.0f));
	}

	void ExperienceOrbEffect::Recycle()
	{
		if (getParent() != nullptr)
		{
			getParent()->getChildren()->Detach(this);
		}

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
