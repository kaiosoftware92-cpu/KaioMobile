#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

using namespace MUnique::OpenMU::Network::Packets; // For CharacterClassNumber

namespace Client::Main::Models
{
	/// <summary>
	/// Represents the appearance of wings based on the byte array data.
	/// Wings are defined by their level (1, 2, 3) and their type within that level.
	/// </summary>
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to the C# readonly struct:
//ORIGINAL LINE: public readonly struct WingAppearance
	class WingAppearance
	{
	private:
		short ItemIndex = -1;
		unsigned char Level = 0;
		unsigned char Type = 0;

		/// <summary>
		/// Initializes a new instance of the <see cref="WingAppearance"/> struct.
		/// </summary>
		/// <param name="level">The level of the wings (1, 2, 3) or 0 if none.</param>
		/// <param name="type">The type of the wings within their level.</param>
	public:
		WingAppearance(unsigned char level, unsigned char type);
		WingAppearance(unsigned char level, unsigned char type, short itemIndex);

		short getItemIndex() const;

		/// <summary>
		/// Gets the level of the wings (1, 2, or 3). A value of 0 means no wings.
		/// </summary>
		unsigned char getLevel() const;

		/// <summary>
		/// Gets the type of the wings within their level.
		/// </summary>
		unsigned char getType() const;

		/// <summary>
		/// Gets a value indicating whether the character has any wings equipped.
		/// </summary>
		bool getHasWings() const;

		WingAppearance() = default;
	};

	/// <summary>
	/// Defines the format of the appearance data.
	/// </summary>
	enum class AppearanceFormat
	{
		/// <summary>
		/// Unknown or empty format.
		/// </summary>
		Unknown = 0,

		/// <summary>
		/// Standard 18-byte appearance format (used in scope/spawn packets).
		/// Contains class in byte 0 bits 4-7 and complex bit-packed item indices.
		/// </summary>
		Standard18Byte = 18,

		/// <summary>
		/// Extended 25-byte equipment format (used in CharacterList Extended from SourceMain5.2).
		/// Contains 3-byte chunks for each equipment slot, no class embedded.
		/// Structure: RightHand(3) + LeftHand(3) + Helm(3) + Armor(3) + Pants(3) + Gloves(3) + Boots(3) + Wings(2) + Helper(2)
		/// </summary>
		Extended25Byte = 25,

		/// <summary>
		/// Extended 27-byte appearance format (used in some CharacterListExtended packets).
		/// Similar to 25-byte but with 2 additional bytes for extra flags.
		/// </summary>
		Extended27Byte = 27
	};

	/// <summary>
	/// Represents the parsed appearance data of a character, including equipped items, wings, and pets.
	/// Supports both the standard 18-byte format (Appearance.md) and the extended 25/27-byte format
	/// (SourceMain5.2 CharacterList Extended packets).
	/// </summary>
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to the C# readonly struct:
//ORIGINAL LINE: public readonly struct AppearanceData
	class AppearanceData
	{
	private:
		ReadOnlyMemory<unsigned char> *const _rawData;

		/// <summary>
		/// Initializes a new instance of the <see cref="AppearanceData"/> struct.
		/// </summary>
		/// <param name="rawData">The raw byte array containing the appearance data.</param>
	public:
		virtual ~AppearanceData()
		{
			delete _rawData;
		}

		AppearanceData(ReadOnlyMemory<unsigned char> *rawData);

		/// <summary>
		/// Gets the raw appearance data.
		/// </summary>
		ReadOnlySpan<unsigned char> *getRawData() const;

		/// <summary>
		/// Gets the detected format of the appearance data.
		/// </summary>
		AppearanceFormat getFormat() const;

		/// <summary>
		/// Gets a value indicating whether this is the extended 25/27-byte format.
		/// </summary>
		bool getIsExtendedFormat() const;

