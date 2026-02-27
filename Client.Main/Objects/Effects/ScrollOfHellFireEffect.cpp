//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ScrollOfHellFireEffect.h"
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

const std::wstring ScrollOfHellFireEffect::CircleBaseName = L"Circle";
const std::wstring ScrollOfHellFireEffect::StoneBaseName = L"Stone";
const std::wstring ScrollOfHellFireEffect::SoundHellFire = L"Sound/sHellFire.wav";

//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public ScrollOfHellFireEffect(WalkerObject caster, Vector3 center)
	ScrollOfHellFireEffect::ScrollOfHellFireEffect(WalkerObject *caster, Vector3 *center) : _caster((caster != nullptr) ? caster : throw std::invalid_argument("caster")), _impactLight(new DynamicLight();
		_impactLight->setOwner(this);
		Vector3 tempVar(1.0f, 0.55f, 0.25f);
		_impactLight->setColor(&tempVar);
		_impactLight->setRadius(300.0f);
		_impactLight->setIntensity(1.5f))
		{
		_center = center;

		setIsTransparent(true);
		setAffectedByTransparency(true);
		setBlendState(getBlendState()->Additive);
		setDepthState(DepthStencilState::DepthRead);

		BoundingBox tempVar2(new Vector3(-320.0f, -320.0f, -80.0f), new Vector3(320.0f, 320.0f, 200.0f));
		setBoundingBoxLocal(&tempVar2);

		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task LoadContent()
	Task *ScrollOfHellFireEffect::LoadContent()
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

	void ScrollOfHellFireEffect::Update(GameTime *gameTime)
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

		if (_circle == nullptr && getWorld() != nullptr)
		{
			SpawnCircleEffects();
		}

		UpdateCircleLightStones();
		UpdateDynamicLight(static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds));
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task ResolvePaths()
	Task *ScrollOfHellFireEffect::ResolvePaths()
	{
		if (_pathsResolved)
		{
			return;
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_circlePath = await ResolveIndexedModelPath(CircleBaseName, 1, L"Skill/Circle.bmd");
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_circleLightPath = await ResolveIndexedModelPath(CircleBaseName, 2, _circlePath);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_stonePaths[0] = await ResolveIndexedModelPath(StoneBaseName, 1, L"Skill/Stone.bmd");
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_stonePaths[1] = await ResolveIndexedModelPath(StoneBaseName, 2, _stonePaths[0]);

		_pathsResolved = true;
	}

	void ScrollOfHellFireEffect::SpawnCircleEffects()
	{
		if (getWorld() == nullptr)
		{
			return;
		}

		if (getWorld()->getTerrain() != nullptr)
		{
			float groundZ = getWorld()->getTerrain()->RequestTerrainHeight(_center->X, _center->Y);
			_center = new Vector3(_center->X, _center->Y, groundZ + ImpactZOffset);
		}
		else
		{
			_center = new Vector3(_center->X, _center->Y, _center->Z + ImpactZOffset);
		}

		SoundController::getInstance()->PlayBuffer(SoundHellFire);

		_circle = new HellFireCircleModel(_circlePath, CircleLifeFrames);
		_circle->setPosition(_center);
		_circle->setAngle(Vector3::Zero);
		_circle->setScale(1.0f);

		_circleLight = new HellFireCircleLightModel(_circleLightPath, CircleLightLifeFrames);
		_circleLight->setPosition(_center);
		_circleLight->setAngle(Vector3::Zero);
		_circleLight->setScale(1.0f);

		getWorld()->getObjects()->Add(_circle);
		getWorld()->getObjects()->Add(_circleLight);
		_ = _circle->Load();
		_ = _circleLight->Load();
	}

	void ScrollOfHellFireEffect::UpdateCircleLightStones()
	{
		if (_circleLight == nullptr || _circleLight->getStatus() != GameControlStatus::Ready)
		{
			return;
		}

		if (!FPSCounter::getInstance()->RandFPSCheck(4))
		{
			return;
		}

		Vector3 *p = new Vector3(0.0f, MuGame::getRandom()->Next(0, 300), 0.0f);
		Vector3 *angleDeg = new Vector3(0.0f, 0.0f, MuGame::getRandom()->Next(0, 360));
		Matrix *matrix = MathUtils::AngleMatrix(angleDeg);
		Vector3 *rotated = MathUtils::VectorRotate(p, matrix);
		Vector3 *position = _center + rotated;

		if (getWorld() == nullptr ? nullptr : getWorld()->getTerrain() != nullptr)
		{
			float groundZ = getWorld()->getTerrain()->RequestTerrainHeight(position->X, position->Y);
			position->Z = groundZ + ImpactZOffset;
		}
		else
		{
			position->Z += ImpactZOffset;
		}

		std::wstring stonePath = _stonePaths[MuGame::getRandom()->Next(0, _stonePaths.size())];
		auto stone = new HellFireStoneModel(stonePath, 40.0f);
		stone->setPosition(position);
		stone->setAngle(Vector3::Zero);
		stone->setScale(0.9f);

		getWorld() == nullptr ? nullptr : getWorld()->getObjects()->Add(stone);
		_ = stone->Load();

//C# TO C++ CONVERTER TODO TASK: A 'delete stone' statement was not added since stone was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete angleDeg' statement was not added since angleDeg was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete p' statement was not added since p was passed to a method or constructor. Handle memory management manually.
	}

	void ScrollOfHellFireEffect::UpdateDynamicLight(float dt)
	{
		if (getWorld() == nullptr ? nullptr : getWorld()->getTerrain() == nullptr)
		{
			return;
		}

		_time += dt;


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
