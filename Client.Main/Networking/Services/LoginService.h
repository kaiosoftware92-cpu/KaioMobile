#pragma once

#include <string>
#include <vector>
#include <stdexcept>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Networking { class ConnectionManager; }

using namespace Microsoft::Extensions::Logging;
using namespace MUnique::OpenMU::Network;
using namespace Client::Main::Networking::PacketHandling;

namespace Client::Main::Networking::Services
{
	/// <summary>
	/// Handles login requests: encrypts credentials and sends the login packet
	/// including client version and serial information.
	/// </summary>
	class LoginService
	{
		// ───────────────────────── Fields ─────────────────────────

	private:
		ConnectionManager *const _connectionManager;
		ILogger<LoginService*> *const _logger;
		const std::vector<unsigned char> _clientVersion;
		const std::vector<unsigned char> _clientSerial;
		const std::vector<unsigned char> _xor3Keys;

		// ─────────────────────── Constructor ───────────────────────

	public:
		virtual ~LoginService()
		{
			delete _connectionManager;
			delete _logger;
		}

		LoginService(ConnectionManager *connectionManager, ILogger<LoginService*> *logger, std::vector<unsigned char> &clientVersion, std::vector<unsigned char> &clientSerial, std::vector<unsigned char> &xor3Keys);

		// ──────────────────────── Public API ───────────────────────

		/// <summary>
		/// Sends a login request using the specified username and password.
		/// Credentials are encrypted with XOR3 before sending.
		/// </summary>
		/// <param name="username">The account username.</param>
		/// <param name="password">The account password.</param>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task SendLoginRequestAsync(string username, string password)
		Task *SendLoginRequestAsync(const std::wstring &username, const std::wstring &password);
	};
}
