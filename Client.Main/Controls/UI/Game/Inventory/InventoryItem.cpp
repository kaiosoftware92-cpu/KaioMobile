#include "InventoryItem.h"

using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

ItemDefinition *InventoryItem::getDefinition() const
{
	return Definition;
}

Point *InventoryItem::getGridPosition() const
{
	return GridPosition;
}

void InventoryItem::setGridPosition(Point *value)
{
	GridPosition = value;
}

int InventoryItem::getDurability() const
{
	return Durability;
}

void InventoryItem::setDurability(int value)
{
	Durability = value;
}

int InventoryItem::getLevel() const
{
	return Level;
}

void InventoryItem::setLevel(int value)
{
	Level = value;
}

std::vector<unsigned char> InventoryItem::getRawData() const
{
	return RawData;
}

ItemDatabase::ItemDetails InventoryItem::getDetails() const
{
	return Details;
}

InventoryItem::InventoryItem(ItemDefinition *def, Point *pos, int durability, int level) : InventoryItem(def, pos, Array::Empty<unsigned char> (), durability, level)
{
}

InventoryItem::InventoryItem(ItemDefinition *def, Point *pos, std::vector<unsigned char> &rawData, int durability, int level)
{
	Definition = def;
	setGridPosition(pos);
	setDurability(durability);
	setLevel(level);

	RawData = rawData ? rawData : Array::Empty<unsigned char>();
	Details = ItemDatabase::ParseItemDetails(getRawData());
}

Rectangle *InventoryItem::GetBounds()
{
	return new(getGridPosition()->X, getGridPosition()->Y, getDefinition()->getWidth(), getDefinition()->getHeight());
}
