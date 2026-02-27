#include "OBJ.h"
#include "MapObject.h"

namespace Client::Data::OBJS
{

	unsigned char OBJ::getVersion() const
	{
		return Version;
	}

	void OBJ::setVersion(unsigned char value)
	{
		Version = value;
	}

	int OBJ::getMapNumber() const
	{
		return MapNumber;
	}

	void OBJ::setMapNumber(int value)
	{
		MapNumber = value;
	}

	std::vector<IMapObject*> OBJ::getObjects() const
	{
		return Objects;
	}

	void OBJ::setObjects(const std::vector<IMapObject*> &value)
	{
		Objects = value;
	}
}
