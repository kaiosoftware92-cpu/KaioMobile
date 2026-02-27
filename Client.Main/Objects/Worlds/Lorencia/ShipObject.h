#pragma once

#include "../../Client.Main.Objects.ModelObject.h"
#include <string>

using namespace Client::Data;
using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::Lorencia
{
	class ShipObject : public ModelObject
	{
	public:
		ShipObject();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task LoadContent()
		Task *LoadContent() override;
	};
}
