//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ScopeObject.h"

using namespace MUnique::OpenMU::Network::Packets;
using namespace Client::Main::Core::Utilities;

namespace Client::Main::Core::Models
{

	unsigned short ScopeObject::getId() const
	{
		return Id;
	}

	void ScopeObject::setId(unsigned short value)
	{
		Id = value;
	}

	unsigned short ScopeObject::getRawId() const
	{
		return RawId;
	}

	void ScopeObject::setRawId(unsigned short value)
	{
		RawId = value;
	}

	unsigned char ScopeObject::getPositionX() const
	{
		return PositionX;
	}

	void ScopeObject::setPositionX(unsigned char value)
	{
		PositionX = value;
	}

	unsigned char ScopeObject::getPositionY() const
	{
		return PositionY;
	}

	void ScopeObject::setPositionY(unsigned char value)
	{
		PositionY = value;
	}

	DateTime ScopeObject::getLastUpdate() const
	{
		return LastUpdate;
	}

	void ScopeObject::setLastUpdate(DateTime value)
	{
		LastUpdate = value;
	}

	ScopeObject::ScopeObject(unsigned short maskedId, unsigned short rawId, unsigned char x, unsigned char y)
	{
		setId(maskedId);
		setRawId(rawId);
		setPositionX(x);
		setPositionY(y);
	}

	std::wstring ScopeObject::ToString()
	{
		return std::wstring::Format(L"ID: {0:X4} (Raw: {1:X4}) ({2}) at [{3},{4}]", getId(), getRawId(), getObjectType(), getPositionX(), getPositionY());
	}

	std::wstring PlayerScopeObject::getName() const
	{
		return Name;
	}

	void PlayerScopeObject::setName(const std::wstring &value)
	{
		Name = value;
	}

	CharacterClassNumber *PlayerScopeObject::getClass() const
	{
		return Class;
	}

	void PlayerScopeObject::setClass(CharacterClassNumber *value)
	{
		Class = value;
	}

	ReadOnlyMemory<unsigned char> *PlayerScopeObject::getAppearanceData() const
	{
		return AppearanceData;
	}

	void PlayerScopeObject::setAppearanceData(ReadOnlyMemory<unsigned char> *value)
	{
		AppearanceData = value;
	}

	ScopeObjectType PlayerScopeObject::getObjectType() const
	{
		return ScopeObjectType::Player;
	}

	PlayerScopeObject::PlayerScopeObject(unsigned short maskedId, unsigned short rawId, unsigned char x, unsigned char y, const std::wstring &name, CharacterClassNumber *cls, ReadOnlyMemory<unsigned char> *appearanceData) : ScopeObject(maskedId, rawId, x, y)
	{
		setName(name);
		setClass(cls);
		setAppearanceData(appearanceData);
	}

	void PlayerScopeObject::Reset(unsigned short maskedId, unsigned short rawId, unsigned char x, unsigned char y, const std::wstring &name, CharacterClassNumber *cls, ReadOnlyMemory<unsigned char> *appearanceData)
	{
		setId(maskedId);
		setRawId(rawId);
		setPositionX(x);
		setPositionY(y);
		setName(name);
		setClass(cls);
		setAppearanceData(appearanceData);
		setLastUpdate(DateTime::UtcNow);
	}

	std::wstring PlayerScopeObject::ToString()
	{
		return std::wstring::Format(L"ID: {0:X4} ({1:X4})  Player: {2}  Class: {3}  @[{4},{5}]", getId(), getRawId(), getName(), getClass(), getPositionX(), getPositionY());
	}

	std::wstring NpcScopeObject::getName() const
	{
		return Name;
	}

	void NpcScopeObject::setName(const std::wstring &value)
	{
		Name = value;
	}

	unsigned short NpcScopeObject::getTypeNumber() const
	{
		return TypeNumber;
	}

	void NpcScopeObject::setTypeNumber(unsigned short value)
	{
		TypeNumber = value;
	}

	unsigned char NpcScopeObject::getDirection() const
	{
		return Direction;
	}

	void NpcScopeObject::setDirection(unsigned char value)
	{
		Direction = value;
	}

	ScopeObjectType NpcScopeObject::getObjectType() const
	{
		return ScopeObjectType::Npc; // Could differentiate based on TypeNumber range if needed (e.g., for monsters vs NPCs)
	}

	NpcScopeObject::NpcScopeObject(unsigned short maskedId, unsigned short rawId, unsigned char x, unsigned char y, unsigned short typeNumber, const std::wstring &name) : ScopeObject(maskedId, rawId, x, y)
	{
		setTypeNumber(typeNumber);
		setName(name);
		setDirection(0);
	}

	void NpcScopeObject::Reset(unsigned short maskedId, unsigned short rawId, unsigned char x, unsigned char y, unsigned short typeNumber, const std::wstring &name)
	{
		setId(maskedId);
		setRawId(rawId);
		setPositionX(x);
		setPositionY(y);
		setTypeNumber(typeNumber);
		setName(name);
		setDirection(0);
		setLastUpdate(DateTime::UtcNow);
	}

	std::wstring NpcScopeObject::ToString()
	{
		// Use NpcDatabase to get the name/designation
		std::wstring identifier = NpcDatabase::GetNpcName(this->getTypeNumber());
		return std::wstring::Format(L"ID: {0:X4} (Raw: {1:X4}) (NPC: {2}) at [{3},{4}]", getId(), getRawId(), identifier, getPositionX(), getPositionY());
	}

	std::wstring ItemScopeObject::getItemDescription() const
	{
		return ItemDescription;
	}

	ReadOnlyMemory<unsigned char> *ItemScopeObject::getItemData() const
	{
		return ItemData;
	}

	ScopeObjectType ItemScopeObject::getObjectType() const
	{
		return ScopeObjectType::Item;
	}

	ItemScopeObject::ItemScopeObject(unsigned short maskedId, unsigned short rawId, unsigned char x, unsigned char y, ReadOnlySpan<unsigned char> *itemData) : ScopeObject(maskedId, rawId, x, y)
	{
		ItemData = itemData->ToArray(); // Store a copy of the item data to prevent external modification
		std::wstring tempVar = ItemDatabase.GetItemName(getItemData().Span);
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to this .NET Convert class method:
		ItemDescription = (tempVar != nullptr) ? tempVar : StringHelper::formatSimple(L"Unknown (Data: {0})", Convert::ToHexString(getItemData()->Span)); // Get item name from database or show raw data if name is not found
	}

	std::wstring ItemScopeObject::ToString()
	{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
