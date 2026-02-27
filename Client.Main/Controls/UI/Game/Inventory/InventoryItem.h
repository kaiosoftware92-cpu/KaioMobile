#pragma once

#include "../../../../Core/Utilities/ItemDatabase.h"
#include <vector>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Core::Utilities { class ItemDetails; }

using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

class InventoryItem
{
private:
	ItemDefinition *Definition;
	Point *GridPosition;
	int Durability = 0;
	int Level = 0;
	std::vector<unsigned char> RawData;
	ItemDatabase::ItemDetails Details;

public:
	ItemDefinition *getDefinition() const;
	Point *getGridPosition() const;
	void setGridPosition(Point *value);
	int getDurability() const;
	void setDurability(int value);
	int getLevel() const;
	void setLevel(int value);

	//  ▼▼ NOWE ▼▼
	std::vector<unsigned char> getRawData() const;
	ItemDatabase::ItemDetails getDetails() const;

	InventoryItem(ItemDefinition *def, Point *pos, int durability = 255, int level = 0);

	InventoryItem(ItemDefinition *def, Point *pos, std::vector<unsigned char> &rawData, int durability = 255, int level = 0);

	Rectangle *GetBounds();
};
