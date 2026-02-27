#include "Giant.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{

	Giant::Giant()
	{
		setRenderShadow(true);
		setScale(1.6f);
		_rightHandWeapon = new WeaponObject();
		_rightHandWeapon->setLinkParentAnimation(false);
		_rightHandWeapon->setParentBoneLink(41);
		_leftHandWeapon = new WeaponObject();
		_leftHandWeapon->setLinkParentAnimation(false);
		_leftHandWeapon->setParentBoneLink(32);
		getChildren()->Add(_rightHandWeapon);
		getChildren()->Add(_leftHandWeapon);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *Giant::Load()
	{
		// Model Loading Type: 5 -> File Number: 5 + 1 = 6
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster06.bmd")));
		auto item = ItemDatabase::GetItemDefinition(1, 2); // Double Axe
		if (item != nullptr)
		{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			_rightHandWeapon->setModel(await BMDLoader::getInstance()->Prepare(item->TexturePath));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			_leftHandWeapon->setModel(await BMDLoader::getInstance()->Prepare(item->TexturePath));
		}
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load(); // Important that base.Load() is called before accessing Model.Actions

		if (getModel() != nullptr && !getModel()->getActions().empty())
		{
			_logger == nullptr ? nullptr : _logger->LogDebug(StringHelper::formatSimple(L"Setting speeds for Giant (Model: {0})", getModel()->getName()));

			SetActionSpeed(MonsterActionType::Stop1, 0.25f);
			SetActionSpeed(MonsterActionType::Stop2, 0.20f);
			SetActionSpeed(MonsterActionType::Walk, 0.34f);
			SetActionSpeed(MonsterActionType::Attack1, 0.33f);
			SetActionSpeed(MonsterActionType::Attack2, 0.33f);
			SetActionSpeed(MonsterActionType::Shock, 0.5f);
			SetActionSpeed(MonsterActionType::Die, 0.55f);
			// If a Run action exists, set its default speed
			// SetActionSpeed(MonsterActionType.Run, DEFAULT_RUN_SPEED);

			_logger == nullptr ? nullptr : _logger->LogDebug(L" - Giant uses default animation speeds.");

			// --- Step 2: (Optional) Set Loop for Die ---
			int dieActionIndex = static_cast<int>(MonsterActionType::Die);
			if (IsValidAction(dieActionIndex))
			{
				// Assuming BMDTextureAction has a bool Loop field
				// Model.Actions[dieActionIndex].Loop = true;
				_logger == nullptr ? nullptr : _logger->LogDebug(StringHelper::formatSimple(L" - Action Die ({0}) should be looped (C++ logic).", dieActionIndex));
				// Note: Looping the death animation may be undesirable in game logic.
			}
		}
		else
		{
			_logger == nullptr ? nullptr : _logger->LogDebug(std::wstring::Format(L"Error: Model or Actions is null for Giant after Load."));
		}
	}

	void Giant::OnIdle()
	{
		MonsterObject::OnIdle();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		// Play one of the idle sounds (index 0 or 1)
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mGiant1.wav", getPosition(), listenerPosition); // Index 0 -> Sound 25
		// SoundController.Instance.PlayBufferWithAttenuation("Sound/mGiant2.wav", Position, listenerPosition); // Index 1 -> Sound 26
	}

	void Giant::OnPerformAttack(int attackType)
	{
		MonsterObject::OnPerformAttack(attackType);
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		// Play one of the attack sounds (index 2 or 3)
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mGiantAttack1.wav", getPosition(), listenerPosition); // Index 2 -> Sound 27
		// SoundController.Instance.PlayBufferWithAttenuation("Sound/mGiantAttack2.wav", Position, listenerPosition); // Index 3 -> Sound 28
	}

	void Giant::OnReceiveDamage()
	{
		MonsterObject::OnReceiveDamage();
		// C++ does not map a sound for OnReceiveDamage (Shock) specifically for Giant in SetMonsterSound.
		// The hit sound will likely be handled globally or by default behavior.
		// We leave unchanged or add a generic hit sound if needed.
	}

	void Giant::OnDeathAnimationStart()
	{
		MonsterObject::OnDeathAnimationStart();
		// Corresponds to Sound index 4 -> Sound ID 29 (mGiantDie.wav)
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mGiantDie.wav", getPosition(), listenerPosition);
	}

	bool Giant::IsValidAction(int actionIndex)
	{
		return getModel() != nullptr && !getModel()->getActions().empty() && actionIndex >= 0 && actionIndex < getModel()->getActions().size() && getModel()->getActions()[actionIndex] != nullptr;
	}

	void Giant::SetActionSpeed(MonsterActionType actionType, float speed)
	{
		int actionIndex = static_cast<int>(actionType);
		if (IsValidAction(actionIndex))
		{
			auto action = getModel()->getActions()[actionIndex];
			action->PlaySpeed = speed * 2;
			_logger == nullptr ? nullptr : _logger->LogDebug(StringHelper::formatSimple(L" - Set PlaySpeed for action {0} ({1}) to {2}", static_cast<MonsterActionType>(actionIndex), actionIndex, speed));
		}
		else
		{
			_logger == nullptr ? nullptr : _logger->LogDebug(StringHelper::formatSimple(L" - Warning: Cannot set PlaySpeed for action {0} ({1}). Action does not exist or is null.", static_cast<MonsterActionType>(actionType), actionIndex));
		}
	}
}
