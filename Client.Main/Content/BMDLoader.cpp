//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "BMDLoader.h"
#include "../Constants.h"
#include "TextureLoader.h"
#include "IVertexDeformer.h"

using namespace Client::Data::BMD;
using namespace Client::Main::Graphics;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Content
{

BMDLoader *BMDLoader::Instance = new BMDLoader();

	BMDLoader *BMDLoader::getInstance()
	{
		return Instance;
	}

	BMDLoader::MeshCacheKey::MeshCacheKey(int assetId, int meshIndex)
	{
		AssetId = assetId;
		MeshIndex = meshIndex;
	}

	int BMDLoader::MeshCacheKey::getAssetId() const
	{
		return AssetId;
	}

	int BMDLoader::MeshCacheKey::getMeshIndex() const
	{
		return MeshIndex;
	}

	bool BMDLoader::MeshCacheKey::Equals(MeshCacheKey other) const
	{
		return getAssetId() == other.getAssetId() && getMeshIndex() == other.getMeshIndex();
	}

	bool BMDLoader::MeshCacheKey::Equals(std::any obj) const
	{
		MeshCacheKey other = dynamic_cast<MeshCacheKey>(obj);
		return other != nullptr && Equals(other);
	}

	int BMDLoader::MeshCacheKey::GetHashCode() const
	{
		return HashCode->Combine(getAssetId(), getMeshIndex());
	}

	int BMDLoader::getFrameVBUpdates() const
	{
		return FrameVBUpdates;
	}

	void BMDLoader::setFrameVBUpdates(int value)
	{
		FrameVBUpdates = value;
	}

	int BMDLoader::getFrameIBUploads() const
	{
		return FrameIBUploads;
	}

	void BMDLoader::setFrameIBUploads(int value)
	{
		FrameIBUploads = value;
	}

	int BMDLoader::getFrameVerticesTransformed() const
	{
		return FrameVerticesTransformed;
	}

	void BMDLoader::setFrameVerticesTransformed(int value)
	{
		FrameVerticesTransformed = value;
	}

	int BMDLoader::getFrameMeshesProcessed() const
	{
		return FrameMeshesProcessed;
	}

	void BMDLoader::setFrameMeshesProcessed(int value)
	{
		FrameMeshesProcessed = value;
	}

	int BMDLoader::getFrameCacheHits() const
	{
		return FrameCacheHits;
	}

	void BMDLoader::setFrameCacheHits(int value)
	{
		FrameCacheHits = value;
	}

	int BMDLoader::getFrameCacheMisses() const
	{
		return FrameCacheMisses;
	}

	void BMDLoader::setFrameCacheMisses(int value)
	{
		FrameCacheMisses = value;
	}

	int BMDLoader::getLastFrameVBUpdates() const
	{
		return LastFrameVBUpdates;
	}

	void BMDLoader::setLastFrameVBUpdates(int value)
	{
		LastFrameVBUpdates = value;
	}

	int BMDLoader::getLastFrameIBUploads() const
	{
		return LastFrameIBUploads;
	}

	void BMDLoader::setLastFrameIBUploads(int value)
	{
		LastFrameIBUploads = value;
	}

	int BMDLoader::getLastFrameVerticesTransformed() const
	{
		return LastFrameVerticesTransformed;
	}

	void BMDLoader::setLastFrameVerticesTransformed(int value)
	{
		LastFrameVerticesTransformed = value;
	}

	int BMDLoader::getLastFrameMeshesProcessed() const
	{
		return LastFrameMeshesProcessed;
	}

	void BMDLoader::setLastFrameMeshesProcessed(int value)
	{
		LastFrameMeshesProcessed = value;
	}

	int BMDLoader::getLastFrameCacheHits() const
	{
		return LastFrameCacheHits;
	}

	void BMDLoader::setLastFrameCacheHits(int value)
	{
		LastFrameCacheHits = value;
	}

	int BMDLoader::getLastFrameCacheMisses() const
	{
		return LastFrameCacheMisses;
	}

	void BMDLoader::setLastFrameCacheMisses(int value)
	{
		LastFrameCacheMisses = value;
	}

	BMDLoader::BufferCacheEntry::BufferCacheEntry(Color *color, int boneMatrixHash)
	{
		LastColor = color;
		LastBoneMatrixHash = boneMatrixHash;
		IsValid = true;
	}

	BMDLoader::BMDLoader()
	{
		LoadBlendingConfig();
	}

	void BMDLoader::LoadBlendingConfig()
	{
		_blendingConfig = new(StringComparer::OrdinalIgnoreCase);

		try
		{
			auto asm_Keyword = Assembly::GetExecutingAssembly();

			// Looking for exactly one resource ending with the file name
			auto resName = asm_Keyword->GetManifestResourceNames().SingleOrDefault([&] (std::any n)
			{
				n->EndsWith(L"bmd_blending_config.json", StringComparison::OrdinalIgnoreCase);
			});

			if (resName == nullptr)
			{
				_logger == nullptr ? nullptr : _logger->LogWarning(std::wstring(L"Embedded resource 'bmd_blending_config.json' not found ") + L"(check Build Action = Embedded Resource and RootNamespace).");
				return;
			}

//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using var stream = asm.GetManifestResourceStream(resName);
			{
				auto stream = asm_Keyword->GetManifestResourceStream(resName);;
				if (stream == nullptr)
				{
					_logger == nullptr ? nullptr : _logger->LogWarning(StringHelper::formatSimple(L"Failed to open stream '{0}'.", resName));
					return;
				}
        
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using var reader = new StreamReader(stream);
				{
					auto reader = StreamReader(stream);;
					auto json = reader.ReadToEnd();
    
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using var doc = JsonDocument.Parse(json);
					{
						auto doc = JsonDocument::Parse(json);;
						auto cleanObj = std::unordered_map<std::wstring, std::unordered_map<int, std::wstring>>(StringComparer::OrdinalIgnoreCase);
        
						for (auto prop : *doc.RootElement::EnumerateObject())
						{
							if (prop->Name->StartsWith(L"comment", StringComparison::OrdinalIgnoreCase))
							{
								continue;
							}
        
							auto innerDict = std::unordered_map<int, std::wstring>();
							for (auto mesh : *prop->Value->EnumerateObject())
							{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
