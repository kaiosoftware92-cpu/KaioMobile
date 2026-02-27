//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ScrollOfEnergyBallEffect.h"
#include "../../MuGame.h"
#include "../../Constants.h"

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

const std::wstring ScrollOfEnergyBallEffect::EnergyTexturePath = L"Effect/Thunder01.OZJ";
const std::wstring ScrollOfEnergyBallEffect::GlowTexturePath = L"Effect/flare.OZJ";
const std::wstring ScrollOfEnergyBallEffect::SparkTexturePath = L"Effect/Spark03.OZJ";

	ScrollOfEnergyBallEffect::ScrollOfEnergyBallEffect(Vector3 *startPosition, Vector3 *targetPosition, float speed) : _startPosition(startPosition), _targetPosition(targetPosition), _duration(MathHelper::Clamp(distance / MathF::Max(1.0f, effectiveSpeed), 0.16f, 1.1f)), _totalDuration(_duration + ImpactDuration), _ballLight(new DynamicLight();
		_ballLight->setOwner(this);
		Vector3 tempVar(0.25f, 0.6f, 1.0f);
		_ballLight->setColor(&tempVar);
		_ballLight->setRadius(180.0f);
		_ballLight->setIntensity(1.05f)), _impactLight(new DynamicLight();
		_impactLight->setOwner(this);
		Vector3 tempVar2(0.25f, 0.55f, 1.0f);
		_impactLight->setColor(&tempVar2);
		_impactLight->setRadius(280.0f);
		_impactLight->setIntensity(0.0f))
		{
		_currentPosition = startPosition;

		Vector3 *delta = targetPosition - startPosition;
		float distance = delta->Length();
		if (distance > 0.001f)
		{
			_direction = delta / distance;
		}
		else
		{
			_direction = Vector3::UnitY;
		}

		float effectiveSpeed = MathHelper::Clamp(speed, 800.0f, 4600.0f);

		setIsTransparent(true);
		setAffectedByTransparency(true);
		setBlendState(getBlendState()->Additive);
		setDepthState(DepthStencilState::DepthRead);

		BoundingBox tempVar3(new Vector3(-140.0f, -140.0f, -120.0f), new Vector3(140.0f, 140.0f, 140.0f));
		setBoundingBoxLocal(&tempVar3);


		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task LoadContent()
	Task *ScrollOfEnergyBallEffect::LoadContent()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await EffectObject::LoadContent();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_ = await TextureLoader::getInstance()->Prepare(EnergyTexturePath);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_ = await TextureLoader::getInstance()->Prepare(GlowTexturePath);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_ = await TextureLoader::getInstance()->Prepare(SparkTexturePath);

		_spriteBatch = GraphicsManager::getInstance()->getSprite();
		Texture2D tempVar = TextureLoader.getInstance().GetTexture2D(EnergyTexturePath);
		_energyTexture = (tempVar != nullptr) ? tempVar : GraphicsManager::getInstance()->getPixel();
		Texture2D tempVar2 = TextureLoader.getInstance().GetTexture2D(GlowTexturePath);
		_glowTexture = (tempVar2 != nullptr) ? tempVar2 : GraphicsManager::getInstance()->getPixel();
		Texture2D tempVar3 = TextureLoader.getInstance().GetTexture2D(SparkTexturePath);
		_sparkTexture = (tempVar3 != nullptr) ? tempVar3 : GraphicsManager::getInstance()->getPixel();

		if (getWorld() == nullptr ? nullptr : getWorld()->getTerrain() != nullptr && !_lightsAdded)
		{
			getWorld()->getTerrain()->AddDynamicLight(_ballLight);
			getWorld()->getTerrain()->AddDynamicLight(_impactLight);
			_lightsAdded = true;
		}
	}

	void ScrollOfEnergyBallEffect::Update(GameTime *gameTime)
	{
		EffectObject::Update(gameTime);

		if (getStatus() == GameControlStatus::NonInitialized)
		{
			_ = Load();
		}

		if (getStatus() != GameControlStatus::Ready)
		{
			return;
		}

		float dt = static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);
		_time += dt;
		_spin += dt * 7.5f;

		if (_time <= _duration)
		{
			float t = MathHelper::Clamp(_time / _duration, 0.0f, 1.0f);
			float eased = 1.0f - MathF::Pow(1.0f - t, 2.0f);
			_currentPosition = Vector3::Lerp(_startPosition, _targetPosition, eased);
			SpawnTrailSparks(dt);
		}
		else
		{
			if (!_impactTriggered)
			{
				TriggerImpact();
			}

			_impactAge += dt;
		}

		UpdateSparks(dt);
		UpdateDynamicLights();

		setPosition(_currentPosition);

		if (_time >= _totalDuration)
		{
			RemoveSelf();
		}
	}

	void ScrollOfEnergyBallEffect::Draw(GameTime *gameTime)
	{
		EffectObject::Draw(gameTime);

		if (!getVisible() || _spriteBatch == nullptr)
		{
			return;
		}

		if (!SpriteBatchScope::getBatchIsBegun())
		{
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (new SpriteBatchScope(_spriteBatch, SpriteSortMode.Deferred, BlendState, SamplerState.LinearClamp, DepthState))
			{
				SpriteBatchScope tempVar = SpriteBatchScope(_spriteBatch, SpriteSortMode::Deferred, getBlendState(), SamplerState::LinearClamp, getDepthState());
				DrawLayers();
			}
		}
		else
		{
			DrawLayers();
		}
	}

	void ScrollOfEnergyBallEffect::DrawLayers()
	{
		float travelAlpha = _impactTriggered ? MathHelper::Clamp(1.0f - _impactAge / 0.08f, 0.0f, 1.0f) : 1.0f;
		float pulse = 0.85f + 0.15f * MathF::Sin(_time * 18.0f);

		if (travelAlpha > 0.0f)
		{
			DrawTail(travelAlpha);
			DrawBall(travelAlpha * pulse);
		}

		if (_impactTriggered)
		{
			DrawImpactFlash();
		}

		DrawSparks();
	}

	void ScrollOfEnergyBallEffect::DrawBall(float alpha)
	{
		float orbit = _spin * 1.6f;
		float orbitRadius = 12.0f + 4.0f * MathF::Sin(_spin * 1.4f);
		Vector3 *orbitOffset = new Vector3(MathF::Cos(orbit) * orbitRadius, MathF::Sin(orbit) * orbitRadius, MathF::Sin(orbit * 1.2f) * 5.0f);

		Vector2 tempVar(0.95f, 0.95f);
		DrawSprite(_energyTexture, _currentPosition, _coreColor * alpha, _spin * 2.2f, &tempVar, VisualScale);

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
