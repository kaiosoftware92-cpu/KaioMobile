//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ItemDataParser.h"

namespace Client::Main::Core::Utilities
{

	ItemDataParser::ExtendedItemData::ExtendedItemData(unsigned char group, short number, unsigned char level, unsigned char durability, unsigned char optionLevel, unsigned char optionType, unsigned char excellentFlags, unsigned char ancientDiscriminator, unsigned char ancientBonusOption, unsigned char harmonyOption, unsigned char socketBonusOption, unsigned char socketCount, ItemOptionFlags flags, int length) : Group(group), Number(number), Level(level), Durability(durability), OptionLevel(optionLevel), OptionType(optionType), ExcellentFlags(excellentFlags), AncientDiscriminator(ancientDiscriminator), AncientBonusOption(ancientBonusOption), HarmonyOption(harmonyOption), SocketBonusOption(socketBonusOption), SocketCount(socketCount), HasLuck(flags::HasFlag(ItemOptionFlags::HasLuck)), HasSkill(flags::HasFlag(ItemOptionFlags::HasSkill)), HasOption(flags::HasFlag(ItemOptionFlags::HasOption)), HasExcellent(flags::HasFlag(ItemOptionFlags::HasExcellent)), HasAncient(flags::HasFlag(ItemOptionFlags::HasAncient)), HasHarmony(flags::HasFlag(ItemOptionFlags::HasHarmony)), HasGuardian(flags::HasFlag(ItemOptionFlags::HasGuardian)), HasSockets(flags::HasFlag(ItemOptionFlags::HasSockets)), Length(length)
	{
	}

	bool ItemDataParser::TryGetExtendedItemLength(ReadOnlySpan<unsigned char> *data, int &length)
	{
		length = 0;
		if (data->Length < ExtendedItemMinLength)
		{
			return false;
		}

		auto flags = static_cast<ItemOptionFlags>(data[4]);
		int size = ExtendedItemMinLength;

		if (flags::HasFlag(ItemOptionFlags::HasOption))
		{
			size++;
		}

		if (flags::HasFlag(ItemOptionFlags::HasExcellent))
		{
			size++;
		}

		if (flags::HasFlag(ItemOptionFlags::HasAncient))
		{
			size++;
		}

		if (flags::HasFlag(ItemOptionFlags::HasHarmony))
		{
			size++;
		}

		if (flags::HasFlag(ItemOptionFlags::HasSockets))
		{
			if (data->Length <= size)
			{
				return false;
			}

			unsigned char socketCount = static_cast<unsigned char>(data[size] & 0x0F);
			size++;
			size += socketCount;
		}

		if (size < ExtendedItemMinLength || size > ExtendedItemMaxLength)
		{
			return false;
		}

		length = size;
		return true;
	}

	bool ItemDataParser::TryParseExtendedItemData(ReadOnlySpan<unsigned char> *data, ExtendedItemData &item)
	{
		item = Client::Main::Core::Utilities::ItemDataParser::ExtendedItemData();
		if (data->Length < ExtendedItemMinLength)
		{
			return false;
		}

		unsigned char group = static_cast<unsigned char>((data[0] >> 4) & 0x0F);
		short number = static_cast<short>(((data[0] & 0x0F) << 8) | data[1]);
		unsigned char level = data[2];
		unsigned char durability = data[3];
		auto flags = static_cast<ItemOptionFlags>(data[4]);

		int offset = ExtendedItemMinLength;
		unsigned char optionLevel = 0;
		unsigned char optionType = 0;
		unsigned char excellentFlags = 0;
		unsigned char ancientDiscriminator = 0;
		unsigned char ancientBonusOption = 0;
		unsigned char harmonyOption = 0;
		unsigned char socketBonusOption = 0;
		unsigned char socketCount = 0;

		if (flags::HasFlag(ItemOptionFlags::HasOption))
		{
			if (data->Length <= offset)
			{
				return false;
			}

			unsigned char opt = data[offset];
			optionLevel = static_cast<unsigned char>(opt & 0x0F);
			optionType = static_cast<unsigned char>((opt >> 4) & 0x0F);
			offset++;
		}

		if (flags::HasFlag(ItemOptionFlags::HasExcellent))
		{
			if (data->Length <= offset)
			{
				return false;
			}

			excellentFlags = data[offset];
			offset++;
		}

		if (flags::HasFlag(ItemOptionFlags::HasAncient))
		{
			if (data->Length <= offset)
			{
				return false;
			}

			unsigned char anc = data[offset];
			ancientDiscriminator = static_cast<unsigned char>(anc & 0x0F);
			ancientBonusOption = static_cast<unsigned char>((anc >> 4) & 0x0F);
			offset++;
		}

		if (flags::HasFlag(ItemOptionFlags::HasHarmony))
		{
			if (data->Length <= offset)
			{
				return false;
			}

			harmonyOption = data[offset];
			offset++;
		}

		if (flags::HasFlag(ItemOptionFlags::HasSockets))
		{
			if (data->Length <= offset)
			{
				return false;
			}

			unsigned char socketInfo = data[offset];
			socketBonusOption = static_cast<unsigned char>((socketInfo >> 4) & 0x0F);
			socketCount = static_cast<unsigned char>(socketInfo & 0x0F);
			offset++;

			if (data->Length < offset + socketCount)
			{
				return false;
			}

			offset += socketCount;
		}

		if (offset < ExtendedItemMinLength || offset > ExtendedItemMaxLength)
		{
			return false;
		}

		item = ExtendedItemData(group, number, level, durability, optionLevel, optionType, excellentFlags, ancientDiscriminator, ancientBonusOption, harmonyOption, socketBonusOption, socketCount, flags, offset);
		return true;
	}

	bool ItemDataParser::TryGetDurability(ReadOnlySpan<unsigned char> *data, unsigned char &durability)
	{
		ExtendedItemData ext;
		if (TryParseExtendedItemData(data, ext) && ext->Length <= data->Length)
		{
			durability = ext::Durability;
			return true;
		}

		if (data->Length > 2)
		{
			durability = data[2];
			return true;
		}

		durability = 0;
		return false;
	}

	bool ItemDataParser::TrySetDurability(Span<unsigned char> *data, unsigned char durability)
	{
		ExtendedItemData ext;
		if (TryParseExtendedItemData(data, ext) && ext->Length <= data->Length)
		{
			if (data->Length > 3)
			{
				data[3] = durability;
				return true;
			}
		}
		else if (data->Length > 2)
		{
			data[2] = durability;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
