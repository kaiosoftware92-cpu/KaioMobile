#include "PartyHandler.h"
#include "../../../MuGame.h"

using namespace Client::Main::Controls::UI;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Core::Models;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Networking::Services;
using namespace Microsoft::Extensions::Logging;
using namespace MUnique::OpenMU::Network::Packets::ServerToClient;

namespace Client::Main::Networking::PacketHandling::Handlers
{

	PartyHandler::PartyHandler(ILoggerFactory *loggerFactory, PartyManager *partyManager, CharacterService *characterService, ScopeManager *scopeManager, CharacterState *characterState) : _logger(loggerFactory->CreateLogger<PartyHandler*>()), _partyManager(partyManager), _characterService(characterService), _scopeManager(scopeManager), _characterState(characterState)
	{
	}

	Task *PartyHandler::HandlePartyRequestAsync(Memory<unsigned char> *packet)
	{
		auto request = new PartyRequest(packet);
		unsigned short requesterId = request->RequesterId;
		string requesterName;
		if (!_scopeManager->TryGetScopeObjectName(requesterId, requesterName))
		{
			requesterName = StringHelper::formatSimple(L"Player (ID: {0})", requesterId & 0x7FFF);
		}
		_logger->LogInformation(L"Received party request from {Name} ({Id}).", requesterName, requesterId);

		MuGame::ScheduleOnMainThread([&] ()
		{
			RequestDialog::Show(StringHelper::formatSimple(L"{0} has invited you to a party.", requesterName), onAccept: [&] ()
			{
						_ = _characterService->SendPartyResponseAsync(true, requesterId);
						_logger->LogInformation(L"Accepted party invite from {Name} ({Id}).", requesterName, requesterId);
			}, onReject: [&] ()
			{
						_ = _characterService->SendPartyResponseAsync(false, requesterId);
						_logger->LogInformation(L"Rejected party invite from {Name} ({Id}).", requesterName, requesterId);
					});
		});

		delete request;
		return Task::CompletedTask;
	}

	Task *PartyHandler::HandlePartyListAsync(Memory<unsigned char> *packet)
	{
		_logger->LogInformation(L"Received party list.");
		auto partyListPacket = new PartyList(packet);
		auto members = std::vector<PartyMemberInfo*>();
		for (int i = 0; i < partyListPacket->Count; i++)
		{
			auto memberData = partyListPacket[i];

			unsigned short memberId = 0;
			auto scopeObject = _scopeManager->GetScopeItems(ScopeObjectType::Player).OfType<PlayerScopeObject*>().FirstOrDefault([&] (std::any p)
			{
			delete partyListPacket;
				return p->Name == memberData->Name;
			});
			if (scopeObject != nullptr)
			{
				memberId = scopeObject->Id;
			}
			else if (_characterState == nullptr ? nullptr : _characterState->getName() == memberData->Name)
			{
				memberId = _characterState->getId();
			}

			if (memberId == 0)
			{
				_logger->LogWarning(L"Could not find an ID for party member '{Name}'. They might be out of scope.", memberData->Name);
			}

			PartyMemberInfo *tempVar = new PartyMemberInfo();
			tempVar->setId(memberId);
			tempVar->setIndex(memberData->Index);
			tempVar->setName(memberData->Name);
			tempVar->setMapId(memberData->MapId);
			tempVar->setPositionX(memberData->PositionX);
			tempVar->setPositionY(memberData->PositionY);
			tempVar->setCurrentHealth(memberData->CurrentHealth);
			tempVar->setMaximumHealth(memberData->MaximumHealth);
			members.push_back(tempVar);

//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar' statement was not added since tempVar was passed to a method or constructor. Handle memory management manually.
		}
		_partyManager->UpdatePartyList(members);

		delete partyListPacket;
		return Task::CompletedTask;
	}

	Task *PartyHandler::HandlePartyMemberKickedAsync(Memory<unsigned char> *packet)
	{
		auto kickedPacket = new RemovePartyMember(packet);
		_logger->LogInformation(L"Party member at index {Index} removed.", kickedPacket->Index);
		_partyManager->RemoveMember(kickedPacket->Index);

		delete kickedPacket;
		return Task::CompletedTask;
	}

	Task *PartyHandler::HandlePartyHealthUpdateAsync(Memory<unsigned char> *packet)
	{
		auto healthUpdate = new PartyHealthUpdate(packet);
		for (int i = 0; i < healthUpdate->Count; i++)
		{
			auto memberHealth = healthUpdate[i];
			float healthPercentage = memberHealth->Value / 10.0f;
			_partyManager->UpdateMemberHealth(memberHealth->Index, healthPercentage);
		}

		delete healthUpdate;
		return Task::CompletedTask;
	}
}
