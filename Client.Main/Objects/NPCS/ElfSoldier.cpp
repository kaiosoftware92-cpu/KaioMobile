#include "ElfSoldier.h"
#include "../../MuGame.h"

using namespace Client::Data;
using namespace Client::Main::Content;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Objects::Wings;
using namespace Client::Main::Objects::Effects;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Extensions::Logging;

namespace Client::Main::Objects::NPCS
{

	ElfSoldier::ElfSoldier() : _logger(getAppLoggerFactory() == nullptr ? nullptr : getAppLoggerFactory()->CreateLogger<ElfSoldier*>())
	{

		_wings = new WingObject();
		_wings->setBlendMesh(0);
		_wings->setBlendMeshState(Microsoft::Xna::Framework::Graphics->BlendState.Additive);
		getChildren()->Add(_wings);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *ElfSoldier::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(L"Player/Player.bmd"));
		if (getModel() == nullptr)
		{
			_logger->LogError(L"CRITICAL: Could not load base player model 'Player/Player.bmd'. NPC cannot be animated.");
			setStatus(GameControlStatus::Error);
			return;
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await SetBodyPartsAsync(L"Player/", L"HelmMale", L"ArmorMale", L"PantMale", L"GloveMale", L"BootMale", 25);

		// Set item enhancement level +11 for all equipment parts
		getHelm()->setItemLevel(11);
		getArmor()->setItemLevel(11);
		getPants()->setItemLevel(11);
		getGloves()->setItemLevel(11);
		getBoots()->setItemLevel(11);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_wings->setModel(await BMDLoader::getInstance()->Prepare(L"Item/Wing04.bmd"));

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await NPCObject::Load();

		setAnimationSpeed(25.0f);
		setCurrentAction(static_cast<int>(PlayerAction::PlayerStopFly));
		setScale(1.0f);

		auto currentBBox = getBoundingBoxLocal();
		BoundingBox tempVar(currentBBox->Min, new Vector3(currentBBox->Max.X, currentBBox->Max.Y, currentBBox->Max.Z + 70.0f));
		setBoundingBoxLocal(&tempVar);
	}

	void ElfSoldier::HandleClick()
	{
		_logger == nullptr ? nullptr : _logger->LogInformation(L"Elf Soldier clicked - sending buff request sequence (NetworkId: {NetworkId})", getNetworkId());

		// Send complete buff sequence: TalkToNpc -> BuffRequest
		auto characterService = MuGame::getNetwork() == nullptr ? nullptr : MuGame::getNetwork()->GetCharacterService();
		if (characterService != nullptr)
		{
			_ = characterService->SendElfSoldierBuffSequenceAsync(getNetworkId());
		}
		else
		{
			_logger == nullptr ? nullptr : _logger->LogWarning(L"CharacterService is null - cannot send Elf Soldier buff sequence");
		}
	}
}
