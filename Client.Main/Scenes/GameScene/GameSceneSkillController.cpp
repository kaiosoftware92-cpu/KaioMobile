//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "GameSceneSkillController.h"
#include "../GameScene.h"
#include "../../Core/Client/CharacterState.h"
#include "../../MuGame.h"
#include "../../Constants.h"

using namespace Client::Data::ATT;
using namespace Client::Main::Controls;
using namespace Client::Main::Controls::UI::Game::Skills;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Objects;
using namespace Client::Main::Objects::Player;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Input;

namespace Client::Main::Scenes
{

	GameSceneSkillController::GameSceneSkillController(GameScene *scene, SkillQuickSlot *skillQuickSlot, ILogger *logger, std::function<bool(PlayerObject*)> isDuelAttackTarget) : _scene((scene != nullptr) ? scene : throw std::invalid_argument("scene")), _skillQuickSlot((skillQuickSlot != nullptr) ? skillQuickSlot : throw std::invalid_argument("skillQuickSlot")), _logger(logger), _isDuelAttackTarget((isDuelAttackTarget != nullptr) ? isDuelAttackTarget : ([&] (std::any _)
	{
			false;
	}))
	{
	}

	void GameSceneSkillController::Update()
	{
		UpdatePendingSkill();
	}

	void GameSceneSkillController::ClearPending()
	{
		ClearPendingSkill();
	}

	void GameSceneSkillController::HandleRightClickSkillUsage()
	{
		if (_scene->getIsMouseInputConsumedThisFrame())
		{
			return;
		}

		if (IsMouseOverUi())
		{
			return;
		}

		auto mouse = MuGame::getInstance()->getMouse();

		// Allow continuous skill usage while holding right mouse button
		// The cooldown system (TryConsumeSkillDelay) will rate-limit the casting
		if (mouse->RightButton != ButtonState::Pressed)
		{
			return;
		}

		auto skill = _skillQuickSlot->getSelectedSkill();
		if (skill == nullptr)
		{
			return;
		}

		auto hero = _scene->getHero();
		not_Keyword *WalkableWorldControl = dynamic_cast<not_Keyword*>(_scene->World);
		if (hero == nullptr || hero->getIsDead() || WalkableWorldControl != nullptr walkableForSkills)
		{
			return;
		}

		// Check if player is in SafeZone
		auto terrainFlags = walkableForSkills::Terrain::RequestTerrainFlag(static_cast<int>(hero->getLocation()->X), static_cast<int>(hero->getLocation()->Y));
		if (terrainFlags->HasFlag(TWFlags::SafeZone))
		{
			_logger == nullptr ? nullptr : _logger->LogDebug(L"Cannot use skill in SafeZone");
			_scene->SetMouseInputConsumed();
			return;
		}

		ClearPendingSkill();
		unsigned int allowedRange = SkillDatabase::GetSkillRange(skill->SkillId);

		if (skill->SkillId == TeleportSkillId)
		{
			auto mouseTile = new Vector2(walkableForSkills::MouseTileX, walkableForSkills::MouseTileY);
			if (IsInSkillRange(mouseTile, allowedRange))
			{
				UseAreaSkill(skill, 0, std::make_optional(mouseTile));
			}
			else
			{
				_logger == nullptr ? nullptr : _logger->LogDebug(L"Teleport target out of range. Target=({X},{Y}) Range={Range}", mouseTile->X, mouseTile->Y, allowedRange);
			}

			_scene->SetMouseInputConsumed();

//C# TO C++ CONVERTER TODO TASK: A 'delete mouseTile' statement was not added since mouseTile was passed to a method or constructor. Handle memory management manually.
			return;
		}

		auto hoveredTarget = GetHoveredSkillTarget();
		if (IsAreaSkill(skill->SkillId))
		{
			if (skill->SkillId == HellFireSkillId || skill->SkillId == InfernoSkillId || skill->SkillId == EvilSpiritSkillId)
			{
				UseAreaSkill(skill);
				_scene->SetMouseInputConsumed();
				return;
			}

			auto skillTarget = hoveredTarget;
			auto mouseTile = new Vector2(walkableForSkills::MouseTileX, walkableForSkills::MouseTileY);
			if (skillTarget == nullptr)
			{
				if (IsInSkillRange(mouseTile, allowedRange))
				{
					UseAreaSkill(skill, 0, std::make_optional(mouseTile));
				}
				else
				{
					QueueAreaSkillCast(skill, mouseTile, allowedRange);
				}
			}
			else if (IsInSkillRange(skillTarget->getLocation(), allowedRange))
			{
				UseAreaSkill(skill, skillTarget->getNetworkId());
			}
			else
			{
				QueueSkillCast(skill, skillTarget, allowedRange, true);
			}

//C# TO C++ CONVERTER TODO TASK: A 'delete mouseTile' statement was not added since mouseTile was passed to a method or constructor. Handle memory management manually.
		}
		else
		{
			MonsterObject *targetMonster = dynamic_cast<MonsterObject*>(hoveredTarget);
			if (targetMonster != nullptr)
			{
				if (IsInSkillRange(targetMonster->getLocation(), allowedRange))
				{
					UseSkillOnTarget(skill, targetMonster);
				}
				else
				{
					QueueSkillCast(skill, targetMonster, allowedRange, false);
				}
			}
			else
			{
				PlayerObject *targetPlayer = dynamic_cast<PlayerObject*>(hoveredTarget);
				if (targetPlayer != nullptr)
				{
					if (IsInSkillRange(targetPlayer->getLocation(), allowedRange))
					{
						UseSkillOnPlayerTarget(skill, targetPlayer);
					}
					else
					{
						QueueSkillCast(skill, targetPlayer, allowedRange, false);
					}
				}
			}
		}

		_scene->SetMouseInputConsumed();
	}

	WalkerObject *GameSceneSkillController::GetHoveredSkillTarget()
	{
		MonsterObject *monster = dynamic_cast<MonsterObject*>(_scene->getMouseHoverObject());
		if (monster != nullptr)
		{
			if (!monster->getIsDead() && monster->getWorld() == _scene->World)
			{
				return monster;
			}
			return nullptr;
		}

		PlayerObject *player = dynamic_cast<PlayerObject*>(_scene->getMouseHoverObject());
		if (player != nullptr)
		{
			if (player != _scene->getHero() && !player->getIsDead() && player->getWorld() == _scene->World && _isDuelAttackTarget(player))
			{
				return player;
			}
		}

		return nullptr;
	}

	bool GameSceneSkillController::IsMouseOverUi()
	{
		return _scene->getMouseHoverControl() != nullptr && _scene->getMouseHoverControl() != _scene->World;
	}

	bool GameSceneSkillController::IsAreaSkill(unsigned short skillId)
	{
		return SkillDatabase::IsAreaSkill(skillId);
	}

	bool GameSceneSkillController::IsInSkillRange(Vector2 *targetLocation, unsigned int allowedRange)
	{
		auto hero = _scene->getHero();
		if (hero == nullptr)
		{
			return false;
		}

		return allowedRange == 0 || Vector2::Distance(hero->getLocation(), targetLocation) <= allowedRange;
	}

	void GameSceneSkillController::QueueSkillCast(Core::Client::SkillEntryState *skill, WalkerObject *target, unsigned int allowedRange, bool isAreaSkill)
	{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
