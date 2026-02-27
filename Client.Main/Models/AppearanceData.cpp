//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "AppearanceData.h"

using namespace MUnique::OpenMU::Network::Packets;

namespace Client::Main::Models
{

	WingAppearance::WingAppearance(unsigned char level, unsigned char type)
	{
		this->Level = level;
		this->Type = type;
	}

	WingAppearance::WingAppearance(unsigned char level, unsigned char type, short itemIndex)
	{
		this->Level = level;
		this->Type = type;
		this->ItemIndex = itemIndex;
	}

	short WingAppearance::getItemIndex() const
	{
		return ItemIndex;
	}

	unsigned char WingAppearance::getLevel() const
	{
		return Level;
	}

	unsigned char WingAppearance::getType() const
	{
		return Type;
	}

	bool WingAppearance::getHasWings() const
	{
		return this->getLevel() > 0 || this->getItemIndex() >= 0;
	}

	AppearanceData::AppearanceData(ReadOnlyMemory<unsigned char> *rawData) : _rawData(rawData)
	{
	}

	ReadOnlySpan<unsigned char> *AppearanceData::getRawData() const
	{
		return _rawData->Span;
	}

	AppearanceFormat AppearanceData::getFormat() const
	{
		if (_rawData->IsEmpty || _rawData->Length == 0)
		{
			return AppearanceFormat::Unknown;
		}
		if (_rawData->Length >= 27)
		{
			return AppearanceFormat::Extended27Byte;
		}
		if (_rawData->Length >= 25)
		{
			return AppearanceFormat::Extended25Byte;
		}
		if (_rawData->Length >= 18)
		{
			return AppearanceFormat::Standard18Byte;
		}
		return AppearanceFormat::Unknown;
	}

	bool AppearanceData::getIsExtendedFormat() const
	{
		return getFormat() == AppearanceFormat::Extended25Byte || getFormat() == AppearanceFormat::Extended27Byte;
	}

	int AppearanceData::getLevelIndex18() const
	{
		return !getIsExtendedFormat() && getRawData()->Length >= 9 ? (getRawData()[6] << 16) | (getRawData()[7] << 8) | getRawData()[8] : 0;
	}

	unsigned char AppearanceData::ConvertGlowToItemLevel(unsigned char glow)
	{
	//C# TO C++ CONVERTER TODO TASK: 'switch expressions' are not converted by C# to C++ Converter:
	//			return glow switch
	//			{
	//				0 => 0,
	//				1 => 3,
	//				2 => 5,
	//				3 => 7,
	//				4 => 9,
	//				5 => 11,
	//				6 => 13,
	//				7 => 15,
	//				_ => 0
	//			};
	}

	unsigned char AppearanceData::GetItemLevel18(int slotIndex) const
	{
		if (getIsExtendedFormat() || getRawData()->Length < 9)
		{
			return 0;
		}

		unsigned char glow = static_cast<unsigned char>((getLevelIndex18() >> (slotIndex * 3)) & 0x7);
		return ConvertGlowToItemLevel(glow);
	}

	CharacterClassNumber *AppearanceData::getCharacterClass() const
	{
		if (getRawData()->Length == 0)
		{
			return CharacterClassNumber::DarkWizard;
		}

		if (getIsExtendedFormat())
		{
			// Extended format doesn't contain class - return default
			// The class should be obtained from the packet's explicit field
			return CharacterClassNumber::DarkWizard;
		}

		// 18-byte format: class in byte 0 bits 4-7
		return static_cast<CharacterClassNumber*>((getRawData()[0] >> 4) & 0xF);
	}

	unsigned char AppearanceData::getCharacterPose() const
	{
		return !getIsExtendedFormat() && getRawData()->Length > 0 ? static_cast<unsigned char>(getRawData()[0] & 0xF): static_cast<unsigned char>(0);
	}

	unsigned char AppearanceData::getLeftHandItemIndex() const
	{
		if (getIsExtendedFormat())
		{
			// Extended: Left hand at offset 3-5
			auto slot = ParseExtendedSlot(getRawData(), 3);
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to 'unchecked' in this context:
//ORIGINAL LINE: return slot.Index < 0 ? (byte)0xFF : unchecked((byte)slot.Index);
			return slot->Index < 0 ? static_cast<unsigned char>(0xFF) : static_cast<unsigned char>(slot->Index);
		}
		// 18-byte: Byte 1
		return getRawData()->Length > 1 ? getRawData()[1] : static_cast<unsigned char>(0xFF);
	}

