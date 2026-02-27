#include "NpcInfoAttribute.h"

unsigned short NpcInfoAttribute::getTypeId() const
{
	return TypeId;
}

std::wstring NpcInfoAttribute::getDisplayName() const
{
	return DisplayName;
}

NpcInfoAttribute::NpcInfoAttribute(unsigned short typeId, const std::wstring &displayName)
{
	TypeId = typeId;
	DisplayName = displayName;
}
