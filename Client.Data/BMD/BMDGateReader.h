#pragma once

#include "../BaseReader.h"
#include <vector>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Data::BMD { class BMDGate; }

namespace Client::Data::BMD
{
	class BMDGateReader : public BaseReader<std::vector<BMDGate>>
	{
	protected:
		std::vector<BMDGate> Read(std::vector<unsigned char> &buffer) override;
	};
}
