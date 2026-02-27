//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ScrollOfIceStormEffect.h"
#include "../WalkerObject.h"
#include "../../MuGame.h"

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

const std::wstring ScrollOfIceStormEffect::BlizzardBaseName = L"Blizzard";
const std::wstring ScrollOfIceStormEffect::IceStoneBaseName = L"ice_stone0";
const std::wstring ScrollOfIceStormEffect::IceImpactBaseName = L"Ice";
const std::wstring ScrollOfIceStormEffect::SoundIceStorm1 = L"Sound/sSuddenIce1.wav";
const std::wstring ScrollOfIceStormEffect::SoundIceStorm2 = L"Sound/sSuddenIce2.wav";

//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public ScrollOfIceStormEffect(WalkerObject caster, Vector3 center)
	ScrollOfIceStormEffect::ScrollOfIceStormEffect(WalkerObject *caster, Vector3 *center) : _caster((caster != nullptr) ? caster : throw std::invalid_argument("caster")), _impactLight(new DynamicLight();
		_impactLight->setOwner(this);
		Vector3 tempVar(0.4f, 0.6f, 1.0f);
		_impactLight->setColor(&tempVar);
		_impactLight->setRadius(275.0f);
		_impactLight->setIntensity(1.1f))
		{
		_center = center;

		setIsTransparent(true);
		setAffectedByTransparency(true);
		setBlendState(getBlendState()->Additive);
		setDepthState(DepthStencilState::DepthRead);

		BoundingBox tempVar2(new Vector3(-400.0f, -400.0f, -80.0f), new Vector3(400.0f, 400.0f, 800.0f));
		setBoundingBoxLocal(&tempVar2);

		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task LoadContent()
	Task *ScrollOfIceStormEffect::LoadContent()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await EffectObject::LoadContent();
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ResolvePaths();

		if (getWorld() == nullptr ? nullptr : getWorld()->getTerrain() != nullptr && !_lightsAdded)
		{
			getWorld()->getTerrain()->AddDynamicLight(_impactLight);
			_lightsAdded = true;
		}
	}

	void ScrollOfIceStormEffect::Update(GameTime *gameTime)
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

		if (!_blizzardsSpawned && getWorld() != nullptr)
		{
			SpawnBlizzards();
			_blizzardsSpawned = true;
			_remainingLifeFrames = EffectLifeFrames;
		}

		if (_blizzardsSpawned)
		{
			float factor = FPSCounter::getInstance()->getFpsAnimationFactor();
			_remainingLifeFrames -= factor;

			if (_remainingLifeFrames <= 0.0f)
			{
				RemoveSelf();
				return;
			}
		}

		UpdateDynamicLight(static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds));
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task ResolvePaths()
	Task *ScrollOfIceStormEffect::ResolvePaths()
	{
		if (_pathsResolved)
		{
			return;
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_blizzardPath = await ResolveIndexedModelPath(BlizzardBaseName, 1, L"Skill/Blizzard.bmd");
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_iceImpactPath = await ResolveIndexedModelPath(IceImpactBaseName, 2, L"Skill/Ice2.bmd");

		for (int i = 0; i < 4; i++)
		{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			_iceStonePaths[i] = await ResolveIndexedModelPath(StringHelper::formatSimple(L"{0}{1}", IceStoneBaseName, i), 0, StringHelper::formatSimple(L"Effect/ice_stone0{0}.bmd", i));
		}

		_pathsResolved = true;
	}

	void ScrollOfIceStormEffect::SpawnBlizzards()
	{
		if (getWorld() == nullptr)
		{
			return;
		}

		if (getWorld()->getTerrain() != nullptr)
		{
			float groundZ = getWorld()->getTerrain()->RequestTerrainHeight(_center->X, _center->Y);
			_center = new Vector3(_center->X, _center->Y, groundZ);
		}

		SoundController::getInstance()->PlayBuffer(SoundIceStorm1);

		for (int i = 0; i < BlizzardCount; i++)
		{
			float offsetX = MuGame::getRandom()->Next(-180, 180);
			float offsetY = MuGame::getRandom()->Next(-180, 180);
			float spawnZ = _center->Z + 500.0f + (30.0f * i);

			Vector3 *spawnPos = new Vector3(_center->X + offsetX, _center->Y + offsetY, spawnZ);
			float scale = 0.2f + (MuGame::getRandom()->Next(0, 15) * 0.01f);

			auto blizzard = new FallingBlizzardModel(_blizzardPath, this, spawnPos);
			blizzard->setPosition(spawnPos);
			blizzard->setAngle(Vector3::Zero);
			blizzard->setScale(scale);

			getWorld()->getObjects()->Add(blizzard);
			_ = blizzard->Load();

//C# TO C++ CONVERTER TODO TASK: A 'delete blizzard' statement was not added since blizzard was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete spawnPos' statement was not added since spawnPos was passed to a method or constructor. Handle memory management manually.
		}
	}

	void ScrollOfIceStormEffect::OnBlizzardImpact(Vector3 *impactPosition)
	{
		if (getWorld() == nullptr)
		{
			return;
		}

		bool playSound = _impactCount == 0;
		_impactCount++;

		Vector3 *debrisPos = new Vector3(impactPosition->X, impactPosition->Y, impactPosition->Z + ImpactZOffset);

		std::wstring stonePath = _iceStonePaths[MuGame::getRandom()->Next(0, _iceStonePaths.size())];
		auto debris = new IceDebrisModel(stonePath);
		debris->setPosition(debrisPos);
		Vector3 tempVar(MuGame::getRandom()->Next(0, 360), MuGame::getRandom()->Next(0, 360), MuGame::getRandom()->Next(0, 360));
		debris->setAngle(&tempVar);
		debris->setScale(0.15f + (MuGame::getRandom()->Next(0, 15) * 0.01f));

		getWorld()->getObjects()->Add(debris);
		_ = debris->Load();

		auto impact = new IceImpactModel(_iceImpactPath, playSound);
		impact->setPosition(debrisPos);
		impact->setAngle(Vector3::Zero);
		impact->setScale(0.5f);

		getWorld()->getObjects()->Add(impact);

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
