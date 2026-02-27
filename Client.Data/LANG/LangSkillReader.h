#pragma once

#include "BaseLangReader.h"
#include <unordered_map>
#include <vector>
#include <cctype>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Data::LANG { class Skill; }

namespace Client::Data::LANG
{
	class LangSkillReader : public BaseLangReader<std::unordered_map<int, Skill>>
	{
	private:
		Encoding *const euckr = CodePagesEncodingProvider::Instance->GetEncoding(51949)!;
	public:
		virtual ~LangSkillReader()
		{
			delete euckr;
		}

	protected:
		std::unordered_map<int, Skill> Read(std::vector<unsigned char> &buffer) override;
	};
}
