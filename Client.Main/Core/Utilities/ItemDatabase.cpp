//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ItemDatabase.h"
#include "ItemDataParser.h"

using namespace Client::Data::BMD;
using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace Microsoft::Extensions::Logging;

namespace Client::Main::Core::Utilities
{

Lazy<std::unordered_map<(unsigned char Group, short Id)*, ItemDefinition*>> *const ItemDatabase::_definitions;
ILogger *const ItemDatabase::_logger = MuGame::getAppLoggerFactory() == nullptr ? nullptr : MuGame::getAppLoggerFactory()->CreateLogger(L"ItemDatabase");

	ItemDatabase::StaticConstructor::StaticConstructor()
	{
		// Use Lazy with Task.Run to avoid blocking the static constructor
		// This prevents deadlocks when ItemBMDReader.Load() needs the UI thread
		_definitions = new Lazy<std::unordered_map<(unsigned char Group, short Id)*, ItemDefinition*>>([&] ()
		{
			// Run initialization on a background thread to avoid deadlock
			return Task::Run(InitializeItemDataAsync)->GetAwaiter().GetResult();
		});
	}

ItemDatabase::StaticConstructor ItemDatabase::staticConstructor;

	ItemDefinition *ItemDatabase::GetItemDefinition(unsigned char group, short id)
	{
		std::any def;
		_definitions->Value.TryGetValue((group, id), def);

		return def;
	}

	bool ItemDatabase::TryGetItemDefinitionByName(const std::wstring &name, ItemDefinition *&definition)
	{
		definition = nullptr;
		if (StringHelper::isEmptyOrWhiteSpace(name))
		{
			return false;
		}

		// Fast path: exact (case-insensitive) match.
		for (auto def : *_definitions->Value)
		{
			if (def->second == nullptr ? nullptr : def->second->Name != nullptr && def->second->Name->Equals(name, StringComparison::OrdinalIgnoreCase))
			{
				definition = def->second;
				return true;
			}
		}

		// Fallback: normalized match (ignores punctuation and article "the").
		std::wstring normalized = NormalizeItemName(name);
		if (normalized.empty())
		{
			return false;
		}

		for (auto def : *_definitions->Value)
		{
			if (def->second == nullptr ? nullptr : def->second->Name == nullptr)
			{
				continue;
			}

			if (NormalizeItemName(def->second->Name) == normalized)
			{
				definition = def->second;
				return true;
			}
		}

		return false;
	}

	std::wstring ItemDatabase::NormalizeItemName(const std::wstring &input)
	{
		if (StringHelper::isEmptyOrWhiteSpace(input))
		{
			return L"";
		}

		auto sb = new StringBuilder(input.length());
		bool prevSpace = false;

		for (auto c : input)
		{
			if (std::isalnum(c))
			{
				sb->append(wchar_t::ToLowerInvariant(c));
				prevSpace = false;
				continue;
			}

			if (!prevSpace)
			{
				sb->append(L' ');
				prevSpace = true;
			}
		}

		auto parts = sb->toString()->Split(L' ', StringSplitOptions::RemoveEmptyEntries);
		if (parts.empty())
		{
			delete sb;
			return L"";
		}

		// Remove "the" to match strings like "Scroll of the Emperor" vs "Scroll of Emperor".
		auto filtered = parts.Where([&] (std::any p)
		{
			!p->Equals(L"the", StringComparison::Ordinal);
		})->ToArray();

		delete sb;
		return std::wstring::Join(L' ', filtered);
	}

	std::vector<ItemDefinition*> ItemDatabase::GetItemDefinitions(unsigned char group)
	{
		return _definitions->Value.Where([&] (std::any predicate)
		{
			return predicate::Key->Group == group;
		})->Select([&] (std::any p)
		{
			p->Value;
		});
	}

	std::vector<ItemDefinition*> ItemDatabase::GetWeapons()
	{
		return _definitions->Value.Where([&] (std::any predicate)
		{
			return predicate::Key->Group <= 6;
		})->Select([&] (std::any p)
		{
			p->Value;
		});
	}

	std::vector<ItemDefinition*> ItemDatabase::GetWings()
	{
		std::vector<short> wingIds = [0][1][2][3][4][5][6][27][28][36][37][38][39][40][41][42][43][49][50][130][131][132][133][134][135][152][154][155][156][157][158][159][160][172][173][174][175][176][177][178][180][181][182][183][184][185][186][187][188][189][190][191][192][193][262][263][264][265][266][267][268][269][270][278][279][280][281][282][283][284][285][286][287][414][415][416][417][418][419][420][421][422][423][424][425][426][427][428][429][430][431][432][433][434][435][436][437][467][468][469][472][473][474][480][489][490][496][];
		return _definitions->Value.Where([&] (std::any predicate)
		{
			return predicate::Key->Group == 12 && std::find(wingIds.begin(), wingIds.end(), predicate::Key->Id) != wingIds.end();
		})->Select([&] (std::any p)
		{
			p->Value;
		});
	}

	std::vector<ItemDefinition*> ItemDatabase::GetArmors()
	{
		return _definitions->Value.Where([&] (std::any predicate)
		{
			return predicate::Key->Group == 8;
		})->Select([&] (std::any p)
		{
			p->Value;
		});
	}

	std::vector<ItemDefinition*> ItemDatabase::GetPets()
	{
		return _definitions->Value.Where([&] (std::any predicate)
		{
			return predicate::Key->Group == 13;
		})->Select([&] (std::any p)
		{
			p->Value;
		});
	}

	ItemDefinition *ItemDatabase::GetItemDefinition(ReadOnlySpan<unsigned char> *itemData)
	{
		if (itemData->IsEmpty)
		{
			return nullptr;
		}

		ExtendedItemData ext;
		if (ItemDataParser::TryParseExtendedItemData(itemData, ext) && ext->Length <= itemData->Length)
		{
			auto def = GetItemDefinition(ext::Group, ext::Number);
			if (def != nullptr)
			{
				return def;
			}
		}

		if (itemData->Length < 6)
		{
			return nullptr;
		}
		short id = itemData[0];
		unsigned char group = static_cast<unsigned char>(itemData[5] >> 4);
		return GetItemDefinition(group, id);
	}

	unsigned char ItemDatabase::GetItemGroup(ReadOnlySpan<unsigned char> *itemData)
	{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
