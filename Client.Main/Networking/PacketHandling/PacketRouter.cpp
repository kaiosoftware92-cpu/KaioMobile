//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "PacketRouter.h"
#include "../NetworkManager.h"

using namespace Microsoft::Extensions::Logging;
using namespace MUnique::OpenMU::Network::Packets::ServerToClient;
using namespace MUnique::OpenMU::Network::Packets::ConnectServer;
using namespace Client::Main::Configuration;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Networking::Services;
using namespace Client::Main::Networking::PacketHandling::Handlers;
using namespace Client::Main::Core::Client;

namespace Client::Main::Networking::PacketHandling
{

	TargetProtocolVersion PacketRouter::getTargetVersion() const
	{
		return TargetVersion;
	}

	PacketRouter::PacketRouter(ILoggerFactory *loggerFactory, CharacterService *characterService, LoginService *loginService, TargetProtocolVersion targetVersion, NetworkManager *networkManager, CharacterState *characterState, ScopeManager *scopeManager, PartyManager *partyManager, MuOnlineSettings *settings) : _logger(loggerFactory->CreateLogger<PacketRouter*>()), _networkManager(networkManager), _settings(settings), _characterDataHandler(new CharacterDataHandler(loggerFactory, characterState, networkManager, targetVersion)), _inventoryHandler(new InventoryHandler(loggerFactory, characterState, networkManager, targetVersion)), _scopeHandler(new ScopeHandler(loggerFactory, scopeManager, characterState, networkManager, partyManager, targetVersion, settings)), _chatMessageHandler(new ChatMessageHandler(loggerFactory)), _connectServerHandler(new ConnectServerHandler(loggerFactory, networkManager)), _miscGamePacketHandler(new MiscGamePacketHandler(loggerFactory, networkManager, characterService, characterState, scopeManager, targetVersion)), _legacyQuestHandler(new LegacyQuestHandler(loggerFactory, characterState, characterService)), _partyHandler(new PartyHandler(loggerFactory, partyManager, characterService, scopeManager, characterState)), _shopHandler(new ShopHandler(loggerFactory, characterState, networkManager, targetVersion)), _tradeHandler(new TradeHandler(loggerFactory, characterState, networkManager, targetVersion)), _bloodCastleHandler(new BloodCastleHandler(loggerFactory, characterState, networkManager))
	{
		TargetVersion = targetVersion;

		// Instantiate handlers

		RegisterAttributeBasedHandlers();
		RegisterConnectServerHandlers();
	}

	void PacketRouter::SetRoutingMode(bool isConnectServer)
	{
		_isConnectServerRouting = isConnectServer;
		_logger->LogInformation(L"Routing mode set to: {Mode}", isConnectServer ? L"Connect Server" : L"Game Server");
	}

	Task *PacketRouter::RoutePacketAsync(ReadOnlySequence<unsigned char> *sequence)
	{
		auto packet = sequence->ToArray()->AsMemory();
		if (_logger->IsEnabled(LogLevel::Debug))
		{
			if (_settings == nullptr ? nullptr : (_settings->getPacketLogging() == nullptr ? nullptr : _settings->getPacketLogging()->getLogPacketsHex()) == true)
			{
				auto span = packet->Span;
				int maxBytes = Math::Clamp(_settings->getPacketLogging()->getLogPacketsHexMaxBytes(), 1, span->Length);
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to this .NET Convert class method:
				std::wstring hex = Convert::ToHexString(span->Slice(0, maxBytes));
				if (span->Length > maxBytes)
				{
					hex = StringHelper::formatSimple(L"{0}…(+{1}B)", hex, span->Length - maxBytes);
				}

				_logger->LogDebug(L"Received packet ({Length} bytes): {Data}", span->Length, hex);
			}
			else
			{
				_logger->LogDebug(L"Received packet ({Length} bytes).", packet->Length);
			}
		}

		return _isConnectServerRouting ? RouteConnectServerPacketAsync(packet) : RouteGameServerPacketAsync(packet);
	}

	Task *PacketRouter::OnDisconnected()
	{
		_logger->LogWarning(L"Disconnected from {Server}.", _isConnectServerRouting ? L"Connect Server" : L"Game Server");
		// TODO: Reset client state as needed, e.g. _networkManager.SetInGameStatus(false);
		return Task::CompletedTask;
	}

	Task *PacketRouter::RouteGameServerPacketAsync(Memory<unsigned char> *packet)
	{
		unsigned char headerType;
		unsigned char code;
		unsigned char subCode;
		if (!TryParseGameServerHeader(packet->Span, headerType, code, subCode))
		{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to this .NET Convert class method:
			_logger->LogWarning(L"Failed to parse Game Server header: {Data}", Convert::ToHexString(packet->Span));
			return Task::CompletedTask;
		}

		_logger->LogDebug(L"GS Packet: Header={H:X2}, Code={C:X2}, Sub={S}", headerType, code, subCode);
		return DispatchPacketInternalAsync(packet, code, subCode, headerType);
	}

