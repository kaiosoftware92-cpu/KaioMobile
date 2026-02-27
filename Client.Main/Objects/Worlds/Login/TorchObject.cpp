#include "TorchObject.h"

using namespace Client::Main::Content;
using namespace Client::Main::Objects::Effects;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Worlds::Login
{

	TorchObject::TorchObject()
	{
		setBoundingBoxColor(getColor()->Blue);
		setParentBoneLink(1);
		FlareEffect *tempVar = new FlareEffect();
		tempVar->setScale(4.0f);
		getChildren()->Add(tempVar);

//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar' statement was not added since tempVar was passed to a method or constructor. Handle memory management manually.
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *TorchObject::Load()
	{
		auto modelPath = Path::Join(std::wstring::Format(L"Object74"), std::wstring::Format(L"Object38.bmd"));

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(modelPath));

		if (getModel() == nullptr)
		{
			_logger == nullptr ? nullptr : _logger->LogDebug(StringHelper::formatSimple(L"Can't load MapObject for model: {0}", modelPath));
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();
	}
}
