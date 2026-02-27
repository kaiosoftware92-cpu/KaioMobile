#include "WorldInfoAttribute.h"

namespace Client::Main::Core::Utilities
{

	unsigned short WorldInfoAttribute::getMapId() const
	{
		return MapId;
	}

	std::wstring WorldInfoAttribute::getDisplayName() const
	{
		return DisplayName;
	}

	WorldInfoAttribute::WorldInfoAttribute(unsigned short mapId, const std::wstring &displayName)
	{
		MapId = mapId;
		DisplayName = displayName;
	}
}
