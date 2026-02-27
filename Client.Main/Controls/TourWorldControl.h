#pragma once

#include "WorldControl.h"
#include "stringhelper.h"
#include "tangible_filesystem.h"

using namespace Client::Data::CWS;
using namespace Client::Main::Controllers;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls
{
	class TourWorldControl(short worldIndex) : public WorldControl(worldIndex)
	{
	private:
		CameraTourController *_tourController;

	public:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void Update(GameTime *time) override;

		virtual ~TourWorldControl();
	};
}