	short AppearanceData::getLeftHandItemNumber() const
	{
		if (getIsExtendedFormat())
		{
			return ParseExtendedSlot(getRawData(), 3).Index;
		}

		return getRawData()->Length > 1 ? getRawData()[1] : static_cast<short>(0xFF);
	}

	unsigned char AppearanceData::getRightHandItemIndex() const
	{
		if (getIsExtendedFormat())
		{
			// Extended: Right hand at offset 0-2
			auto slot = ParseExtendedSlot(getRawData(), 0);
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to 'unchecked' in this context:
//ORIGINAL LINE: return slot.Index < 0 ? (byte)0xFF : unchecked((byte)slot.Index);
			return slot->Index < 0 ? static_cast<unsigned char>(0xFF) : static_cast<unsigned char>(slot->Index);
		}
		// 18-byte: Byte 2
		return getRawData()->Length > 2 ? getRawData()[2] : static_cast<unsigned char>(0xFF);
	}

	short AppearanceData::getRightHandItemNumber() const
	{
		if (getIsExtendedFormat())
		{
			return ParseExtendedSlot(getRawData(), 0).Index;
		}

		return getRawData()->Length > 2 ? getRawData()[2] : static_cast<short>(0xFF);
	}

	unsigned char AppearanceData::getLeftHandItemGroup() const
	{
		if (getIsExtendedFormat())
		{
			auto slot = ParseExtendedSlot(getRawData(), 3);
			return slot->Group;
		}
		// 18-byte: Byte 12, bits 5-7
		return getRawData()->Length > 12 ? static_cast<unsigned char>((getRawData()[12] >> 5) & 0x7): static_cast<unsigned char>(0x7);
	}

	unsigned char AppearanceData::getRightHandItemGroup() const
	{
		if (getIsExtendedFormat())
		{
			auto slot = ParseExtendedSlot(getRawData(), 0);
			return slot->Group;
		}
		// 18-byte: Byte 13, bits 5-7
		return getRawData()->Length > 13 ? static_cast<unsigned char>((getRawData()[13] >> 5) & 0x7): static_cast<unsigned char>(0x7);
	}

	short AppearanceData::getHelmItemIndex() const
	{
		if (getIsExtendedFormat())
		{
			// Extended: Helm at offset 6-8
			auto slot = ParseExtendedSlot(getRawData(), 6);
			return slot->Index;
		}
		// 18-byte format
		if (getRawData()->Length < 14)
		{
			return 0xFF;
		}
		unsigned char lower4 = static_cast<unsigned char>((getRawData()[3] >> 4) & 0xF);
		unsigned char bit5 = static_cast<unsigned char>((getRawData()[9] >> 7) & 0x1);
		unsigned char upper4 = static_cast<unsigned char>(getRawData()[13] & 0xF);
		return static_cast<short>(lower4 | (bit5 << 4) | (upper4 << 5));
	}

	short AppearanceData::getArmorItemIndex() const
	{
		if (getIsExtendedFormat())
		{
			// Extended: Armor at offset 9-11
			auto slot = ParseExtendedSlot(getRawData(), 9);
			return slot->Index;
		}
		// 18-byte format
		if (getRawData()->Length < 15)
		{
			return 0xFF;
		}
		unsigned char lower4 = static_cast<unsigned char>(getRawData()[3] & 0xF);
		unsigned char bit5 = static_cast<unsigned char>((getRawData()[9] >> 6) & 0x1);
		unsigned char upper4 = static_cast<unsigned char>((getRawData()[14] >> 4) & 0xF);
		return static_cast<short>(lower4 | (bit5 << 4) | (upper4 << 5));
	}

	short AppearanceData::getPantsItemIndex() const
	{
		if (getIsExtendedFormat())
		{
			// Extended: Pants at offset 12-14
			auto slot = ParseExtendedSlot(getRawData(), 12);
			return slot->Index;
		}
		// 18-byte format

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
