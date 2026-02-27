#include "OZB.h"

namespace Client::Data::OZB
{

	unsigned char OZB::getVersion() const
	{
		return Version;
	}

	void OZB::setVersion(unsigned char value)
	{
		Version = value;
	}

	int OZB::getWidth() const
	{
		return Width;
	}

	void OZB::setWidth(int value)
	{
		Width = value;
	}

	int OZB::getHeight() const
	{
		return Height;
	}

	void OZB::setHeight(int value)
	{
		Height = value;
	}

	std::vector<Color> OZB::getData() const
	{
		return Data;
	}

	void OZB::setData(const std::vector<Color> &value)
	{
		Data = value;
	}
}
