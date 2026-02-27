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

#nullable enable
using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Controls;
using namespace Client::Main::Graphics;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Client::Main::Objects;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{
	/// <summary>
	/// Rageful Blow (Fury Strike) visual effect built from original MU assets:
	/// EarthQuake (Skill/EarthQuake*.bmd), flashing (Skill/flashing.bmd), tail (Skill/tail.bmd).
	/// </summary>
	class RagefulBlowEffect final : public EffectObject
	{
	private:
		static const std::wstring WaveModelPath;
		static const std::wstring TailModelPath;
		static const std::wstring EarthQuakeBasePath;

		static const std::wstring ExplosionTexturePath;
		static const std::wstring JointSparkTexturePath;
		static const std::wstring SparkTexturePath;

		static const std::wstring SoundStrike1;
		static const std::wstring SoundStrike2;
		static const std::wstring SoundStrike3;

		static constexpr float ImpactZOffset = 70.0f;
		static constexpr int ExplosionFrameCount = 16;
		static constexpr int ExplosionFrameColumns = 4;
		static constexpr int ExplosionFrameRows = 4;
		static constexpr float ExplosionLifeFrames = 20.0f;
		static constexpr int MaxJointSparks = 12;
		static constexpr int MaxSparks = 24;

		WalkerObject *const _caster;
		const std::vector<std::wstring> _earthQuakePaths = std::vector<std::wstring>(9);
		bool _earthQuakePathsResolved = false;

		Vector3 *_startPosition;
		Vector3 *_position;
		Vector3 *_ownerAngleDeg;
		Vector3 *_baseAngleDeg;
		Vector3 *_headAngleDeg;
		Vector3 *_direction;
		float _gravity = 0;
		float _lifeTimeFrames = 20.0f;
		int _subType = 0;
		bool _initialized = false;
		bool _impactTriggered = false;
		bool _tailSpawned = false;
		bool _secondaryBurstSpawned = false;

		SpriteBatch *_spriteBatch = nullptr!;
		Texture2D *_explosionTexture = nullptr!;
		Texture2D *_jointSparkTexture = nullptr!;
		Texture2D *_sparkTexture = nullptr!;
		bool _texturesLoaded = false;
		DynamicLight *const _impactLight;
		bool _lightsAdded = false;
		float _time = 0;

	private:
		class ExplosionParticle
		{
		public:
			bool Active = false;
			Vector3 *Position;
			float LifeFrames = 0;
			float Scale = 0;
			virtual ~ExplosionParticle()
			{
				delete Position;
			}

		};

	private:
		class JointSparkParticle
		{
		public:
			bool Active = false;
			Vector3 *Position;
			float LifeFrames = 0;
			float MaxLife = 0;
			float Scale = 0;
			float Rotation = 0;
			virtual ~JointSparkParticle()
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
			float Gravity = 0;
			float LifeFrames = 0;
			float MaxLife = 0;
			float Rotation = 0;
			float Scale = 0;
			virtual ~SparkParticle()
			{
				delete Position;
				delete Velocity;
			}

		};

	private:
		ExplosionParticle _explosion;
		const std::vector<JointSparkParticle> _jointSparks = std::vector<JointSparkParticle>(MaxJointSparks);
		const std::vector<SparkParticle> _sparks = std::vector<SparkParticle>(MaxSparks);

	private:
		class RagefulSubEffect : public ModelObject
		{
		private:
			std::wstring ModelPath;

		protected:

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
