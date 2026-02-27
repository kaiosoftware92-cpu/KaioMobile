#include "PlayerMaskHelmObject.h"
#include "PlayerObject.h"
#include "HelmModelRules.h"

using namespace Client::Main::Content;
using namespace Client::Main::Models;
using namespace Microsoft::Extensions::Logging;

namespace Client::Main::Objects::Player
{

	PlayerClass PlayerMaskHelmObject::getPlayerClass() const
	{
		return _playerClass;
	}

	void PlayerMaskHelmObject::setPlayerClass(PlayerClass value)
	{
		_playerClass = value;
	} // Only set the field, no async logic here

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SetPlayerClassAsync(PlayerClass playerClass)
	Task *PlayerMaskHelmObject::SetPlayerClassAsync(PlayerClass playerClass)
	{
		if (_playerClass != playerClass)
		{
			_playerClass = playerClass;
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			await OnChangePlayerClass();
		}
		else
		{
			_logger == nullptr ? nullptr : _logger->LogDebug(std::wstring::Format(L"SetPlayerClass Warning: Attempted to set class on a null part."));
		}
	}

	PlayerMaskHelmObject::PlayerMaskHelmObject()
	{
		setRenderShadow(true); // Or false if it shouldn't cast shadows
	}

	bool PlayerMaskHelmObject::ShouldApplyItemMaterial(int meshIndex)
	{
		std::wstring tempVar = getModel().getName();
		int shellMesh = HelmModelRules::GetHelmetShellMeshIndex(getModel() == nullptr ? L"": (tempVar != nullptr) ? tempVar : L"");
		return meshIndex == shellMesh;
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task OnChangePlayerClass()
	Task *PlayerMaskHelmObject::OnChangePlayerClass()
	{
		// Determine path based on class, potentially male/female if needed
		// Assuming a single file per class for now
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Player/MaskHelmMale{0:D2}.bmd", static_cast<int>(getPlayerClass())))); // Adjust path as needed
		if (getModel() != nullptr && getStatus() == GameControlStatus::Error)
		{
			setStatus(GameControlStatus::Ready);
		}
		else if (getModel() == nullptr)
		{
			_logger == nullptr ? nullptr : _logger->LogDebug(std::wstring::Format(L"PlayerMaskHelmObject: Failed to load model for PlayerClass {0}. Path: Player/MaskHelmMale{1:D2}.bmd", static_cast<int>(getPlayerClass()), static_cast<int>(getPlayerClass())));
			setStatus(GameControlStatus::Error);
		}
	}
}
