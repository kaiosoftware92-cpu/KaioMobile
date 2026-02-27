#include "PacketHandlerAttribute.h"

namespace Client::Main::Core::Utilities
{

	unsigned char PacketHandlerAttribute::getMainCode() const
	{
		return MainCode;
	}

	unsigned char PacketHandlerAttribute::getSubCode() const
	{
		return SubCode;
	}

	PacketHandlerAttribute::PacketHandlerAttribute(unsigned char mainCode, unsigned char subCode)
	{
		MainCode = mainCode;
		SubCode = subCode;
	}
}
