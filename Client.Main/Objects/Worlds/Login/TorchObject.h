#pragma once

#include "../../Client.Main.Objects.ModelObject.h"
#include <string>
#include "stringhelper.h"

using namespace Client::Main::Content;
using namespace Client::Main::Objects::Effects;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Worlds::Login
{
	class TorchObject : public ModelObject
	{
	private:
		ILogger *_logger = ModelObject::getAppLoggerFactory() == nullptr ? nullptr : ModelObject::getAppLoggerFactory()->CreateLogger<ModelObject*>();

	public:
		virtual ~TorchObject()
		{
			delete _logger;
		}

		TorchObject();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;
	};
}
