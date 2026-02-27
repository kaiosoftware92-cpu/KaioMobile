#include "StreetLightObject.h"

using namespace Client::Data;
using namespace Client::Main::Content;
using namespace Client::Main::Controls;
using namespace Client::Main::Controls::Terrain;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::Lorencia
{

	StreetLightObject::StreetLightObject()
	{
		setLightEnabled(true);
		setBlendMesh(1);
		setBlendMeshState(getBlendState()->Additive);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *StreetLightObject::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Object1/StreetLight01.bmd")));

		// Create dynamic light for street lamp
		_dynamicLight = new DynamicLight();
		_dynamicLight->setOwner(this);
		Vector3 tempVar(1.0f, 0.9f, 0.7f);
		_dynamicLight->setColor(&tempVar);
		_dynamicLight->setRadius(300.0f);
		_dynamicLight->setIntensity(1.5f);
		_dynamicLight->setPosition(Vector3::Zero);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();
	}

	void StreetLightObject::Update(GameTime *gameTime)
	{
		ModelObject::Update(gameTime);

		// Update light position to match object position
		if (_dynamicLight != nullptr && getWorld() == nullptr ? nullptr : getWorld()->getTerrain() != nullptr)
		{
			// Position light slightly above the lamp (adjust Y offset as needed)
			// Raise light above ground along Z (height) axis
			Vector3 tempVar(0.0f, 0.0f, 200.0f);
			_dynamicLight->setPosition(getWorldPosition()->Translation + &tempVar);

			// Add to terrain lighting system once
			if (!_lightAdded)
			{
				getWorld()->getTerrain()->AddDynamicLight(_dynamicLight);
				_lightAdded = true;
			}
		}
	}

	StreetLightObject::~StreetLightObject()
	{
		delete _dynamicLight;
		if (_dynamicLight != nullptr && getWorld() == nullptr ? nullptr : getWorld()->getTerrain() != nullptr)
		{
			getWorld()->getTerrain()->RemoveDynamicLight(_dynamicLight);
			_dynamicLight = nullptr;
		}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//		base.Dispose();
	}
}
