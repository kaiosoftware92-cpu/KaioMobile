//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "DroppedItemObject.h"
#include "../Constants.h"
#include "../Core/Utilities/ItemDatabase.h"
#include "../Controls/WalkableWorldControl.h"
#include "../MuGame.h"
#include "../Controls/WorldControl.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Core::Models;
using namespace Client::Main::Graphics;
using namespace Client::Main::Models;
using namespace Client::Main::Networking::Services;
using namespace Client::Main::Controls::UI;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Extensions::Logging::Abstractions;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Client::Main::Core::Client;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace Client::Main::Helpers;
using namespace Client::Main::Content;
using namespace Client::Main::Scenes;
using namespace Client::Main::Objects::Effects;

namespace Client::Main::Objects
{

std::unordered_map<int, unsigned short> DroppedItemObject::_tileSelectedRawId(512);
unsigned int DroppedItemObject::_cullFrameId = std::numeric_limits<unsigned int>::max();
unsigned int DroppedItemObject::_strideFrameId = std::numeric_limits<unsigned int>::max();
int DroppedItemObject::_globalStride = 1;

	unsigned short DroppedItemObject::getRawId() const
	{
		unsigned short tempVar = _scope.getRawId();
		return _scope == nullptr ? nullptr : (tempVar != nullptr) ? tempVar : 0;
	}

	std::wstring DroppedItemObject::getDisplayName() const
	{
		return DisplayName;
	}

	void DroppedItemObject::setDisplayName(const std::wstring &value)
	{
		DisplayName = value;
	}

System::Collections::Concurrent::ConcurrentBag<DroppedItemObject*> *const DroppedItemObject::_pool = new System::Collections::Concurrent::ConcurrentBag<DroppedItemObject*>();

	DroppedItemObject *DroppedItemObject::Rent(ScopeObject *scope, unsigned short mainPlayerId, CharacterService *charSvc, ILogger<DroppedItemObject*> *logger)
	{
		T obj;
		if (_pool->TryTake(obj))
		{
			obj::ResetFromScope(scope, mainPlayerId, charSvc, logger);
			return obj;
		}
		return new DroppedItemObject(scope, mainPlayerId, charSvc, logger);
	}

	void DroppedItemObject::Recycle()
	{
		try
		{
			delete this;
		}
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the exception 'finally' clause:
		finally
		{
			_pool->Add(this);
		}
	}

	DroppedItemObject::DroppedItemObject(ScopeObject *scope, unsigned short mainPlayerId, CharacterService *charSvc, ILogger<DroppedItemObject*> *logger)
	{
		ResetFromScope(scope, mainPlayerId, charSvc, logger);
	}

	void DroppedItemObject::ResetFromScope(ScopeObject *scope, unsigned short mainPlayerId, CharacterService *charSvc, ILogger<DroppedItemObject*> *logger)
	{
//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: _scope = scope ?? throw new ArgumentNullException(nameof(scope));
		_scope = (scope != nullptr) ? scope : throw std::invalid_argument("scope");
		_mainPlayerId = mainPlayerId;
//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: _charSvc = charSvc ?? throw new ArgumentNullException(nameof(charSvc));
		_charSvc = (charSvc != nullptr) ? charSvc : throw std::invalid_argument("charSvc");
		_log = (logger != nullptr) ? logger : ModelObject::getAppLoggerFactory() == nullptr ? nullptr : ((ModelObject::getAppLoggerFactory()->CreateLogger<DroppedItemObject*>()) != nullptr) ? ModelObject::getAppLoggerFactory()->CreateLogger<DroppedItemObject*>() : NullLogger<DroppedItemObject*>::Instance;

		setNetworkId(scope->getId());
		setInteractive(true);
		setHidden(false);
		setStatus(GameControlStatus::NonInitialized);
		_pickedUp = false;
		_modelObj = nullptr;
		_definition = nullptr;
		_isMoney = false;
		_coinModels.clear();
		_shineEffect = nullptr;
		_renderVisualsThisFrame = true;

		// Initialize position at ground level (will be adjusted in Load() after terrain height is known)
		setPosition(new(scope->getPositionX() * Constants::TERRAIN_SCALE + Constants::TERRAIN_SCALE / 2.0f, scope->getPositionY() * Constants::TERRAIN_SCALE + Constants::TERRAIN_SCALE / 2.0f, 0.0f)); // Ground level, bottom of bounding box

		std::wstring baseName = L"Unknown Drop";
		ItemDatabase::ItemDetails itemDetails = Client::Main::Core::Utilities::ItemDatabase::ItemDetails();

		ItemScopeObject *itemScope = dynamic_cast<ItemScopeObject*>(scope);
		if (itemScope != nullptr)
		{
			ReadOnlySpan<unsigned char> *itemData = itemScope->getItemData()->Span;
			baseName = itemScope->getItemDescription();
			itemDetails = ItemDatabase::ParseItemDetails(itemData);
			_definition = ItemDatabase::GetItemDefinition(itemData);
			_isMoney = false;
		}
		else
		{
			MoneyScopeObject *moneyScope = dynamic_cast<MoneyScopeObject*>(scope);
			if (moneyScope != nullptr)
			{
				baseName = StringHelper::formatSimple(L"{0} Zen", moneyScope->getAmount());
				_isMoney = true;
			}
		}

		setDisplayName(FormatItemDisplayName(baseName, itemDetails));
		_labelColor = GetLabelColor(scope, itemDetails);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *DroppedItemObject::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await WorldObject::Load();

		if (getWorld() != nullptr)
		{
			float z = getWorld()->getTerrain()->RequestTerrainHeight(getPosition()->X, getPosition()->Y);
			setPosition(new(getPosition()->X, getPosition()->Y, z + HeightOffset));
		}

		_font = GraphicsManager::getInstance()->getFont();

		// Handle money (gold coin) model - create a pile of coins
		if (_isMoney)
		{
			try
			{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
				auto bmd = await BMDLoader::getInstance()->Prepare(L"Item\\Gold01.bmd");
				if (bmd == nullptr)
				{
					_log->LogWarning(L"Gold coin BMD model is null after loading");
					return;
				}

				// Determine coin count based on amount (more zen = more coins, capped at reasonable number)
				auto moneyScope = dynamic_cast<MoneyScopeObject*>(_scope);
				unsigned int tempVar = moneyScope.getAmount();
				int coinCount = std::min(CalculateCoinCount(moneyScope == nullptr ? nullptr : (tempVar != nullptr) ? tempVar : 0), MaxCoinModels);

				// Use deterministic random based on RawId for consistent results
				auto random = new Random(getRawId());

				// Create multiple coins in a pile with anti-collision positioning
				for (int i = 0; i < coinCount; i++)
				{
					auto model = new DroppedItemModel();
					model->setModel(bmd);

					// Position coins in a circular pile pattern with vertical stacking
					float radius = static_cast<float>(std::sqrt(i)) * 8.0f; // Spiral outward
					float angle = i * 2.4f; // Golden angle for even distribution
					float offsetX = static_cast<float>(std::cos(angle)) * radius;
					float offsetY = static_cast<float>(std::sin(angle)) * radius;
					float offsetZ = (i / 3) * 2.0f + 1.0f; // Stack coins, start slightly above ground

					// Add small random variation to prevent perfect alignment

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
