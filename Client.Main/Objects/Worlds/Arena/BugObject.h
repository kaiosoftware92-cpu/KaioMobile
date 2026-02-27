#pragma once

#include "../../Client.Main.Objects.ModelObject.h"
#include <string>

using namespace Client::Data;
using namespace Client::Main::Content;

namespace Client::Main::Objects::Worlds::Arena
{
	class BugObject : public ModelObject
	{
	public:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;
	};
}