		// ------------------------------------------------------------------
		// Extended format parsing helpers (25/27-byte SourceMain5.2 format)
		// Structure per equipment slot (3 bytes):
		//   Byte 0: Low 4 bits = item number high nibble, High 4 bits = item group
		//   Byte 1: Item number low byte
		//   Byte 2: Bit 2 = ancient, Bit 3 = excellent, Bits 4-7 = glow level
		// ------------------------------------------------------------------

	private:
		static constexpr unsigned char HelperItemGroup = 13;
		static constexpr short HelperDinorantNumber = 3;
		static constexpr short HelperDarkHorseNumber = 4;
		static constexpr short HelperFenrirNumber = 37;
		static constexpr short MaxItemIndex = 512;

//C# TO C++ CONVERTER TODO TASK: Methods returning tuples are not converted by C# to C++ Converter:
//		private static(short Index, byte Group, byte Level, bool Excellent, bool Ancient) ParseExtendedSlot(ReadOnlySpan<byte> data, int offset)
//		{
//			if (data.Length < offset + 3)
//				return (-1, 0xFF, 0, false, false);
//
//			byte b0 = data[offset];
//			byte b1 = data[offset + 1];
//			byte b2 = data[offset + 2];
//
//			// Check for empty slot (0xFF markers)
//			if (b0 == 0xFF && b1 == 0xFF)
//				return (-1, 0xFF, 0, false, false);
//
//			// SourceMain5.2: MAKEWORD(Equipment[offset + 1], Equipment[offset] & 0x0F)
//			// => item number = low byte (b1) + high nibble bits from b0
//			short itemNumber = (short)(b1 | ((b0 & 0x0F) << 8));
//			byte group = (byte)((b0 >> 4) & 0x0F);
//
//			// Parse flags from byte 2
//			bool ancient = (b2 & 0x04) != 0; // Bit 2
//			bool excellent = (b2 & 0x08) != 0; // Bit 3
//			byte glowLevel = (byte)((b2 >> 4) & 0x0F); // Bits 4-7
//
//			// SourceMain5.2 applies LevelConvert(glowLevel), where only 0..7 are valid,
//			// and values above 7 are treated as level 0.
//			byte convertedLevel = ConvertGlowToItemLevel(glowLevel);
//
//			return (itemNumber, group, convertedLevel, excellent, ancient);
//		}

//C# TO C++ CONVERTER TODO TASK: Methods returning tuples are not converted by C# to C++ Converter:
//		private static(short Index, byte Group) ParseExtendedWings(ReadOnlySpan<byte> data, int offset)
//		{
//			if (data.Length < offset + 2)
//				return (-1, 0xFF);
//
//			byte b0 = data[offset];
//			byte b1 = data[offset + 1];
//
//			if (b0 == 0xFF && b1 == 0xFF)
//				return (-1, 0xFF);
//
//			// Wings use a different 2-byte packing in SourceMain5.2:
//			// number = Equipment[offset + 1] + ((Equipment[offset] & 0x0F) << 4)
//			// Group: (b0 >> 4) & 0x0F
//			short itemNumber = (short)(b1 + ((b0 & 0x0F) << 4));
//			byte group = (byte)((b0 >> 4) & 0x0F);
//
//			return (itemNumber, group);
//		}

//C# TO C++ CONVERTER TODO TASK: Methods returning tuples are not converted by C# to C++ Converter:
//		private static(short ItemNumber, byte Group, byte Variant) ParseExtendedHelper(ReadOnlySpan<byte> data, int offset)
//		{
//			if (data.Length < offset + 2)
//				return (-1, 0xFF, 0);
//
//			byte b0 = data[offset];
//			byte b1 = data[offset + 1];
//			if (b0 == 0xFF && b1 == 0xFF)
//				return (-1, 0xFF, 0);
//
//			// SourceMain5.2:
//			// number = b1 + ((b0 & 0x0F) << 8);
//			// itemNumber = number & (MAX_ITEM_INDEX - 1)
//			short number = (short)(b1 | ((b0 & 0x0F) << 8));
//			short itemNumber = (short)(number & (MaxItemIndex - 1));
//			byte group = (byte)((b0 >> 4) & 0x0F);
//			byte variant = (byte)((b0 & 0x0E) >> 1);
//			return (itemNumber, group, variant);
//		}

