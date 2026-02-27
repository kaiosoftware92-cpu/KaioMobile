#include "GravityEffect.h"
#include "../../../MuGame.h"
#include "../Particle.h"

using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Particles::Effects
{

	float GravityEffect::getInitialVelocity() const
	{
		return InitialVelocity;
	}

	void GravityEffect::setInitialVelocity(float value)
	{
		InitialVelocity = value;
	}

	Vector3 *GravityEffect::getCurrentVelocity() const
	{
		return CurrentVelocity;
	}

	void GravityEffect::setCurrentVelocity(Vector3 *value)
	{
		CurrentVelocity = value;
	}

	Vector3 *GravityEffect::getGravity() const
	{
		return Gravity;
	}

	void GravityEffect::setGravity(Vector3 *value)
	{
		Gravity = value;
	}

	Vector3 *GravityEffect::getMinGravity() const
	{
		return MinGravity;
	}

	void GravityEffect::setMinGravity(Vector3 *value)
	{
		MinGravity = value;
	}

	Vector3 *GravityEffect::getMaxGravity() const
	{
		return MaxGravity;
	}

	void GravityEffect::setMaxGravity(Vector3 *value)
	{
		MaxGravity = value;
	}

	void GravityEffect::Init()
	{
		Vector3 tempVar(static_cast<float>(getMinGravity()->X + (MuGame::getRandom()->NextDouble() * (getMaxGravity()->X - getMinGravity()->X))), static_cast<float>(getMinGravity()->Y + (MuGame::getRandom()->NextDouble() * (getMaxGravity()->Y - getMinGravity()->Y))), static_cast<float>(getMinGravity()->Z + (MuGame::getRandom()->NextDouble() * (getMaxGravity()->Z - getMinGravity()->Z))));
		setGravity(&tempVar);
		setCurrentVelocity(getGravity() * getInitialVelocity());
	}

	void GravityEffect::Update(GameTime *time)
	{
		if (getParticle() == nullptr)
		{
			return;
		}

		float elapsedSeconds = static_cast<float>(time->ElapsedGameTime.TotalSeconds);
		setCurrentVelocity(getCurrentVelocity() + getGravity() * elapsedSeconds);
		getParticle()->setPosition(getParticle()->getPosition() + getCurrentVelocity() * elapsedSeconds);
	}

	BaseEffect *GravityEffect::Copy()
	{
		return Create(getMinGravity(), getMaxGravity(), getInitialVelocity());
	}

	GravityEffect *GravityEffect::Create(Vector3 *minGravity, Vector3 *maxGravity, float initialVelocity)
	{
		GravityEffect *tempVar = new GravityEffect();
		tempVar->setInitialVelocity(initialVelocity);
		tempVar->setMinGravity(minGravity);
		tempVar->setMaxGravity(maxGravity);

//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar' statement was not added since tempVar was used in a 'return' or 'throw' statement.
		return tempVar;
	}

	GravityEffect *GravityEffect::Create(Vector3 *gravity, float initialVelocity)
	{
		return Create(gravity, gravity, initialVelocity);
	}
}
