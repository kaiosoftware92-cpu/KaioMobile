#pragma once

#include "../Constants.h"
#include <vector>
#include <algorithm>
#include <cmath>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Graphics { class Camera; }

using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Client::Main::Objects;
using namespace Client::Main::Objects::Player;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Graphics
{
	/// <summary>
	/// Renders a single directional shadow map for the main sun light.
	/// Keeps allocations low by reusing render targets and matrices.
	/// </summary>
	class ShadowMapRenderer final
	{
	private:
		Matrix *LightView = Matrix::Identity;
		Matrix *LightProjection = Matrix::Identity;
		Matrix *LightViewProjection = Matrix::Identity;
		Vector3 *LightDirection = Vector3::Normalize(Constants::SUN_DIRECTION);

		GraphicsDevice *const _graphicsDevice;
		RenderTarget2D *_shadowMap;
		int _frameCounter = 0;
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly List<(ModelObject model, float distSq)> _casterCandidates = new(64);
		std::vector<(ModelObject model, float distSq)*> _casterCandidates = std::vector<(ModelObject model, float distSq)*>(64);
		BoundingFrustum *const _lightFrustum = new BoundingFrustum(Matrix::Identity);
		Vector3 *_lastCameraPosition = new Vector3(float::NaN, float::NaN, float::NaN);
		Vector3 *_lastCameraTarget = new Vector3(float::NaN, float::NaN, float::NaN);
		float _lastShadowDistance = float::NaN;
		bool _forceRender = true;

	public:
		Matrix *getLightView() const;
		void setLightView(Matrix *value);
		Matrix *getLightProjection() const;
		void setLightProjection(Matrix *value);
		Matrix *getLightViewProjection() const;
		void setLightViewProjection(Matrix *value);
		// Direction from light toward the world (used both for shading and the shadow-map camera forward)
		Vector3 *getLightDirection() const;
		void setLightDirection(Vector3 *value);

		RenderTarget2D *getShadowMap() const;
		bool getIsReady() const;

//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public ShadowMapRenderer(GraphicsDevice graphicsDevice)
		ShadowMapRenderer(GraphicsDevice *graphicsDevice);

		~ShadowMapRenderer();

		void EnsureRenderTarget();

		void RenderShadowMap(WorldControl *world);

		void ApplyShadowParameters(Effect *effect);

	private:
		float ComputeShadowDistance(Camera *camera);

		bool HasCameraChanged(Camera *camera, float shadowDistance);

		void UpdateLightMatrices(Camera *camera, float shadowDistance);

		static BoundingBox *ExpandBoundingBox(BoundingBox *box, float amount);
	};
}
