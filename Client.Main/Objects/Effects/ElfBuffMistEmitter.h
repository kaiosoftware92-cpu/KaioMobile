#pragma once

#include "WaterMistParticleSystem.h"
#include <cmath>

using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Effects
{
	/// <summary>
	/// Red mist emitter that follows a player's hand bone.
	/// Used to visualize the Elf Soldier NPC buff.
	/// </summary>
	class ElfBuffMistEmitter : public WaterMistParticleSystem
	{
	private:
		PlayerObject *const _owner;
		const int _boneIndex;
		Vector3 *const _offset;
		const float _baseEmissionRate;
		DynamicLight *const _dynamicLight;
		float _pulseTimer = 0;
		float _spawnBoostTimer = 0.35f;
		static constexpr float SpawnBoostRate = 32.0f;

	public:
//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public ElfBuffMistEmitter(PlayerObject owner, int boneIndex, Vector3 offset)
		ElfBuffMistEmitter(PlayerObject *owner, int boneIndex, Vector3 *offset);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task LoadContent()
		Task *LoadContent() override;

		void Update(GameTime *gameTime) override;

	private:
		bool TryUpdateTransform();

		void UpdateEmissionState();

		void UpdateColorPulse(float dt);

		void UpdateDynamicLightVisibility(bool shouldHide);

	public:
		float getDepth() const override;

	private:
		void RemoveSelf();

	public:
		virtual ~ElfBuffMistEmitter();
	};
}
