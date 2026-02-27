#pragma once

#include "../Client.Main.Objects.ModelObject.h"
#include <string>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects::Player { class PlayerObject; }

using namespace Client::Main::Content;
using namespace Client::Main::Models;
using namespace Microsoft::Extensions::Logging;

namespace Client::Main::Objects::Player
{
	class PlayerGloveObject : public ModelObject
	{
	private:
		PlayerClass _playerClass = static_cast<PlayerClass>(0);
	public:
		virtual ~PlayerGloveObject()
		{
			delete _logger;
		}

		PlayerClass getPlayerClass() const;
		void setPlayerClass(PlayerClass value);

	private:
		ILogger *_logger = ModelObject::getAppLoggerFactory() == nullptr ? nullptr : ModelObject::getAppLoggerFactory()->CreateLogger<PlayerObject*>();

	public:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SetPlayerClassAsync(PlayerClass playerClass)
		Task *SetPlayerClassAsync(PlayerClass playerClass);

		PlayerGloveObject();

	private:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task OnChangePlayerClass()
		Task *OnChangePlayerClass();
	};
}
