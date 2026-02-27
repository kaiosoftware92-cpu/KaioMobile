#pragma once

#include "../BaseReader.h"
#include <vector>
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Data::CWS { class CameraWalkScript; }

namespace Client::Data::CWS
{

	class CWSReader : public BaseReader<CameraWalkScript*>
	{
	private:
		static constexpr unsigned int MagicNumber = 0x00535743;
	protected:
		CameraWalkScript *Read(std::vector<unsigned char> &buffer) override;
	};
}
