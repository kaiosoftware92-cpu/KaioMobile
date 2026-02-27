#pragma once

#include "../../Client.Main.Objects.ModelObject.h"

using namespace Client::Main::Objects::Effects;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Worlds::Atlans
{
	class BubblesObject : public ModelObject
	{
	public:
		bool IsActive = false;
		Vector3 *OriginalPosition;
		float OriginalTexCoordV = 0;
		float CurrentTexCoordV = 0;

		virtual ~BubblesObject()
		{
			delete OriginalPosition;
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void Update(GameTime *gameTime) override;

		void Draw(GameTime *gameTime) override;
	};
}
