#pragma once

#include "../EffectObject.h"
#include <string>
#include <vector>
#include <cmath>
#include <functional>

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Graphics;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{
	/// <summary>
	/// Enhanced lightning bolt between two world positions (Scroll of Lightning / AT_SKILL_THUNDER).
	/// Features: true zigzag path, branching bolts, glow, sparks, impact flash, energy coronas, dynamic lighting.
	/// </summary>
	class ScrollOfLightningEffect final : public EffectObject
	{
	private:
		static const std::wstring JointTexturePath;
		static const std::wstring EnergyTexturePath;
		static const std::wstring FlarePath;
		static const std::wstring SparkPath;
		static constexpr int MaxSegments = 12;
		static constexpr int MaxBranches = 3;
		static constexpr int MaxSparks = 16;

		const std::function<Vector3*()> _sourceProvider;
		const std::function<Vector3*()> _targetProvider;

		// Zigzag path points (screen space, calculated each frame)
		const std::vector<Vector2*> _pathPoints = std::vector<Vector2*>(MaxSegments + 1);
		const std::vector<float> _pathDepths = std::vector<float>(MaxSegments + 1);

		// Persistent offsets for zigzag (normalized -1 to 1)
		const std::vector<float> _zigzagOffsets = std::vector<float>(MaxSegments + 1);

		// Branch data
		const std::vector<std::vector<float>> _branchOffsets = std::vector<std::vector<float>>(MaxBranches);
		const std::vector<int> _branchStartSegment = std::vector<int>(MaxBranches);
		const std::vector<float> _branchAngle = std::vector<float>(MaxBranches);
		const std::vector<bool> _branchActive = std::vector<bool>(MaxBranches);
		const std::vector<float> _branchLengthRatio = std::vector<float>(MaxBranches);
		const std::vector<std::vector<Vector2*>> _branchPath = std::vector<std::vector<Vector2*>>(MaxBranches);
		const std::vector<int> _branchSegmentCount = std::vector<int>(MaxBranches);

		// Spark system - bigger, more visible
		const std::vector<Vector2*> _sparkOffsets = std::vector<Vector2*>(MaxSparks);
		const std::vector<Vector2*> _sparkVelocities = std::vector<Vector2*>(MaxSparks);
		const std::vector<float> _sparkLife = std::vector<float>(MaxSparks);
		const std::vector<float> _sparkMaxLife = std::vector<float>(MaxSparks);
		const std::vector<float> _sparkScale = std::vector<float>(MaxSparks);
		const std::vector<float> _sparkRotation = std::vector<float>(MaxSparks);
		const std::vector<int> _sparkType = std::vector<int>(MaxSparks);

		// Dynamic lights
		DynamicLight *_sourceLight;
		DynamicLight *_targetLight;
		bool _lightsAdded = false;

		Texture2D *_jointTexture;
		Texture2D *_energyTexture;
		Texture2D *_flareTexture;
		Texture2D *_sparkTexture;
		SpriteBatch *_spriteBatch;

		// Locked positions - source fixed at spawn, target can track
		Vector3 *_lockedSource;
		Vector3 *_currentTarget;
		bool _sourceInitialized = false;

		float _remaining = 0;
		float _time = 0;
		float _reshapeTimer = 0;
		float _flickerValue = 1.0f;
		float _burstTimer = 0;
		bool _isBurst = false;
		const float _duration;

		// Visual parameters
		const float _zigzagAmplitude = 50.0f;
		const float _thicknessGlow = 10.0f;
		const float _thicknessOuter = 2.2f;
		const float _thicknessInner = 0.9f;
		const float _coronaScale = 1.5f;
		const float _flashScale = 2.5f;

		// Colors
		Color *const _glowColor = new Color(0.3f, 0.45f, 0.95f, 0.2f);
		Color *const _outerColor = new Color(0.55f, 0.75f, 1.0f, 0.9f);
		Color *const _innerColor = new Color(0.97f, 0.98f, 1.0f, 1.0f);
		Color *const _branchColor = new Color(0.6f, 0.8f, 1.0f, 0.85f);
		Color *const _sparkColor = new Color(0.8f, 0.9f, 1.0f, 1.0f);

		// Light color (bright blue-white)
		Vector3 *const _lightColor = new Vector3(0.7f, 0.85f, 1.0f);

		// Corona rotation
		float _sourceCoronaRotation = 0;
		float _targetCoronaRotation = 0;

	public:
//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public ScrollOfLightningEffect(System.Func<Vector3> sourceProvider, System.Func<Vector3> targetProvider, float durationSeconds = 0.6f)
		ScrollOfLightningEffect(std::function<Vector3*()> sourceProvider, std::function<Vector3*()> targetProvider, float durationSeconds = 0.6f);

	private:
		void InitSpark(int index, bool initial = false);

	public:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task LoadContent()
		Task *LoadContent() override;

		void Update(GameTime *gameTime) override;

	private:
		void UpdateDynamicLights();

		void ReshapeBolt();

		void UpdateFlicker(float dt);

		void UpdateBranches();

		void UpdateSparks(float dt);

	public:
		void Draw(GameTime *gameTime) override;

	private:
		void BuildZigzagPath(Vector2 *start, Vector2 *dir, Vector2 *perp, float step, int segments, float sourceDepth, float targetDepth);

		float CalculateLifeAlpha();

		void DrawAllLayers(Vector2 *start, Vector2 *end, int segments, float flickerAlpha, float thicknessScale, float sourceDepth, float targetDepth);

		void DrawBoltFromPath(int segments, float thickness, Color *color);

		void DrawBranches(int mainSegments, float flickerAlpha, float thicknessScale);

		void DrawCorona(Vector2 *position, float depth, float rotation, float alpha, float scale);

		void DrawFlash(Vector2 *position, float depth, float alpha);

		void DrawSparks(Vector2 *start, Vector2 *end, int segments, float flickerAlpha);

		void UpdateBounds(Vector3 *source, Vector3 *target);

	public:
		virtual ~ScrollOfLightningEffect();
	};
}
