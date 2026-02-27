#include "ChaosMachineObject.h"
#include "../../../Controls/WalkableWorldControl.h"

using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework;
using namespace Client::Main::Controllers;

namespace Client::Main::Objects::Worlds::Noria
{

	ChaosMachineObject::ChaosMachineObject()
	{
		auto startX = 0;
		auto startY = 0;
		auto startZ = 140;
		auto position = new Vector3(startX, startY, startZ);

		//Children.Add(new Warp01NPCObject() { Angle = new Vector3(0, 0, 10), Position = position });
		//Children.Add(new Warp02NPCObject() { Angle = new Vector3(0, 0, 10), Position = position });
		//Children.Add(new Warp03NPCObject() { Angle = new Vector3(0, 0, 10), Position = position });

		// Children.Add(
		//    ParticleSystem.Create()
		//       .SetMaxParticles(10)
		//       .SetRegeneration(0.01f, 0.05f)
		//       .Register<Spark03Effect>()
		//           .SetPosition(position, position)
		//           .UseEffect(GravityEffect.Create(new Vector3(0, 0, 0), new Vector3(0, 0, 2), 0))
		//           .UseEffect(DurationEffect.Create(50, 66))
		//           // .UseEffect(BrightEffect.Create())
		//           .EnableRotation()
		//           .SetScale(4f, 5f)
		//           .EnableRotation()
		//       .System
		//);

		delete position;
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *ChaosMachineObject::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Object4/Object40.bmd")));
		setBlendMesh(1);
		Vector3 tempVar(getPosition()->X, getPosition()->Y, getPosition()->Z - 40.0f);
		setPosition(&tempVar);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();
	}

	void ChaosMachineObject::Update(GameTime *gameTime)
	{
		ModelObject::Update(gameTime);

		if (!getVisible())
		{
			return;
		}

		Vector3 *listenerPosition = (static_cast<Controls::WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/nMix.wav", getPosition(), listenerPosition, 1000.0f, true);
	}
}
