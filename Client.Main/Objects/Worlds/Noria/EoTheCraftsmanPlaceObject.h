#pragma once

#include "../../Client.Main.Objects.ModelObject.h"
#include <string>

using namespace Client::Main::Content;
using namespace Client::Main::Graphics;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::Noria
{

	class EoTheCraftsmanPlaceObject : public ModelObject
	{
	public:
		EoTheCraftsmanPlaceObject();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void Update(GameTime *gameTime) override;

		void Draw(GameTime *gameTime) override;

		void DrawMesh(int mesh) override;
	};
}
