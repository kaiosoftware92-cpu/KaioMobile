//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ElfBuffMistEmitter.h"

using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Effects
{

//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public ElfBuffMistEmitter(PlayerObject owner, int boneIndex, Vector3 offset)
	ElfBuffMistEmitter::ElfBuffMistEmitter(PlayerObject *owner, int boneIndex, Vector3 *offset) : _owner((owner != nullptr) ? owner : throw std::invalid_argument("owner")), _boneIndex(boneIndex), _offset(offset), _baseEmissionRate(getEmissionRate()), _dynamicLight(new DynamicLight();
		_dynamicLight->setOwner(this);
		Vector3 tempVar(1.0f, 0.2f, 0.15f);
		_dynamicLight->setColor(&tempVar);
		_dynamicLight->setRadius(120.0f);
		_dynamicLight->setIntensity(0.6f))
		{

		setEmissionRate(30.0f);
		Vector2 tempVar2(4.0f, 4.0f);
		setSpawnRadius(&tempVar2);
		Vector2 tempVar3(0.3f, 0.4f);
		setLifetimeRange(&tempVar3);
		Vector2 tempVar4(0.65f, 1.25f);
		setScaleRange(&tempVar4);
		setUseDistanceEmissionScaling(false);
		setUseDistanceScaling(false);
		setUseConstantWorldSize(true);
		setReferenceDistance(800.0f);
		Vector2 tempVar5(-8.0f, 8.0f);
		setHorizontalVelocityRange(&tempVar5);
		Vector2 tempVar6(22.0f, 30.0f);
		setUpwardVelocityRange(&tempVar6);
		setUpwardAcceleration(10.0f);
		setScaleGrowth(0.45f);
		setMaxDistance(3200.0f);
		Vector2 tempVar7(4.0f, 4.0f);
		setWind(&tempVar7);
		Color tempVar8(240, 60, 60, 210);
		setParticleColor(&tempVar8);
		setIsTransparent(true);
		setAffectedByTransparency(true);


		// Create red dynamic light for the hand effect
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task LoadContent()
	Task *ElfBuffMistEmitter::LoadContent()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await WaterMistParticleSystem::LoadContent();

		if (getWorld() == nullptr ? nullptr : getWorld()->getTerrain() != nullptr)
		{
			_dynamicLight->setPosition(getPosition());
			getWorld()->getTerrain()->AddDynamicLight(_dynamicLight);
		}
	}

	void ElfBuffMistEmitter::Update(GameTime *gameTime)
	{
		if (!TryUpdateTransform())
		{
			return;
		}

		float dt = static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);
		if (_spawnBoostTimer > 0.0f)
		{
			_spawnBoostTimer -= dt;
		}

		UpdateEmissionState();
		UpdateColorPulse(dt);

		WaterMistParticleSystem::Update(gameTime);
	}

	bool ElfBuffMistEmitter::TryUpdateTransform()
	{
		if (_owner == nullptr || _owner->getStatus() == GameControlStatus::Disposed || _owner->getWorld() == nullptr)
		{
			RemoveSelf();
			return false;
		}

		if (_owner->getStatus() != GameControlStatus::Ready)
		{
			return true;
		}

		Matrix worldMatrix;
		if (_owner->TryGetBoneWorldMatrix(_boneIndex, worldMatrix))
		{
			setPosition(worldMatrix::Translation + _offset);
		}

		return true;
	}

	void ElfBuffMistEmitter::UpdateEmissionState()
	{
		bool shouldHide = _owner->getStatus() != GameControlStatus::Ready || _owner->getHidden() || _owner->getIsDead();

		setHidden(shouldHide);
		UpdateDynamicLightVisibility(shouldHide);

		if (shouldHide)
		{
			setEmissionRate(0.0f);
			return;
		}

		float rate = _baseEmissionRate;
		if (_spawnBoostTimer > 0.0f)
		{
			rate = MathF::Max(rate, SpawnBoostRate);
		}

		setEmissionRate(rate);
	}

	void ElfBuffMistEmitter::UpdateColorPulse(float dt)
	{
		_pulseTimer += dt;

		float pulse = MathF::Sin(_pulseTimer * 6.0f) * 0.25f + 0.75f;
		unsigned char r = static_cast<unsigned char>(Math::Clamp(220.0f + 40.0f * pulse, 0.0f, 255.0f));
		unsigned char g = static_cast<unsigned char>(Math::Clamp(35.0f + 45.0f * pulse, 0.0f, 255.0f));
		unsigned char b = static_cast<unsigned char>(Math::Clamp(35.0f + 45.0f * pulse, 0.0f, 255.0f));
		unsigned char a = static_cast<unsigned char>(Math::Clamp(170.0f + 70.0f * pulse, 0.0f, 255.0f));

		Color tempVar(r, g, b, a);
		setParticleColor(&tempVar);

		// Update dynamic light to pulse with the color
		if (_dynamicLight != nullptr)
		{
			_dynamicLight->setPosition(getPosition());
			_dynamicLight->setIntensity(0.4f + pulse * 0.4f);
			Vector3 tempVar2(0.9f + pulse * 0.1f, 0.15f + pulse * 0.1f, 0.1f + pulse * 0.1f);
			_dynamicLight->setColor(&tempVar2);
		}
	}

	void ElfBuffMistEmitter::UpdateDynamicLightVisibility(bool shouldHide)
	{
		if (_dynamicLight != nullptr)
		{
			_dynamicLight->setIntensity(shouldHide ? 0.0f : 0.6f);
		}
	}

	float ElfBuffMistEmitter::getDepth() const
	{
		return getPosition()->Y + getPosition()->Z;
	}

	void ElfBuffMistEmitter::RemoveSelf()
	{
		if (getParent() != nullptr)
		{
			getParent()->getChildren()->Remove(this);
			return;
		}

		if (getWorld() != nullptr)
		{
			getWorld()->getObjects()->Remove(this);
			return;
		}

		delete this;
	}

	ElfBuffMistEmitter::~ElfBuffMistEmitter()
	{
		delete _owner;
		delete _offset;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
