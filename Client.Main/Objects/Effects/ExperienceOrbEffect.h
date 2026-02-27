#pragma once

#include "../SpriteObject.h"
#include <string>
#include <cmath>
#include <stdexcept>
#include <functional>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects::Effects { class WeaponTrailEffect; }

using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{
	/// <summary>
	/// Small glowing orb that homes toward a target and leaves a weapon-style trail.
	/// Intended to visualize experience pickup after killing a monster.
	/// </summary>
	class ExperienceOrbEffect : public SpriteObject
	{
	private:
		static constexpr float MaxLifetime = 3.5f;
		static constexpr float CatchDistance = 45.0f;
		static constexpr float CatchDistanceSq = CatchDistance * CatchDistance;

		static ConcurrentBag<ExperienceOrbEffect*> *const _pool;

		std::function<Vector3*()> _targetProvider;
		WeaponTrailEffect *const _trail;
		float _hoverPhase = 0;
		float _swirlStrength = 0;
		float _sideDrift = 0;
		Vector3 *_sideAxis;
		float _speedJitter = 0;
		Vector3 *_velocity;
		float _age = 0;

	public:
		virtual ~ExperienceOrbEffect()
		{
			delete _trail;
			delete _sideAxis;
			delete _velocity;
		}

		std::wstring getTexturePath() const override;

		ExperienceOrbEffect(Vector3 *startPosition, std::function<Vector3*()> targetProvider);

		static ExperienceOrbEffect *Rent(Vector3 *startPosition, std::function<Vector3*()> targetProvider);

	private:
		void Reset(Vector3 *startPosition, std::function<Vector3*()> targetProvider);

	public:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void Update(GameTime *gameTime) override;

	private:
		void Recycle();

	public:
		static void SpawnBurst(WorldControl *world, Vector3 *origin, std::function<Vector3*()> targetProvider, int count);
	};
}
