#include "CandleObject.h"

using namespace Client::Data;
using namespace Client::Main::Content;
using namespace Client::Main::Controls;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Worlds::Lorencia
{

Random *const CandleObject::_random = new Random();

	CandleObject::CandleObject()
	{
		setLightEnabled(true);
		setBlendMesh(1);

		// Initialize the unique properties for this candle instance.
		_timeOffset = static_cast<float>(_random->NextDouble()) * 1000.0f;

		_dynamicLight = new DynamicLight();
		_dynamicLight->setOwner(this);
		Vector3 tempVar(1.0f, 0.8f, 0.5f);
		_dynamicLight->setColor(&tempVar);
		_dynamicLight->setRadius(250.0f);
		_dynamicLight->setIntensity(1.2f);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *CandleObject::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(L"Object1/Candle01.bmd"));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();

		// Add the dynamic light to the world's lighting system.
		if (getWorld() != nullptr)
		{
			getWorld()->getTerrain()->AddDynamicLight(_dynamicLight);
		}
	}

	void CandleObject::Update(GameTime *gameTime)
	{
		ModelObject::Update(gameTime);

		// Use the unique offset time to calculate the flicker.
		float time = static_cast<float>(gameTime->TotalGameTime.TotalSeconds) + _timeOffset;

		// Calculate the flickering intensity for this frame.
		float luminosity = CalculateBaseLuminosity(time);

		// Update the light's properties.
		UpdateDynamicLight(luminosity);
	}

	void CandleObject::UpdateDynamicLight(float intensity)
	{
		// The light's position is the candle's world position plus a height offset for the flame.
		Vector3 tempVar(0, 0, _flameHeight);
		_dynamicLight->setPosition(getWorldPosition()->Translation + &tempVar);
		_dynamicLight->setIntensity(intensity);
	}

	float CandleObject::CalculateBaseLuminosity(float time)
	{
		return 0.9f + static_cast<float>(std::sin(time * 1.8f)) * 0.15f + static_cast<float>(std::sin(time * 3.7f)) * 0.08f;
	}

	CandleObject::~CandleObject()
	{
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
