#pragma once

#include "../BaseReader.h"
#include <vector>
#include <stdexcept>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Data::OBJS { class OBJ; }

namespace Client::Data::OBJS
{
	class OBJReader : public BaseReader<OBJ*>
	{
	protected:
		OBJ *Read(std::vector<unsigned char> &buffer) override;
	};
}
