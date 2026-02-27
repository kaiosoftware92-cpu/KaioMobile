//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ScrollOfInfernoEffect.h"
#include "../WalkerObject.h"
#include "../../Helpers/SpriteBatchScope.h"
#include "../../MuGame.h"
#include "../../Constants.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Graphics;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Client::Main::Objects;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{

const std::wstring ScrollOfInfernoEffect::InfernoModelPath = L"Skill/inferno01.bmd";
const std::wstring ScrollOfInfernoEffect::InfernoTexturePath = L"Effect/inferno.jpg";
const std::wstring ScrollOfInfernoEffect::ExplosionTexturePath = L"Effect/Explotion01.jpg";
const std::wstring ScrollOfInfernoEffect::SparkTexturePath = L"Effect/Spark03.jpg";
const std::wstring ScrollOfInfernoEffect::StoneBaseName = L"Stone";
const std::wstring ScrollOfInfernoEffect::SoundInferno = L"Sound/sFlame.wav";

//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public ScrollOfInfernoEffect(WalkerObject caster, Vector3 center)
	ScrollOfInfernoEffect::ScrollOfInfernoEffect(WalkerObject *caster, Vector3 *center) : _caster((caster != nullptr) ? caster : throw std::invalid_argument("caster")), _coreLight(new DynamicLight();
		_coreLight->setOwner(this);
		Vector3 tempVar(1.0f, 0.35f, 0.1f);
		_coreLight->setColor(&tempVar);
		_coreLight->setRadius(320.0f);
		_coreLight->setIntensity(2.1f))
		{
		_center = center;

		setIsTransparent(true);
		setAffectedByTransparency(true);
		setBlendState(getBlendState()->Additive);
		setDepthState(DepthStencilState::DepthRead);

		BoundingBox tempVar2(new Vector3(-350.0f, -350.0f, -80.0f), new Vector3(350.0f, 350.0f, 260.0f));
		setBoundingBoxLocal(&tempVar2);

		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task LoadContent()
	Task *ScrollOfInfernoEffect::LoadContent()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await EffectObject::LoadContent();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ResolveStonePaths();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_ = await TextureLoader::getInstance()->Prepare(InfernoTexturePath);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_ = await TextureLoader::getInstance()->Prepare(ExplosionTexturePath);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_ = await TextureLoader::getInstance()->Prepare(SparkTexturePath);

		_spriteBatch = GraphicsManager::getInstance()->getSprite();
		Texture2D tempVar = TextureLoader.getInstance().GetTexture2D(InfernoTexturePath);
		_infernoTexture = (tempVar != nullptr) ? tempVar : GraphicsManager::getInstance()->getPixel();
		Texture2D tempVar2 = TextureLoader.getInstance().GetTexture2D(ExplosionTexturePath);
		_explosionTexture = (tempVar2 != nullptr) ? tempVar2 : GraphicsManager::getInstance()->getPixel();
		Texture2D tempVar3 = TextureLoader.getInstance().GetTexture2D(SparkTexturePath);
		_sparkTexture = (tempVar3 != nullptr) ? tempVar3 : GraphicsManager::getInstance()->getPixel();
		_texturesLoaded = true;

		if (getWorld() == nullptr ? nullptr : getWorld()->getTerrain() != nullptr && !_lightsAdded)
		{
			getWorld()->getTerrain()->AddDynamicLight(_coreLight);
			_lightsAdded = true;
		}
	}

	void ScrollOfInfernoEffect::Update(GameTime *gameTime)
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

		if (_caster->getStatus() == GameControlStatus::Disposed || _caster->getWorld() == nullptr)
		{
			RemoveSelf();
			return;
		}

		if (!_initialized)
		{
			InitializeEffect();
		}

		float factor = FPSCounter::getInstance()->getFpsAnimationFactor();
		_time += static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);

		UpdateBursts(factor);
		UpdateSparks(factor);
		UpdateDynamicLight();

		_lifeFrames -= factor;
		if (_lifeFrames <= 0.0f)
		{
			RemoveSelf();
			return;
		}
	}

	void ScrollOfInfernoEffect::Draw(GameTime *gameTime)
	{
		EffectObject::Draw(gameTime);

		if (!_texturesLoaded || !getVisible())
		{
			return;
		}

		if (!Helpers::SpriteBatchScope::getBatchIsBegun())
		{
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (new Helpers.SpriteBatchScope(_spriteBatch, SpriteSortMode.Deferred, BlendState, SamplerState.PointClamp, DepthState))
			{
				Helpers::SpriteBatchScope tempVar = Helpers::SpriteBatchScope(_spriteBatch, SpriteSortMode::Deferred, getBlendState(), SamplerState::PointClamp, getDepthState());
				DrawBursts();
				DrawSparks();
			}
		}
		else
		{
			DrawBursts();
			DrawSparks();
		}
	}

	void ScrollOfInfernoEffect::InitializeEffect()
	{
		if (getWorld() == nullptr ? nullptr : getWorld()->getTerrain() != nullptr)
		{
			float groundZ = getWorld()->getTerrain()->RequestTerrainHeight(_center->X, _center->Y);
			_center = new Vector3(_center->X, _center->Y, groundZ + ImpactZOffset);
		}

		SoundController::getInstance()->PlayBuffer(SoundInferno);

		_core = new InfernoCoreModel(InfernoModelPath, CoreLifeFrames);
		_core->setPosition(_center);
		_core->setAngle(Vector3::Zero);
		_core->setScale(0.9f);

		getWorld() == nullptr ? nullptr : getWorld()->getObjects()->Add(_core);
		_ = _core->Load();

		SpawnBursts();
		_initialized = true;
	}

	void ScrollOfInfernoEffect::SpawnBursts()
	{
		for (int i = 0; i < BurstCount; i++)
		{
			Vector3 *angleDeg = new Vector3(0.0f, 0.0f, i * 45.0f);
			Vector3 *p = new Vector3(0.0f, -RingRadius, 0.0f);
			Matrix *matrix = MathUtils::AngleMatrix(angleDeg);
			Vector3 *rotated = MathUtils::VectorRotate(p, matrix);
			Vector3 *pos = _center + rotated;

			if (getWorld() == nullptr ? nullptr : getWorld()->getTerrain() != nullptr)
			{
				float groundZ = getWorld()->getTerrain()->RequestTerrainHeight(pos->X, pos->Y);

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
