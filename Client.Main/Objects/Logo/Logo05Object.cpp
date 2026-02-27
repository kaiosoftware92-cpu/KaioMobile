#include "Logo05Object.h"

using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Logo
{

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task LoadContent()
	Task *Logo05Object::LoadContent()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(L"Logo/Card04.bmd"));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::LoadContent();
	}
}
