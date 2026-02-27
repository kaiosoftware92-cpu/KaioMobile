#pragma once

namespace Client::Main::Models
{
	/// <summary>
	/// Data structure for equipment slot information from AppearanceChanged packet
	/// </summary>
	class EquipmentSlotData
	{
	private:
		unsigned char ItemGroup = 0;
		unsigned short ItemNumber = 0;
		int ItemType = 0;
		unsigned char ItemLevel = 0;
		unsigned char ItemOptions = 0;
		unsigned char ExcellentFlags = 0;
		unsigned char AncientDiscriminator = 0;
		bool IsAncientSetComplete = false;

		/// <summary>
		/// Item group (0-15) - actual group after decoding
		/// </summary>
	public:
		unsigned char getItemGroup() const;
		void setItemGroup(unsigned char value);

		/// <summary>
		/// Item number within the group
		/// </summary>
		unsigned short getItemNumber() const;
		void setItemNumber(unsigned short value);

		/// <summary>
		/// Final calculated item type (group * 512 + number)
		/// </summary>
		int getItemType() const;
		void setItemType(int value);

		/// <summary>
		/// Item level (0-15)
		/// </summary>
		unsigned char getItemLevel() const;
		void setItemLevel(unsigned char value);

		/// <summary>
		/// Item options (Skill, Luck, etc.)
		/// </summary>
		unsigned char getItemOptions() const;
		void setItemOptions(unsigned char value);

		/// <summary>
		/// Excellent flags bitmask
		/// </summary>
		unsigned char getExcellentFlags() const;
		void setExcellentFlags(unsigned char value);

		/// <summary>
		/// Ancient set discriminator
		/// </summary>
		unsigned char getAncientDiscriminator() const;
		void setAncientDiscriminator(unsigned char value);

		/// <summary>
		/// Whether the character has a complete ancient set
		/// </summary>
		bool getIsAncientSetComplete() const;
		void setIsAncientSetComplete(bool value);
	};
}
