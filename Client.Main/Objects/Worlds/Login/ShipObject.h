#pragma once

#include "../../Client.Main.Objects.ModelObject.h"
#include "stringhelper.h"

using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Client::Main::Controllers;
using namespace Microsoft::Xna::Framework;
using namespace Client::Main::Graphics;

namespace Client::Main::Objects::Worlds::Login
{
	class ShipObject : public ModelObject
	{
	public:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void DrawMesh(int mesh) override;
	};

}
