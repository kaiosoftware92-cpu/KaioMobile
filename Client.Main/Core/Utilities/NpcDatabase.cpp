#include "NpcDatabase.h"
#include "NpcInfoAttribute.h"

using namespace Client::Main::Objects;

namespace Client::Main::Core::Utilities
{

std::unordered_map<unsigned short, std::wstring> NpcDatabase::NpcNames;
std::unordered_map<unsigned short, std::type_info> NpcDatabase::NpcTypes;

	IReadOnlyDictionary<unsigned short, std::wstring> *NpcDatabase::getNames()
	{
		return NpcNames;
	}

	NpcDatabase::StaticConstructor::StaticConstructor()
	{
		NpcNames = std::unordered_map<unsigned short, std::wstring>();
		NpcTypes = std::unordered_map<unsigned short, std::type_info>();
        
		// Zakres skanowania: bieżące assembly
		auto asm_Keyword = Assembly::GetExecutingAssembly();
        
		for (auto type : *asm_Keyword->GetTypes().Where([&] (std::any t)
		{
			typeof(WalkerObject)->IsAssignableFrom(t);
		}))
		{
			auto attr = type::GetCustomAttribute<NpcInfoAttribute*>();
			if (attr != nullptr)
			{
				// jeśli powtórka ID, ostatni wpis wygrywa
				NpcNames[attr->TypeId] = attr->DisplayName;
				NpcTypes[attr->TypeId] = type;
			}
		}
	}

NpcDatabase::StaticConstructor NpcDatabase::staticConstructor;

	std::wstring NpcDatabase::GetNpcName(unsigned short typeId)
	{
		TValue name;
		std::unordered_map<unsigned short, std::wstring>::const_iterator NpcNames_iterator = NpcNames.find(typeId);
		return NpcNames_iterator != NpcNames.end() ? name : StringHelper::formatSimple(L"Unknown NPC/Monster ({0})", typeId);
		name = NpcNames_iterator->second;
	}

	bool NpcDatabase::TryGetNpcType(unsigned short typeId, std::type_info &npcType)
	{
		std::unordered_map<unsigned short, std::type_info>::const_iterator NpcTypes_iterator = NpcTypes.find(typeId);
		return NpcTypes_iterator != NpcTypes.end();
		npcType = NpcTypes_iterator->second;
	}

	IReadOnlyDictionary<unsigned short, std::type_info> *NpcDatabase::getAllNpcTypes()
	{
		return NpcTypes;
	}

	bool NpcDatabase::CanNpcRepair(unsigned short typeId)
	{
		TValue npcType;
		std::unordered_map<unsigned short, std::type_info>::const_iterator NpcTypes_iterator = NpcTypes.find(typeId);
		if (NpcTypes_iterator == NpcTypes.end())
		{
			npcType = NpcTypes_iterator->second;
			return false;
		}
		else
		{
			npcType = NpcTypes_iterator->second;
		}

		// Try to create an instance and check CanRepair property
		try
		{
//C# TO C++ CONVERTER TODO TASK: C++ has no equivalent to C# pattern variables in 'is' expressions:
//ORIGINAL LINE: if (Activator.CreateInstance(npcType) is NPCObject npcInstance)
			if (dynamic_cast<NPCObject*>(Activator::CreateInstance(npcType)) != nullptr npcInstance)
			{
				return npcInstance::CanRepair;
			}
		}
		catch (...)
		{
			// If we can't instantiate, return false
		}

		return false;
	}
}
