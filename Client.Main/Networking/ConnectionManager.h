#pragma once

#include <string>
#include <stdexcept>
#include "exceptionhelper.h"

using namespace Microsoft::Extensions::Logging;
using namespace MUnique::OpenMU::Network;
using namespace MUnique::OpenMU::Network::SimpleModulus;
using namespace MUnique::OpenMU::Network::Xor;
using namespace Pipelines::Sockets::Unofficial; // Requires the Pipelines.Sockets.Unofficial NuGet package

namespace Client::Main::Networking
{
	/// <summary>
	/// Manages TCP network connections, including establishing, maintaining, and disconnecting connections.
	/// Handles encryption and decryption pipelines using SimpleModulus and Xor32 algorithms.
	/// Supports sequential connections to different endpoints (e.g., Connect Server then Game Server).
	/// Implements IAsyncDisposable for proper resource management.
	/// </summary>
	class ConnectionManager : public IAsyncDisposable
	{
	private:
		ILoggerFactory *const _loggerFactory;
		ILogger<ConnectionManager*> *const _logger;
		SimpleModulusKeys *const _encryptKeys; // Encryption keys for SimpleModulus
		SimpleModulusKeys *const _decryptKeys; // Decryption keys for SimpleModulus

		// --- State Fields ---
		// These are volatile during the connect/disconnect cycle
		SocketConnection *_socketConnection; // Underlying socket connection
		IConnection *_connection; // Abstraction for network connection (potentially encrypted)
		CancellationTokenSource *_receiveCts; // Controls the receive loop for the CURRENT connection

		/// <summary>
		/// Gets the current network connection. Throws an exception if the connection is not initialized or has been disconnected.
		/// </summary>
	public:
		virtual ~ConnectionManager()
		{
			delete _loggerFactory;
			delete _logger;
			delete _encryptKeys;
			delete _decryptKeys;
			delete _socketConnection;
			delete _connection;
			delete _receiveCts;
		}

		IConnection *getConnection() const;

		/// <summary>
		/// Gets a value indicating whether the current network connection is established and active.
		/// Checks both the connection object and its underlying Connected property.
		/// </summary>
		bool getIsConnected() const;

		/// <summary>
		/// Initializes a new instance of the <see cref="ConnectionManager"/> class.
		/// </summary>
		/// <param name="loggerFactory">The logger factory used to create loggers.</param>
		/// <param name="encryptKeys">The SimpleModulus keys for encryption.</param>
		/// <param name="decryptKeys">The SimpleModulus keys for decryption.</param>
		ConnectionManager(ILoggerFactory *loggerFactory, SimpleModulusKeys *encryptKeys, SimpleModulusKeys *decryptKeys);

		/// <summary>
		/// Establishes a TCP connection to the specified host and port.
		/// Configures the packet processing pipeline, including optional encryption.
		/// Creates connection resources but DOES NOT start the receiving loop automatically.
		/// Uses local variables for new resources and assigns them to class fields only upon full success.
		/// </summary>
		/// <param name="host">The host name or IP address of the server.</param>
		/// <param name="port">The port number of the server.</param>
		/// <param name="useEncryption">True to enable encryption (SimpleModulus and Xor32), false for a raw, unencrypted connection.</param>
		/// <param name="cancellationToken">A cancellation token that can be used to cancel the connection attempt.</param>
		/// <returns>True if the connection infrastructure was successfully established; otherwise, false.</returns>
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task<bool> ConnectAsync(string host, int port, bool useEncryption, CancellationToken cancellationToken = default)
		Task<bool> *ConnectAsync(const std::wstring &host, int port, bool useEncryption, CancellationToken cancellationToken = System::Threading::CancellationToken());
	};
