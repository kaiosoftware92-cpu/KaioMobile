#pragma once

#include <stdexcept>

using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Client::Main::Controllers;

namespace Client::Main::Effects
{
	class MonsterMaterialEffect
	{
	private:
		Matrix *World = Matrix::Identity;
		Matrix *View = Matrix::Identity;
		Matrix *Projection = Matrix::Identity;
		Vector3 *EyePosition = Vector3::Zero;
		Vector3 *LightDirection = new Vector3(0.707f, -0.707f, 0.0f);
		Texture2D *DiffuseTexture;
		Vector3 *GlowColor = new Vector3(1.0f, 0.8f, 0.0f);
		float GlowIntensity = 0.0f;
		float Time = 0.0f;
		bool EnableGlow = false;

		Effect *_effect;
		EffectParameter *_worldParam;
		EffectParameter *_viewParam;
		EffectParameter *_projectionParam;
		EffectParameter *_eyePositionParam;
		EffectParameter *_lightDirectionParam;
		EffectParameter *_diffuseTextureParam;
		EffectParameter *_glowColorParam;
		EffectParameter *_glowIntensityParam;
		EffectParameter *_timeParam;
		EffectParameter *_enableGlowParam;

	public:
		virtual ~MonsterMaterialEffect()
		{
			delete _effect;
			delete _worldParam;
			delete _viewParam;
			delete _projectionParam;
			delete _eyePositionParam;
			delete _lightDirectionParam;
			delete _diffuseTextureParam;
			delete _glowColorParam;
			delete _glowIntensityParam;
			delete _timeParam;
			delete _enableGlowParam;
		}

		Matrix *getWorld() const;
		void setWorld(Matrix *value);
		Matrix *getView() const;
		void setView(Matrix *value);
		Matrix *getProjection() const;
		void setProjection(Matrix *value);
		Vector3 *getEyePosition() const;
		void setEyePosition(Vector3 *value);
		Vector3 *getLightDirection() const;
		void setLightDirection(Vector3 *value);
		Texture2D *getDiffuseTexture() const;
		void setDiffuseTexture(Texture2D *value);
		Vector3 *getGlowColor() const;
		void setGlowColor(Vector3 *value);
		float getGlowIntensity() const;
		void setGlowIntensity(float value);
		float getTime() const;
		void setTime(float value);
		bool getEnableGlow() const;
		void setEnableGlow(bool value);

		MonsterMaterialEffect(GraphicsDevice *graphicsDevice);

	private:
		void CacheParameters();

	public:
		void Apply();

		EffectPass *getCurrentTechnique() const;

		void SetGlow(Vector3 *color, float intensity);

		void DisableGlow();

		// Predefined glow colors for convenience
	public:
		class GlowColors final
		{
		public:
			static Vector3 *const Gold;
			static Vector3 *const Red;
			static Vector3 *const Blue;
			static Vector3 *const Green;
			static Vector3 *const Purple;
			static Vector3 *const White;
			static Vector3 *const Orange;
		};
	};
}
