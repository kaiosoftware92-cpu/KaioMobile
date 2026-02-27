#pragma once

#include "../BaseReader.h"
#include <vector>
#include <stdexcept>
#include "stringhelper.h"

using namespace ICSharpCode::SharpZipLib::Zip;
using namespace static LEA::Symmetric::Lea;

namespace Client::Data::LANG
{
	class LangMPRReader : public BaseReader<ZipFile*>
	{
	protected:
		ZipFile *Read(std::vector<unsigned char> &buffer) override;

	private:
		unsigned int CalculateCRC(std::vector<unsigned char> &data, int Length, unsigned short wkey);

		std::vector<unsigned char> Decrypt(std::vector<unsigned char> &data);
	};
}
