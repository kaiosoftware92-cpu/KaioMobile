#pragma once

#include <string>
#include <unordered_map>
#include "stringhelper.h"

namespace Client::Main::Core::Utilities
{
	/// <summary>
	/// Provides mapping between map numbers and their names.
	/// </summary>
	class MapDatabase final
	{
	private:
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private static readonly Dictionary<ushort, string> MapNames = InitializeMapData();
		static std::unordered_map<unsigned short, std::wstring> MapNames;

		static std::unordered_map<unsigned short, std::wstring> InitializeMapData();

		/// <summary>
		/// Gets the name of the map based on its number.
		/// </summary>
		/// <param name="mapId">The map number (ID).</param>
		/// <returns>The name of the map, or a default string if not found.</returns>
	public:
		static std::wstring GetMapName(unsigned short mapId);
	};
}
