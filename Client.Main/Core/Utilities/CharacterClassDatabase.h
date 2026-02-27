#pragma once

#include <string>
#include <unordered_map>

using namespace MUnique::OpenMU::Network::Packets;

namespace Client::Main::Core::Utilities
{
	/// <summary>
	/// Provides mapping between character class numbers and names.
	/// </summary>
	class CharacterClassDatabase final
	{
	private:
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private static readonly Dictionary<CharacterClassNumber, string> ClassNames = InitializeClassData();
		static std::unordered_map<CharacterClassNumber*, std::wstring> ClassNames;

		static std::unordered_map<CharacterClassNumber*, std::wstring> InitializeClassData();

		/// <summary>
		/// Gets the name of the character class based on its number.
		/// </summary>
		/// <param name="classNumber">The character class number.</param>
		/// <returns>The name of the class, or the number as a string if not found.</returns>
	public:
		static std::wstring GetClassName(CharacterClassNumber *classNumber);

		/// <summary>
		/// Tries to parse the character class number from the appearance data.
		/// Based on the 18-byte appearance format from Appearance.md:
		/// - Byte 0, bits 4-7 (upper 4 bits): Character class (4 bits = values 0-15)
		/// - Byte 0, bits 0-3 (lower 4 bits): Character pose
		///
		/// The 4-bit class value represents the base class (0-6) with evolution level,
		/// which needs to be mapped to CharacterClassNumber enum values.
		/// </summary>
		/// <param name="appearanceData">The appearance data span (18 or 27 bytes).</param>
		/// <param name="classNumber">The parsed class number.</param>
		/// <returns>True if parsing was successful, false otherwise.</returns>
		static bool TryParseClassFromAppearance(ReadOnlySpan<unsigned char> *appearanceData, CharacterClassNumber *&classNumber);

		/// <summary>
		/// Maps a raw 4-bit appearance class value to a CharacterClassNumber.
		/// This is a more lenient version that also handles SERVER_CLASS_TYPE values
		/// which may be directly stored in some packet formats.
		/// </summary>
		/// <param name="rawValue">The raw class value (4 or 5 bits).</param>
		/// <returns>The mapped CharacterClassNumber.</returns>
		static CharacterClassNumber *MapRawClassToEnum(int rawValue);
	};
}
