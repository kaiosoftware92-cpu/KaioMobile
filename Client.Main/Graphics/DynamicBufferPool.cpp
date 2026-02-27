//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "DynamicBufferPool.h"
#include "../Constants.h"

using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Graphics
{

std::map<int, std::deque<PoolEntry<DynamicVertexBuffer*>*>> DynamicBufferPool::_vertexPools;
std::map<int, std::deque<PoolEntry<DynamicIndexBuffer*>*>> DynamicBufferPool::_index16Pools;
std::map<int, std::deque<PoolEntry<DynamicIndexBuffer*>*>> DynamicBufferPool::_index32Pools;
const std::any DynamicBufferPool::_vertexLock = std::any();
const std::any DynamicBufferPool::_index16Lock = std::any();
const std::any DynamicBufferPool::_index32Lock = std::any();
GraphicsDevice *DynamicBufferPool::_graphicsDevice;
int DynamicBufferPool::_frameId = 0;
VertexDeclaration *DynamicBufferPool::_explicitVertexDeclaration;

	int DynamicBufferPool::getCurrentFrameId()
	{
		return Volatile::Read(_frameId);
	}

	VertexDeclaration *DynamicBufferPool::GetExplicitVertexDeclaration()
	{
		if (_explicitVertexDeclaration == nullptr)
		{
			VertexElement tempVar(0, VertexElementFormat::Vector3, VertexElementUsage::Position, 0);
			VertexElement tempVar4(28, VertexElementFormat::Vector2, VertexElementUsage::TextureCoordinate, 0);
			VertexElement tempVar3(16, VertexElementFormat::Vector3, VertexElementUsage::Normal, 0);
			VertexElement tempVar2(12, VertexElementFormat::Color, VertexElementUsage::Color, 0);
			_explicitVertexDeclaration = new VertexDeclaration(&tempVar, &tempVar2, &tempVar3, &tempVar4); // Total: 36 bytes
		}
		return _explicitVertexDeclaration;
	}

	void DynamicBufferPool::SetGraphicsDevice(GraphicsDevice *graphicsDevice)
	{
		if (_graphicsDevice != nullptr)
		{
			_graphicsDevice->DeviceResetting -= OnDeviceResetting;
			_graphicsDevice->DeviceReset -= OnDeviceReset;
			_graphicsDevice->DeviceLost -= OnDeviceLost;
		}

		_graphicsDevice = graphicsDevice;
		Volatile::Write(_frameId, 0);

		if (_graphicsDevice != nullptr)
		{
			_graphicsDevice->DeviceResetting += OnDeviceResetting;
			_graphicsDevice->DeviceReset += OnDeviceReset;
			_graphicsDevice->DeviceLost += OnDeviceLost;
		}

		ClearPools();
	}

	void DynamicBufferPool::SetEnabled(bool enabled)
	{
		Constants::ENABLE_DYNAMIC_BUFFER_POOL = enabled;
		if (!enabled)
		{
			ClearPools();
		}
	}

	void DynamicBufferPool::BeginFrame(int frameIndex)
	{
		if (!Constants::ENABLE_DYNAMIC_BUFFER_POOL)
		{
			return;
		}

		if (frameIndex < 0)
		{
			frameIndex = 0;
		}

		int current = Volatile::Read(_frameId);
		if (frameIndex <= current)
		{
			frameIndex = current + 1; // guarantee monotonic progression
		}

		Volatile::Write(_frameId, frameIndex);
		PruneStaleBuffers();
	}

	DynamicVertexBuffer *DynamicBufferPool::RentVertexBuffer(int requiredVertexCount)
	{
		if (_graphicsDevice == nullptr || requiredVertexCount <= 0)
		{
			return nullptr;
		}

		if (!Constants::ENABLE_DYNAMIC_BUFFER_POOL)
		{
			return new DynamicVertexBuffer(_graphicsDevice, GetExplicitVertexDeclaration(), requiredVertexCount, BufferUsage::WriteOnly);
		}

		auto pooled = RentFromPool(_vertexPools, _vertexLock, requiredVertexCount);
		if (pooled != nullptr)
		{
			return pooled;
		}

		return new DynamicVertexBuffer(_graphicsDevice, GetExplicitVertexDeclaration(), requiredVertexCount, BufferUsage::WriteOnly);
	}

	DynamicIndexBuffer *DynamicBufferPool::RentIndexBuffer(int requiredIndexCount, bool prefer16Bit)
	{
		if (_graphicsDevice == nullptr || requiredIndexCount <= 0)
		{
			return nullptr;
		}

		if (!Constants::ENABLE_DYNAMIC_BUFFER_POOL)
		{
			return new DynamicIndexBuffer(_graphicsDevice, prefer16Bit ? IndexElementSize::SixteenBits : IndexElementSize::ThirtyTwoBits, requiredIndexCount, BufferUsage::WriteOnly);
		}

		auto targetPools = prefer16Bit ? _index16Pools : _index32Pools;
		auto targetLock = prefer16Bit ? _index16Lock : _index32Lock;

		auto pooled = RentFromPool(targetPools, targetLock, requiredIndexCount);
		if (pooled != nullptr)
		{
			return pooled;
		}

		return new DynamicIndexBuffer(_graphicsDevice, prefer16Bit ? IndexElementSize::SixteenBits : IndexElementSize::ThirtyTwoBits, requiredIndexCount, BufferUsage::WriteOnly);
	}

	void DynamicBufferPool::ReturnVertexBuffer(DynamicVertexBuffer *buffer)
	{
		if (buffer == nullptr || buffer->IsDisposed)
		{
			return;
		}

		if (!Constants::ENABLE_DYNAMIC_BUFFER_POOL)
		{
			delete buffer;
			return;
		}

		if (buffer->GraphicsDevice != _graphicsDevice)
		{
			delete buffer;
			return;
		}

		ReturnToPool(_vertexPools, _vertexLock, buffer->VertexCount, buffer);
	}

	void DynamicBufferPool::ReturnIndexBuffer(DynamicIndexBuffer *buffer)
	{
		if (buffer == nullptr || buffer->IsDisposed)
		{
			return;
		}

		if (!Constants::ENABLE_DYNAMIC_BUFFER_POOL)
		{
			delete buffer;
			return;
		}

		if (buffer->GraphicsDevice != _graphicsDevice)
		{
			delete buffer;
			return;
		}

		auto pools = buffer->IndexElementSize == IndexElementSize::SixteenBits ? _index16Pools : _index32Pools;
		auto targetLock = buffer->IndexElementSize == IndexElementSize::SixteenBits ? _index16Lock : _index32Lock;

		ReturnToPool(pools, targetLock, buffer->IndexCount, buffer);
	}

	void DynamicBufferPool::ClearPools()
	{
		ClearPool(_vertexPools, _vertexLock);
		ClearPool(_index16Pools, _index16Lock);
		ClearPool(_index32Pools, _index32Lock);
	}

	void DynamicBufferPool::OnDeviceResetting(std::any sender, EventArgs *e)
	{
		ClearPools();
	}

	void DynamicBufferPool::OnDeviceReset(std::any sender, EventArgs *e)
	{
		ClearPools();
	}

	void DynamicBufferPool::OnDeviceLost(std::any sender, EventArgs *e)
	{
		ClearPools();
	}

	void DynamicBufferPool::PruneStaleBuffers()
	{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
