#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "../EffectObject.h"
#include <vector>

using namespace Client::Main::Controllers;
using namespace Client::Main::Graphics;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{
	/// <summary>
	/// High-performance water mist particle system with procedural texture generation.
	/// Optimized for minimal allocations and GPU-friendly rendering.
	/// </summary>
	class WaterMistParticleSystem : public EffectObject
	{
	private:
		float EmissionRate = 8.0f;
		Vector2 *ScaleRange = new Vector2(0.4f, 0.8f);
		Vector2 *LifetimeRange = new Vector2(2.5f, 4.0f);
		Vector2 *HorizontalVelocityRange = new Vector2(-8.0f, 8.0f);
		Vector2 *UpwardVelocityRange = new Vector2(12.0f, 22.0f);
		float UpwardAcceleration = 4.0f;
		Color *ParticleColor = new Color(200, 220, 255, 180);
		Vector2 *SpawnRadius = new Vector2(6.0f, 6.0f);
		float MaxDistance = 1500.0f;
		bool UseDistanceEmissionScaling = true;
		bool UseDistanceScaling = true;
		float MinDistanceScale = 0.5f;
		float ScaleGrowth = 0.4f;
		Vector2 *Wind = Vector2::Zero;
		bool UseConstantWorldSize = false;
		float ReferenceDistance = 800.0f;

		// Fixed-size particle pool - no allocations during runtime
		static constexpr int MAX_PARTICLES = 256;

		// Structure of Arrays for cache coherency
		const std::vector<Vector3*> _positions = std::vector<Vector3*>(MAX_PARTICLES);
		const std::vector<Vector3*> _velocities = std::vector<Vector3*>(MAX_PARTICLES);
		const std::vector<float> _lives = std::vector<float>(MAX_PARTICLES);
		const std::vector<float> _maxLives = std::vector<float>(MAX_PARTICLES);
		const std::vector<float> _baseScales = std::vector<float>(MAX_PARTICLES);
		const std::vector<float> _rotations = std::vector<float>(MAX_PARTICLES);

		int _activeCount = 0;
		float _emissionAccumulator = 0;

		// Pre-generated procedural texture
		Texture2D *_texture;
		Vector2 *_textureCenter;

		// Cached random for particle emission
		Random *const _random = new Random();

		// Cached matrices to avoid per-frame allocations
		Matrix *_viewProj;
		Vector3 *_cameraPos;

		// Cached reflection for OutOfView property
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		static System::Reflection::PropertyInfo *const _outOfViewProperty;

		// === Tunable Properties ===
	public:
		float getEmissionRate() const;
		void setEmissionRate(float value);
		Vector2 *getScaleRange() const;
		void setScaleRange(Vector2 *value);
		Vector2 *getLifetimeRange() const;
		void setLifetimeRange(Vector2 *value);
		Vector2 *getHorizontalVelocityRange() const;
		void setHorizontalVelocityRange(Vector2 *value);
		Vector2 *getUpwardVelocityRange() const;
		void setUpwardVelocityRange(Vector2 *value);
		float getUpwardAcceleration() const;
		void setUpwardAcceleration(float value);
		Color *getParticleColor() const;
		void setParticleColor(Color *value);
		Vector2 *getSpawnRadius() const;
		void setSpawnRadius(Vector2 *value);
		float getMaxDistance() const;
		void setMaxDistance(float value);
		bool getUseDistanceEmissionScaling() const;
		void setUseDistanceEmissionScaling(bool value);
		bool getUseDistanceScaling() const;
		void setUseDistanceScaling(bool value);
		float getMinDistanceScale() const;
		void setMinDistanceScale(float value);
		float getScaleGrowth() const;
		void setScaleGrowth(float value);
		Vector2 *getWind() const;
		void setWind(Vector2 *value);
		/// <summary>
		/// When true, compensates for perspective so particles maintain constant size
		/// relative to 3D world objects regardless of camera distance.
		/// </summary>
		bool getUseConstantWorldSize() const;
		void setUseConstantWorldSize(bool value);
		/// <summary>
		/// Reference distance at which particle scale = 1.0 when UseConstantWorldSize is true.
		/// </summary>
		float getReferenceDistance() const;
		void setReferenceDistance(float value);

		WaterMistParticleSystem();

		Task *LoadContent() override;

		/// <summary>
		/// Generates a soft, glowing particle texture procedurally.
		/// Uses radial gradient with smooth falloff - no external assets needed.
		/// </summary>
	private:
		void GenerateProceduralTexture();

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [MethodImpl(MethodImplOptions.AggressiveInlining)] private float RandomRange(float min, float max)
		float RandomRange(float min, float max);

		/// <summary>
		/// Forces this particle system to be visible by bypassing OutOfView culling.
		/// Uses cached reflection to set the private OutOfView property.
		/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [MethodImpl(MethodImplOptions.AggressiveInlining)] private void ForceVisible()
		void ForceVisible();

		void EmitParticle();

	public:
		void Update(GameTime *gameTime) override;

	private:
		void UpdateParticles(float dt);


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
