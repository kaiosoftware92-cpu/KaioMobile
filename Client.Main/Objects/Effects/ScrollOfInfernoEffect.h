#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "../EffectObject.h"
#include "../Client.Main.Objects.ModelObject.h"
#include <string>
#include <vector>
#include <cmath>
#include <optional>
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects { class WalkerObject; }
namespace Client::Main::Objects::Effects { class InfernoCoreModel; }
namespace Client::Main::Objects::Effects { class Burst; }
namespace Client::Main::Objects::Effects { class SparkParticle; }

#nullable enable
using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Graphics;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Client::Main::Objects;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{
	/// <summary>
	/// Scroll of Inferno visual effect (Skill ID 14) based on original MU client behavior.
	/// </summary>
	class ScrollOfInfernoEffect final : public EffectObject
	{
	private:
		static const std::wstring InfernoModelPath;
		static const std::wstring InfernoTexturePath;
		static const std::wstring ExplosionTexturePath;
		static const std::wstring SparkTexturePath;
		static const std::wstring StoneBaseName;
		static const std::wstring SoundInferno;

		static constexpr float RingRadius = 220.0f;
		static constexpr float ImpactZOffset = 0.0f;
		static constexpr float BombZOffset = 80.0f;
		static constexpr float CoreLifeFrames = 15.0f;
		static constexpr float BurstLifeFrames = 20.0f;
		static constexpr int BurstCount = 8;
		static constexpr int SparksPerBurst = 20;
		static constexpr int MaxSparks = BurstCount * SparksPerBurst;

		WalkerObject *const _caster;
		Vector3 *_center;
		bool _initialized = false;

		SpriteBatch *_spriteBatch = nullptr!;
		Texture2D *_infernoTexture = nullptr!;
		Texture2D *_explosionTexture = nullptr!;
		Texture2D *_sparkTexture = nullptr!;
		bool _texturesLoaded = false;

		const std::vector<std::wstring> _stonePaths = std::vector<std::wstring>(2);
		bool _stonePathsResolved = false;

//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: private InfernoCoreModel? _core;
		InfernoCoreModel *_core;

		const std::vector<Burst> _bursts = std::vector<Burst>(BurstCount);
		const std::vector<SparkParticle> _sparks = std::vector<SparkParticle>(MaxSparks);

		float _lifeFrames = CoreLifeFrames;
		float _time = 0;
		DynamicLight *const _coreLight;
		bool _lightsAdded = false;

	public:
//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public ScrollOfInfernoEffect(WalkerObject caster, Vector3 center)
		ScrollOfInfernoEffect(WalkerObject *caster, Vector3 *center);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task LoadContent()
		Task *LoadContent() override;

		void Update(GameTime *gameTime) override;

		void Draw(GameTime *gameTime) override;

	private:
		void InitializeEffect();

		void SpawnBursts();

		void SpawnBurstSparks(Vector3 *position);

		void SpawnBurstStones(Vector3 *position);

		void UpdateBursts(float factor);

		void UpdateSparks(float factor);

		void UpdateDynamicLight();

		void DrawBursts();

		void DrawExplosionSprite(Vector3 *position, float t, float alpha);

		void DrawSparks();

		void DrawSprite(Texture2D *texture, Vector3 *worldPos, Color *color, float rotation, Vector2 *scale, float scaleMultiplier = 1.0f, std::optional<Rectangle*> &source = std::nullopt);

		static float ComputeScreenScale(Vector3 *worldPos, float baseScale);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task ResolveStonePaths()
		Task *ResolveStonePaths();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private static async Task<string> ResolveIndexedModelPath(string baseName, int index, string fallback)
		static Task<std::wstring> *ResolveIndexedModelPath(const std::wstring &baseName, int index, const std::wstring &fallback);

		int FindDeadSpark();

		void RemoveSelf();

		static float RandomRange(float min, float max);

		static Vector3 *RandomUnitVector3(float zMin, float zMax);

	public:
		virtual ~ScrollOfInfernoEffect();

	private:
		class Burst
		{
		public:
			bool Active = false;
			Vector3 *Position;
			float LifeFrames = 0;
			float MaxLife = 0;
			float Rotation = 0;
			float RotationSpeed = 0;
			float Scale = 0;
			virtual ~Burst()
			{
				delete Position;
			}

		};

	private:
		class SparkParticle
		{
		public:
			bool Active = false;
			Vector3 *Position;
			Vector3 *Velocity;
			float LifeFrames = 0;
			float MaxLife = 0;
			float Rotation = 0;
			float RotationSpeed = 0;
			float Scale = 0;
			Color *Color;
			virtual ~SparkParticle()
			{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
