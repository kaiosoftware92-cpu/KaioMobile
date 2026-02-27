//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "DeathStabEffect.h"
#include "../WalkerObject.h"
#include "../../MuGame.h"
#include "DeathStabVictimEffect.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Graphics;
using namespace Client::Main::Models;
using namespace Client::Main::Objects;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{

const std::wstring DeathStabEffect::EnergyParticleBaseName = L"RidingSpear";
const std::wstring DeathStabEffect::SpikeBaseName = L"Spear";
const std::wstring DeathStabEffect::SoundAttack = L"Sound/eRageBlow_2.wav";

//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: public DeathStabEffect(WalkerObject caster, WalkerObject? target)
//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
	DeathStabEffect::DeathStabEffect(WalkerObject *caster, WalkerObject *target) : _caster((caster != nullptr) ? caster : throw std::invalid_argument("caster")), _target(target), _chargeLight(new DynamicLight();
		_chargeLight->setOwner(this);
		Vector3 tempVar(0.65f, 0.85f, 1.0f);
		_chargeLight->setColor(&tempVar);
		_chargeLight->setRadius(220.0f);
		_chargeLight->setIntensity(1.2f)), _impactLight(new DynamicLight();
		_impactLight->setOwner(this);
		Vector3 tempVar2(0.8f, 0.95f, 1.0f);
		_impactLight->setColor(&tempVar2);
		_impactLight->setRadius(200.0f);
		_impactLight->setIntensity(0.0f))
		{

		setIsTransparent(true);
		setAffectedByTransparency(true);
		setBlendState(getBlendState()->Additive);
		setDepthState(DepthStencilState::DepthRead);

		BoundingBox tempVar3(new Vector3(-200.0f, -200.0f, -80.0f), new Vector3(200.0f, 200.0f, 200.0f));
		setBoundingBoxLocal(&tempVar3);


		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task LoadContent()
	Task *DeathStabEffect::LoadContent()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await EffectObject::LoadContent();
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ResolvePaths();

		if (getWorld() == nullptr ? nullptr : getWorld()->getTerrain() != nullptr && !_lightsAdded)
		{
			getWorld()->getTerrain()->AddDynamicLight(_chargeLight);
			getWorld()->getTerrain()->AddDynamicLight(_impactLight);
			_lightsAdded = true;
		}
	}

	void DeathStabEffect::Update(GameTime *gameTime)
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

		_time += static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);
		UpdateWeaponTipPosition();

		int lifeInt = static_cast<int>(_lifeTimeFrames);

		// Phase 1: Energy Charge (frames 12-18, counting down from 20)
		if (lifeInt >= 12 && lifeInt <= 18)
		{
			UpdateWeaponTipPosition();
			SpawnEnergyParticles();
		}

		// Phase 2: Spike Attack (frames 8-14)
		if (lifeInt >= 8 && lifeInt <= 14)
		{
			SpawnSpikeEffects();

			if (lifeInt == 12 && !_soundPlayed)
			{
				SoundController::getInstance()->PlayBuffer(SoundAttack);
				_soundPlayed = true;
			}
		}

		// Phase 3: Target Impact (frame 10)
		if (lifeInt == 10 && !_impactApplied && _target != nullptr)
		{
			ApplyVictimEffect();
			_impactApplied = true;
		}

		_lifeTimeFrames -= FPSCounter::getInstance()->getFpsAnimationFactor();

		if (_lifeTimeFrames <= 0.0f)
		{
			RemoveSelf();
		}

		UpdateDynamicLights(lifeInt);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task ResolvePaths()
	Task *DeathStabEffect::ResolvePaths()
	{
		if (_pathsResolved)
		{
			return;
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_energyPath = await ResolveModelPath(EnergyParticleBaseName, L"Skill/", L"Skill/RidingSpear01.bmd");
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_spikePath = await ResolveModelPath(SpikeBaseName, L"Item/", L"Item/Spear02.bmd");

		_pathsResolved = true;
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private static async Task<string> ResolveModelPath(string baseName, string folder, string fallback)
	Task<std::wstring> *DeathStabEffect::ResolveModelPath(const std::wstring &baseName, const std::wstring &folder, const std::wstring &fallback)
	{
		std::wstring path01 = StringHelper::formatSimple(L"{0}{1}01.bmd", folder, baseName);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		if (await BMDLoader::getInstance()->AssestExist(path01))
		{
			return path01;
		}

		std::wstring pathPlain = StringHelper::formatSimple(L"{0}{1}.bmd", folder, baseName);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		if (await BMDLoader::getInstance()->AssestExist(pathPlain))
		{
			return pathPlain;
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		if (await BMDLoader::getInstance()->AssestExist(fallback))
		{
			return fallback;
		}

		return path01;
	}

	void DeathStabEffect::UpdateWeaponTipPosition()
	{
		Vector3 *weaponOffset = new Vector3(EnergyTargetDistance * MathF::Sin(_caster->getAngle()->Z), -EnergyTargetDistance * MathF::Cos(_caster->getAngle()->Z), 120.0f);

		_weaponTipPosition = _caster->getPosition() + weaponOffset;

		delete weaponOffset;
	}

	void DeathStabEffect::UpdateDynamicLights(int lifeInt)
	{
		if (getWorld() == nullptr ? nullptr : getWorld()->getTerrain() == nullptr)
		{
			return;
		}

		float pulse = 0.8f + 0.2f * MathF::Sin(_time * 14.0f);
		bool chargeActive = lifeInt >= 8 && lifeInt <= 18;

		_chargeLight->setPosition(_weaponTipPosition);
		_chargeLight->setIntensity(chargeActive ? 1.2f * pulse : 0.0f);
		_chargeLight->setRadius(chargeActive ? 220.0f : 140.0f);

		if (_impactApplied && _target != nullptr)
		{
			Vector3 tempVar(0.0f, 0.0f, 80.0f);
			_impactLight->setPosition(_target->getPosition() + &tempVar);
			float impactAlpha = MathHelper::Clamp(_lifeTimeFrames / 10.0f, 0.0f, 1.0f);
			_impactLight->setIntensity(1.4f * impactAlpha);
			_impactLight->setRadius(200.0f + 40.0f * (1.0f - impactAlpha));
		}
		else
		{
			_impactLight->setIntensity(0.0f);
		}
	}


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
