#pragma once

#include "BaseEffect.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects::Particles::Effects { class BaseEffect; }

using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Particles::Effects
{
	class GravityEffect : public BaseEffect
	{
	private:
		float InitialVelocity = 0;
		Vector3 *CurrentVelocity;
		Vector3 *Gravity;
		Vector3 *MinGravity;
		Vector3 *MaxGravity;

	public:
		float getInitialVelocity() const;
		void setInitialVelocity(float value);
		Vector3 *getCurrentVelocity() const;
		void setCurrentVelocity(Vector3 *value);
		Vector3 *getGravity() const;
		void setGravity(Vector3 *value);

		Vector3 *getMinGravity() const;
		void setMinGravity(Vector3 *value);
		Vector3 *getMaxGravity() const;
		void setMaxGravity(Vector3 *value);

		void Init() override;

		void Update(GameTime *time) override;

		BaseEffect *Copy() override;

		static GravityEffect *Create(Vector3 *minGravity, Vector3 *maxGravity, float initialVelocity = 1.0f);

		static GravityEffect *Create(Vector3 *gravity, float initialVelocity = 1.0f);
	};
}
