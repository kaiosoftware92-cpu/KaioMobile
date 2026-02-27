#pragma once

#include "IGamePacketHandler.h"
#include <vector>
#include "stringhelper.h"

using namespace Client::Main::Controls::UI;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Core::Models;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Networking::Services;
using namespace Microsoft::Extensions::Logging;
using namespace MUnique::OpenMU::Network::Packets::ServerToClient;

namespace Client::Main::Networking::PacketHandling::Handlers
{
	class PartyHandler : public IGamePacketHandler
	{
	private:
		ILogger<PartyHandler*> *const _logger;
		PartyManager *const _partyManager;
		CharacterService *const _characterService;
		ScopeManager *const _scopeManager;
		CharacterState *const _characterState;

	public:
		virtual ~PartyHandler()
		{
			delete _logger;
			delete _partyManager;
			delete _characterService;
			delete _scopeManager;
			delete _characterState;
		}

		PartyHandler(ILoggerFactory *loggerFactory, PartyManager *partyManager, CharacterService *characterService, ScopeManager *scopeManager, CharacterState *characterState);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x40, PacketRouter.NoSubCode)] public Task HandlePartyRequestAsync(Memory<byte> packet)
		Task *HandlePartyRequestAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x42, PacketRouter.NoSubCode)] public Task HandlePartyListAsync(Memory<byte> packet)
		Task *HandlePartyListAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x43, PacketRouter.NoSubCode)] public Task HandlePartyMemberKickedAsync(Memory<byte> packet)
		Task *HandlePartyMemberKickedAsync(Memory<unsigned char> *packet);

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [PacketHandler(0x44, PacketRouter.NoSubCode)] public Task HandlePartyHealthUpdateAsync(Memory<byte> packet)
		Task *HandlePartyHealthUpdateAsync(Memory<unsigned char> *packet);
	};
}
