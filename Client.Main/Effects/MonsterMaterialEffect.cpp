#include "MonsterMaterialEffect.h"
#include "../MuGame.h"

using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Client::Main::Controllers;

namespace Client::Main::Effects
{

	Matrix *MonsterMaterialEffect::getWorld() const
	{
		return World;
	}

	void MonsterMaterialEffect::setWorld(Matrix *value)
	{
		World = value;
	}

	Matrix *MonsterMaterialEffect::getView() const
	{
		return View;
	}

	void MonsterMaterialEffect::setView(Matrix *value)
	{
		View = value;
	}

	Matrix *MonsterMaterialEffect::getProjection() const
	{
		return Projection;
	}

	void MonsterMaterialEffect::setProjection(Matrix *value)
	{
		Projection = value;
	}

	Vector3 *MonsterMaterialEffect::getEyePosition() const
	{
		return EyePosition;
	}

	void MonsterMaterialEffect::setEyePosition(Vector3 *value)
	{
		EyePosition = value;
	}

	Vector3 *MonsterMaterialEffect::getLightDirection() const
	{
		return LightDirection;
	}

	void MonsterMaterialEffect::setLightDirection(Vector3 *value)
	{
		LightDirection = value;
	}

	Texture2D *MonsterMaterialEffect::getDiffuseTexture() const
	{
		return DiffuseTexture;
	}

	void MonsterMaterialEffect::setDiffuseTexture(Texture2D *value)
	{
		DiffuseTexture = value;
	}

	Vector3 *MonsterMaterialEffect::getGlowColor() const
	{
		return GlowColor;
	}

	void MonsterMaterialEffect::setGlowColor(Vector3 *value)
	{
		GlowColor = value;
	}

	float MonsterMaterialEffect::getGlowIntensity() const
	{
		return GlowIntensity;
	}

	void MonsterMaterialEffect::setGlowIntensity(float value)
	{
		GlowIntensity = value;
	}

	float MonsterMaterialEffect::getTime() const
	{
		return Time;
	}

	void MonsterMaterialEffect::setTime(float value)
	{
		Time = value;
	}

	bool MonsterMaterialEffect::getEnableGlow() const
	{
		return EnableGlow;
	}

	void MonsterMaterialEffect::setEnableGlow(bool value)
	{
		EnableGlow = value;
	}

	MonsterMaterialEffect::MonsterMaterialEffect(GraphicsDevice *graphicsDevice)
	{
		// Try to load from content manager first, fallback to graphics manager
		try
		{
			auto graphicsManager = GraphicsManager::getInstance();
			if (graphicsManager == nullptr ? nullptr : graphicsManager->getItemMaterialEffect() != nullptr)
			{
				// Clone the existing effect for monster use
				_effect = graphicsManager->getItemMaterialEffect()->Clone();
			}
			else
			{
				// Load directly - this should work if MonsterMaterial.fx is in Content
				auto content = MuGame::getInstance() == nullptr ? nullptr : MuGame::getInstance()->Content;
				if (content != nullptr)
				{
					_effect = content->Load<Effect*>(L"MonsterMaterial");
				}
				else
				{
					throw std::runtime_error("Could not load MonsterMaterial effect");
				}
			}
		}
		catch (...)
		{
			// Fallback: try to load from GraphicsManager
			auto graphicsManager = GraphicsManager::getInstance();
//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: _effect = graphicsManager == null ? null : (graphicsManager.ItemMaterialEffect == null ? null : graphicsManager.ItemMaterialEffect.Clone()) ?? throw new System.Exception("Could not initialize MonsterMaterialEffect");
			_effect = graphicsManager == nullptr ? nullptr : ((graphicsManager->getItemMaterialEffect() == nullptr ? nullptr : graphicsManager->getItemMaterialEffect()->Clone()) != nullptr) ? (graphicsManager->getItemMaterialEffect() == nullptr ? nullptr : graphicsManager->getItemMaterialEffect()->Clone()) : throw std::runtime_error("Could not initialize MonsterMaterialEffect");
		}

		CacheParameters();
	}

	void MonsterMaterialEffect::CacheParameters()
	{
		_worldParam = _effect->Parameters[L"World"];
		_viewParam = _effect->Parameters[L"View"];
		_projectionParam = _effect->Parameters[L"Projection"];
		_eyePositionParam = _effect->Parameters[L"EyePosition"];
		_lightDirectionParam = _effect->Parameters[L"LightDirection"];
		_diffuseTextureParam = _effect->Parameters[L"DiffuseTexture"];

		// Monster-specific parameters
		_glowColorParam = _effect->Parameters[L"GlowColor"];
		_glowIntensityParam = _effect->Parameters[L"GlowIntensity"];
		_timeParam = _effect->Parameters[L"Time"];
		_enableGlowParam = _effect->Parameters[L"EnableGlow"];
	}

	void MonsterMaterialEffect::Apply()
	{
		_worldParam == nullptr ? nullptr : _worldParam->SetValue(getWorld());
		_viewParam == nullptr ? nullptr : _viewParam->SetValue(getView());
		_projectionParam == nullptr ? nullptr : _projectionParam->SetValue(getProjection());
		_eyePositionParam == nullptr ? nullptr : _eyePositionParam->SetValue(getEyePosition());
		_lightDirectionParam == nullptr ? nullptr : _lightDirectionParam->SetValue(getLightDirection());
		_diffuseTextureParam == nullptr ? nullptr : _diffuseTextureParam->SetValue(getDiffuseTexture());

		_glowColorParam == nullptr ? nullptr : _glowColorParam->SetValue(getGlowColor());
		_glowIntensityParam == nullptr ? nullptr : _glowIntensityParam->SetValue(getGlowIntensity());
		_timeParam == nullptr ? nullptr : _timeParam->SetValue(getTime());
		_enableGlowParam == nullptr ? nullptr : _enableGlowParam->SetValue(getEnableGlow());
	}

	EffectPass *MonsterMaterialEffect::getCurrentTechnique() const
	{
		return _effect->CurrentTechnique.Passes[0];
	}

	void MonsterMaterialEffect::SetGlow(Vector3 *color, float intensity)
	{
		setGlowColor(color);
		setGlowIntensity(intensity);
		setEnableGlow(intensity > 0.0f);
	}

	void MonsterMaterialEffect::DisableGlow()
	{
		setEnableGlow(false);
		setGlowIntensity(0.0f);
	}

Vector3 *const MonsterMaterialEffect::GlowColors::Gold = new Vector3(1.0f, 0.8f, 0.0f);
Vector3 *const MonsterMaterialEffect::GlowColors::Red = new Vector3(1.0f, 0.2f, 0.2f);
Vector3 *const MonsterMaterialEffect::GlowColors::Blue = new Vector3(0.2f, 0.4f, 1.0f);
Vector3 *const MonsterMaterialEffect::GlowColors::Green = new Vector3(0.2f, 1.0f, 0.2f);
Vector3 *const MonsterMaterialEffect::GlowColors::Purple = new Vector3(0.8f, 0.2f, 1.0f);
Vector3 *const MonsterMaterialEffect::GlowColors::White = new Vector3(1.0f, 1.0f, 1.0f);
Vector3 *const MonsterMaterialEffect::GlowColors::Orange = new Vector3(1.0f, 0.5f, 0.0f);
}
