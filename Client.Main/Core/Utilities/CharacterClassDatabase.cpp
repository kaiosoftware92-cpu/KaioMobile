#include "CharacterClassDatabase.h"

using namespace MUnique::OpenMU::Network::Packets;

namespace Client::Main::Core::Utilities
{

std::unordered_map<CharacterClassNumber*, std::wstring> CharacterClassDatabase::ClassNames = InitializeClassData();

	std::unordered_map<CharacterClassNumber*, std::wstring> CharacterClassDatabase::InitializeClassData()
	{
		// Populate the dictionary based on the CharacterClassNumber enum
		return std::unordered_map<CharacterClassNumber*, std::wstring>
		{
			{CharacterClassNumber::DarkWizard, L"Dark Wizard"},
			{CharacterClassNumber::SoulMaster, L"Soul Master"},
			{CharacterClassNumber::GrandMaster, L"Grand Master"},
			{CharacterClassNumber::DarkKnight, L"Dark Knight"},
			{CharacterClassNumber::BladeKnight, L"Blade Knight"},
			{CharacterClassNumber::BladeMaster, L"Blade Master"},
			{CharacterClassNumber::FairyElf, L"Fairy Elf"},
			{CharacterClassNumber::MuseElf, L"Muse Elf"},
			{CharacterClassNumber::HighElf, L"High Elf"},
			{CharacterClassNumber::MagicGladiator, L"Magic Gladiator"},
			{CharacterClassNumber::DuelMaster, L"Duel Master"},
			{CharacterClassNumber::DarkLord, L"Dark Lord"},
			{CharacterClassNumber::LordEmperor, L"Lord Emperor"},
			{CharacterClassNumber::Summoner, L"Summoner"},
			{CharacterClassNumber::BloodySummoner, L"Bloody Summoner"},
			{CharacterClassNumber::DimensionMaster, L"Dimension Master"},
			{CharacterClassNumber::RageFighter, L"Rage Fighter"},
			{CharacterClassNumber::FistMaster, L"Fist Master"}
		};
	}

	std::wstring CharacterClassDatabase::GetClassName(CharacterClassNumber *classNumber)
	{
		TValue name;
		std::unordered_map<CharacterClassNumber*, std::wstring>::const_iterator ClassNames_iterator = ClassNames.find(classNumber);
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to 'ToString':
		return ClassNames_iterator != ClassNames.end() ? name : classNumber->ToString();
		name = ClassNames_iterator->second;
	}

	bool CharacterClassDatabase::TryParseClassFromAppearance(ReadOnlySpan<unsigned char> *appearanceData, CharacterClassNumber *&classNumber)
	{
		classNumber = CharacterClassNumber::DarkWizard; // Default
		if (appearanceData->IsEmpty || appearanceData->Length < 1)
		{
			return false; // Not enough data
		}

		// According to Appearance.md:
		// Byte 0, bits 4-7 (upper 4 bits) = Character class
		// The 4-bit value encodes both base class and evolution level
		unsigned char classByte = appearanceData[0];
		int rawClassValue = (classByte >> 4) & 0x0F; // Upper 4 bits (0-15)

		// Map the 4-bit rendering class to CharacterClassNumber
		// The 4-bit encoding is based on original client CLASS_TYPE:
		// 0=DW, 1=DK, 2=Elf, 3=MG, 4=DL, 5=Sum, 6=RF + evolution bits
		//
		// Mapping for standard OpenMU/S6:
		// Bits 0-2: Base class (0-6)
		// Bit 3: Evolution flag (0=base/1st, 1=2nd/3rd)
		//
		// However, for better compatibility, we try to map known values directly:
	//C# TO C++ CONVERTER TODO TASK: 'switch expressions' are not converted by C# to C++ Converter:
	//			classNumber = rawClassValue switch
	//			{
	//				// Base classes (1st job)
	//				0 => CharacterClassNumber.DarkWizard,      // 0b0000
	//				1 => CharacterClassNumber.DarkKnight,      // 0b0001
	//				2 => CharacterClassNumber.FairyElf,        // 0b0010
	//				3 => CharacterClassNumber.MagicGladiator,  // 0b0011
	//				4 => CharacterClassNumber.DarkLord,        // 0b0100
	//				5 => CharacterClassNumber.Summoner,        // 0b0101
	//				6 => CharacterClassNumber.RageFighter,     // 0b0110
	//
	//				// 2nd classes (with evolution bit set)
	//				8 => CharacterClassNumber.SoulMaster,      // 0b1000 (DW 2nd)
	//				9 => CharacterClassNumber.BladeKnight,     // 0b1001 (DK 2nd)
	//				10 => CharacterClassNumber.MuseElf,        // 0b1010 (Elf 2nd)
	//				11 => CharacterClassNumber.DuelMaster,     // 0b1011 (MG 2nd) - Note: MG only has 3rd
	//				12 => CharacterClassNumber.LordEmperor,    // 0b1100 (DL 2nd) - Note: DL only has 3rd
	//				13 => CharacterClassNumber.BloodySummoner, // 0b1101 (Sum 2nd)
	//				14 => CharacterClassNumber.FistMaster,     // 0b1110 (RF 2nd) - Note: RF only has 3rd
	//
	//				// 3rd classes (alternative encoding if used)
	//				15 => CharacterClassNumber.GrandMaster,    // 0b1111 - might be used for 3rd
	//
	//				_ => CharacterClassNumber.DarkWizard       // Default fallback
	//			};

		return true;
	}

	CharacterClassNumber *CharacterClassDatabase::MapRawClassToEnum(int rawValue)
	{
		// First try direct mapping if it's a valid SERVER_CLASS_TYPE value
	//C# TO C++ CONVERTER TODO TASK: 'switch expressions' are not converted by C# to C++ Converter:
	//			return rawValue switch
	//			{
	//				// SERVER_CLASS_TYPE values (used in CharacterList packets)
	//				0 => CharacterClassNumber.DarkWizard,
	//				2 => CharacterClassNumber.SoulMaster,
	//				3 => CharacterClassNumber.GrandMaster,
	//				4 => CharacterClassNumber.DarkKnight,
	//				6 => CharacterClassNumber.BladeKnight,
	//				7 => CharacterClassNumber.BladeMaster,
	//				8 => CharacterClassNumber.FairyElf,
	//				10 => CharacterClassNumber.MuseElf,
	//				11 => CharacterClassNumber.HighElf,
	//				12 => CharacterClassNumber.MagicGladiator,
	//				13 => CharacterClassNumber.DuelMaster,
	//				16 => CharacterClassNumber.DarkLord,
	//				17 => CharacterClassNumber.LordEmperor,
	//				20 => CharacterClassNumber.Summoner,
	//				22 => CharacterClassNumber.BloodySummoner,
	//				23 => CharacterClassNumber.DimensionMaster,
	//				24 => CharacterClassNumber.RageFighter,
	//				25 => CharacterClassNumber.FistMaster,
	//
	//				// Fallback for 4-bit appearance class (rendering class)
	//				1 => CharacterClassNumber.DarkKnight,   // CLASS_KNIGHT
	//				5 => CharacterClassNumber.Summoner,     // CLASS_SUMMONER
	//				9 => CharacterClassNumber.BladeKnight,  // 2nd DK in 4-bit
	//				14 => CharacterClassNumber.FistMaster,  // 2nd RF in 4-bit
	//				15 => CharacterClassNumber.GrandMaster, // 3rd class flag
	//
	//				_ => CharacterClassNumber.DarkWizard    // Default fallback
	//			};
	}
}