		// ------------------------------------------------------------------
		// Standard 18-byte format parsing helpers
		// ------------------------------------------------------------------

		/// <summary>
		/// Gets the 24‑bit combined glow‐level index packed in bytes 6–8 (18-byte format only).
		/// </summary>
		int getLevelIndex18() const;

		/// <summary>
		/// Converts a 3‑bit glow level (0–7) to the actual item level.
		/// </summary>
		static unsigned char ConvertGlowToItemLevel(unsigned char glow);

		/// <summary>
		/// Gets the item level for the specified slot index (18-byte format).
		/// </summary>
		unsigned char GetItemLevel18(int slotIndex) const;

		// ------------------------------------------------------------------
		// Character class (only valid for 18-byte format)
		// In extended format, class comes from the packet's explicit field
		// ------------------------------------------------------------------

		/// <summary>
		/// Gets the character class from appearance data.
		/// Only valid for 18-byte format where class is in byte 0 bits 4-7.
		/// For extended format, use the explicit class from the CharacterList packet.
		/// </summary>
	public:
		CharacterClassNumber *getCharacterClass() const;

		/// <summary>
		/// Gets the character pose (18-byte format only, byte 0 bits 0-3).
		/// </summary>
		unsigned char getCharacterPose() const;

		// ------------------------------------------------------------------
		// Weapon indices
		// ------------------------------------------------------------------

		/// <summary>
		/// Gets the left hand (Weapon 1) item index.
		/// </summary>
		unsigned char getLeftHandItemIndex() const;

		/// <summary>
		/// Gets the left hand (Weapon 1) item number.
		/// </summary>
		short getLeftHandItemNumber() const;

		/// <summary>
		/// Gets the right hand (Weapon 2) item index.
		/// </summary>
		unsigned char getRightHandItemIndex() const;

		/// <summary>
		/// Gets the right hand (Weapon 2) item number.
		/// </summary>
		short getRightHandItemNumber() const;

		/// <summary>
		/// Gets the left hand item group.
		/// </summary>
		unsigned char getLeftHandItemGroup() const;

		/// <summary>
		/// Gets the right hand item group.
		/// </summary>
		unsigned char getRightHandItemGroup() const;

		// ------------------------------------------------------------------
		// Armor indices (Helm, Armor, Pants, Gloves, Boots)
		// ------------------------------------------------------------------

		/// <summary>
		/// Gets the helm item index.
		/// </summary>
		short getHelmItemIndex() const;

		/// <summary>
		/// Gets the armor item index.
		/// </summary>
		short getArmorItemIndex() const;

		/// <summary>
		/// Gets the pants item index.
		/// </summary>
		short getPantsItemIndex() const;

		/// <summary>
		/// Gets the gloves item index.
		/// </summary>
		short getGlovesItemIndex() const;

		/// <summary>
		/// Gets the boots item index.
		/// </summary>
		short getBootsItemIndex() const;

		// ------------------------------------------------------------------
		// Item levels
		// ------------------------------------------------------------------

		unsigned char getLeftHandItemLevel() const;

		unsigned char getRightHandItemLevel() const;

		unsigned char getHelmItemLevel() const;

		unsigned char getArmorItemLevel() const;

		unsigned char getPantsItemLevel() const;

		unsigned char getGlovesItemLevel() const;

		unsigned char getBootsItemLevel() const;

		// ------------------------------------------------------------------
		// Excellent flags
		// ------------------------------------------------------------------

		bool getHelmExcellent() const;

		bool getArmorExcellent() const;

		bool getPantsExcellent() const;

		bool getGlovesExcellent() const;

		bool getBootsExcellent() const;


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
