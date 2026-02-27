//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "NetworkManager.h"
#include "ConnectionManager.h"
#include "../MuGame.h"

using namespace Client::Main::Configuration;
using namespace Client::Main::Controls;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Core::Models;
using namespace Client::Main::Networking::PacketHandling;
using namespace Client::Main::Networking::Services;
using namespace Client::Main::Scenes;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace MUnique::OpenMU::Network;
using namespace MUnique::OpenMU::Network::Packets;
using namespace MUnique::OpenMU::Network::Packets::ServerToClient;
using namespace MUnique::OpenMU::Network::SimpleModulus;
using namespace MUnique::OpenMU::Network::Xor;

namespace Client::Main::Networking
{

SimpleModulusKeys *const NetworkManager::EncryptKeys = PipelinedSimpleModulusEncryptor::DefaultClientKey;
SimpleModulusKeys *const NetworkManager::DecryptKeys = PipelinedSimpleModulusDecryptor::DefaultClientKey;
const std::vector<unsigned char> NetworkManager::Xor3Keys = DefaultKeys::Xor3Keys;

	ClientConnectionState NetworkManager::getCurrentState() const
	{
		return _currentState;
	}

	bool NetworkManager::getIsConnected() const
	{
		return _connectionManager->getIsConnected();
	}

	CharacterState *NetworkManager::GetCharacterState()
	{
		return _characterState;
	}

	Task *NetworkManager::SendClientReadyAfterMapChangeAsync()
	{
		return _characterService->SendClientReadyAfterMapChangeAsync();
	}

	CharacterService *NetworkManager::GetCharacterService()
	{
		return _characterService;
	}

	ScopeManager *NetworkManager::GetScopeManager()
	{
		return _scopeManager;
	}

	PartyManager *NetworkManager::GetPartyManager()
	{
		return _partyManager;
	}

	TargetProtocolVersion NetworkManager::getTargetVersion() const
	{
		return _packetRouter->getTargetVersion();
	}

	std::wstring NetworkManager::getCurrentHost() const
	{
		return _currentHost;
	}

