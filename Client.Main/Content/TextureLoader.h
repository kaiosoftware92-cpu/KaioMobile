#pragma once

#include "../MuGame.h"
#include <string>
#include <unordered_map>
#include <vector>
#include <stdexcept>
#include <functional>
#include "exceptionhelper.h"
#include "stringhelper.h"
#include "tangible_filesystem.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Content { class ClientTexture; }
namespace Client::Main::Content { class TextureScript; }

using namespace Client::Data;
using namespace Client::Data::Texture;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Extensions::Logging;

namespace Client::Main::Content
{
	class TextureLoader
	{
	private:
		static TextureLoader *Instance;

	public:
		virtual ~TextureLoader()
		{
			delete _textureTasks;
			delete _textures;
			delete _pathResolutionCache;
			delete _cleanupCts;
			delete _graphicsDevice;
			delete _logger;
		}

		static TextureLoader *getInstance();

		std::function<std::vector<unsigned char>(TextureData*)> CustomDecompressFunction = nullptr;

	private:
		ConcurrentDictionary<std::wstring, Lazy<Task<TextureData*>*>*> *const _textureTasks = new ConcurrentDictionary<std::wstring, Lazy<Task<TextureData*>*>*>();
		ConcurrentDictionary<std::wstring, ClientTexture*> *const _textures = new ConcurrentDictionary<std::wstring, ClientTexture*>();

		// Cache: Key -> Resolved Full Path (or empty if not found)
		ConcurrentDictionary<std::wstring, std::wstring> *const _pathResolutionCache = new ConcurrentDictionary<std::wstring, std::wstring>();

		CancellationTokenSource *const _cleanupCts = new CancellationTokenSource();
		const TimeSpan _cleanupInterval = TimeSpan::FromSeconds(60);
		const TimeSpan _textureTtl = TimeSpan::FromMinutes(5);
		GraphicsDevice *_graphicsDevice;

		readonly std::unordered_map<std::wstring, BaseReader<TextureData*>*> _readers = new()
		{
			{
				L".ozt", new OZTReader()
			}
		   ,
		   {
				L".tga", new OZTReader()
		   }
		   ,
		   {
				L".ozj", new OZJReader()
		   }
		   ,
		   {
				L".jpg", new OZJReader()
		   }
		   ,
		   {
				L".ozp", new OZPReader()
		   }
		   ,
		   {
				L".png", new OZPReader()
		   }
		   ,
		   {
				L".ozd", new OZDReader()
		   }
		   ,
		   {
				L".dds", new OZDReader() }
		   }

		ILogger *_logger = MuGame::getAppLoggerFactory() == nullptr ? nullptr : MuGame::getAppLoggerFactory()->CreateLogger<TextureLoader*>();

		// Precompiled logging messages
		static const std::function<void(ILogger*, const std::wstring&, std::runtime_error)> _logUnsupportedExt;
		static const std::function<void(ILogger*, const std::wstring&, std::runtime_error)> _logFailedLoadData;
		static const std::function<void(ILogger*, const std::wstring&, std::runtime_error)> _logFileNotFound;
		static const std::function<void(ILogger*, const std::wstring&, std::runtime_error)> _logFailedAsset;

		TextureLoader();

	public:
		void SetGraphicsDevice(GraphicsDevice *graphicsDevice);

		Task<TextureData*> *Prepare(const std::wstring &path);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task<Texture2D> PrepareAndGetTexture(string path)
		Task<Texture2D*> *PrepareAndGetTexture(const std::wstring &path);

	private:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task<TextureData> InternalPrepare(string path)
		Task<TextureData*> *InternalPrepare(const std::wstring &path);

		std::wstring FindTexturePath(const std::wstring &fullPath, const std::wstring &ext);

		/// <summary>
		/// Resolves a file path on a case-sensitive file system by finding the actual existing file 
		/// matching the path case-insensitively. Handles both mixed-case directories and filenames.
		/// </summary>
		std::wstring ResolveCaseInsensitivePath(const std::wstring &fullPath);

		std::wstring RecursiveResolvePath(const std::wstring &path);

		static std::wstring NormalizePathKey(const std::wstring &path);

		static TextureScript *ParseScript(const std::wstring &fileName);

	public:
		TextureData *Get(const std::wstring &path);

		TextureScript *GetScript(const std::wstring &path);

		Texture2D *GetTexture2D(const std::wstring &path);

	private:
		ClientTexture *TouchAndReturn(ClientTexture *texture);

		void Touch(ClientTexture *texture);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task CleanupLoopAsync(CancellationToken token)
		Task *CleanupLoopAsync(CancellationToken token);

		void CleanupStaleTextures();
		}
	};