	Task *PacketRouter::RouteConnectServerPacketAsync(Memory<unsigned char> *packet)
	{
		unsigned char headerType;
		unsigned char code;
		unsigned char subCode;
		if (!TryParseConnectServerHeader(packet->Span, headerType, code, subCode))
		{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to this .NET Convert class method:
			_logger->LogWarning(L"Failed to parse Connect Server header: {Data}", Convert::ToHexString(packet->Span));
			return Task::CompletedTask;
		}

		_logger->LogDebug(L"CS Packet: Header={H:X2}, Code={C:X2}, Sub={S}", headerType, code, subCode);
		return DispatchPacketInternalAsync(packet, code, subCode, headerType);
	}

	Task *PacketRouter::DispatchPacketInternalAsync(Memory<unsigned char> *packet, unsigned char code, unsigned char subCode, unsigned char headerType)
	{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to 'ToString':
		_logger->LogTrace(L"Dispatching {Mode} packet: Code={C:X2}, Sub={S}, Len={L}", _isConnectServerRouting ? L"CS" : L"GS", code, subCode == NoSubCode ? L"N/A" : subCode.ToString(L"X2"), packet->Length);

		if (ShouldSkipPacket(code))
		{
			return Task::CompletedTask;
		}

		auto key = (code, subCode);
		TValue handler;
		std::unordered_map<(byte MainCode, byte SubCode)*, Func<Memory<unsigned char>*, Task*>*>::const_iterator _packetHandlers_iterator = _packetHandlers.find(key);
		if (_packetHandlers_iterator != _packetHandlers.end())
		{
			handler = _packetHandlers_iterator->second;
			_logger->LogTrace(L"Executing handler for {C:X2}-{S}", code, subCode);
			return ExecuteHandlerAsync(handler, packet, code, subCode);
		}
		else
		{
			handler = _packetHandlers_iterator->second;
		}

		// Fallback to main-code-only handler
		std::unordered_map<(byte MainCode, byte SubCode)*, Func<Memory<unsigned char>*, Task*>*>::const_iterator _packetHandlers_iterator = _packetHandlers.find((code, NoSubCode));
		if (subCode != NoSubCode && _packetHandlers_iterator != _packetHandlers.end())
		{
			handler = _packetHandlers_iterator->second;
			_logger->LogTrace(L"Executing main-code handler for {C:X2}-FF", code);
			return ExecuteHandlerAsync(handler, packet, code, NoSubCode);
		}
		else
		{
			handler = _packetHandlers_iterator->second;
		}

		LogUnhandled(code, subCode);
		return Task::CompletedTask;
	}

	bool PacketRouter::ShouldSkipPacket(unsigned char code)
	{
		if (code == WeatherStatusUpdate::Code && !_settings->getPacketLogging()->getShowWeather())
		{
			_logger->LogTrace(L"Skipping weather packet by config.");
			return true;
		}
		if (code == ObjectHit::Code && !_settings->getPacketLogging()->getShowDamage())
		{
			_logger->LogTrace(L"Skipping damage packet by config.");
			return true;
		}
		return false;
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task ExecuteHandlerAsync(System.Func<Memory<byte>, Task> handler, Memory<byte> packet, byte code, byte subCode)
	Task *PacketRouter::ExecuteHandlerAsync(std::function<Task*(Memory<unsigned char>*)> handler, Memory<unsigned char> *packet, unsigned char code, unsigned char subCode)
	{
		try
		{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			await handler(packet);
		}
		catch (const std::runtime_error &ex)
		{
			_logger->LogError(ex, L"Error in handler {C:X2}-{S}", code, subCode);
			if (!_isConnectServerRouting && (code == ObjectMoved::Code || code == ObjectWalked::Code))
			{
				// Ensure walk lock is released on error
				// _networkManager.SignalMovementHandledIfWalking();
			}
		}
	}

	void PacketRouter::RegisterAttributeBasedHandlers()
	{
		auto handlers = std::vector<IGamePacketHandler*> {_characterDataHandler, _inventoryHandler, _scopeHandler, _chatMessageHandler, _miscGamePacketHandler, _legacyQuestHandler, _partyHandler, _shopHandler, _tradeHandler, _bloodCastleHandler};

		int registered = 0;
		for (auto instance : handlers)
		{
			auto methods = instance->GetType()->GetMethods(BindingFlags::Instance | BindingFlags::Public | BindingFlags::NonPublic).Where([&] (std::any m)
			{
				return m::GetCustomAttribute<PacketHandlerAttribute*>() != nullptr;
			});

			for (auto method : *methods)
			{
				auto attr = method->GetCustomAttribute<PacketHandlerAttribute*>()!;
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
				if (method->ReturnType != typeof(Task) || method->GetParameters()->Length != 1 || method->GetParameters()[0].ParameterType != typeof(Memory<unsigned char>))
				{
					_logger->LogWarning(L"Invalid handler signature: {Type}.{Method}", instance->GetType()->Name, method->Name);
					continue;
				}

//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
