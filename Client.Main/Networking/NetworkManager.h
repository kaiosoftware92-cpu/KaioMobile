#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include <string>
#include <unordered_map>
#include <vector>
#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <optional>
#include "stringhelper.h"
#include "tangible_event.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Networking { class ConnectionManager; }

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
using namespace MUnique::OpenMU::Network::Packets; // For CharacterClassNumber
using namespace MUnique::OpenMU::Network::Packets::ServerToClient;
using namespace MUnique::OpenMU::Network::SimpleModulus;
using namespace MUnique::OpenMU::Network::Xor;

namespace Client::Main::Networking
{
	class NetworkManager final : public IAsyncDisposable
	{
		// Fields
	private:
		static SimpleModulusKeys *const EncryptKeys;
		static SimpleModulusKeys *const DecryptKeys;
		static const std::vector<unsigned char> Xor3Keys;
		static constexpr int ClientVersionLength = 5;
		static constexpr int ClientSerialLength = 16;

		ILoggerFactory *const _loggerFactory;
		ILogger<NetworkManager*> *const _logger;
		MuOnlineSettings *const _settings;
		ConnectionManager *const _connectionManager;
		PacketRouter *const _packetRouter;
		LoginService *const _loginService;
		CharacterService *const _characterService;
		ConnectServerService *const _connectServerService;
		CharacterState *const _characterState;
		PartyManager *const _partyManager;
		ScopeManager *const _scopeManager;
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly Dictionary<byte, byte> _serverDirectionMap;
		std::unordered_map<unsigned char, unsigned char> _serverDirectionMap;
		std::wstring _selectedCharacterNameForLogin = std::wstring::Empty;
		Ping *const _pingSender = new Ping();

		ClientConnectionState _currentState = ClientConnectionState::Initial;
		std::vector<ServerInfo*> _serverList = std::vector<ServerInfo*>();
		std::vector<(std::wstring Name, CharacterClassNumber Class, unsigned short Level, unsigned char[] Appearance)*> _lastCharacterList;
		CancellationTokenSource *_managerCts;

		std::wstring _currentHost = std::wstring::Empty; // Host of current connection
		int _currentPort = 0; // Port of current connection

		// Events
	public:
		TangibleEvent<EventHandler<ClientConnectionState>> *ConnectionStateChanged = new TangibleEvent<EventHandler<ClientConnectionState>>();
		TangibleEvent<EventHandler<List<ServerInfo>>> *ServerListReceived = new TangibleEvent<EventHandler<List<ServerInfo>>>();
		TangibleEvent<EventHandler<string>> *ErrorOccurred = new TangibleEvent<EventHandler<string>>();
		TangibleEvent<EventHandler<List<(string Name, CharacterClassNumber Class, ushort Level, byte[] Appearance)>>> *CharacterListReceived = new TangibleEvent<EventHandler<List<(string Name, CharacterClassNumber Class, ushort Level, byte[] Appearance)>>>();
		TangibleEvent<EventHandler> *LoginSuccess = new TangibleEvent<EventHandler>();
		TangibleEvent<EventHandler> *EnteredGame = new TangibleEvent<EventHandler>();
		TangibleEvent<EventHandler<LoginResponse.LoginResult>> *LoginFailed = new TangibleEvent<EventHandler<LoginResponse.LoginResult>>();
		TangibleEvent<EventHandler<LogOutType>> *LogoutResponseReceived = new TangibleEvent<EventHandler<LogOutType>>();

		// Properties
		virtual ~NetworkManager()
		{
			delete _loggerFactory;
			delete _logger;
			delete _settings;
			delete _connectionManager;
			delete _packetRouter;
			delete _loginService;
			delete _characterService;
			delete _connectServerService;
			delete _characterState;
			delete _partyManager;
			delete _scopeManager;
			delete _pingSender;
			delete _managerCts;
		}

		ClientConnectionState getCurrentState() const;
		bool getIsConnected() const;
		CharacterState *GetCharacterState();
		Task *SendClientReadyAfterMapChangeAsync();

