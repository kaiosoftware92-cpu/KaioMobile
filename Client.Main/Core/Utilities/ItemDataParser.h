#pragma once

namespace Client::Main::Core::Utilities
{
	/// <summary>
	/// Helpers for parsing extended (5-15 bytes) MU item data packets used by Season 6 clients.
	/// </summary>
	class ItemDataParser final
	{
	public:
		static constexpr int ExtendedItemMinLength = 5;
		static constexpr int ExtendedItemMaxLength = 15;

	public:
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [Flags] internal enum ItemOptionFlags : byte
		enum class ItemOptionFlags : unsigned char
		{
			None = 0x00,
			HasOption = 0x01,
			HasLuck = 0x02,
			HasSkill = 0x04,
			HasExcellent = 0x08,
			HasAncient = 0x10,
			HasHarmony = 0x20,
			HasGuardian = 0x40,
			HasSockets = 0x80
		};

	public:
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to the C# readonly struct:
//ORIGINAL LINE: internal readonly struct ExtendedItemData
		class ExtendedItemData
		{
		public:
			const unsigned char Group;
			const short Number;
			const unsigned char Level;
			const unsigned char Durability;
			const unsigned char OptionLevel;
			const unsigned char OptionType;
			const unsigned char ExcellentFlags;
			const unsigned char AncientDiscriminator;
			const unsigned char AncientBonusOption;
			const unsigned char HarmonyOption;
			const unsigned char SocketBonusOption;
			const unsigned char SocketCount;
			const bool HasLuck;
			const bool HasSkill;
			const bool HasOption;
			const bool HasExcellent;
			const bool HasAncient;
			const bool HasHarmony;
			const bool HasGuardian;
			const bool HasSockets;
			const int Length;

			ExtendedItemData(unsigned char group, short number, unsigned char level, unsigned char durability, unsigned char optionLevel, unsigned char optionType, unsigned char excellentFlags, unsigned char ancientDiscriminator, unsigned char ancientBonusOption, unsigned char harmonyOption, unsigned char socketBonusOption, unsigned char socketCount, ItemOptionFlags flags, int length);

			ExtendedItemData() : Group(0), Number(0), Level(0), Durability(0), OptionLevel(0), OptionType(0), ExcellentFlags(0), AncientDiscriminator(0), AncientBonusOption(0), HarmonyOption(0), SocketBonusOption(0), SocketCount(0), HasLuck(false), HasSkill(false), HasOption(false), HasExcellent(false), HasAncient(false), HasHarmony(false), HasGuardian(false), HasSockets(false), Length(0)
			{
			}
		};

	public:
		static bool TryGetExtendedItemLength(ReadOnlySpan<unsigned char> *data, int &length);

		static bool TryParseExtendedItemData(ReadOnlySpan<unsigned char> *data, ExtendedItemData &item);

		static bool TryGetDurability(ReadOnlySpan<unsigned char> *data, unsigned char &durability);

		static bool TrySetDurability(Span<unsigned char> *data, unsigned char durability);

		static bool TryGetExcellentFlags(ReadOnlySpan<unsigned char> *data, unsigned char &flags);

		static bool TryGetGroupAndNumber(ReadOnlySpan<unsigned char> *data, unsigned char &group, short &number);
	};
}
