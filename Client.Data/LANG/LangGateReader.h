#pragma once

#include "BaseLangReader.h"
#include <unordered_map>
#include <vector>
#include <cctype>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Data::LANG { class Gate; }

namespace Client::Data::LANG
{
	class LangGateReader : public BaseLangReader<std::unordered_map<int, Gate>>
	{
	private:
		Encoding *const euckr = CodePagesEncodingProvider::Instance->GetEncoding(51949)!;
	public:
		virtual ~LangGateReader()
		{
			delete euckr;
		}

	protected:
		std::unordered_map<int, Gate> Read(std::vector<unsigned char> &buffer) override;
	};
}
