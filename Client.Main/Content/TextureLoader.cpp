//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "TextureLoader.h"
#include "ClientTextureData.h"
#include "../Constants.h"
#include "TextureScript.h"

using namespace Client::Data;
using namespace Client::Data::Texture;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Extensions::Logging;

namespace Client::Main::Content
{

TextureLoader *TextureLoader::Instance = new TextureLoader();

	TextureLoader *TextureLoader::getInstance()
	{
		return Instance;
	}

const std::function<void(ILogger*, const std::wstring&, std::runtime_error)> TextureLoader::_logUnsupportedExt = LoggerMessage::Define<std::wstring>(LogLevel::Debug, new EventId(1001, L"_logUnsupportedExt"), L"Unsupported file extension: {Ext}");
const std::function<void(ILogger*, const std::wstring&, std::runtime_error)> TextureLoader::_logFailedLoadData = LoggerMessage::Define<std::wstring>(LogLevel::Debug, new EventId(1002, L"_logFailedLoadData"), L"Failed to load texture data from: {Path}");
const std::function<void(ILogger*, const std::wstring&, std::runtime_error)> TextureLoader::_logFileNotFound = LoggerMessage::Define<std::wstring>(LogLevel::Debug, new EventId(1003, L"_logFileNotFound"), L"Texture file not found: {Path}");
const std::function<void(ILogger*, const std::wstring&, std::runtime_error)> TextureLoader::_logFailedAsset = LoggerMessage::Define<std::wstring>(LogLevel::Debug, new EventId(1004, L"_logFailedAsset"), L"Failed to load asset {Path}");

	TextureLoader::TextureLoader()
	{
		Task::Run([&] ()
		{
			CleanupLoopAsync(_cleanupCts->Token);
		});
	}

	void TextureLoader::SetGraphicsDevice(GraphicsDevice *graphicsDevice)
	{
		_graphicsDevice = graphicsDevice;
	}

