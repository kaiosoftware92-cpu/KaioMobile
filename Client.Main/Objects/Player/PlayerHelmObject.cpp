#include "PlayerHelmObject.h"
#include "PlayerObject.h"
#include "HelmModelRules.h"

using namespace Client::Main::Content;
using namespace Client::Main::Models;
using namespace Microsoft::Extensions::Logging;

namespace Client::Main::Objects::Player
{

	PlayerClass PlayerHelmObject::getPlayerClass() const
	{
		return _playerClass;
	}

	void PlayerHelmObject::setPlayerClass(PlayerClass value)
	{
		_playerClass = value;
	} // Only set the field, no async logic here

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SetPlayerClassAsync(PlayerClass playerClass)
	Task *PlayerHelmObject::SetPlayerClassAsync(PlayerClass playerClass)
	{
		if (_playerClass != playerClass)
		{
			_playerClass = playerClass;
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			await OnChangePlayerClass();
		}
	}

	PlayerHelmObject::PlayerHelmObject()
	{
		setRenderShadow(true);
		// Initial class might be set later by PlayerObject
	}

	bool PlayerHelmObject::ShouldApplyItemMaterial(int meshIndex)
	{
		std::wstring tempVar = getModel().getName();
		int shellMesh = HelmModelRules::GetHelmetShellMeshIndex(getModel() == nullptr ? L"": (tempVar != nullptr) ? tempVar : L"");
		return meshIndex == shellMesh;
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task OnChangePlayerClass()
	Task *PlayerHelmObject::OnChangePlayerClass()
	{
		// Uses the PlayerClass enum value (e.g., 1 for DW) and formats it to two digits (01)
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Player/HelmClass{0:D2}.bmd", static_cast<int>(getPlayerClass()))));
		if (getModel() != nullptr && getStatus() == GameControlStatus::Error)
		{
			setStatus(GameControlStatus::Ready);
		}
		else if (getModel() == nullptr)
		{
			// Explicitly log if model failed to load for this specific class
			_logger == nullptr ? nullptr : _logger->LogDebug(std::wstring::Format(L"PlayerHelmObject: Failed to load model for PlayerClass {0}. Path: Player/HelmClass{1:D2}.bmd", static_cast<int>(getPlayerClass()), static_cast<int>(getPlayerClass())));
			setStatus(GameControlStatus::Error); // Keep error status if model is null
		}
	}
}
