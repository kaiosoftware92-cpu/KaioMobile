#pragma once

#include "../EffectObject.h"
#include "../Client.Main.Objects.ModelObject.h"
#include <string>
#include <vector>
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects { class WalkerObject; }
namespace Client::Main::Objects::Effects { class HellFireCircleModel; }
namespace Client::Main::Objects::Effects { class HellFireCircleLightModel; }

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
	/// Scroll of HellFire visual effect (Skill ID 10) using original Circle models.
	/// </summary>
	class ScrollOfHellFireEffect final : public EffectObject
	{
	private:
		static const std::wstring CircleBaseName;
		static const std::wstring StoneBaseName;
		static const std::wstring SoundHellFire;
		static constexpr float ImpactZOffset = 70.0f;

		static constexpr float CircleLifeFrames = 45.0f;
		static constexpr float CircleLightLifeFrames = 40.0f;

		Vector3 *_center;
		WalkerObject *const _caster;

		std::wstring _circlePath = L"Skill/Circle.bmd";
		std::wstring _circleLightPath = L"Skill/Circle.bmd";
		const std::vector<std::wstring> _stonePaths = std::vector<std::wstring>(2);
		bool _pathsResolved = false;

//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: private HellFireCircleModel? _circle;
		HellFireCircleModel *_circle;
//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: private HellFireCircleLightModel? _circleLight;
		HellFireCircleLightModel *_circleLight;
		DynamicLight *const _impactLight;
		bool _lightsAdded = false;
		float _time = 0;

	public:
//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public ScrollOfHellFireEffect(WalkerObject caster, Vector3 center)
		ScrollOfHellFireEffect(WalkerObject *caster, Vector3 *center);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task LoadContent()
		Task *LoadContent() override;

		void Update(GameTime *gameTime) override;

	private:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task ResolvePaths()
		Task *ResolvePaths();

		void SpawnCircleEffects();

		void UpdateCircleLightStones();

		void UpdateDynamicLight(float dt);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private static async Task<string> ResolveIndexedModelPath(string baseName, int index, string fallback)
		static Task<std::wstring> *ResolveIndexedModelPath(const std::wstring &baseName, int index, const std::wstring &fallback);

		void RemoveSelf();

	public:
		virtual ~ScrollOfHellFireEffect();

	private:
		class HellFireCircleModel final : public ModelObject
		{
		private:
			const std::wstring _path;
			float _lifeFrames = 0;

		public:
			HellFireCircleModel(const std::wstring &path, float lifeFrames);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
			Task *Load() override;

			void Update(GameTime *gameTime) override;

		private:
			void RemoveSelf();
		};

	private:
		class HellFireCircleLightModel final : public ModelObject
		{
		private:
			const std::wstring _path;
			float _lifeFrames = 0;

		public:
			HellFireCircleLightModel(const std::wstring &path, float lifeFrames);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
			Task *Load() override;

			void Update(GameTime *gameTime) override;

		private:
			void RemoveSelf();
		};

	private:
		class HellFireStoneModel final : public ModelObject
		{
		private:
			const std::wstring _path;
			float _lifeFrames = 0;
			float _gravity = 0;

		public:
			HellFireStoneModel(const std::wstring &path, float lifeFrames);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
			Task *Load() override;

			void Update(GameTime *gameTime) override;

		private:
			void RemoveSelf();
		};
	};
}
