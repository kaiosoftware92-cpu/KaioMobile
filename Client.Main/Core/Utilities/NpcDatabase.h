#pragma once

#include <string>
#include <unordered_map>
#include <typeinfo>
#include "stringhelper.h"

using namespace Client::Main::Objects;

namespace Client::Main::Core::Utilities
{
	class NpcDatabase final
	{
	private:
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private static readonly Dictionary<ushort, string> NpcNames;
		static std::unordered_map<unsigned short, std::wstring> NpcNames;
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private static readonly Dictionary<ushort, Type> NpcTypes;
		static std::unordered_map<unsigned short, std::type_info> NpcTypes;
	public:
		static IReadOnlyDictionary<unsigned short, std::wstring> *getNames();

	private:
		class StaticConstructor
		{
		public:
			StaticConstructor();
		};

	private:
		static NpcDatabase::StaticConstructor staticConstructor;


		/// <summary>Zwraca nazwę NPC/Monstera po jego TypeId.</summary>
	public:
		static std::wstring GetNpcName(unsigned short typeId);

		/// <summary>Próbuje zwrócić klasę (Type) skojarzoną z danym TypeId.</summary>
		static bool TryGetNpcType(unsigned short typeId, std::type_info &npcType);

		/// <summary>Pełna mapa typów (do iteracji lub debugowania).</summary>
		static IReadOnlyDictionary<unsigned short, std::type_info> *getAllNpcTypes();

		/// <summary>
		/// Checks if an NPC can repair items by checking if the NPC type has CanRepair = true.
		/// </summary>
		/// <param name="typeId">The NPC type ID.</param>
		/// <returns>True if the NPC can repair items, false otherwise.</returns>
		static bool CanNpcRepair(unsigned short typeId);
	};
}
