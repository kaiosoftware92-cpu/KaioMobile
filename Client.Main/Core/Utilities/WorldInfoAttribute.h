#pragma once

#include <string>

namespace Client::Main::Core::Utilities
{
	/// <summary>
	/// Describes a game world, linking a class to a specific map ID and its display name.
	/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [AttributeUsage(AttributeTargets.Class, AllowMultiple = false, Inherited = false)] public sealed class WorldInfoAttribute : Attribute
	class WorldInfoAttribute final : public Attribute
	{
	private:
		unsigned short MapId = 0;
		std::wstring DisplayName;

		/// <summary>
		/// The unique numeric identifier for the map (e.g., 0 for Lorencia).
		/// </summary>
	public:
		unsigned short getMapId() const;

		/// <summary>
		/// The display name of the map (e.g., "Lorencia").
		/// </summary>
		std::wstring getDisplayName() const;

		WorldInfoAttribute(unsigned short mapId, const std::wstring &displayName);
	};
}
