#include "PlayerPantObject.h"
#include "PlayerObject.h"

using namespace Client::Main::Content;
using namespace Client::Main::Models;
using namespace Microsoft::Extensions::Logging;

namespace Client::Main::Objects::Player
{

	PlayerClass PlayerPantObject::getPlayerClass() const
	{
		return _playerClass;
	}

	void PlayerPantObject::setPlayerClass(PlayerClass value)
	{
		_playerClass = value;
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SetPlayerClassAsync(PlayerClass playerClass)
	Task *PlayerPantObject::SetPlayerClassAsync(PlayerClass playerClass)
	{
		if (_playerClass != playerClass)
		{
			_playerClass = playerClass;
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			await OnChangePlayerClass();
		}
	}

	PlayerPantObject::PlayerPantObject()
	{
		setRenderShadow(true);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task OnChangePlayerClass()
	Task *PlayerPantObject::OnChangePlayerClass()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Player/PantClass{0:D2}.bmd", static_cast<int>(getPlayerClass()))));
		if (getModel() != nullptr && getStatus() == GameControlStatus::Error)
		{
			setStatus(GameControlStatus::Ready);
		}
		else if (getModel() == nullptr)
		{
			_logger == nullptr ? nullptr : _logger->LogDebug(std::wstring::Format(L"PlayerPantObject: Failed to load model for PlayerClass {0}. Path: Player/PantClass{1:D2}.bmd", static_cast<int>(getPlayerClass()), static_cast<int>(getPlayerClass())));
			setStatus(GameControlStatus::Error);
		}
	}
}
