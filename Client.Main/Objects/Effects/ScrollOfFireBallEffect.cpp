//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ScrollOfFireBallEffect.h"
#include "FireBallCoreModel.h"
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

const std::wstring ScrollOfFireBallEffect::CoreTexturePath = L"Effect/flare01.jpg";
const std::wstring ScrollOfFireBallEffect::GlowTexturePath = L"Effect/flare.jpg";
const std::wstring ScrollOfFireBallEffect::TailTexturePath = L"Effect/firehik01.jpg";
const std::wstring ScrollOfFireBallEffect::SparkTexturePath = L"Effect/Spark03.jpg";

	ScrollOfFireBallEffect::ScrollOfFireBallEffect(Vector3 *startPosition, Vector3 *targetPosition, float speed) : _startPosition(startPosition), _targetPosition(targetPosition), _duration(MathHelper::Clamp(distance / MathF::Max(1.0f, effectiveSpeed), 0.18f, 1.2f)), _totalDuration(_duration + ImpactDuration), _ballLight(new DynamicLight();
		_ballLight->setOwner(this);
		Vector3 tempVar(1.0f, 0.35f, 0.15f);
		_ballLight->setColor(&tempVar);
		_ballLight->setRadius(200.0f);
		_ballLight->setIntensity(1.2f)), _impactLight(new DynamicLight();
		_impactLight->setOwner(this);
		Vector3 tempVar2(1.0f, 0.4f, 0.2f);
		_impactLight->setColor(&tempVar2);
		_impactLight->setRadius(320.0f);
		_impactLight->setIntensity(0.0f)), _coreModel(new FireBallCoreModel();
		_coreModel->setScale(1.1f);
		_coreModel->setPosition(Vector3::Zero))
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

		float effectiveSpeed = MathHelper::Clamp(speed, 600.0f, 4200.0f);

		setIsTransparent(true);
		setAffectedByTransparency(true);
		setBlendState(getBlendState()->Additive);
		setDepthState(DepthStencilState::DepthRead);

		BoundingBox tempVar3(new Vector3(-160.0f, -160.0f, -120.0f), new Vector3(160.0f, 160.0f, 160.0f));
		setBoundingBoxLocal(&tempVar3);



		getChildren()->Add(_coreModel);
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task LoadContent()
	Task *ScrollOfFireBallEffect::LoadContent()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await EffectObject::LoadContent();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_ = await TextureLoader::getInstance()->Prepare(CoreTexturePath);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_ = await TextureLoader::getInstance()->Prepare(GlowTexturePath);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_ = await TextureLoader::getInstance()->Prepare(TailTexturePath);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_ = await TextureLoader::getInstance()->Prepare(SparkTexturePath);

		_spriteBatch = GraphicsManager::getInstance()->getSprite();
		Texture2D tempVar = TextureLoader.getInstance().GetTexture2D(CoreTexturePath);
		_coreTexture = (tempVar != nullptr) ? tempVar : GraphicsManager::getInstance()->getPixel();
		Texture2D tempVar2 = TextureLoader.getInstance().GetTexture2D(GlowTexturePath);
		_glowTexture = (tempVar2 != nullptr) ? tempVar2 : GraphicsManager::getInstance()->getPixel();
		Texture2D tempVar3 = TextureLoader.getInstance().GetTexture2D(TailTexturePath);
		_tailTexture = (tempVar3 != nullptr) ? tempVar3 : GraphicsManager::getInstance()->getPixel();
		Texture2D tempVar4 = TextureLoader.getInstance().GetTexture2D(SparkTexturePath);
		_sparkTexture = (tempVar4 != nullptr) ? tempVar4 : GraphicsManager::getInstance()->getPixel();

		if (getWorld() == nullptr ? nullptr : getWorld()->getTerrain() != nullptr && !_lightsAdded)
		{
			getWorld()->getTerrain()->AddDynamicLight(_ballLight);
			getWorld()->getTerrain()->AddDynamicLight(_impactLight);
			_lightsAdded = true;
		}
	}

	void ScrollOfFireBallEffect::Update(GameTime *gameTime)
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
		_spin += dt * 6.5f;

		float travelAlpha = _impactTriggered ? MathHelper::Clamp(1.0f - _impactAge / 0.1f, 0.0f, 1.0f) : 1.0f;
		_coreModel->setAlpha(travelAlpha);
		Vector3 tempVar(0.0f, 0.0f, _spin);
		_coreModel->setAngle(&tempVar);
		_coreModel->setLight(new Vector3(1.0f, 0.35f, 0.15f) * (0.7f + 0.3f * MathF::Sin(_time * 16.0f)));
		_coreModel->setBlendMeshLight(0.75f + 0.25f * MathF::Sin(_time * 12.0f));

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

	void ScrollOfFireBallEffect::Draw(GameTime *gameTime)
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

	void ScrollOfFireBallEffect::DrawLayers()
	{
		float travelAlpha = _impactTriggered ? MathHelper::Clamp(1.0f - _impactAge / 0.1f, 0.0f, 1.0f) : 1.0f;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
