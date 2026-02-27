#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "../MuGame.h"
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <algorithm>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <any>
#include <mutex>
#include "stringhelper.h"
#include "tangible_filesystem.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Content { class BufferCacheEntry; }
namespace Client::Main::Content { class IVertexDeformer; }

using namespace Client::Data::BMD;
using namespace Client::Main::Graphics;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Client::Main::Core::Utilities;
//C# TO C++ CONVERTER TODO TASK: The C# 'using static' statement  cannot be converted to C++:
//using static Client::Main::Core::Utilities::Utils;

namespace Client::Main::Content
{
	class BMDLoader
	{
	private:
		static BMDLoader *Instance;
		int FrameVBUpdates = 0;
		int FrameIBUploads = 0;
		int FrameVerticesTransformed = 0;
		int FrameMeshesProcessed = 0;
		int FrameCacheHits = 0;
		int FrameCacheMisses = 0;
		int LastFrameVBUpdates = 0;
		int LastFrameIBUploads = 0;
		int LastFrameVerticesTransformed = 0;
		int LastFrameMeshesProcessed = 0;
		int LastFrameCacheHits = 0;
		int LastFrameCacheMisses = 0;

	public:
		virtual ~BMDLoader()
		{
			delete _reader;
			delete _graphicsDevice;
			delete _logger;
		}

		static BMDLoader *getInstance();

	private:
		BMDReader *const _reader = new BMDReader();
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly Dictionary<string, Task<BMD>> _bmds = [];
		std::unordered_map<std::wstring, Task<BMD*>*> _bmds = [];
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly Dictionary<BMD, Dictionary<string, string>> _texturePathMap = [];
		std::unordered_map<BMD*, std::unordered_map<std::wstring, std::wstring>> _texturePathMap = [];
		std::unordered_map<std::wstring, std::unordered_map<int, std::wstring>> _blendingConfig;

	private:
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to the C# readonly struct:
//ORIGINAL LINE: private readonly struct MeshCacheKey : IEquatable<MeshCacheKey>
		class MeshCacheKey : public IEquatable<MeshCacheKey>
		{
		private:
			int AssetId = 0;
			int MeshIndex = 0;

		public:
			MeshCacheKey(int assetId, int meshIndex);

			int getAssetId() const;
			int getMeshIndex() const;

			bool Equals(MeshCacheKey other) override const;

			bool Equals(std::any obj) const;

			int GetHashCode() const;

			MeshCacheKey() = default;
		};

	private:
		static constexpr bool DisableGlobalMeshCache = false;
		// Enhanced cache state for GetModelBuffers to avoid redundant calculations
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly Dictionary<MeshCacheKey, BufferCacheEntry> _bufferCacheState = [];
		std::unordered_map<MeshCacheKey, BufferCacheEntry> _bufferCacheState = [];
		// Per-mesh optimization: track which bones influence a mesh
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly Dictionary<MeshCacheKey, short[]> _meshUsedBones = [];
		std::unordered_map<MeshCacheKey, std::vector<short>> _meshUsedBones = [];
		// Cache per (asset,mesh) vertex count to avoid per-frame summing
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly Dictionary<MeshCacheKey, int> _meshVertexCountCache = [];
		std::unordered_map<MeshCacheKey, int> _meshVertexCountCache = [];
		// Track if index data has been uploaded for this (asset,mesh) so we can skip re-upload
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly HashSet<MeshCacheKey> _indexInitialized = [];
		std::unordered_set<MeshCacheKey> _indexInitialized = [];

		// Track chosen index element size per mesh (true => 16-bit)
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly Dictionary<MeshCacheKey, bool> _indexIs16Bit = [];
		std::unordered_map<MeshCacheKey, bool> _indexIs16Bit = [];

		// Per-frame instrumentation (queried by DebugPanel)
	public:
		int getFrameVBUpdates() const;
		void setFrameVBUpdates(int value);
		int getFrameIBUploads() const;
		void setFrameIBUploads(int value);
		int getFrameVerticesTransformed() const;
		void setFrameVerticesTransformed(int value);
		int getFrameMeshesProcessed() const;
		void setFrameMeshesProcessed(int value);
		int getFrameCacheHits() const;
		void setFrameCacheHits(int value);
		int getFrameCacheMisses() const;
		void setFrameCacheMisses(int value);

		// Snapshot of previous frame (stable for UI)
		int getLastFrameVBUpdates() const;
		void setLastFrameVBUpdates(int value);
		int getLastFrameIBUploads() const;
		void setLastFrameIBUploads(int value);
		int getLastFrameVerticesTransformed() const;
		void setLastFrameVerticesTransformed(int value);
		int getLastFrameMeshesProcessed() const;
		void setLastFrameMeshesProcessed(int value);
		int getLastFrameCacheHits() const;
		void setLastFrameCacheHits(int value);
		int getLastFrameCacheMisses() const;
		void setLastFrameCacheMisses(int value);

	private:
		class BufferCacheEntry
		{
		public:
			Color *LastColor;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