		CharacterService *GetCharacterService();
		ScopeManager *GetScopeManager();
		PartyManager *GetPartyManager();
		TargetProtocolVersion getTargetVersion() const;
		std::wstring getCurrentHost() const;
		int getCurrentPort() const;
//C# TO C++ CONVERTER TODO TASK: Methods returning tuples are not converted by C# to C++ Converter:
//		public IReadOnlyList<(string Name, CharacterClassNumber Class, ushort Level, byte[] Appearance)> GetCachedCharacterList()
//		{
//			return _lastCharacterList is nullptr ? Array.Empty<(string, CharacterClassNumber, ushort, byte[])>() : new List<(string, CharacterClassNumber, ushort, byte[])>(_lastCharacterList);
//		}

		// Constructors
		NetworkManager(ILoggerFactory *loggerFactory, MuOnlineSettings *settings, CharacterState *characterState, ScopeManager *scopeManager);

		// Public Methods
		IReadOnlyDictionary<unsigned char, unsigned char> *GetDirectionMap();

		/// <summary>
		/// Sends a public chat message (including party, guild, gens with prefixes) to the server.
		/// </summary>
		/// <param name="message">The message content, potentially including prefixes like ~, @, $.</param>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendPublicChatMessageAsync(string message)
		Task *SendPublicChatMessageAsync(const std::wstring &message);

		/// <summary>
		/// Sends a whisper message to the specified receiver.
		/// </summary>
		/// <param name="receiver">The name of the character to receive the whisper.</param>
		/// <param name="message">The message content.</param>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendWhisperMessageAsync(string receiver, string message)
		Task *SendWhisperMessageAsync(const std::wstring &receiver, const std::wstring &message);

		/// <summary>
		/// Gets a read-only view of the currently cached server list.
		/// </summary>
		/// <returns>A read-only list of ServerInfo objects.</returns>
		IReadOnlyList<ServerInfo*> *GetCachedServerList();

		Task *SendWalkRequestAsync(unsigned char startX, unsigned char startY, std::vector<unsigned char> &path);

		Task *SendInstantMoveRequestAsync(unsigned char x, unsigned char y);

		Task *SendHitRequestAsync(unsigned short targetId, unsigned char attackAnimation, unsigned char lookingDirection);

		/// <summary>
		/// Sends a warp command request to the server.
		/// </summary>
		/// <param name="warpInfoIndex">The index of the warp destination.</param>
		/// <param name="commandKey">Optional command key, if required by the server (default is 0).</param>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendWarpRequestAsync(ushort warpInfoIndex, uint commandKey = 0)
		Task *SendWarpRequestAsync(unsigned short warpInfoIndex, unsigned int commandKey = 0);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task ConnectToConnectServerAsync()
		Task *ConnectToConnectServerAsync();

		/// <summary>
		/// Disconnects any existing Connect Server connection and reconnects using the current settings.
		/// Useful when host/port are changed at runtime (e.g., from UI).
		/// </summary>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task ForceReconnectToConnectServerAsync()
		Task *ForceReconnectToConnectServerAsync();

		/// <summary>
		/// Updates the connect server host/port used for subsequent connections.
		/// </summary>
		void UpdateConnectServerSettings(const std::wstring &host, int port);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task RequestServerListAsync()
		Task *RequestServerListAsync();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task RequestGameServerConnectionAsync(ushort serverId)
		Task *RequestGameServerConnectionAsync(unsigned short serverId);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task RequestServerListAsync(bool initiatedByUi = false)
		Task *RequestServerListAsync(bool initiatedByUi = false);

		/// <summary>
		/// Sends a login request using the provided username and password.
		/// </summary>
		/// <param name="username">Username from UI.</param>
		/// <param name="password">Password from UI.</param>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendLoginRequestAsync(string username, string password)
		Task *SendLoginRequestAsync(const std::wstring &username, const std::wstring &password);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendSelectCharacterRequestAsync(string characterName)
		Task *SendSelectCharacterRequestAsync(const std::wstring &characterName);

		// Internal Methods
		void ProcessCharacterRespawn(unsigned short mapId, unsigned char x, unsigned char y, unsigned char direction);

		void UpdateState(ClientConnectionState newState);


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
