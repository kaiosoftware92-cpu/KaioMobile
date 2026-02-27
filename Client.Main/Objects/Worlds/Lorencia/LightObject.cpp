#include "LightObject.h"

using namespace Client::Data;
using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::Lorencia
{

	LightObject::LightObject()
	{
		setLightEnabled(true);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *LightObject::Load()
	{
		// var idx = (Type - (ushort)ModelType.Light01 + 1).ToString().PadLeft(2, '0');
		// Model = await BMDLoader.Instance.Prepare($"Object1/Light{idx}.bmd");
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();
	}
}