	int NetworkManager::getCurrentPort() const
	{
		return _currentPort;
	}

//C# TO C++ CONVERTER TODO TASK: The following lambda expression could not be converted:
	NetworkManager::NetworkManager(ILoggerFactory *loggerFactory, MuOnlineSettings *settings, CharacterState *characterState, ScopeManager *scopeManager) : _loggerFactory(loggerFactory), _logger(loggerFactory->CreateLogger<NetworkManager*>()), _settings(settings), _connectionManager(new ConnectionManager(loggerFactory, EncryptKeys, DecryptKeys)), _packetRouter(new PacketRouter(loggerFactory, _characterService, _loginService, targetVersion, this, _characterState, _scopeManager, _partyManager, _settings)), _loginService(new LoginService(_connectionManager, _loggerFactory->CreateLogger<LoginService*>(), clientVersionBytes, clientSerialBytes, Xor3Keys)), _characterService(new CharacterService(_connectionManager, _loggerFactory->CreateLogger<CharacterService*>())), _connectServerService(new ConnectServerService(_connectionManager, _loggerFactory->CreateLogger<ConnectServerService*>())), _characterState(characterState), _partyManager(new PartyManager(_loggerFactory)), _scopeManager(scopeManager), _serverDirectionMap(settings->getDirectionMap().empty() ? std::unordered_map<unsigned char, unsigned char>() : ((settings->getDirectionMap().ToDictionary(kv => TangibleLambdaToken324, kv => TangibleLambdaToken323)) != nullptr) ? settings->getDirectionMap().ToDictionary([&] (std::any kv))
	{

		auto clientVersionBytes = BuildClientVersionBytes(settings->getClientVersion(), _logger);
		auto clientSerialBytes = BuildClientSerialBytes(settings->getClientSerial(), _logger);
		auto targetVersion = System::Enum::Parse<TargetProtocolVersion>(settings->getProtocolVersion(), ignoreCase: true);




		_managerCts = new CancellationTokenSource();

	}

	IReadOnlyDictionary<unsigned char, unsigned char> *NetworkManager::GetDirectionMap()
	{
		return _serverDirectionMap;
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendPublicChatMessageAsync(string message)
	Task *NetworkManager::SendPublicChatMessageAsync(const std::wstring &message)
	{
		if (!getIsConnected() || _currentState < ClientConnectionState::InGame)
		{
			_logger->LogWarning(L"Cannot send public chat message, not connected or not in game. State: {State}", _currentState);
			return;
		}

		std::wstring tempVar = _characterState.getName();
		std::wstring characterName = (tempVar != nullptr) ? tempVar : L"Unknown";
		if (characterName == L"???" || characterName == L"Unknown")
		{
			_logger->LogWarning(L"Cannot send public chat message, character name not available yet.");
			OnErrorOccurred(L"Cannot send chat message: Character data not loaded.");
			return;
		}

		_logger->LogInformation(L"✉️ Sending Public Chat: '{Message}'", message);
		try
		{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			await _connectionManager->getConnection()->SendAsync([&] ()
			{
				PacketBuilder::BuildPublicChatMessagePacket(_connectionManager->getConnection()->Output, characterName, message);
			});
		}
		catch (const std::runtime_error &ex)
		{
			_logger->LogError(ex, L"💥 Error sending public chat message.");
			OnErrorOccurred(L"Error sending chat message.");
		}
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendWhisperMessageAsync(string receiver, string message)
	Task *NetworkManager::SendWhisperMessageAsync(const std::wstring &receiver, const std::wstring &message)
	{
		if (!getIsConnected() || _currentState < ClientConnectionState::InGame)
		{
			_logger->LogWarning(L"Cannot send whisper message, not connected or not in game. State: {State}", _currentState);
			return;
		}

		_logger->LogInformation(L"Sending Whisper to '{Receiver}': '{Message}'", receiver, message);
		try
		{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			await _connectionManager->getConnection()->SendAsync([&] ()
			{
				PacketBuilder::BuildWhisperMessagePacket(_connectionManager->getConnection()->Output, receiver, message);
			});
		}
		catch (const std::runtime_error &ex)
		{
			_logger->LogError(ex, L"💥 Error sending whisper message to {Receiver}.", receiver);
			OnErrorOccurred(StringHelper::formatSimple(L"Error sending whisper to {0}.", receiver));
		}
	}

	IReadOnlyList<ServerInfo*> *NetworkManager::GetCachedServerList()
	{
		// Return a copy or ReadOnly view to prevent external modification.
		// ToList() creates a new list (a copy).
		// Or use ReadOnlyCollection for a more efficient read-only view:
		return new ReadOnlyCollection<ServerInfo*>(_serverList);
	}

	Task *NetworkManager::SendWalkRequestAsync(unsigned char startX, unsigned char startY, std::vector<unsigned char> &path)
	{
		return _characterService->SendWalkRequestAsync(startX, startY, path);
	}

	Task *NetworkManager::SendInstantMoveRequestAsync(unsigned char x, unsigned char y)
	{
		return _characterService->SendInstantMoveRequestAsync(x, y);
	}

	Task *NetworkManager::SendHitRequestAsync(unsigned short targetId, unsigned char attackAnimation, unsigned char lookingDirection)
	{
		return _characterService->SendHitRequestAsync(targetId, attackAnimation, lookingDirection);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendWarpRequestAsync(ushort warpInfoIndex, uint commandKey = 0)
	Task *NetworkManager::SendWarpRequestAsync(unsigned short warpInfoIndex, unsigned int commandKey)
	{
		if (!getIsConnected() || _currentState < ClientConnectionState::InGame)
		{
			_logger->LogWarning(L"Cannot send warp request, not connected or not in game. State: {State}", _currentState);
			OnErrorOccurred(L"Cannot warp: Not in game.");
			return;
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await _characterService->SendWarpCommandRequestAsync(warpInfoIndex, commandKey);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task ConnectToConnectServerAsync()
	Task *NetworkManager::ConnectToConnectServerAsync()
	{
		if (_connectionManager->getIsConnected())
		{
			OnErrorOccurred(L"Already connected. Disconnect first.");
			return;
		}

		auto cancellationToken = _managerCts->Token;
		if (cancellationToken.IsCancellationRequested)
		{
			return;
		}

		UpdateState(ClientConnectionState::ConnectingToConnectServer);
		_packetRouter->SetRoutingMode(true); // Set routing to CS mode

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		if (await _connectionManager->ConnectAsync(_settings->getConnectServerHost(), _settings->getConnectServerPort(), false, cancellationToken))
		{
			_currentHost = _settings->getConnectServerHost();

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
