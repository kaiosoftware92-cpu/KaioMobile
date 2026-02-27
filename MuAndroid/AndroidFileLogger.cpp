//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "AndroidFileLogger.h"

using namespace Android::App;
using namespace Android::Content;
using namespace Android::Provider;
using namespace Microsoft::Extensions::Logging;

namespace MuAndroid
{

	AndroidFileLoggerProvider::AndroidFileLoggerProvider() : _writer(new AndroidFileLogWriter())
	{
	}

	ILogger *AndroidFileLoggerProvider::CreateLogger(const std::wstring &categoryName)
	{
		return _loggers->GetOrAdd(categoryName, [&] (std::any name)
		{
			new AndroidFileLogger(name, _writer);
		});
	}

	AndroidFileLoggerProvider::~AndroidFileLoggerProvider()
	{
		delete _loggers;
		_loggers->Clear();
		delete _writer;
	}

	AndroidFileLogger::AndroidFileLogger(const std::wstring &categoryName, AndroidFileLogWriter *writer) : _categoryName(categoryName), _writer(writer)
	{
	}

	bool AndroidFileLogger::IsEnabled(LogLevel *logLevel)
	{
		return logLevel != LogLevel::None;
	}

	std::wstring AndroidFileLogger::GetLogLevelString(LogLevel *logLevel)
	{
	//C# TO C++ CONVERTER TODO TASK: 'switch expressions' are not converted by C# to C++ Converter:
	//			return logLevel switch
	//			{
	//				LogLevel.Trace => "TRACE",
	//				LogLevel.Debug => "DEBUG",
	//				LogLevel.Information => "INFO ",
	//				LogLevel.Warning => "WARN ",
	//				LogLevel.Error => "ERROR",
	//				LogLevel.Critical => "CRIT ",
	//				_ => "NONE "
	//			};
	}

	AndroidFileLogWriter::AndroidFileLogWriter() : _writerThread(new Thread([&] () {WriterLoop();});
		_writerThread->IsBackground = true;
		_writerThread->Name = L"AndroidFileLogWriter")
		{
		auto ctx = Application->Context;
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to 'ToString':
		auto timestamp = DateTime::Now.ToString(L"yyyyMMdd_HHmmss");
		auto fileName = StringHelper::formatSimple(L"MuAndroid_{0}.log", timestamp);

		// Try legacy path first (Android < 10)
		try
		{
			auto downloadsPath = Android::OS::Environment::GetExternalStoragePublicDirectory(Android::OS::Environment::DirectoryDownloads).AbsolutePath;

			_logFilePath = FileSystem::combine(downloadsPath, fileName);
			FileSystem::createDirectory(downloadsPath);

			// Test write
			File::WriteAllText(_logFilePath, std::wstring::Format(L"=== MuAndroid Log Started at {0:yyyy-MM-dd HH:mm:ss} ===\n", DateTime::Now));
		}
		catch (...)
		{
			// Android 10+ requires MediaStore API
			_logFilePath = CreateFileViaMediaStore(fileName);
		}

		// Start background writer thread
		_writerThread->Start();
		}

	std::wstring AndroidFileLogWriter::CreateFileViaMediaStore(const std::wstring &fileName)
	{
		// MediaStore API is only available on Android 10+ (API 29)
		if (!OperatingSystem::IsAndroidVersionAtLeast(29))
		{
			return L"";
		}

		auto ctx = Application->Context;

		auto values = new ContentValues();
		values->Put(MediaStore::IMediaColumns::DisplayName, fileName);
		values->Put(MediaStore::IMediaColumns::MimeType, L"text/plain");
		values->Put(MediaStore::IMediaColumns::RelativePath, Android::OS::Environment::DirectoryDownloads);

		auto uri = ctx->ContentResolver->Insert(MediaStore::Downloads::ExternalContentUri, values);

		if (uri != nullptr)
		{
			try
			{
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using var stream = ctx.ContentResolver.OpenOutputStream(uri);
				{
					auto stream = ctx->ContentResolver.OpenOutputStream(uri);;
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using var writer = new StreamWriter(stream);
					{
						auto writer = StreamWriter(stream);;
						writer.WriteLine(std::wstring::Format(L"=== MuAndroid Log Started at {0:yyyy-MM-dd HH:mm:ss} ===", DateTime::Now));
						writer.Flush();
					}
				}
			}
			catch (...)
			{
			}

//C# TO C++ CONVERTER TODO TASK: A 'delete values' statement was not added since values was passed to a method or constructor. Handle memory management manually.
			return StringHelper::formatSimple(L"/storage/emulated/0/Download/{0}", fileName);
		}

//C# TO C++ CONVERTER TODO TASK: A 'delete values' statement was not added since values was passed to a method or constructor. Handle memory management manually.
		return L"";
	}

