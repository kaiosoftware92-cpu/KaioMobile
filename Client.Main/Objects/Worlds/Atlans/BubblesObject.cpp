#include "BubblesObject.h"

using namespace Client::Main::Objects::Effects;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Worlds::Atlans
{

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *BubblesObject::Load()
	{
		// Load model if needed
		//Model = await BMDLoader.Instance.Prepare($"Object8/Object{Type + 1}.bmd");
		OriginalPosition = getPosition();
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();

		// Create the bubble particle system instance
		auto bubbleSystem = new BubbleParticleSystem();
		// Set its position (for example, to match the position of BubblesObject)
		Vector3 tempVar(getPosition()->X, getPosition()->Y, getPosition()->Z);
		bubbleSystem->setPosition(&tempVar);

		// Add the bubble system to the world's object list directly
		getWorld()->getObjects()->Add(bubbleSystem);

//C# TO C++ CONVERTER TODO TASK: A 'delete bubbleSystem' statement was not added since bubbleSystem was passed to a method or constructor. Handle memory management manually.
	}

	void BubblesObject::Update(GameTime *gameTime)
	{
		ModelObject::Update(gameTime);
	}

	void BubblesObject::Draw(GameTime *gameTime)
	{
		ModelObject::Draw(gameTime);
	}
}
