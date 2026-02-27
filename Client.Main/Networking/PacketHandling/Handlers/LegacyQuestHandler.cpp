//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "LegacyQuestHandler.h"
#include "../../../MuGame.h"
#include "../../../Controls/UI/Game/Quest/QuestDialogControl.h"

using namespace Client::Main;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Controls::UI::Game::Quest;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Models;
using namespace Client::Main::Networking::Services;
using namespace Client::Main::Scenes;
using namespace Microsoft::Extensions::Logging;
using namespace MUnique::OpenMU::Network::Packets;
using namespace MUnique::OpenMU::Network::Packets::ServerToClient;

namespace Client::Main::Networking::PacketHandling::Handlers
{

	LegacyQuestHandler::LegacyQuestHandler(ILoggerFactory *loggerFactory, CharacterState *characterState, CharacterService *characterService) : _logger(loggerFactory->CreateLogger<LegacyQuestHandler*>()), _characterState(characterState), _characterService(characterService)
	{
	}

	Task *LegacyQuestHandler::HandleLegacyQuestStateDialogAsync(Memory<unsigned char> *packet)
	{
		try
		{
			auto dialog = new LegacyQuestStateDialog(packet);
			unsigned char questIndex = dialog->QuestIndex;

			int group = questIndex / 4;
			if (group is >= 0 and_Keyword < 2)
			{
				_characterState->UpdateLegacyQuestStateGroup(questIndex, dialog->State);
			}

			auto state = _characterState->GetLegacyQuestState(questIndex);
			bool canProceed = state != LegacyQuestState::Complete && state != LegacyQuestState::Undefined;
			std::wstring blockReason;
			bool meetsRequirements = CheckAllRequirements(questIndex, _characterState, blockReason);

			auto questData = BuildQuestData(questIndex, state, _characterState, blockReason);

			MuGame::ScheduleOnMainThread([&] ()
			{
				bool shouldSendCloseNpc = true;
				auto questDialog = QuestDialogControl::getInstance();
    
				// Always show two buttons for legacy quests (Continue/Close)
				// Only show single OK for completed quests
				bool isCompleted = state == LegacyQuestState::Complete;
    
				_logger->LogInformation(L"Quest dialog: questIndex={QuestIndex}, state={State}, isCompleted={IsCompleted}", questIndex, state, isCompleted);
    
				questDialog->ShowQuest(questData, !isCompleted, [&] ()
				{
							_logger->LogInformation(L"onAccept callback invoked! isCompleted={IsCompleted}", isCompleted);

							try
							{
								if (!isCompleted)
								{
									// SourceMain behavior: don't send proceed when requirements are missing.
									// This prevents the NPC dialog from getting stuck "open" on the server.
									std::wstring requirementError;
									if (!CheckAllRequirements(questIndex, _characterState, requirementError))
									{
										shouldSendCloseNpc = true;
										if (!StringHelper::isEmptyOrWhiteSpace(requirementError))
										{
											MuGame::ScheduleOnMainThread([&] ()
											{
					RequestDialog::ShowInfo(requirementError);
											});
										}

			delete dialog;
										return;
									}

									// Requirements met -> proceed (keep NPC dialog open until server responds).
									shouldSendCloseNpc = false;
									_logger->LogInformation(L"Sending LegacyQuestProceedRequest for questIndex={QuestIndex}", questIndex);
									Task::Run(async[&] ()
									{
										try
										{
											await _characterService->SendLegacyQuestProceedRequestAsync(questIndex);
											_logger->LogInformation(L"LegacyQuestProceedRequest sent successfully");
										}
										catch (const std::runtime_error &ex)
										{
											_logger->LogError(ex, L"Error in SendLegacyQuestProceedRequestAsync");
										}
									});
								}
							}
							catch (const std::runtime_error &ex)
							{
								_logger->LogError(ex, L"Error in onAccept callback");
							}
				}, nullptr);
    
				AttachNpcCloseOnQuestDialogClosed(questDialog, [&] ()
				{
					shouldSendCloseNpc;
				});
			});

			delete dialog;
		}
		catch (const std::runtime_error &ex)
		{
			_logger->LogError(ex, L"Error parsing LegacyQuestStateDialog packet.");
		}

		return Task::CompletedTask;
	}

	Task *LegacyQuestHandler::HandleLegacySetQuestStateResponseAsync(Memory<unsigned char> *packet)
	{
		try
		{
			auto res = new LegacySetQuestStateResponse(packet);
			_characterState->UpdateLegacyQuestStateGroup(res->QuestIndex, res->NewState);

			if (res->Result == 0)
			{
				auto state = _characterState->GetLegacyQuestState(res->QuestIndex);
				auto questData = BuildQuestData(res->QuestIndex, state, _characterState, L"");

				MuGame::ScheduleOnMainThread([&] ()
				{
					auto scene = MuGame::getInstance() == nullptr ? nullptr : dynamic_cast<GameScene*>(MuGame::getInstance()->getActiveScene());
					scene == nullptr ? nullptr : (scene->getChatLog() == nullptr ? nullptr : scene->getChatLog()->AddMessage(L"System", L"Quest: progress updated.", MessageType::System));
    
					auto questDialog = QuestDialogControl::getInstance();
					questDialog->ShowInfo(questData);
					AttachNpcCloseOnQuestDialogClosed(questDialog, nullptr);
				});
			}
			else
			{
				MuGame::ScheduleOnMainThread([&] ()
				{
					auto errorData = new QuestDialogControl::QuestData();
					errorData->QuestIndex = res->QuestIndex;
					errorData->Title = GetQuestTitle(res->QuestIndex);
					errorData->NpcName = GetNpcName(res->QuestIndex);
					errorData->Description = StringHelper::formatSimple(L"Quest action failed (code {0}).\\nPlease check requirements (Zen/items/level).", res->Result);
					errorData->StateText = L"Failed";
					errorData->State = LegacyQuestState::Undefined;
					errorData->CanProceed = false;
					auto questDialog = QuestDialogControl::getInstance();
					questDialog->ShowInfo(errorData);
					AttachNpcCloseOnQuestDialogClosed(questDialog, nullptr);

//C# TO C++ CONVERTER TODO TASK: A 'delete errorData' statement was not added since errorData was passed to a method or constructor. Handle memory management manually.
				});
			}

			delete res;
		}
		catch (const std::runtime_error &ex)
		{
			_logger->LogError(ex, L"Error parsing LegacySetQuestStateResponse packet.");
		}

		return Task::CompletedTask;
	}

	Task *LegacyQuestHandler::HandleLegacyQuestRewardAsync(Memory<unsigned char> *packet)
	{
		try
		{
			auto reward = new LegacyQuestReward(packet);
			unsigned short maskedId = static_cast<unsigned short>(reward->PlayerId & 0x7FFF);

			if (maskedId != (_characterState->getId() & 0x7FFF))
			{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
