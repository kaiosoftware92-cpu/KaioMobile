//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ScopeManager.h"
#include "CharacterState.h"

using namespace Microsoft::Extensions::Logging;
using namespace Client::Main::Core::Models;
using namespace Client::Main::Core::Utilities;
using namespace MUnique::OpenMU::Network::Packets;

namespace Client::Main::Core::Client
{

	ScopeManager::ScopeManager(ILoggerFactory *loggerFactory, CharacterState *characterState) : _logger(loggerFactory->CreateLogger<ScopeManager*>()), _characterState(characterState)
	{
	}

	void ScopeManager::AddOrUpdatePlayerInScope(unsigned short maskedId, unsigned short rawId, unsigned char x, unsigned char y, const std::wstring &name)
	{
		PlayerScopeObject *existingPlayer = dynamic_cast<PlayerScopeObject*>(existing);
		TValue existing;
		if (_objectsInScope->TryGetValue(maskedId, existing) && existingPlayer != nullptr)
		{
			// Fast-path: mutate existing to avoid allocations
			existingPlayer->setPositionX(x);
			existingPlayer->setPositionY(y);
			existingPlayer->setName(name);
			existingPlayer->setLastUpdate(DateTime::UtcNow);
		}
		else
		{
			// Replace mismatched type or missing entry
			if (existing != nullptr)
			{
				ReturnScopeObject(existing);
			}
			auto player = RentPlayer(maskedId, rawId, x, y, name);
			_objectsInScope[maskedId] = player;
		}
		_logger->LogTrace(L"Scope Add/Update: Player {Name} ({Id:X4}, Raw: {RawId:X4}) at [{X},{Y}]", name, maskedId, rawId, x, y);
	}

	void ScopeManager::AddOrUpdateNpcInScope(unsigned short maskedId, unsigned short rawId, unsigned char x, unsigned char y, unsigned short typeNumber, const std::wstring &name)
	{
		NpcScopeObject *existingNpc = dynamic_cast<NpcScopeObject*>(existing);
		TValue existing;
		if (_objectsInScope->TryGetValue(maskedId, existing) && existingNpc != nullptr)
		{
			existingNpc->setPositionX(x);
			existingNpc->setPositionY(y);
			existingNpc->setTypeNumber(typeNumber);
			existingNpc->setName(name);
			existingNpc->setLastUpdate(DateTime::UtcNow);
		}
		else
		{
			if (existing != nullptr)
			{
				ReturnScopeObject(existing);
			}
			auto npc = RentNpc(maskedId, rawId, x, y, typeNumber, name);
			_objectsInScope[maskedId] = npc;
		}
		_logger->LogTrace(L"Scope Add/Update: NPC Type {Type} ({Id:X4}, Raw: {RawId:X4}) at [{X},{Y}]", typeNumber, maskedId, rawId, x, y);
	}

	void ScopeManager::AddOrUpdateItemInScope(unsigned short maskedId, unsigned short rawId, unsigned char x, unsigned char y, ReadOnlySpan<unsigned char> *itemData)
	{
		ItemScopeObject *existingItem = dynamic_cast<ItemScopeObject*>(existing);
		TValue existing;
		if (_objectsInScope->TryGetValue(maskedId, existing) && existingItem != nullptr)
		{
			existingItem->setPositionX(x);
			existingItem->setPositionY(y);
			// Item data itself usually doesn't change while on the ground, so no update needed for ItemData/Description
			existingItem->setLastUpdate(DateTime::UtcNow);
		}
		else
		{
			auto item = new ItemScopeObject(maskedId, rawId, x, y, itemData);
			_objectsInScope[maskedId] = item;

			delete item;
		}
		_logger->LogTrace(L"Scope Add/Update: Item ({Id:X4}, Raw: {RawId:X4}) at [{X},{Y}]", maskedId, rawId, x, y);
	}

	void ScopeManager::AddOrUpdateMoneyInScope(unsigned short maskedId, unsigned short rawId, unsigned char x, unsigned char y, unsigned int amount)
	{
		MoneyScopeObject *existingMoney = dynamic_cast<MoneyScopeObject*>(existing);
		TValue existing;
		if (_objectsInScope->TryGetValue(maskedId, existing) && existingMoney != nullptr)
		{
			existingMoney->setPositionX(x);
			existingMoney->setPositionY(y);
			existingMoney->setAmount(amount);
			existingMoney->setLastUpdate(DateTime::UtcNow);
		}
		else
		{
			if (existing != nullptr)
			{
				ReturnScopeObject(existing);
			}
			auto money = RentMoney(maskedId, rawId, x, y, amount);
			_objectsInScope[maskedId] = money;
		}
		_logger->LogTrace(L"Scope Add/Update: Money ({Id:X4}, Raw: {RawId:X4}) Amount {Amount} at [{X},{Y}]", maskedId, rawId, amount, x, y);
	}

	bool ScopeManager::RemoveObjectFromScope(unsigned short maskedId)
	{
		TValue removedObject;
		if (_objectsInScope->TryRemove(maskedId, removedObject))
		{
			ReturnScopeObject(removedObject);
			_logger->LogTrace(L"🔭 Scope Remove: ID {Id:X4} ({Type}) - Success", maskedId, removedObject::ObjectType);
			return true;
		}
		else
		{
			// Only log if we're at trace level to reduce log spam
			if (_logger->IsEnabled(LogLevel::Trace))
			{
				_logger->LogTrace(L"🔭 Scope Remove: ID {Id:X4} - Failed (Not Found)", maskedId);
			}
			return false;
		}
	}

	bool ScopeManager::TryUpdateScopeObjectPosition(unsigned short maskedId, unsigned char x, unsigned char y)
	{
		ScopeObject scopeObject;
		if (_objectsInScope->TryGetValue(maskedId, scopeObject))
		{
			scopeObject->PositionX = x;
			scopeObject->PositionY = y;
			scopeObject->LastUpdate = DateTime::UtcNow; // Update the last update timestamp
			return true;
		}
		return false;
	}

	PlayerScopeObject *ScopeManager::RentPlayer(unsigned short maskedId, unsigned short rawId, unsigned char x, unsigned char y, const std::wstring &name)
	{
		{
			std::scoped_lock<std::mutex> lock(_poolLock);
			if (_playerPool.size() > 0)
			{
				auto obj = _playerPool.pop();
				obj->Reset(maskedId, rawId, x, y, name, CharacterClassNumber::DarkWizard, nullptr);
				return obj;
			}
		}
		return new PlayerScopeObject(maskedId, rawId, x, y, name);
	}

	NpcScopeObject *ScopeManager::RentNpc(unsigned short maskedId, unsigned short rawId, unsigned char x, unsigned char y, unsigned short typeNumber, const std::wstring &name)
	{
		{
			std::scoped_lock<std::mutex> lock(_poolLock);
			if (_npcPool.size() > 0)
			{
				auto obj = _npcPool.pop();
				obj->Reset(maskedId, rawId, x, y, typeNumber, name);
				return obj;
			}
		}
		return new NpcScopeObject(maskedId, rawId, x, y, typeNumber, name);
	}

	MoneyScopeObject *ScopeManager::RentMoney(unsigned short maskedId, unsigned short rawId, unsigned char x, unsigned char y, unsigned int amount)
	{
		{
			std::scoped_lock<std::mutex> lock(_poolLock);
			if (_moneyPool.size() > 0)
			{
				auto obj = _moneyPool.pop();
				obj->Reset(maskedId, rawId, x, y, amount);
				return obj;
			}
		}
		return new MoneyScopeObject(maskedId, rawId, x, y, amount);
	}


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
