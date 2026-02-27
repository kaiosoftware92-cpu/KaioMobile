#include "LoginService.h"
#include "../ConnectionManager.h"

using namespace Microsoft::Extensions::Logging;
using namespace MUnique::OpenMU::Network;
using namespace Client::Main::Networking::PacketHandling;

namespace Client::Main::Networking::Services
{

	LoginService::LoginService(ConnectionManager *connectionManager, ILogger<LoginService*> *logger, std::vector<unsigned char> &clientVersion, std::vector<unsigned char> &clientSerial, std::vector<unsigned char> &xor3Keys) : _connectionManager(connectionManager), _logger(logger), _clientVersion(clientVersion), _clientSerial(clientSerial), _xor3Keys(xor3Keys)
	{
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendLoginRequestAsync(string username, string password)
	Task *LoginService::SendLoginRequestAsync(const std::wstring &username, const std::wstring &password)
	{
		if (!_connectionManager->getIsConnected())
		{
			_logger->LogError(L"No connection – cannot send login packet.");
			return;
		}

		_logger->LogInformation(L"Sending login packet for user '{Username}'...", username);
		try
		{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			await _connectionManager->getConnection()->SendAsync([&] ()
			{
				PacketBuilder::BuildLoginPacket(_connectionManager->getConnection()->Output, username, password, _clientVersion, _clientSerial, _xor3Keys);
			});
			_logger->LogInformation(L"Login packet sent.");
		}
		catch (const std::runtime_error &ex)
		{
			_logger->LogError(ex, L"Error while sending login packet.");
		}
	}
}
