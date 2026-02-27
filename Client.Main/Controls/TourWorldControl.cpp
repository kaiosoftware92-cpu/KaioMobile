#include "TourWorldControl.h"
#include "../Constants.h"

using namespace Client::Data::CWS;
using namespace Client::Main::Controllers;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls
{

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *TourWorldControl::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await WorldControl(worldIndex)::Load();

		auto worldFolder = StringHelper::formatSimple(L"World{0}", WorldIndex);
		auto cameraWalkScriptReader = new CWSReader();
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		auto cameraWalkScript = await cameraWalkScriptReader->Load(FileSystem::combine(Constants::DataPath, worldFolder, StringHelper::formatSimple(L"CWScript{0}.cws", WorldIndex)));
		_tourController = new CameraTourController(cameraWalkScript->WayPoints, true, this);

		delete cameraWalkScriptReader;
	}

	void TourWorldControl::Update(GameTime *time)
	{
		WorldControl(worldIndex)::Update(time);
		_tourController == nullptr ? nullptr : _tourController->Update(time);
	}

	TourWorldControl::~TourWorldControl()
	{
		delete _tourController;
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//		base.Dispose();
		_tourController = nullptr;
	}
}
