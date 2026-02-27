#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "../EffectObject.h"
#include "../../MuGame.h"
#include <string>
#include <unordered_map>
#include <vector>
#include <optional>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects::Effects { class FlameParticle; }
namespace Client::Main::Objects::Effects { class GroundFlame; }

#nullable enable
using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Graphics;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{
	/// <summary>
	/// Flame (Scroll of Flame) effect - cylindrical fire wall with volumetric flames.
	/// Combines cylinder structure with organic rising fire particles.
	/// </summary>
	class ScrollOfFlameEffect final : public EffectObject
	{
	private:
		static constexpr unsigned short FlameSkillId = 5;

		static const std::wstring FlameTexturePath;
		static const std::wstring FlameFallbackTexturePath;
		static const std::wstring SparkTexturePath;
		static const std::wstring GlowTexturePath;

		// Timing
		static constexpr float AreaDurationSeconds = 2.2f;
		static constexpr float TargetedDurationSeconds = 1.4f;
		static constexpr float FadeOutSeconds = 0.5f;

		// Cylinder parameters - compact fire pillar
		static constexpr float CylinderRadius = 35.0f;
		static constexpr float CylinderHeight = 450.0f;
		static constexpr float CylinderThickness = 10.0f; // very tight spawn area

		// Damage (matches original client behavior: hits in radius ~150 every ~20 frames @ 25fps)
		static constexpr float DamageRadius = 150.0f;
		static constexpr float DamageTickSeconds = 20.0f / 25.0f;
		static constexpr int MaxHitTargets = 5;
		static constexpr double LastCastMatchWindowMs = 1500;

		// Flame particles - dense fire column
		static constexpr int MaxFlameParticles = 350;
		static constexpr float FlameSpawnRate = 280.0f; // per second - very dense
		static constexpr float FlameLifetimeMin = 0.55f;
		static constexpr float FlameLifetimeMax = 0.95f;
		static constexpr float FlameRiseSpeedMin = 420.0f;
		static constexpr float FlameRiseSpeedMax = 620.0f;
		static constexpr float FlameSizeMin = 28.0f;
		static constexpr float FlameSizeMax = 55.0f;
		static constexpr float FlameAcceleration = 280.0f;

		// Ground flames
		static constexpr int GroundFlameCount = 10;
		static constexpr float GroundFlameSize = 50.0f;

		// Sparks
		static constexpr int MaxSparks = 48;
		static constexpr float SparkSpawnRate = 35.0f;
		static constexpr float SparkLifetimeMin = 0.35f;
		static constexpr float SparkLifetimeMax = 0.75f;
		static constexpr float SparkRiseSpeed = 320.0f;
		static constexpr float SparkSizeMin = 16.0f;
		static constexpr float SparkSizeMax = 36.0f;

		Vector3 *const _center;
		const bool _isTargeted;
		const bool _dealsDamage;
		const float _totalDuration;
		float _time = 0;

		const unsigned char _targetTileX;
		const unsigned char _targetTileY;
		unsigned char _animationCounter = 0;
		unsigned char _hitCounter = 0;
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly System.Collections.Generic.Dictionary<ushort, float> _nextHitTimeByTarget = new();
		std::unordered_map<unsigned short, float> _nextHitTimeByTarget = std::unordered_map<unsigned short, float>();
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly System.Nullable<ILogger> _logger = MuGame.AppLoggerFactory == null ? null : MuGame.AppLoggerFactory.CreateLogger<ScrollOfFlameEffect>();
		std::optional<ILogger*> _logger = MuGame::getAppLoggerFactory() == nullptr ? std::nullopt : MuGame::getAppLoggerFactory()->CreateLogger<ScrollOfFlameEffect*>();

		Texture2D *_flameTexture = nullptr!;
		Texture2D *_sparkTexture = nullptr!;
		Texture2D *_glowTexture = nullptr!;

		// Particles
		const std::vector<FlameParticle> _flames = std::vector<FlameParticle>(MaxFlameParticles);
		int _flameCount = 0;
		float _flameSpawnTimer = 0;

		const std::vector<FlameParticle> _sparks = std::vector<FlameParticle>(MaxSparks);
		int _sparkCount = 0;
		float _sparkSpawnTimer = 0;

		// Ground flames (stationary, arranged in circle)
		const std::vector<GroundFlame> _groundFlames = std::vector<GroundFlame>(GroundFlameCount);

		// Vertex buffers
		static constexpr int MaxQuads = MaxFlameParticles + MaxSparks + GroundFlameCount + 1; // +1 for central glow
		const std::vector<VertexPositionColorTexture*> _vertices = std::vector<VertexPositionColorTexture*>(MaxQuads * 4);
		const std::vector<short> _indices = std::vector<short>(MaxQuads * 6);

		DynamicLight *const _flameLight;
		DynamicLight *const _topLight;
		bool _lightsAdded = false;

	private:
		class FlameParticle
		{
		public:
			Vector3 *Position;
			Vector3 *Velocity;
			float Age = 0;
			float Lifetime = 0;
			float Size = 0;
			float Rotation = 0;
			float RotationSpeed = 0;
			float HeightScale = 0; // for elongated flames
			virtual ~FlameParticle()
			{
				delete Position;
				delete Velocity;
			}

		};

	private:
		class GroundFlame
		{
		public:
			Vector3 *Position;
			float Angle = 0;
			float Phase = 0; // for animation offset
			virtual ~GroundFlame()
			{
				delete Position;
			}

		};

	public:
		ScrollOfFlameEffect(Vector3 *center, bool isTargeted = false, bool dealsDamage = false);


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
