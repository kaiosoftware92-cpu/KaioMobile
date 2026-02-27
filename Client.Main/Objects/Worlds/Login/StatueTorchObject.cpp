#include "StatueTorchObject.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controls;
using namespace Client::Main::Objects::Effects;
using namespace Client::Main::Objects::Particles;
using namespace Client::Main::Objects::Particles::Effects;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Extensions::Logging;

namespace Client::Main::Objects::Worlds::Login
{

Random *const StatueTorchObject::_random = new Random();

	StatueTorchObject::StatueTorchObject()
	{
		setHiddenMesh(0);
		setLightEnabled(true);

		_timeOffset = static_cast<float>(_random->NextDouble()) * 1000.0f;

		_dynamicLight = new DynamicLight();
		_dynamicLight->setOwner(this);
		Vector3 tempVar(1.0f, 0.75f, 0.45f);
		_dynamicLight->setColor(&tempVar);
		_dynamicLight->setRadius(350.0f);
		_dynamicLight->setIntensity(1.0f);

		Flare01Effect *tempVar2 = new Flare01Effect();
		tempVar2->setScale(2.0f);
		getChildren()->Add(tempVar2);

		Vector3 tempVar3(0, 0, 0.64f);
		Vector3 tempVar8(0, 0, 0.88f);
		Vector3 tempVar7(0, 0, 0.64f);
		Vector3 tempVar6(0, 0, 0.88f);
		Vector3 tempVar5(0, 0, 0.64f);
		Vector3 tempVar4(0, 0, 0.88f);
		getChildren()->Add(ParticleSystem::Create()->SetMaxParticles(30)->SetRegeneration(0.01f, 0.05f)->Register<FireHik01Effect*>()->UseEffect(GravityEffect::Create(&tempVar3, &tempVar4, 100.0f))->UseEffect(DurationEffect::Create(27, 32))->UseEffect(BrightEffect::Create())->SetScale(0.72f, 1.44f)->EnableRotation()->getSystem()->Register<FireHik02Effect*>()->UseEffect(GravityEffect::Create(&tempVar5, &tempVar6, 100.0f))->UseEffect(DurationEffect::Create(17, 12))->UseEffect(BrightEffect::Create())->SetScale(0.72f, 1.44f)->EnableRotation()->getSystem()->Register<FireHik03Effect*>()->UseEffect(DurationEffect::Create(17, 22))->UseEffect(GravityEffect::Create(&tempVar7, &tempVar8, 100.0f))->UseEffect(BrightEffect::Create())->SetScale(0.72f, 1.44f)->EnableRotation()->getSystem());

//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar2' statement was not added since tempVar2 was passed to a method or constructor. Handle memory management manually.
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *StatueTorchObject::Load()
	{
		auto modelPath = Path::Join(L"Object74", L"Object80.bmd");
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(modelPath));

		if (getModel() == nullptr)
		{
			_logger == nullptr ? nullptr : _logger->LogDebug(StringHelper::formatSimple(L"Can't load MapObject for model: {0}", modelPath));
		}

		// Add the dynamic light to the world's lighting system.
		if (getWorld() != nullptr)
		{
			getWorld()->getTerrain()->AddDynamicLight(_dynamicLight);
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();
	}

	void StatueTorchObject::Update(GameTime *gameTime)
	{
		ModelObject::Update(gameTime);

		// Use the unique offset time to calculate the flicker.
		float time = static_cast<float>(gameTime->TotalGameTime.TotalSeconds) + _timeOffset;

		// Calculate the flickering intensity for this frame.
		float luminosity = CalculateBaseLuminosity(time);

		// Update the light's properties.
		UpdateDynamicLight(luminosity);
	}

	void StatueTorchObject::UpdateDynamicLight(float intensity)
	{
		// The light's position is based on the object's first bone transform plus a height offset.
		// This assumes the torch flame originates from near BoneTransform[0].
		// If the model is different, this index might need to change.
		Vector3 *localPosition = getBoneTransform()[0]->Translation + new Vector3(0, 0, _flameHeight);

		_dynamicLight->setPosition(Vector3::Transform(localPosition, getWorldPosition()));
		_dynamicLight->setIntensity(intensity);
	}

	float StatueTorchObject::CalculateBaseLuminosity(float time)
	{
		return 0.9f + static_cast<float>(std::sin(time * 6.0f)) * 0.15f + static_cast<float>(std::sin(time * 11.0f)) * 0.08f;
	}

	StatueTorchObject::~StatueTorchObject()
	{
		delete _logger;
		delete _dynamicLight;
		// Remove the dynamic light from the world when the object is disposed.
		if (getWorld() != nullptr)
		{
			getWorld()->getTerrain()->RemoveDynamicLight(_dynamicLight);
		}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//		base.Dispose();
	}
}
