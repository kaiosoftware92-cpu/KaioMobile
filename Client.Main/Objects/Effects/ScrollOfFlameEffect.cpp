//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ScrollOfFlameEffect.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Graphics;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{

const std::wstring ScrollOfFlameEffect::FlameTexturePath = L"Effect/Flame01.jpg";
const std::wstring ScrollOfFlameEffect::FlameFallbackTexturePath = L"Effect/firehik01.jpg";
const std::wstring ScrollOfFlameEffect::SparkTexturePath = L"Effect/Spark03.jpg";
const std::wstring ScrollOfFlameEffect::GlowTexturePath = L"Effect/flare.jpg";

	ScrollOfFlameEffect::ScrollOfFlameEffect(Vector3 *center, bool isTargeted, bool dealsDamage) : _center(center), _isTargeted(isTargeted), _dealsDamage(dealsDamage), _totalDuration(isTargeted ? TargetedDurationSeconds : AreaDurationSeconds), _targetTileX(static_cast<unsigned char>(Math::Clamp(static_cast<int>(_center->X / Constants::TERRAIN_SCALE), 0, Constants::TERRAIN_SIZE - 1))), _targetTileY(static_cast<unsigned char>(Math::Clamp(static_cast<int>(_center->Y / Constants::TERRAIN_SCALE), 0, Constants::TERRAIN_SIZE - 1))), _flameLight(new DynamicLight();
		_flameLight->setOwner(this);
		Vector3 tempVar(1.0f, 0.35f, 0.08f);
		_flameLight->setColor(&tempVar);
		_flameLight->setRadius(280.0f);
		_flameLight->setIntensity(2.0f)), _topLight(new DynamicLight();
		_topLight->setOwner(this);
		Vector3 tempVar2(1.0f, 0.4f, 0.1f);
		_topLight->setColor(&tempVar2);
		_topLight->setRadius(180.0f);
		_topLight->setIntensity(1.2f))
		{

		setIsTransparent(true);
		setAffectedByTransparency(true);
		setBlendState(getBlendState()->Additive);


		float boundSize = CylinderRadius + 120.0f;
		BoundingBox tempVar3(new Vector3(-boundSize, -boundSize, -20.0f), new Vector3(boundSize, boundSize, CylinderHeight + 200.0f));
		setBoundingBoxLocal(&tempVar3);



		setPosition(_center);

		InitializeIndices();
		InitializeGroundFlames();
		}

	void ScrollOfFlameEffect::InitializeIndices()
	{
		for (int i = 0; i < MaxQuads; i++)
		{
			int vi = i * 4;
			int ii = i * 6;
			_indices[ii] = static_cast<short>(vi);
			_indices[ii + 1] = static_cast<short>(vi + 1);
			_indices[ii + 2] = static_cast<short>(vi + 2);
			_indices[ii + 3] = static_cast<short>(vi);
			_indices[ii + 4] = static_cast<short>(vi + 2);
			_indices[ii + 5] = static_cast<short>(vi + 3);
		}
	}

	void ScrollOfFlameEffect::InitializeGroundFlames()
	{
		for (int i = 0; i < GroundFlameCount; i++)
		{
			float angle = (i / static_cast<float>(GroundFlameCount)) * MathHelper::TwoPi;
			float radius = CylinderRadius * RandomRange(0.85f, 1.05f);
			GroundFlame tempVar = GroundFlame();
			tempVar.Position = _center + new Vector3(MathF::Cos(angle) * radius, MathF::Sin(angle) * radius, 8.0f);
			tempVar.Angle = angle;
			tempVar.Phase = RandomRange(0.0f, MathHelper::TwoPi);
			_groundFlames[i] = tempVar;
		}
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task LoadContent()
	Task *ScrollOfFlameEffect::LoadContent()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await EffectObject::LoadContent();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_ = await TextureLoader::getInstance()->Prepare(FlameTexturePath);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_ = await TextureLoader::getInstance()->Prepare(FlameFallbackTexturePath);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_ = await TextureLoader::getInstance()->Prepare(SparkTexturePath);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_ = await TextureLoader::getInstance()->Prepare(GlowTexturePath);

		Texture2D tempVar = TextureLoader.getInstance().GetTexture2D(FlameTexturePath);
		Texture2D tempVar2 = TextureLoader.getInstance().GetTexture2D(FlameFallbackTexturePath);
		_flameTexture = (tempVar != nullptr) ? tempVar : (tempVar2 != nullptr) ? tempVar2 : GraphicsManager::getInstance()->getPixel();
		Texture2D tempVar3 = TextureLoader.getInstance().GetTexture2D(SparkTexturePath);
		_sparkTexture = (tempVar3 != nullptr) ? tempVar3 : GraphicsManager::getInstance()->getPixel();
		Texture2D tempVar4 = TextureLoader.getInstance().GetTexture2D(GlowTexturePath);
		_glowTexture = (tempVar4 != nullptr) ? tempVar4 : GraphicsManager::getInstance()->getPixel();

		if (getWorld() == nullptr ? nullptr : getWorld()->getTerrain() != nullptr && !_lightsAdded)
		{
			getWorld()->getTerrain()->AddDynamicLight(_flameLight);
			getWorld()->getTerrain()->AddDynamicLight(_topLight);
			_lightsAdded = true;
		}
	}

	void ScrollOfFlameEffect::Update(GameTime *gameTime)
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

		UpdateDamage(dt);

		bool isEmitting = _time < _totalDuration - FadeOutSeconds;

		if (isEmitting)
		{
			SpawnFlames(dt);
			SpawnSparks(dt);
		}

		UpdateFlames(dt);
		UpdateSparks(dt);
		UpdateDynamicLights();

		if (_time >= _totalDuration && _flameCount == 0 && _sparkCount == 0)
		{
			RemoveSelf();
		}
	}

	void ScrollOfFlameEffect::Draw(GameTime *gameTime)
	{
		EffectObject::Draw(gameTime);

		if (!getVisible() || _flameTexture == nullptr)
		{
			return;
		}

		DrawEffect();
	}

	void ScrollOfFlameEffect::DrawEffect()
	{
		auto gd = GraphicsManager::getInstance()->getGraphicsDevice();
		auto effect = GraphicsManager::getInstance()->getBasicEffect3D();
		auto camera = Camera::getInstance();
		if (camera == nullptr || effect == nullptr)
		{
			return;
		}

		// Save state
		auto prevBlend = gd->BlendState;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
