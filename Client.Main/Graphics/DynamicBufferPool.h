#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include <map>
#include <vector>
#include <deque>
#include <any>
#include <mutex>
#include <type_traits>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Graphics { template<typename TBuffer>class PoolEntry; }

using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Graphics
{
	/// <summary>
	/// Lightweight pool for dynamic vertex and index buffers that hides GPU allocation latency.
	/// Buffers are bucketed by capacity (rounded up) and reused on demand.
	/// </summary>
	class DynamicBufferPool final
	{
	private:
		static constexpr int MaxBuffersPerBucket = 8;

		// DX needs extra breathing room to avoid reusing buffers the GPU still references.
#if defined(WINDOWS_DX)
		static constexpr int MinFramesBeforeReuse = 4; // more conservative reuse window for DX
#else
		static constexpr int MinFramesBeforeReuse = 2; // avoid same-frame reuse elsewhere too
#endif
		// Increase idle window to avoid churn on iGPU: ~60s at 60 FPS
		static constexpr int MaxIdleFrames = 3600; // drop long-idle buffers to cap VRAM usage

//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private static readonly SortedDictionary<int, Queue<PoolEntry<DynamicVertexBuffer>>> _vertexPools = new();
		static std::map<int, std::deque<PoolEntry<DynamicVertexBuffer*>*>> _vertexPools;
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private static readonly SortedDictionary<int, Queue<PoolEntry<DynamicIndexBuffer>>> _index16Pools = new();
		static std::map<int, std::deque<PoolEntry<DynamicIndexBuffer*>*>> _index16Pools;
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private static readonly SortedDictionary<int, Queue<PoolEntry<DynamicIndexBuffer>>> _index32Pools = new();
		static std::map<int, std::deque<PoolEntry<DynamicIndexBuffer*>*>> _index32Pools;

		static const std::any _vertexLock;
		static const std::any _index16Lock;
		static const std::any _index32Lock;

		static GraphicsDevice *_graphicsDevice;
		static int _frameId;

		// Explicit VertexDeclaration to ensure correct layout on DirectX
		static VertexDeclaration *_explicitVertexDeclaration;

	private:
		template<typename TBuffer>
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to the C# readonly struct:
//ORIGINAL LINE: private readonly struct PoolEntry<TBuffer> where TBuffer : GraphicsResource
		class PoolEntry
		{
		static_assert(std::is_base_of<GraphicsResource, TBuffer>::value, L"TBuffer must inherit from GraphicsResource");
		private:
			TBuffer Buffer;
			int LastUsedFrame = 0;

		public:
			PoolEntry(TBuffer buffer, int frameId)
			{
				Buffer = buffer;
				LastUsedFrame = frameId;
			}

			TBuffer getBuffer() const
			{
				return Buffer;
			}
			int getLastUsedFrame() const
			{
				return LastUsedFrame;
			}

			PoolEntry() = default;
		};

	private:
		static int getCurrentFrameId();

		static VertexDeclaration *GetExplicitVertexDeclaration();

	public:
		static void SetGraphicsDevice(GraphicsDevice *graphicsDevice);

		/// <summary>
		/// Toggle pooling at runtime; disabling flushes existing pooled buffers.
		/// </summary>
		static void SetEnabled(bool enabled);

		/// <summary>
		/// Call once per frame (from the render thread) so pooling can enforce a safe reuse delay.
		/// </summary>
		static void BeginFrame(int frameIndex);

		static DynamicVertexBuffer *RentVertexBuffer(int requiredVertexCount);

		static DynamicIndexBuffer *RentIndexBuffer(int requiredIndexCount, bool prefer16Bit);

		static void ReturnVertexBuffer(DynamicVertexBuffer *buffer);

		static void ReturnIndexBuffer(DynamicIndexBuffer *buffer);

	private:
		static void ClearPools();

		static void OnDeviceResetting(std::any sender, EventArgs *e);
		static void OnDeviceReset(std::any sender, EventArgs *e);
		static void OnDeviceLost(std::any sender, EventArgs *e);

		template<typename TBuffer>
		static void ClearPool(std::map<int, std::deque<PoolEntry<TBuffer>*>> &pools, std::any poolLock)
		{
			static_assert(std::is_base_of<GraphicsResource, TBuffer>::value, L"TBuffer must inherit from GraphicsResource");

			{
				std::scoped_lock<std::mutex> lock(poolLock);
				for (auto queue : pools)
				{
					while (queue->Count > 0)
					{
						auto entry = queue->second.Dequeue();
						entry->Buffer == nullptr ? nullptr : entry->Buffer->Dispose();
					}
				}
				pools.clear();
			}
		}

		template<typename TBuffer>
		static TBuffer RentFromPool(std::map<int, std::deque<PoolEntry<TBuffer>*>> &pools, std::any poolLock, int requiredCount)
		{
			static_assert(std::is_base_of<GraphicsResource, TBuffer>::value, L"TBuffer must inherit from GraphicsResource");

			int currentFrame = getCurrentFrameId();

			{
				std::scoped_lock<std::mutex> lock(poolLock);
				TValue queue;
				std::unordered_map<int, std::deque<PoolEntry<TBuffer>*>>::const_iterator pools_iterator = pools.find(requiredCount);
				if (pools_iterator == pools.end() || queue->Count == 0)
				{
					queue = pools_iterator->second;
					return nullptr;
				}
				else
				{
					queue = pools_iterator->second;
				}

				while (queue->Count > 0)
				{
					auto entry = queue->Peek();
					if (entry->Buffer == nullptr || entry->Buffer->IsDisposed || entry->Buffer->GraphicsDevice != _graphicsDevice)
					{
						queue::Dequeue();
						entry->Buffer == nullptr ? nullptr : entry->Buffer->Dispose();
						continue;
					}

					if (!IsReusable(currentFrame, entry->LastUsedFrame))
					{
						return nullptr; // oldest entry is still hot; keep it for later
					}

					queue::Dequeue();
					return entry->Buffer;
				}
			}

			return nullptr;
		}

		template<typename TBuffer>
		static void ReturnToPool(std::map<int, std::deque<PoolEntry<TBuffer>*>> &pools, std::any poolLock, int bucketSize, TBuffer buffer)
		{
			static_assert(std::is_base_of<GraphicsResource, TBuffer>::value, L"TBuffer must inherit from GraphicsResource");

			int currentFrame = getCurrentFrameId();

			{
				std::scoped_lock<std::mutex> lock(poolLock);
				TValue queue;
				std::unordered_map<int, std::deque<PoolEntry<TBuffer>*>>::const_iterator pools_iterator = pools.find(bucketSize);
				if (pools_iterator == pools.end())
				{
					queue = pools_iterator->second;
					queue = std::deque<PoolEntry<TBuffer>*>();
					pools[bucketSize] = queue;
				}
				else
				{
					queue = pools_iterator->second;
				}

				if (queue->Count >= MaxBuffersPerBucket)
				{
					delete buffer;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
