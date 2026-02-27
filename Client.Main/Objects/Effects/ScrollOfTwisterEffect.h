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
namespace Client::Main::Objects::Effects { class TwisterStormModel; }
namespace Client::Main::Objects::Effects { class SmokeParticle; }

#nullable enable
using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Graphics;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{
	/// <summary>
	/// Scroll of Twister visual effect (Skill ID 8) based on original MU client MODEL_STORM behavior.
	/// </summary>
	class ScrollOfTwisterEffect final : public EffectObject
	{
	private:
		static constexpr unsigned short TwisterSkillId = 8;
		static const std::wstring StormBaseName;
		static const std::wstring DefaultStormPath;
		static const std::wstring SmokeTexturePath;
		static const std::wstring ThunderTexturePath;
		static const std::wstring StoneBaseName;
		static const std::wstring SoundTwister;

		static constexpr float LifeFrames = 59.0f;
		static constexpr float ImpactZOffset = 0.0f;
		static constexpr float ThunderHeight = 700.0f;
		static constexpr float ThunderOffset = 200.0f;
		static constexpr float SmokeSpawnInterval = 0.035f;
		static constexpr float SmokeSpawnRadius = 120.0f;
		static constexpr float MoveSpeed = 240.0f;
		static constexpr float StormSpinSpeed = 8.0f;

		static constexpr float DamageRadius = 150.0f;
		static constexpr float DamageTickFrames = 15.0f;
		static constexpr int MaxHitTargets = 32;
		static constexpr double LastCastMatchWindowMs = 1500;

		static constexpr int MaxSmoke = 24;
		static constexpr int MaxBolts = 4;
		static constexpr int BoltSegments = 6;
		static constexpr float BoltLifeFrames = 12.0f;

		WalkerObject *const _caster;
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly System.Nullable<Vector3> _targetPosition;
		std::optional<Vector3*> _targetPosition;
		Vector3 *_center;
		Vector3 *_moveDirection;

		std::wstring _stormPath = DefaultStormPath;
		const std::vector<std::wstring> _stonePaths = std::vector<std::wstring>(2);
		bool _pathsResolved = false;

//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: private TwisterStormModel? _storm;
		TwisterStormModel *_storm;
		float _lifeFrames = LifeFrames;
		float _time = 0;
		bool _initialized = false;
		bool _soundPlayed = false;

		SpriteBatch *_spriteBatch = nullptr!;
		Texture2D *_smokeTexture = nullptr!;
		Texture2D *_thunderTexture = nullptr!;
		bool _texturesLoaded = false;

		const std::vector<SmokeParticle> _smokes = std::vector<SmokeParticle>(MaxSmoke);
		float _smokeTimer = 0;

//C# TO C++ CONVERTER NOTE: The following call to the 'RectangularVectors' helper class reproduces the rectangular array initialization that is automatic in C#:
//ORIGINAL LINE: private readonly Vector3[,] _boltPoints = new Vector3[MaxBolts, BoltSegments + 1];
		const std::vector<std::vector<Vector3*>> _boltPoints = RectangularVectors::RectangularVector3Vector(MaxBolts, BoltSegments + 1);
		const std::vector<float> _boltLife = std::vector<float>(MaxBolts);
		const std::vector<float> _boltMaxLife = std::vector<float>(MaxBolts);

		float _damageFrameAccumulator = 0;
		unsigned char _animationCounter = 0;
		unsigned char _hitCounter = 0;
		unsigned char _castTileX = 0;
		unsigned char _castTileY = 0;

		DynamicLight *const _darkLight;
		bool _lightAdded = false;

	private:
		class SmokeParticle
		{
		public:
			Vector3 *Position;
			Vector3 *Velocity;
			float Life = 0;
			float MaxLife = 0;
			float Rotation = 0;
			float Scale = 0;
			virtual ~SmokeParticle()
			{
				delete Position;
				delete Velocity;
			}

		};

	public:
//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public ScrollOfTwisterEffect(WalkerObject caster, Vector3 center, System.Nullable<Vector3> targetPosition = null)
		ScrollOfTwisterEffect(WalkerObject *caster, Vector3 *center, std::optional<Vector3*> &targetPosition = std::nullopt);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task LoadContent()
		Task *LoadContent() override;

		void Update(GameTime *gameTime) override;

		void Draw(GameTime *gameTime) override;

	private:
		void InitializeEffect();

		void UpdateDynamicLight();

		void UpdateDamage(float frameFactor);

		void EnsureAnimationCounterInitialized();

		int CollectTargetsToHit(Span<unsigned short> *targetBuffer);

		void TrySpawnSmoke(float dt);

		void SpawnSmokeParticle();

		void UpdateSmoke(float dt);

		void DrawSmoke();

		void TrySpawnThunder();

		void SpawnThunderBolt(float offsetX);

		void BuildBoltPoints(int index, Vector3 *start, Vector3 *end);

		void UpdateBolts(float factor);

		void DrawBolts();


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
