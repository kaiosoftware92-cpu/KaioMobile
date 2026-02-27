//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "BmdPreviewRenderer.h"
#include "InventoryItem.h"
#include "ItemDefinition.h"
#include "../../../../MuGame.h"
#include "../../../../Constants.h"
#include "../../../../../Client.Data/BMD/BMDTextureMesh.h"
#include "../../../../../Client.Data/BMD/BMDTextureBone.h"

using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Client::Main;
using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Graphics;
using namespace Client::Main::Models;

namespace Client::Main::Controls::UI::Game::Inventory
{

	ItemRenderProperties BmdPreviewRenderer::ItemRenderProperties::getDefault()
	{
		return new(0, false, false);
	}

	BmdPreviewRenderer::ItemRenderProperties::ItemRenderProperties(int level, bool isExcellent, bool isAncient)
	{
		Level = Math::Clamp(level, 0, 15);
		IsExcellent = isExcellent;
		IsAncient = isAncient;
	}

	int BmdPreviewRenderer::ItemRenderProperties::getLevel() const
	{
		return Level;
	}

	bool BmdPreviewRenderer::ItemRenderProperties::getIsExcellent() const
	{
		return IsExcellent;
	}

	bool BmdPreviewRenderer::ItemRenderProperties::getIsAncient() const
	{
		return IsAncient;
	}

	bool BmdPreviewRenderer::ItemRenderProperties::getRequiresDistinctKey() const
	{
		return getLevel() != 0 || getIsExcellent() || getIsAncient();
	}

	bool BmdPreviewRenderer::ItemRenderProperties::getShouldUseItemMaterial() const
	{
		return getLevel() >= 7 || getIsExcellent() || getIsAncient();
	}

	int BmdPreviewRenderer::ItemRenderProperties::getItemOptions() const
	{
		return (getLevel() & 0x0F) | (getIsExcellent() ? 0x10 : 0);
	}

	BmdPreviewRenderer::PreviewCacheEntry::PreviewCacheEntry(RenderTarget2D *texture, float lastUpdateTime, bool requiresAnimation)
	{
		setTexture(texture);
		setLastUpdateTime(lastUpdateTime);
		setRequiresAnimation(requiresAnimation);
	}

	RenderTarget2D *BmdPreviewRenderer::PreviewCacheEntry::getTexture() const
	{
		return Texture;
	}

	void BmdPreviewRenderer::PreviewCacheEntry::setTexture(RenderTarget2D *value)
	{
		Texture = value;
	}

	float BmdPreviewRenderer::PreviewCacheEntry::getLastUpdateTime() const
	{
		return LastUpdateTime;
	}

	void BmdPreviewRenderer::PreviewCacheEntry::setLastUpdateTime(float value)
	{
		LastUpdateTime = value;
	}

	bool BmdPreviewRenderer::PreviewCacheEntry::getRequiresAnimation() const
	{
		return RequiresAnimation;
	}

	void BmdPreviewRenderer::PreviewCacheEntry::setRequiresAnimation(bool value)
	{
		RequiresAnimation = value;
	}

	void BmdPreviewRenderer::PreviewCacheEntry::UpdateTexture(RenderTarget2D *texture)
	{
		if (ReferenceEquals(getTexture(), texture))
		{
			return;
		}

		getTexture() == nullptr ? nullptr : getTexture()->Dispose();
		setTexture(texture);
	}

	BmdPreviewRenderer::PreviewCacheEntry::~PreviewCacheEntry()
	{
		getTexture() == nullptr ? nullptr : getTexture()->Dispose();
		setTexture(nullptr);
	}

std::unordered_map<std::wstring, PreviewCacheEntry*> BmdPreviewRenderer::_cache;
std::unordered_map<std::wstring, PreviewCacheEntry*> BmdPreviewRenderer::_rotatingCache;
std::deque<std::wstring> BmdPreviewRenderer::_rotatingCacheKeys;
std::unordered_set<std::wstring> BmdPreviewRenderer::_failedRenders;
std::unordered_map<std::wstring, BlendState*> BmdPreviewRenderer::_previewBlendStateCache;
const std::vector<Vector3*> BmdPreviewRenderer::_transformedCornersBuffer = std::vector<Vector3*>(8);

	BmdPreviewRenderer::ItemRenderProperties BmdPreviewRenderer::CreateRenderProperties(InventoryItem *item)
	{
		if (item == nullptr)
		{
			return ItemRenderProperties::getDefault();
		}

		auto details = item->getDetails();
		int level = std::max(details->Level, item->getLevel());
		bool isExcellent = details->IsExcellent;
		bool isAncient = details->IsAncient;

		return ItemRenderProperties(level, isExcellent, isAncient);
	}

	std::wstring BmdPreviewRenderer::BuildCacheKey(ItemDefinition *definition, int width, int height, float rotationAngle, ItemRenderProperties const props)
	{
		if (definition == nullptr || StringHelper::isEmptyOrWhiteSpace(definition->getTexturePath()))
		{
			return L"";
		}

		std::wstring key = StringHelper::formatSimple(L"{0}:{1}x{2}", definition->getTexturePath(), width, height);
		if (rotationAngle != 0.0f)
		{
			key = std::wstring::Format(L"{0}:{1:F0}", key, rotationAngle);
		}

		if (props.getRequiresDistinctKey())
		{
			key = std::wstring::Format(L"{0}:lvl{1:X2}:ex{2}:an{3}", key, props.getLevel(), (props.getIsExcellent() ? 1 : 0), (props.getIsAncient() ? 1 : 0));
		}

		return key;
	}

	BmdPreviewRenderer::PreviewCacheEntry *BmdPreviewRenderer::GetCacheEntry(const std::wstring &key, bool isRotating)
	{
		if (key.empty())
		{
			return nullptr;
		}

		if (!isRotating)
		{
			TValue cached;
			std::unordered_map<std::wstring, PreviewCacheEntry*>::const_iterator _cache_iterator = _cache.find(key);
			return _cache_iterator != _cache.end() ? cached : nullptr;
			cached = _cache_iterator->second;
		}

		TValue cachedRot;
		std::unordered_map<std::wstring, PreviewCacheEntry*>::const_iterator _rotatingCache_iterator = _rotatingCache.find(key);
		return _rotatingCache_iterator != _rotatingCache.end() ? cachedRot : nullptr;
		cachedRot = _rotatingCache_iterator->second;
	}

	void BmdPreviewRenderer::StoreCacheEntry(const std::wstring &key, PreviewCacheEntry *entry, bool isRotating)
	{
		if (key.empty() || entry == nullptr)
		{
			return;
		}

		if (!isRotating)
		{
			TValue existing;
			std::unordered_map<std::wstring, PreviewCacheEntry*>::const_iterator _cache_iterator = _cache.find(key);
			if (_cache_iterator != _cache.end() && !ReferenceEquals(existing, entry))
			{
				existing = _cache_iterator->second;
				delete existing;
			}
			else
			{
				existing = _cache_iterator->second;
			}
			_cache[key] = entry;
			return;
		}

		if (_rotatingCache.find(key) == _rotatingCache.end())
		{
			_rotatingCacheKeys.push_back(key);
		}

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