	Task<TextureData*> *TextureLoader::Prepare(const std::wstring &path)
	{
		if (StringHelper::isEmptyOrWhiteSpace(path))
		{
//C# TO C++ CONVERTER TODO TASK: This exception's constructor requires only one argument:
//ORIGINAL LINE: throw new ArgumentException("Path cannot be null or whitespace.", nameof(path));
			throw std::invalid_argument("Path cannot be null or whitespace.");
		}

		std::wstring normalizedKey = NormalizePathKey(path);
		auto lazyTextureTask = _textureTasks->GetOrAdd(normalizedKey, [&] (std::any key)
		{
			new Lazy<Task<TextureData*>*>([&] ()
			{
				Task::Run([&] ()
				{
				InternalPrepare(path);
				});
			});
		}); // Pass original path to InternalPrepare

		return lazyTextureTask->Value;
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task<Texture2D> PrepareAndGetTexture(string path)
	Task<Texture2D*> *TextureLoader::PrepareAndGetTexture(const std::wstring &path)
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await Prepare(path);
		return GetTexture2D(path);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task<TextureData> InternalPrepare(string path)
	Task<TextureData*> *TextureLoader::InternalPrepare(const std::wstring &path)
	{
		try
		{
			// Note: path is relative here (e.g. "Interface/GF_logo.ozj")
			auto dataPath = FileSystem::combine(Constants::DataPath, path);
//C# TO C++ CONVERTER TODO TASK: There is no direct C++ equivalent to this .NET String method:
			std::wstring ext = Path::GetExtension(path) == L"" ? L"" : Path::GetExtension(path).ToLowerInvariant();

			std::any reader;
			if (ext.empty() || !_readers::TryGetValue(ext, reader))
			{
				if (_logger != nullptr && _logger->IsEnabled(LogLevel::Debug))
				{
					_logUnsupportedExt(_logger, (ext != nullptr) ? ext : L"", nullptr);
				}
				return nullptr;
			}

			std::wstring fullPath = FindTexturePath(dataPath, ext);
			if (fullPath == L"")
			{
				return nullptr;
			}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			auto data = await reader::Load(fullPath);
			if (data == nullptr)
			{
				if (_logger != nullptr && _logger->IsEnabled(LogLevel::Debug))
				{
					_logFailedLoadData(_logger, fullPath, nullptr);
				}
				return nullptr;
			}

			auto clientTexture = new ClientTexture();
			clientTexture->setInfo(data);
			clientTexture->setScript(ParseScript(path));
			clientTexture->setLastAccessUtc(DateTime::UtcNow);

			_textures->TryAdd(NormalizePathKey(path), clientTexture);

//C# TO C++ CONVERTER TODO TASK: A 'delete clientTexture' statement was not added since clientTexture was passed to a method or constructor. Handle memory management manually.
			return clientTexture->getInfo();
		}
		catch (const std::runtime_error &ex)
		{
			if (_logger != nullptr && _logger->IsEnabled(LogLevel::Debug))
			{
				_logFailedAsset(_logger, (path != nullptr) ? path : L"", ex);
			}
			return nullptr;
		}
	}

	std::wstring TextureLoader::FindTexturePath(const std::wstring &fullPath, const std::wstring &ext)
	{
		std::any reader;
		if (!_readers::TryGetValue(ext, reader))
		{
			return L"";
		}

		// Determine expected extension based on reader type logic (legacy MU logic)
//C# TO C++ CONVERTER TODO TASK: There is no direct C++ equivalent to this .NET String method:
		std::wstring expectedExtension = StringHelper::replace(reader->GetType()->Name->ToLowerInvariant(), L"reader", L"");

		// 1. Try path with correct extension
		std::wstring expectedFilePath = Path::ChangeExtension(fullPath, expectedExtension);
		std::wstring actualPath = ResolveCaseInsensitivePath(expectedFilePath);

		if (actualPath != L"")
		{
			return actualPath;
		}

		// 2. Try MU specific fallback: look in "texture" subdirectory of the parent
		// e.g., if looking for Data/World1/Terrain.jpg, look in Data/World1/texture/Terrain.jpg
		std::wstring parentFolder = FileSystem::getDirectoryName(expectedFilePath);
		if (!parentFolder.empty())
		{
			std::wstring fileName = FileSystem::getFileName(expectedFilePath);
			std::wstring fallbackPath = FileSystem::combine(parentFolder, L"texture", fileName);
			actualPath = ResolveCaseInsensitivePath(fallbackPath);

			if (actualPath != L"")
			{
				return actualPath;
			}
		}

		if (_logger != nullptr && _logger->IsEnabled(LogLevel::Debug))
		{
			_logFileNotFound(_logger, expectedFilePath, nullptr);
		}
		return L"";
	}

	std::wstring TextureLoader::ResolveCaseInsensitivePath(const std::wstring &fullPath)
	{
		if (fullPath.empty())
		{
			return L"";
		}

		std::wstring cacheKey = NormalizePathKey(fullPath);

		// Check cache
		TValue cachedPath;
		if (_pathResolutionCache->TryGetValue(cacheKey, cachedPath))
		{
			return cachedPath::empty() ? L"" : cachedPath;
		}

		// Fast path: Check if file exists exactly as requested
		if (FileSystem::fileExists(fullPath))
		{
			_pathResolutionCache->TryAdd(cacheKey, fullPath);
			return fullPath;
		}

		// Slow path: Resolve path components
		std::wstring resolvedPath = RecursiveResolvePath(fullPath);

		// Update cache (store empty string for failure to avoid repeated failed lookups)
		_pathResolutionCache->TryAdd(cacheKey, (resolvedPath != nullptr) ? resolvedPath : L"");

		return resolvedPath;
	}

	std::wstring TextureLoader::RecursiveResolvePath(const std::wstring &path)
	{
		// If the path points to an existing directory or file, we are good.
		if (FileSystem::fileExists(path) || FileSystem::directoryExists(path))
		{
			return path;
		}

		// Get the parent directory
		std::wstring parent = FileSystem::getDirectoryName(path);
		if (parent.empty())
		{
			return L""; // Root reached and not found
		}

		// Recursively resolve the parent first
		// This ensures we find the "Anchor" (e.g. Constants.DataPath) correctly
		std::wstring resolvedParent = RecursiveResolvePath(parent);

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
