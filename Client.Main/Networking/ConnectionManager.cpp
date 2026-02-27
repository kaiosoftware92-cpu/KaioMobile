#include "ConnectionManager.h"

using namespace Microsoft::Extensions::Logging;
using namespace MUnique::OpenMU::Network;
using namespace MUnique::OpenMU::Network::SimpleModulus;
using namespace MUnique::OpenMU::Network::Xor;
using namespace Pipelines::Sockets::Unofficial;

namespace Client::Main::Networking
{

	IConnection *ConnectionManager::getConnection() const
	{
//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: return _connection ?? throw new InvalidOperationException("Connection has not been initialized or is disconnected.");
		return (_connection != nullptr) ? _connection : throw InvalidOperationException("Connection has not been initialized or is disconnected.");
	}

	bool ConnectionManager::getIsConnected() const
	{
		return _connection == nullptr ? nullptr : (_connection->Connected != nullptr) ? _connection->Connected : false;
	}

	ConnectionManager::ConnectionManager(ILoggerFactory *loggerFactory, SimpleModulusKeys *encryptKeys, SimpleModulusKeys *decryptKeys) : _loggerFactory(loggerFactory), _logger(_loggerFactory->CreateLogger<ConnectionManager*>()), _encryptKeys(encryptKeys), _decryptKeys(decryptKeys)
	{
		_logger->LogDebug(L"ConnectionManager created.");
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task<bool> ConnectAsync(string host, int port, bool useEncryption, CancellationToken cancellationToken = default)
	Task<bool> *ConnectionManager::ConnectAsync(const std::wstring &host, int port, bool useEncryption, CancellationToken cancellationToken)
	{
		if (getIsConnected())
		{
			_logger->LogWarning(L"🔌 Already connected. Disconnect first before connecting to {Host}:{Port}.", host, port);
			return false;
		}

		_logger->LogInformation(L"🔌 Attempting connection infrastructure setup for {Host}:{Port} (Encryption: {UseEncryption})...", host, port, useEncryption);

		// --- STEP 1: Ensure previous connection state is fully cleaned up ---
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await CleanupCurrentConnectionAsync();
		_logger->LogDebug(L"Pre-connection cleanup completed.");

		// --- STEP 2: Create NEW resources using LOCAL variables ---
		SocketConnection *newSocketConn = nullptr;
		IConnection *newConnection = nullptr;
		CancellationTokenSource *newReceiveCts = nullptr;

		try
		{
			// Resolve host name to IP addresses and select the first IPv4 address
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			auto ipAddress = (await Dns::GetHostAddressesAsync(host, cancellationToken)).FirstOrDefault([&] (std::any a)
			{
				return a->AddressFamily == AddressFamily::InterNetwork;
			});
			if (ipAddress == nullptr)
			{
				_logger->LogError(L"❓ Failed to resolve IPv4 address for host: {Host}", host);
				return false;
			}
			auto endPoint = new IPEndPoint(ipAddress, port);

			// Create new SocketConnection
			auto pipeOptions = new PipeOptions();
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			newSocketConn = await SocketConnection::ConnectAsync(endPoint, pipeOptions);
			_logger->LogInformation(L"✔️ Socket connected to {EndPoint}. Socket HashCode: {HashCode}", endPoint, newSocketConn->GetHashCode());

			auto connectionLogger = _loggerFactory->CreateLogger<getConnection()*>();
			IDuplexPipe *transportPipe = newSocketConn;

			// Setup encryption pipeline if requested
			if (useEncryption)
			{
				auto decryptor = new PipelinedSimpleModulusDecryptor(transportPipe->Input, _decryptKeys);
				auto simpleModulusEncryptor = new PipelinedSimpleModulusEncryptor(transportPipe->Output, _encryptKeys);
				auto xor32Encryptor = new PipelinedXor32Encryptor(simpleModulusEncryptor->Writer);
				newConnection = new Connection(transportPipe, decryptor, xor32Encryptor, connectionLogger);
				_logger->LogInformation(L"🔒 Encryption pipeline established for new connection. Connection HashCode: {HashCode}", newConnection->GetHashCode());

//C# TO C++ CONVERTER TODO TASK: A 'delete xor32Encryptor' statement was not added since xor32Encryptor was passed to a method or constructor. Handle memory management manually.
				delete simpleModulusEncryptor;
//C# TO C++ CONVERTER TODO TASK: A 'delete decryptor' statement was not added since decryptor was passed to a method or constructor. Handle memory management manually.
			}
			else
			{
				newConnection = new Connection(transportPipe, nullptr, nullptr, connectionLogger);
				_logger->LogInformation(L"🔓 Raw (unencrypted) pipeline established for new connection. Connection HashCode: {HashCode}", newConnection->GetHashCode());
			}

			// Create a specific CancellationTokenSource for this connection's receive loop but DO NOT start the loop here.
			newReceiveCts = new CancellationTokenSource();
			_logger->LogDebug(L"Created new CTS HashCode {CtsHash} for Connection HashCode {ConnHash}", newReceiveCts->GetHashCode(), newConnection->GetHashCode());

			// --- STEP 3: Assign NEW resources to class fields ONLY AFTER success ---
			_socketConnection = newSocketConn;
			_connection = newConnection;
			_receiveCts = newReceiveCts;

			_logger->LogInformation(L"✅ Connection infrastructure established, ready to start listening.");

//C# TO C++ CONVERTER TODO TASK: A 'delete transportPipe' statement was not added since transportPipe was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete pipeOptions' statement was not added since pipeOptions was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete endPoint' statement was not added since endPoint was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete newReceiveCts' statement was not added since newReceiveCts was assigned to a field. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete newConnection' statement was not added since newConnection was assigned to a field. Handle memory management manually.
			return true;
		}
		catch (const SocketException &ex)
		{
			_logger->LogError(ex, L"❌ Socket error during connection to {Host}:{Port}: {ErrorCode}", host, port, ex->SocketErrorCode);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			await CleanupTemporaryResourcesAsync(newSocketConn, newConnection, newReceiveCts);

//C# TO C++ CONVERTER TODO TASK: A 'delete newReceiveCts' statement was not added since newReceiveCts was assigned to a field. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete newConnection' statement was not added since newConnection was assigned to a field. Handle memory management manually.
			return false;
		}
		catch (const OperationCanceledException &e1)
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//			when (cancellationToken.IsCancellationRequested)
	//			{
	//				_logger.LogWarning("🚫 Connection attempt to {Host}:{Port} cancelled by external token.", host, port);
	//				await CleanupTemporaryResourcesAsync(newSocketConn, newConnection, newReceiveCts);
	//				return false;
	//			}
		catch (const OperationCanceledException &ex)
		{
			_logger->LogWarning(ex, L"🚫 Operation cancelled during connection setup for {Host}:{Port}.", host, port);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			await CleanupTemporaryResourcesAsync(newSocketConn, newConnection, newReceiveCts);

//C# TO C++ CONVERTER TODO TASK: A 'delete newReceiveCts' statement was not added since newReceiveCts was assigned to a field. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete newConnection' statement was not added since newConnection was assigned to a field. Handle memory management manually.
			return false;
		}
		catch (const std::runtime_error &ex)
		{
			_logger->LogError(ex, L"💥 Unexpected error while connecting to {Host}:{Port}.", host, port);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			await CleanupTemporaryResourcesAsync(newSocketConn, newConnection, newReceiveCts);

//C# TO C++ CONVERTER TODO TASK: A 'delete newReceiveCts' statement was not added since newReceiveCts was assigned to a field. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete newConnection' statement was not added since newConnection was assigned to a field. Handle memory management manually.
			return false;
		}
	}

	/// <summary>
	/// Starts the background packet receiving loop for the established connection.
	/// Should only be called after ConnectAsync returns true.
	/// </summary>
	/// <param name="externalCancellationToken">Optional external cancellation token to link with the internal CTS.</param>
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//	public void StartReceiving(CancellationToken externalCancellationToken = default)
	//		{
	//			var currentConnection = _connection;
	//			var currentCts = _receiveCts;
	//
	//			if (currentConnection == nullptr || currentCts == nullptr || currentCts.IsCancellationRequested)
	//			{
	//				_logger.LogError("Cannot start receiving: Connection (IsNull={ConnNull}) or CTS (IsNull={CtsNull}, IsCancelled={CtsCancelled}) is not valid.", currentConnection == nullptr, currentCts == nullptr, currentCts == nullptr ? nullptr : currentCts.IsCancellationRequested);
	//				return;
	//			}
	//
	//			try
	//			{
	//				var linkedCts = CancellationTokenSource.CreateLinkedTokenSource(currentCts.Token, externalCancellationToken);
	//				_logger.LogDebug("Explicitly starting BeginReceiveAsync for Connection HashCode {HashCode} with linked CTS (Internal CTS HashCode: {CtsHash}).", currentConnection.GetHashCode(), currentCts.GetHashCode());
	//				_ = currentConnection.BeginReceiveAsync();
	//				_logger.LogInformation("👂 Started listening for packets on connection (Connection HashCode: {ConnHash}).", currentConnection.GetHashCode());
	//			}
	//			catch (ObjectDisposedException odEx)
	//			{
	//				_logger.LogError(odEx, "💥 Failed to start BeginReceiveAsync: ObjectDisposedException. Connection or CTS might have been disposed concurrently.");
	//			}
	//			catch (Exception ex)
	//			{
	//				_logger.LogError(ex, "💥 Failed to start BeginReceiveAsync for connection (Connection HashCode: {ConnHash}).", currentConnection == nullptr ? nullptr : currentConnection.GetHashCode() ?? 0);
	//			}
	//		}

	/// <summary>
	/// Gracefully disconnects the current active network connection.
	/// </summary>
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//	public async Task DisconnectAsync()
	//		{
	//			var connectionToDisconnect = _connection;
	//			var socketToDisconnect = _socketConnection;
	//			var ctsToCancel = _receiveCts;
	//
	//			if (connectionToDisconnect != nullptr && connectionToDisconnect.Connected)
	//			{
	//				_logger.LogInformation("🔌 Disconnecting current connection (Connection HashCode: {ConnHash}, Socket HashCode: {SockHash})...", connectionToDisconnect.GetHashCode(), socketToDisconnect == nullptr ? nullptr : socketToDisconnect.GetHashCode() ?? 0);
	//
	//				if (ctsToCancel != nullptr && !ctsToCancel.IsCancellationRequested)
	//				{
	//					_logger.LogDebug("Requesting cancellation of receive loop (CTS HashCode: {CtsHash})", ctsToCancel.GetHashCode());
	//					try
	//					{
	//						ctsToCancel.Cancel();
	//						await Task.Delay(50);
	//					}
	//					catch (ObjectDisposedException)
	//					{
	//						_logger.LogWarning("CTS (HashCode: {CtsHash}) was already disposed before cancel.", ctsToCancel.GetHashCode());
	//					}
	//					catch (Exception ex)
	//					{
	//						_logger.LogError(ex, "Error cancelling CTS (HashCode: {CtsHash})", ctsToCancel.GetHashCode());
	//					}
	//				}
	//
	//				try
	//				{
	//					await connectionToDisconnect.DisconnectAsync();
	//					_logger.LogInformation("✔️ Connection.DisconnectAsync() completed for Connection HashCode: {ConnHash}.", connectionToDisconnect.GetHashCode());
	//				}
	//				catch (Exception ex)
	//				{
	//					_logger.LogError(ex, "💥 Error during connection.DisconnectAsync() for Connection HashCode: {ConnHash}. Proceeding with cleanup.", connectionToDisconnect.GetHashCode());
	//				}
	//
	//				await Task.Delay(50);
	//			}
	//			else
	//			{
	//				_logger.LogInformation("🔌 No active connection found to disconnect, or already disconnected.");
	//			}
	//
	//			await CleanupCurrentConnectionAsync();
	//		}

	/// <summary>
	/// Cleans up resources associated with the CURRENT connection fields.
	/// </summary>
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//	private async Task CleanupCurrentConnectionAsync()
	//		{
	//			_logger.LogDebug("CleanupCurrentConnectionAsync started...");
	//
	//			var connectionToClean = _connection;
	//			var socketToClean = _socketConnection;
	//			var ctsToClean = _receiveCts;
	//
	//			_connection = nullptr;
	//			_socketConnection = nullptr;
	//			_receiveCts = nullptr;
	//
	//			if (ctsToClean != nullptr)
	//			{
	//				if (!ctsToClean.IsCancellationRequested)
	//				{
	//					try
	//					{
	//						ctsToClean.Cancel();
	//					}
	//					catch
	//					{
	//					}
	//				}
	//				try
	//				{
	//					_logger.LogTrace("Cleanup: Disposing CTS HashCode: {CtsHash}", ctsToClean.GetHashCode());
	//					delete ctsToClean;
	//				}
	//				catch
	//				{
	//				}
	//			}
	//
	//			if (connectionToClean != nullptr)
	//			{
	//				_logger.LogTrace("Cleanup: Disposing Connection HashCode: {ConnHash}", connectionToClean.GetHashCode());
	//				if (connectionToClean is IAsyncDisposable asyncDisposableConnection)
	//				{
	//					try
	//					{
	//						await asyncDisposableConnection.DisposeAsync();
	//					}
	//					catch
	//					{
	//					}
	//				}
	//				else if (connectionToClean is IDisposable disposableConnection)
	//				{
	//					try
	//					{
	//						delete disposableConnection;
	//					}
	//					catch
	//					{
	//					}
	//				}
	//			}
	//
	//			if (socketToClean != nullptr)
	//			{
	//				_logger.LogTrace("Cleanup: Disposing SocketConnection HashCode: {SockHash}", socketToClean.GetHashCode());
	//				try
	//				{
	//					delete socketToClean;
	//				}
	//				catch
	//				{
	//				}
	//			}
	//
	//			_logger.LogDebug("CleanupCurrentConnectionAsync finished.");
	//		}

	/// <summary>
	/// Helper method to clean up resources created temporarily during a failed ConnectAsync attempt.
	/// </summary>
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//	private async Task CleanupTemporaryResourcesAsync(SocketConnection socketConn, IConnection conn, CancellationTokenSource cts)
	//		{
	//			_logger.LogWarning("Cleaning up temporary resources from failed connection attempt...");
	//			if (cts != nullptr)
	//			{
	//				if (!cts.IsCancellationRequested)
	//				{
	//					try
	//					{
	//						cts.Cancel();
	//					}
	//					catch
	//					{
	//					}
	//				}
	//				try
	//				{
	//					delete cts;
	//				}
	//				catch
	//				{
	//				}
	//			}
	//			if (conn != nullptr)
	//			{
	//				if (conn is IAsyncDisposable ad)
	//				{
	//					try
	//					{
	//						await ad.DisposeAsync();
	//					}
	//					catch
	//					{
	//					}
	//				}
	//				else if (conn is IDisposable d)
	//				{
	//					try
	//					{
	//						delete d;
	//					}
	//					catch
	//					{
	//					}
	//				}
	//			}
	//			if (socketConn != nullptr)
	//			{
	//				try
	//				{
	//					delete socketConn;
	//				}
	//				catch
	//				{
	//				}
	//			}
	//			_logger.LogWarning("Temporary resource cleanup finished.");
	//		}

	/// <summary>
	/// Asynchronously disposes of the ConnectionManager, ensuring all resources are released.
	/// </summary>
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//	public async ValueTask DisposeAsync()
	//		{
	//			_logger.LogInformation("🧹 Disposing ConnectionManager...");
	//			await DisconnectAsync();
	//			_logger.LogInformation("✔️ ConnectionManager disposed.");
	//			GC.SuppressFinalize(this);
	//		}

//C# TO C++ CONVERTER TODO TASK: A 'delete newReceiveCts' statement was not added since newReceiveCts was assigned to a field. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete newConnection' statement was not added since newConnection was assigned to a field. Handle memory management manually.
}