	void AndroidFileLogWriter::WriteLog(const std::wstring &logEntry)
	{
		if (!_disposed && !_logFilePath.empty())
		{
			try
			{
				_logQueue->Add(logEntry, _cts->Token);
			}
			catch (const OperationCanceledException &e1)
			{
				// Logger is being disposed
			}
		}
	}

	void AndroidFileLogWriter::WriterLoop()
	{
		auto buffer = new StringBuilder(4096);

		while (!_cts->Token.IsCancellationRequested)
		{
			try
			{
				// Wait for log entry with timeout
				T logEntry;
				if (_logQueue->TryTake(logEntry, 500, _cts->Token))
				{
					buffer->appendLine(logEntry);

					// Batch write: collect more entries if available
					while (_logQueue->TryTake(logEntry, 0) && buffer->length() < 32768)
					{
						buffer->appendLine(logEntry);
					}

					// Write to file
					FlushToFile(buffer->toString());
					buffer->clear();
				}
			}
			catch (const OperationCanceledException &e1)
			{
				break;
			}
			catch (const std::runtime_error &ex)
			{
				Android::Util::Log->Error(L"AndroidFileLogWriter", StringHelper::formatSimple(L"Error writing log: {0}", ex));
			}
		}

		// Final flush
		if (buffer->length() > 0)
		{
			FlushToFile(buffer->toString());
		}

		delete buffer;
	}

	void AndroidFileLogWriter::FlushToFile(const std::wstring &content)
	{
		if (_logFilePath.empty())
		{
			return;
		}

		try
		{
			File::AppendAllText(_logFilePath, content);
		}
		catch (...)
		{
			// If legacy path fails, try MediaStore
			FlushViaMediaStore(content);
		}
	}

	void AndroidFileLogWriter::FlushViaMediaStore(const std::wstring &content)
	{
		if (!OperatingSystem::IsAndroidVersionAtLeast(29))
		{
			return;
		}

		try
		{
			auto ctx = Application->Context;
			auto fileName = FileSystem::getFileName(_logFilePath);

			// Query for existing file
			auto selection = StringHelper::formatSimple(L"{0} = ?", MediaStore::IMediaColumns::DisplayName);
			auto selectionArgs = std::vector<std::wstring> {fileName};

//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using var cursor = ctx.ContentResolver.Query(MediaStore.Downloads.ExternalContentUri, new[] { "_id" }, selection, selectionArgs, null);
			{
				auto cursor = ctx->ContentResolver.Query(MediaStore::Downloads::ExternalContentUri, std::vector<std::wstring> {L"_id"}, selection, selectionArgs, nullptr);;
        
				if (cursor != nullptr && cursor.MoveToFirst())
				{
					auto idColumn = cursor.GetColumnIndex(L"_id");
					auto id = cursor.GetLong(idColumn);
					auto uri = ContentUris::WithAppendedId(MediaStore::Downloads::ExternalContentUri, id);
        
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using var stream = ctx.ContentResolver.OpenOutputStream(uri, "wa");
					{
						auto stream = ctx->ContentResolver.OpenOutputStream(uri, L"wa");;
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using var writer = new StreamWriter(stream);
						{
							auto writer = StreamWriter(stream);;
							writer.Write(content);
							writer.Flush();
						}
					}
				}
			}
		}
		catch (const std::runtime_error &ex)
		{
			Android::Util::Log->Error(L"AndroidFileLogWriter", StringHelper::formatSimple(L"MediaStore write error: {0}", ex));
		}
	}

	AndroidFileLogWriter::~AndroidFileLogWriter()
	{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
