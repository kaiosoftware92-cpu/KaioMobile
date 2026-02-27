#include "EquipmentSlotData.h"

namespace Client::Main::Models
{

	unsigned char EquipmentSlotData::getItemGroup() const
	{
		return ItemGroup;
	}

	void EquipmentSlotData::setItemGroup(unsigned char value)
	{
		ItemGroup = value;
	}

	unsigned short EquipmentSlotData::getItemNumber() const
	{
		return ItemNumber;
	}

	void EquipmentSlotData::setItemNumber(unsigned short value)
	{
		ItemNumber = value;
	}

	int EquipmentSlotData::getItemType() const
	{
		return ItemType;
	}

	void EquipmentSlotData::setItemType(int value)
	{
		ItemType = value;
	}

	unsigned char EquipmentSlotData::getItemLevel() const
	{
		return ItemLevel;
	}

	void EquipmentSlotData::setItemLevel(unsigned char value)
	{
		ItemLevel = value;
	}

	unsigned char EquipmentSlotData::getItemOptions() const
	{
		return ItemOptions;
	}

	void EquipmentSlotData::setItemOptions(unsigned char value)
	{
		ItemOptions = value;
	}

	unsigned char EquipmentSlotData::getExcellentFlags() const
	{
		return ExcellentFlags;
	}

	void EquipmentSlotData::setExcellentFlags(unsigned char value)
	{
		ExcellentFlags = value;
	}

	unsigned char EquipmentSlotData::getAncientDiscriminator() const
	{
		return AncientDiscriminator;
	}

	void EquipmentSlotData::setAncientDiscriminator(unsigned char value)
	{
		AncientDiscriminator = value;
	}

	bool EquipmentSlotData::getIsAncientSetComplete() const
	{
		return IsAncientSetComplete;
	}

	void EquipmentSlotData::setIsAncientSetComplete(bool value)
	{
		IsAncientSetComplete = value;
	}
}
