#pragma once

#include "../EffectObject.h"
#include "../Client.Main.Objects.ModelObject.h"
#include <string>
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects { class WalkerObject; }

#nullable enable
using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Graphics;
using namespace Client::Main::Models;
using namespace Client::Main::Objects;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{
	/// <summary>
	/// Death Stab (Orb of Blow) visual effect (Skill ID 43) using original MU assets.
	/// Three-phase effect: energy charge-up, spike attack, and victim lightning impact.
	/// </summary>
	class DeathStabEffect final : public EffectObject
	{
	private:
		static const std::wstring EnergyParticleBaseName;
		static const std::wstring SpikeBaseName;
		static const std::wstring SoundAttack;

		static constexpr float EnergySpawnDistance = 600.0f;
		static constexpr float EnergyTargetDistance = 300.0f;
		static constexpr float EnergySpawnRandomRadius = 300.0f;
		static constexpr float EnergyParticleLifeFrames = 20.0f;

		static constexpr float SpikeBaseDistance = 100.0f;
		static constexpr float SpikeLifeFrames = 10.0f;
		static constexpr float TotalLifeFrames = 20.0f;

		WalkerObject *const _caster;
//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: private readonly WalkerObject? _target;
		WalkerObject *const _target;
		float _lifeTimeFrames = TotalLifeFrames;
		Vector3 *_weaponTipPosition;
		bool _soundPlayed = false;
		bool _impactApplied = false;

		std::wstring _energyPath = L"Skill/RidingSpear01.bmd";
		std::wstring _spikePath = L"Item/Spear02.bmd";
		bool _pathsResolved = false;

		DynamicLight *const _chargeLight;
		DynamicLight *const _impactLight;
		bool _lightsAdded = false;
		float _time = 0;

	public:
//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: public DeathStabEffect(WalkerObject caster, WalkerObject? target)
//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
		DeathStabEffect(WalkerObject *caster, WalkerObject *target);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task LoadContent()
		Task *LoadContent() override;

		void Update(GameTime *gameTime) override;

	private:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task ResolvePaths()
		Task *ResolvePaths();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private static async Task<string> ResolveModelPath(string baseName, string folder, string fallback)
		static Task<std::wstring> *ResolveModelPath(const std::wstring &baseName, const std::wstring &folder, const std::wstring &fallback);

		void UpdateWeaponTipPosition();

		void UpdateDynamicLights(int lifeInt);

		void SpawnEnergyParticles();

		void SpawnSpikeEffects();

		void ApplyVictimEffect();

		void RemoveSelf();

	public:
		virtual ~DeathStabEffect();

	private:
		class DeathStabEnergyParticle final : public ModelObject
		{
		private:
			const std::wstring _path;
			Vector3 *const _startPosition;
			Vector3 *const _targetPosition;
			float _lifeFrames = 0;
			const float _maxLife;

		public:
			virtual ~DeathStabEnergyParticle()
			{
				delete _startPosition;
				delete _targetPosition;
			}

			DeathStabEnergyParticle(const std::wstring &path, Vector3 *start, Vector3 *target, float life);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
			Task *Load() override;

			void Update(GameTime *gameTime) override;

		private:
			void RemoveSelf();
		};

	private:
		class DeathStabSpikeEffect final : public ModelObject
		{
		private:
			const std::wstring _path;
			float _lifeFrames = 0;

		public:
			DeathStabSpikeEffect(const std::wstring &path, float life);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
			Task *Load() override;

			void Update(GameTime *gameTime) override;

		private:
			void RemoveSelf();
		};
	};
}
