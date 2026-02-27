#pragma once

#include "../EffectObject.h"
#include "../Client.Main.Objects.ModelObject.h"
#include <string>
#include <vector>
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
	/// Scroll of Ice Storm visual effect (Skill ID 39) using Blizzard models.
	/// Creates 10 cascading falling ice shards with particle trails and ground debris.
	/// </summary>
	class ScrollOfIceStormEffect final : public EffectObject
	{
	private:
		static const std::wstring BlizzardBaseName;
		static const std::wstring IceStoneBaseName;
		static const std::wstring IceImpactBaseName;
		static const std::wstring SoundIceStorm1;
		static const std::wstring SoundIceStorm2;
		static constexpr float ImpactZOffset = 80.0f;
		static constexpr int BlizzardCount = 20;
		static constexpr float EffectLifeFrames = 120.0f;

		Vector3 *_center;
		WalkerObject *const _caster;

		std::wstring _blizzardPath = L"Skill/Blizzard.bmd";
		std::wstring _iceImpactPath = L"Skill/Ice2.bmd";
		const std::vector<std::wstring> _iceStonePaths = std::vector<std::wstring>(4);
		bool _pathsResolved = false;

		DynamicLight *const _impactLight;
		bool _lightsAdded = false;
		float _time = 0;
		bool _blizzardsSpawned = false;
		int _impactCount = 0;
		float _remainingLifeFrames = 0;

	public:
//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public ScrollOfIceStormEffect(WalkerObject caster, Vector3 center)
		ScrollOfIceStormEffect(WalkerObject *caster, Vector3 *center);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task LoadContent()
		Task *LoadContent() override;

		void Update(GameTime *gameTime) override;

	private:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task ResolvePaths()
		Task *ResolvePaths();

		void SpawnBlizzards();

		void OnBlizzardImpact(Vector3 *impactPosition);

		void UpdateDynamicLight(float dt);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private static async Task<string> ResolveIndexedModelPath(string baseName, int index, string fallback)
		static Task<std::wstring> *ResolveIndexedModelPath(const std::wstring &baseName, int index, const std::wstring &fallback);

		void RemoveSelf();

	public:
		virtual ~ScrollOfIceStormEffect();

	private:
		class FallingBlizzardModel final : public ModelObject
		{
		private:
			const std::wstring _path;
			ScrollOfIceStormEffect *const _parent;
			float _lifeFrames = 0;
			float _gravity = 0;
			Vector3 *_startPosition;
			Vector3 *_lightColor;

		public:
			virtual ~FallingBlizzardModel()
			{
				delete _parent;
				delete _startPosition;
				delete _lightColor;
			}

			FallingBlizzardModel(const std::wstring &path, ScrollOfIceStormEffect *parent, Vector3 *startPos);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
			Task *Load() override;

			void Update(GameTime *gameTime) override;

		private:
			void RemoveSelf();
		};

	private:
		class IceDebrisModel final : public ModelObject
		{
		private:
			const std::wstring _path;
			float _lifeFrames = 0;

		public:
			IceDebrisModel(const std::wstring &path);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
			Task *Load() override;

			void Update(GameTime *gameTime) override;

		private:
			void RemoveSelf();
		};

	private:
		class IceImpactModel final : public ModelObject
		{
		private:
			const std::wstring _path;
			const bool _playSound;
			float _lifeFrames = 0;
			bool _soundPlayed = false;

		public:
			IceImpactModel(const std::wstring &path, bool playSound);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
			Task *Load() override;

			void Update(GameTime *gameTime) override;

		private:
			void RemoveSelf();
		};
	};
}
