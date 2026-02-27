//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ScrollOfMeteoriteEffect.h"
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

const std::wstring ScrollOfMeteoriteEffect::CoreTexturePath = L"Effect/flare01.jpg";
const std::wstring ScrollOfMeteoriteEffect::GlowTexturePath = L"Effect/flare.jpg";
const std::wstring ScrollOfMeteoriteEffect::FireTexturePath = L"Effect/Shiny05.jpg";
const std::wstring ScrollOfMeteoriteEffect::SparkTexturePath = L"Effect/Spark03.jpg";
const std::wstring ScrollOfMeteoriteEffect::RingTexturePath = L"Effect/Shiny02.jpg";

	ScrollOfMeteoriteEffect::ScrollOfMeteoriteEffect(Vector3 *targetPosition, float durationSeconds) : _seedTarget(targetPosition), _duration(MathHelper::Clamp(durationSeconds, 0.8f, 2.5f)), _fallDuration(MathHelper::Clamp(_duration * 0.55f, 0.3f, _duration - 0.25f)), _impactDuration(MathF::Max(0.2f, _duration - _fallDuration)), _meteorLight(new DynamicLight();
		_meteorLight->setOwner(this);
		Vector3 tempVar(1.0f, 0.65f, 0.35f);
		_meteorLight->setColor(&tempVar);
		_meteorLight->setRadius(320.0f);
		_meteorLight->setIntensity(1.6f)), _impactLight(new DynamicLight();
		_impactLight->setOwner(this);
		Vector3 tempVar2(1.0f, 0.5f, 0.25f);
		_impactLight->setColor(&tempVar2);
		_impactLight->setRadius(520.0f);
		_impactLight->setIntensity(0.0f)), _ambientLight(new DynamicLight();
		_ambientLight->setOwner(this);
		Vector3 tempVar3(1.0f, 0.7f, 0.4f);
		_ambientLight->setColor(&tempVar3);
		_ambientLight->setRadius(180.0f);
		_ambientLight->setIntensity(0.0f))
		{


		setIsTransparent(true);
		setAffectedByTransparency(true);
		setBlendState(getBlendState()->Additive);
		setDepthState(DepthStencilState::DepthRead);

		BoundingBox tempVar4(new Vector3(-500.0f, -500.0f, -150.0f), new Vector3(500.0f, 500.0f, 1050.0f));
		setBoundingBoxLocal(&tempVar4);



		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task LoadContent()
	Task *ScrollOfMeteoriteEffect::LoadContent()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await EffectObject::LoadContent();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_ = await TextureLoader::getInstance()->Prepare(CoreTexturePath);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_ = await TextureLoader::getInstance()->Prepare(GlowTexturePath);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_ = await TextureLoader::getInstance()->Prepare(FireTexturePath);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_ = await TextureLoader::getInstance()->Prepare(SparkTexturePath);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_ = await TextureLoader::getInstance()->Prepare(RingTexturePath);

		_spriteBatch = GraphicsManager::getInstance()->getSprite();
		Texture2D tempVar = TextureLoader.getInstance().GetTexture2D(CoreTexturePath);
		_coreTexture = (tempVar != nullptr) ? tempVar : GraphicsManager::getInstance()->getPixel();
		Texture2D tempVar2 = TextureLoader.getInstance().GetTexture2D(GlowTexturePath);
		_glowTexture = (tempVar2 != nullptr) ? tempVar2 : GraphicsManager::getInstance()->getPixel();
		Texture2D tempVar3 = TextureLoader.getInstance().GetTexture2D(FireTexturePath);
		_fireTexture = (tempVar3 != nullptr) ? tempVar3 : GraphicsManager::getInstance()->getPixel();
		Texture2D tempVar4 = TextureLoader.getInstance().GetTexture2D(SparkTexturePath);
		_sparkTexture = (tempVar4 != nullptr) ? tempVar4 : GraphicsManager::getInstance()->getPixel();
		Texture2D tempVar5 = TextureLoader.getInstance().GetTexture2D(RingTexturePath);
		_ringTexture = (tempVar5 != nullptr) ? tempVar5 : GraphicsManager::getInstance()->getPixel();

		if (getWorld() == nullptr ? nullptr : getWorld()->getTerrain() != nullptr && !_lightsAdded)
		{
			getWorld()->getTerrain()->AddDynamicLight(_meteorLight);
			getWorld()->getTerrain()->AddDynamicLight(_impactLight);
			getWorld()->getTerrain()->AddDynamicLight(_ambientLight);
			_lightsAdded = true;
		}
	}

	void ScrollOfMeteoriteEffect::Update(GameTime *gameTime)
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

		if (!_positionsReady)
		{
			InitializePositions();
		}

		float dt = static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);
		_time += dt;

		if (_time >= _duration)
		{
			RemoveSelf();
			return;
		}

		float fallT = MathHelper::Clamp(_time / _fallDuration, 0.0f, 1.0f);
		float eased = fallT * fallT * (3.0f - 2.0f * fallT); // smoothstep for better motion
		_meteorPosition = Vector3::Lerp(_startPosition, _targetPosition, eased);

		if (!_impactTriggered && fallT >= 1.0f)
		{
			TriggerImpact();
		}

		if (_impactTriggered)
		{
			_impactAge += dt;
		}

		UpdateTrailParticles(dt);
		UpdateParticles(dt);
		UpdateDynamicLights();
	}

	void ScrollOfMeteoriteEffect::Draw(GameTime *gameTime)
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

	void ScrollOfMeteoriteEffect::DrawLayers()
	{
		float lifeAlpha = MathHelper::Clamp(1.0f - (_time - _fallDuration) / _impactDuration, 0.0f, 1.0f);
		float travelAlpha = _impactTriggered ? MathHelper::Clamp(1.0f - _impactAge / 0.15f, 0.0f, 1.0f) : 1.0f;

		if (travelAlpha > 0.0f)
		{
			DrawMeteorBody(travelAlpha * lifeAlpha);
		}

		if (_impactTriggered)
		{
			DrawImpactEffects();
		}

		DrawParticles();
	}

	void ScrollOfMeteoriteEffect::DrawMeteorBody(float alpha)
	{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
