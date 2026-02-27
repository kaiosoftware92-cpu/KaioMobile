#pragma once

#include "../BaseReader.h"
#include <vector>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Data::OZB { class OZB; }

namespace Client::Data::OZB
{
	class OZBReader : public BaseReader<OZB*>
	{
	protected:
		OZB *Read(std::vector<unsigned char> &buffer) override;

	private:
		OZB *ReadBM8(BinaryReader *br, unsigned char version);

		OZB *ReadBM6(BinaryReader *br, unsigned char version);
	};
}
