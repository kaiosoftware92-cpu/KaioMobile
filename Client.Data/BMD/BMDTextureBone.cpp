#include "BMDTextureBone.h"
#include "BMDBoneMatrix.h"

namespace Client::Data::BMD
{

	std::wstring BMDTextureBone::getName() const
	{
		return Name;
	}

	void BMDTextureBone::setName(const std::wstring &value)
	{
		Name = value;
	}

	short BMDTextureBone::getParent() const
	{
		return Parent;
	}

	void BMDTextureBone::setParent(short value)
	{
		Parent = value;
	}

	std::vector<BMDBoneMatrix> BMDTextureBone::getMatrixes() const
	{
		return Matrixes;
	}

	void BMDTextureBone::setMatrixes(const std::vector<BMDBoneMatrix> &value)
	{
		Matrixes = value;
	}
}
