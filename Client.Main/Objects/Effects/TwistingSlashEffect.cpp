//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "TwistingSlashEffect.h"
#include "../WalkerObject.h"
#include "TwistingSlashWeaponShadow.h"
#include "../../MuGame.h"
#include "../../Constants.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controls;
using namespace Client::Main::Controllers;
using namespace Client::Main::Graphics;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{

const std::wstring TwistingSlashEffect::SlashTexturePath = L"Effect/flare01.jpg";
const std::wstring TwistingSlashEffect::GlowTexturePath = L"Effect/flare.jpg";
const std::wstring TwistingSlashEffect::CoreTexturePath = L"Effect/Shiny05.jpg";
const std::wstring TwistingSlashEffect::SparkTexturePath = L"Effect/Spark03.jpg";
const float TwistingSlashEffect::WeaponShadowTilt = MathHelper::PiOver2;

//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public TwistingSlashEffect(WalkerObject caster, float durationSeconds = 0.65f)
	TwistingSlashEffect::TwistingSlashEffect(WalkerObject *caster, float durationSeconds) : _caster((caster != nullptr) ? caster : throw std::invalid_argument("caster")), _duration(MathHelper::Clamp(durationSeconds, 0.2f, 1.5f)), _centerLight(new DynamicLight();
		_centerLight->setOwner(this);
		Vector3 tempVar(1.0f, 0.6f, 0.25f);
		_centerLight->setColor(&tempVar);
		_centerLight->setRadius(260.0f);
		_centerLight->setIntensity(1.25f)), _orbitLight(new DynamicLight();
		_orbitLight->setOwner(this);
		Vector3 tempVar2(1.0f, 0.7f, 0.35f);
		_orbitLight->setColor(&tempVar2);
		_orbitLight->setRadius(180.0f);
		_orbitLight->setIntensity(1.4f))
		{
		_remaining = _duration;

		setIsTransparent(true);
		setAffectedByTransparency(true);
		setBlendState(getBlendState()->Additive);
		setDepthState(DepthStencilState::DepthRead);

		BoundingBox tempVar3(new Vector3(-220.0f, -220.0f, -40.0f), new Vector3(220.0f, 220.0f, 220.0f));
		setBoundingBoxLocal(&tempVar3);



		for (int i = 0; i < MaxSparks; i++)
		{
			_sparks[i].Life = 0.0f;
		}

		for (int i = 0; i < BurstSparkCount; i++)
		{
			SpawnSpark();
		}

		PlayerObject *player = dynamic_cast<PlayerObject*>(_caster);
		if (player != nullptr)
		{
			auto weapon = GetWeaponSource(player);
			if (weapon != nullptr && (!weapon->getTexturePath().empty() || weapon->getModel() != nullptr))
			{
				_weaponModelPath = weapon->getTexturePath();
				_weaponItemLevel = weapon->getItemLevel();
				_weaponExcellent = weapon->getIsExcellentItem();
				_weaponAncient = weapon->getIsAncientItem();

				_weaponShadow = new TwistingSlashWeaponShadow();
				getChildren()->Add(_weaponShadow);
			}
		}
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task LoadContent()
	Task *TwistingSlashEffect::LoadContent()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await EffectObject::LoadContent();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_ = await TextureLoader::getInstance()->Prepare(SlashTexturePath);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_ = await TextureLoader::getInstance()->Prepare(GlowTexturePath);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_ = await TextureLoader::getInstance()->Prepare(CoreTexturePath);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_ = await TextureLoader::getInstance()->Prepare(SparkTexturePath);

		_spriteBatch = GraphicsManager::getInstance()->getSprite();
		Texture2D tempVar = TextureLoader.getInstance().GetTexture2D(SlashTexturePath);
		_slashTexture = (tempVar != nullptr) ? tempVar : GraphicsManager::getInstance()->getPixel();
		Texture2D tempVar2 = TextureLoader.getInstance().GetTexture2D(GlowTexturePath);
		_glowTexture = (tempVar2 != nullptr) ? tempVar2 : GraphicsManager::getInstance()->getPixel();
		Texture2D tempVar3 = TextureLoader.getInstance().GetTexture2D(CoreTexturePath);
		_coreTexture = (tempVar3 != nullptr) ? tempVar3 : GraphicsManager::getInstance()->getPixel();
		Texture2D tempVar4 = TextureLoader.getInstance().GetTexture2D(SparkTexturePath);
		_sparkTexture = (tempVar4 != nullptr) ? tempVar4 : GraphicsManager::getInstance()->getPixel();

		if (_weaponShadow != nullptr && !_weaponShadowInitialized)
		{
			_weaponShadowInitialized = true;

			if (!_weaponModelPath.empty())
			{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
				_weaponShadow->setModel(await BMDLoader::getInstance()->Prepare(_weaponModelPath));
				_weaponShadow->setItemLevel(_weaponItemLevel);
				_weaponShadow->setIsExcellentItem(_weaponExcellent);
				_weaponShadow->setIsAncientItem(_weaponAncient);
			}
			else
			{
				_weaponShadow->setHidden(true);
			}
		}

		if (getWorld() == nullptr ? nullptr : getWorld()->getTerrain() != nullptr && !_lightsAdded)
		{
			getWorld()->getTerrain()->AddDynamicLight(_centerLight);
			getWorld()->getTerrain()->AddDynamicLight(_orbitLight);
			_lightsAdded = true;
		}
	}

	void TwistingSlashEffect::Update(GameTime *gameTime)
	{
		EffectObject::Update(gameTime);
		if (getStatus() != GameControlStatus::Ready)
		{
			return;
		}

		if (_caster == nullptr || _caster->getStatus() == GameControlStatus::Disposed || _caster->getWorld() == nullptr)
		{
			RemoveSelf();
			return;
		}

		float dt = static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);
		_remaining -= dt;
		_time += dt;

		if (_remaining <= 0.0f)
		{
			RemoveSelf();
			return;
		}

		_center = _caster->getWorldPosition()->Translation + new Vector3(0.0f, 0.0f, _orbitHeight);

		float facing = _caster->getAngle()->Z;
		_spin -= dt * _spinSpeed;

		float orbitAngle = facing + _spin;
		float orbitBob = MathF::Sin(_time * 6.0f) * 12.0f;
		_orbitPosition = _center + new Vector3(MathF::Cos(orbitAngle) * _orbitRadius, MathF::Sin(orbitAngle) * _orbitRadius, orbitBob);

		UpdateWeaponShadow(orbitAngle);
		UpdateSparks(dt);
		UpdateDynamicLights();

		setPosition(_center);
	}

	void TwistingSlashEffect::Draw(GameTime *gameTime)
	{
		EffectObject::Draw(gameTime);


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
