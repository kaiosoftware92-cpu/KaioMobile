//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "GameSceneScopeImportController.h"
#include "../GameScene.h"
#include "../../MuGame.h"
#include "../../Controllers/TaskScheduler.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Core::Models;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Models;
using namespace Client::Main::Objects;
using namespace Client::Main::Objects::Effects;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Networking::PacketHandling::Handlers;
using namespace Client::Main::Worlds;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Extensions::Logging::Abstractions;
using namespace Microsoft::Xna::Framework;
using namespace Client::Main::Controls;
using TaskScheduler = Client::Main::Controllers::TaskScheduler;

namespace Client::Main::Scenes
{

//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public GameSceneScopeImportController(GameScene scene, ILogger logger)
	GameSceneScopeImportController::GameSceneScopeImportController(GameScene *scene, ILogger *logger) : _scene((scene != nullptr) ? scene : throw std::invalid_argument("scene")), _logger((logger != nullptr) ? logger : NullLogger<GameSceneScopeImportController*>::Instance)
	{
	}

	Task *GameSceneScopeImportController::ImportPendingNpcsMonstersAsync()
	{
		not_Keyword *WalkableWorldControl = dynamic_cast<not_Keyword*>(_scene->World);
		if (WalkableWorldControl != nullptr w)
		{
			return Task::CompletedTask;
		}
		auto list = ScopeHandler::TakePendingNpcsMonsters();
		if (list.empty())
		{
			return Task::CompletedTask;
		}

		for (auto s : list)
		{
			if (std::find(_activeNpcIds.begin(), _activeNpcIds.end(), s->getId()) != _activeNpcIds.end() || std::find(_activeMonsterIds.begin(), _activeMonsterIds.end(), s->getId()) != _activeMonsterIds.end())
			{
				continue;
			}

			Type objectType;
			if (!NpcDatabase::TryGetNpcType(s->getTypeNumber(), objectType))
			{
				continue;
			}
//C# TO C++ CONVERTER TODO TASK: C++ has no equivalent to C# pattern variables in 'is' expressions:
//ORIGINAL LINE: if (Activator.CreateInstance(objectType) is WalkerObject npcMonster)
			if (dynamic_cast<WalkerObject*>(Activator::CreateInstance(objectType)) != nullptr npcMonster)
			{
				npcMonster->NetworkId = s->getId();
				npcMonster->Location = new Vector2(s->getPositionX(), s->getPositionY());
				npcMonster->Direction = static_cast<Models::Direction>(s->getDirection());
				npcMonster->World = w;

				MuGame::getTaskScheduler()->QueueTask(async[&] ()
				{
					try
					{
						await npcMonster::Load();
						w::Objects->Add(npcMonster);
    
						if (dynamic_cast<MonsterObject*>(npcMonster) != nullptr)
						{
							_activeMonsterIds.insert(s->getId());
						}
						else
						{
							_activeNpcIds.insert(s->getId());
						}
					}
					catch (const std::runtime_error &ex)
					{
						_logger == nullptr ? nullptr : _logger->LogError(ex, std::wstring::Format(L"Error loading pending NPC/Monster {0:X4}", s->getId()));
						delete npcMonster;
					}
				}, TaskScheduler::Priority::High);
			}
		}

		return Task::CompletedTask;
	}

	Task *GameSceneScopeImportController::ImportPendingRemotePlayersAsync()
	{
		not_Keyword *WalkableWorldControl = dynamic_cast<not_Keyword*>(_scene->World);
		if (WalkableWorldControl != nullptr w)
		{
			return Task::CompletedTask;
		}
		auto list = ScopeHandler::TakePendingPlayers();

		auto heroId = MuGame::getNetwork()->GetCharacterState()->getId();
		for (auto s : list)
		{
			if (s->getId() == heroId)
			{
				continue;
			}

			if (std::find(_activePlayerIds.begin(), _activePlayerIds.end(), s->getId()) != _activePlayerIds.end())
			{
				continue;
			}

			auto remote = new PlayerObject(AppearanceData(s->getAppearanceData()))
			{
				NetworkId = s->getId(), Name = s->getName(), CharacterClass = s->getClass(), Location = new Vector2(s->getPositionX(), s->getPositionY()), World = w
			};

			MuGame::getTaskScheduler()->QueueTask(async[&] ()
			{
				try
				{
					await remote->Load();
					w::Objects->Add(remote);
    
					_activePlayerIds.insert(s->getId());
    
					ElfBuffEffectManager::getInstance() == nullptr ? nullptr : ElfBuffEffectManager::getInstance()->EnsureBuffsForPlayer(s->getId());
				}
				catch (const std::runtime_error &ex)
				{
					_logger == nullptr ? nullptr : _logger->LogError(ex, std::wstring::Format(L"Error loading pending remote player {0} ({1:X4})", s->getName(), s->getId()));
					delete remote;
				}
			}, TaskScheduler::Priority::High);

//C# TO C++ CONVERTER TODO TASK: A 'delete remote' statement was not added since remote was passed to a method or constructor. Handle memory management manually.
		}

		return Task::CompletedTask;
	}

	Task *GameSceneScopeImportController::ImportPendingDroppedItemsAsync()
	{
		not_Keyword *WalkableWorldControl = dynamic_cast<not_Keyword*>(_scene->World);
		if (WalkableWorldControl != nullptr w)
		{
			return Task::CompletedTask;
		}

		auto scopeManager = MuGame::getNetwork() == nullptr ? nullptr : MuGame::getNetwork()->GetScopeManager();
		if (scopeManager == nullptr)
		{
			return Task::CompletedTask;
		}

		auto allDrops = scopeManager->GetScopeItems(ScopeObjectType::Item).Concat(scopeManager->GetScopeItems(ScopeObjectType::Money))->Cast<ScopeObject*>();

		for (auto s : *allDrops)
		{
			if (std::find(_activeItemIds.begin(), _activeItemIds.end(), s->Id) != _activeItemIds.end())
			{
				continue;
			}

			MuGame::ScheduleOnMainThread([&] ()
			{
				if (w::Status != GameControlStatus::Ready || std::find(_activeItemIds.begin(), _activeItemIds.end(), s->Id) != _activeItemIds.end())
				{
					return;
				}
    
				auto obj = DroppedItemObject::Rent(s, MuGame::getNetwork()->GetCharacterState()->getId(), MuGame::getNetwork()->GetCharacterService(), MuGame::getAppLoggerFactory()->CreateLogger<DroppedItemObject*>());
    
				obj->setWorld(w);
				w::Objects->Add(obj);
    
				_activeItemIds.insert(s->Id);
    
				MuGame::getTaskScheduler()->QueueTask(async[&] ()
				{
						try
						{
							await obj->Load();
						}
						catch (const std::runtime_error &ex)
						{
							_logger == nullptr ? nullptr : _logger->LogError(ex, std::wstring::Format(L"Error loading pending dropped item {0:X4}", s->Id));
							w::Objects->Remove(obj);
							_activeItemIds.Remove(s->Id);
							obj->Recycle();
						}
				}, TaskScheduler::Priority::Low);
			});
		}


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
