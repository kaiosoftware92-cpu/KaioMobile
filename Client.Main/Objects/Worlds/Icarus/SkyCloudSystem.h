#pragma once

#include "../../WorldObject.h"
#include <vector>
#include <cmath>
#include <stdexcept>
#include <optional>
#include "stringhelper.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Graphics;
using namespace Client::Main::Helpers;
using namespace Client::Main::Scenes;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::Icarus
{
	class SkyCloudParticle
	{
	private:
		int Layer = 0;

	public:
		Vector3 *Position;
		Vector3 *Velocity;
		float Life = 0;
		float MaxLife = 0;
		Color *Color;
		float Scale = 0;
		float Rotation = 0;
		float RotationSpeed = 0;
		float Alpha = 0;
		float BaseAlpha = 0;
		float AlphaVariation = 0;
		float FadeInTime = 0;
		float FadeOutTime = 0;
		float ScaleX = 0; // Fixed X scale for this particle
		float ScaleY = 0; // Fixed Y scale for this particle
		virtual ~SkyCloudParticle()
		{
			delete Position;
			delete Velocity;
			delete Color;
		}

		int getLayer() const;
		void setLayer(int value);

		SkyCloudParticle(Vector3 *position, Vector3 *velocity, float maxLife, float scale, float rotation, float rotationSpeed, int layerIndex, float initialLifeFraction = 1.0f);

		void Reset(Vector3 *position, Vector3 *velocity, float maxLife, float scale, float rotation, float rotationSpeed, int layerIndex, float initialLifeFraction = 1.0f);

		void Update(GameTime *gameTime, Vector3 *gravity, Vector3 *wind);

		bool getIsAlive() const;
	};

	class SkyCloudSystem : public WorldObject
	{
	private:
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly List<SkyCloudParticle> _particles = new List<SkyCloudParticle>();
		std::vector<SkyCloudParticle*> _particles = std::vector<SkyCloudParticle*>();
		Random *const _random = new Random();
		float _emissionTimer = 0;
		const float _emissionRate = 0.001f; // Slower emission
		const int _maxParticles = 4000; // More particles for wide pre-loading
		Texture2D *_cloudTexture;
		Texture2D *_cloudLightTexture;
		Vector3 *_wind = new Vector3(16.0f, 8.0f, 0);
		std::vector<VertexPositionColorTexture*> _vertices;
		std::vector<short> _indices;
		BasicEffect *_effect;
		bool _initialized = false;

		// Map coverage settings
		Vector2 *_mapCenter = new Vector2(1280, 1280);
		std::vector<Vector3*> _emissionPoints;

	public:
		SkyCloudSystem();

		// Cloud layer heights (constant for each layer)
	private:
		static const std::vector<float> LayerHeights;

		// Wind strength for each layer (higher = stronger wind)
		static const std::vector<Vector3*> LayerWinds;

	public:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

	private:
		void SetupEmissionPoints();

	public:
		void Update(GameTime *time) override;

	private:
		void PrewarmParticles();

		void UpdateParticles(GameTime *time);

		Vector3 *GetPlayerPosition();

		void EmitParticleFromRandomPoint(float initialLifeFraction = 1.0f, std::optional<Vector3*> &originOverride = std::nullopt);

		SkyCloudParticle *CreateParticle(Vector3 *origin, float initialLifeFraction);

		int ResolveLayerIndex(float height);

		Vector3 *GenerateEmitPosition(Vector3 *playerPos);

		float GetScaleForLayer(float layerHeight);

		bool IsPositionTooClose(Vector3 *newPosition, float minDistance);

		float CalculateRequiredDistance(Vector3 *existingPos, Vector3 *newPos, float minDistance);

	public:
		void Draw(GameTime *time) override;

	private:
		void DrawParticles(GameTime *time);

		void CreateBillboard(SkyCloudParticle *particle, int index);

	public:
		virtual ~SkyCloudSystem();
	};
}
