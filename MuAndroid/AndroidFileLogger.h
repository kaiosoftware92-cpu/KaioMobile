#pragma once

#include <string>
#include <vector>
#include <stdexcept>
#include <functional>
#include "exceptionhelper.h"
#include "stringhelper.h"
#include "stringbuilder.h"
#include "tangible_filesystem.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MuAndroid { class AndroidFileLogger; }
namespace MuAndroid { class AndroidFileLogWriter; }

using namespace Android::App;
using namespace Android::Content;
using namespace Android::Provider;
using namespace Microsoft::Extensions::Logging;

namespace MuAndroid
{
	/// <summary>
	/// File logger provider for Android that writes logs to Downloads folder.
	/// Uses MediaStore API for Android 10+ compatibility.
	/// </summary>
	class AndroidFileLoggerProvider : public ILoggerProvider
	{
	private:
		ConcurrentDictionary<std::wstring, AndroidFileLogger*> *const _loggers = new ConcurrentDictionary<std::wstring, AndroidFileLogger*>();
		AndroidFileLogWriter *const _writer;

	public:
		AndroidFileLoggerProvider();

		ILogger *CreateLogger(const std::wstring &categoryName);

		~AndroidFileLoggerProvider();
	};

	class AndroidFileLogger : public ILogger
	{
	private:
		const std::wstring _categoryName;
		AndroidFileLogWriter *const _writer;

	public:
		virtual ~AndroidFileLogger()
		{
			delete _writer;
		}

		AndroidFileLogger(const std::wstring &categoryName, AndroidFileLogWriter *writer);

		template<typename TState>
		IDisposable *BeginScope(TState state)
		{
			return nullptr;
		}

		bool IsEnabled(LogLevel *logLevel);

		template<typename TState>
		void Log(LogLevel *logLevel, EventId *eventId, TState state, std::runtime_error exception, std::function<std::wstring(TState, std::runtime_error)> formatter)
		{
			if (!IsEnabled(logLevel))
			{
				return;
			}

//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to 'ToString':
			auto timestamp = DateTime::Now.ToString(L"yyyy-MM-dd HH:mm:ss.fff");
			auto level = GetLogLevelString(logLevel);
			auto message = formatter(state, exception);

			auto logEntry = std::wstring::Format(L"[{0}] [{1}] {2}: {3}", timestamp, level, _categoryName, message);

			if (exception != nullptr)
			{
				logEntry += StringHelper::formatSimple(L"\n{0}", exception);
			}

			_writer->WriteLog(logEntry);
		}

	private:
		static std::wstring GetLogLevelString(LogLevel *logLevel);
	};

	class AndroidFileLogWriter
	{
	private:
		BlockingCollection<std::wstring> *const _logQueue = new BlockingCollection<std::wstring>(1000);
		Thread *const _writerThread;
		CancellationTokenSource *const _cts = new CancellationTokenSource();
		const std::wstring _logFilePath;
		bool _disposed = false;

	public:
		AndroidFileLogWriter();

	private:
		std::wstring CreateFileViaMediaStore(const std::wstring &fileName);

	public:
		void WriteLog(const std::wstring &logEntry);

	private:
		void WriterLoop();

		void FlushToFile(const std::wstring &content);

		void FlushViaMediaStore(const std::wstring &content);

	public:
		~AndroidFileLogWriter();
	};
}
