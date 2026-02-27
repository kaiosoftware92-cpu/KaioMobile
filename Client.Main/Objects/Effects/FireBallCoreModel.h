#pragma once

#include "../Client.Main.Objects.ModelObject.h"

#nullable enable
using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{
	/// <summary>
	/// Core fireball model from original MU client (Skill/Fire.bmd).
	/// </summary>
	class FireBallCoreModel final : public ModelObject
	{
	public:
		FireBallCoreModel();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;
	};
}
