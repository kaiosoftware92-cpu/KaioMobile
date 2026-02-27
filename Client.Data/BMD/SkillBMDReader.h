#pragma once

#include "../BaseReader.h"
#include <string>
#include <unordered_map>
#include <vector>
#include "exceptionhelper.h"
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Data::BMD { class SkillBMD; }

namespace Client::Data::BMD
{
	class SkillBMDReader : public BaseReader<std::unordered_map<int, SkillBMD*>>
	{
	private:
		static constexpr int MaxSkills = 1024;
		static constexpr int RecordSize = 88;
		static constexpr int NameLength = 32;
		static constexpr unsigned short ChecksumKey = 0x5A18;

		const std::vector<unsigned char> BuxCode = {0xFC, 0xCF, 0xAB};

		void DecryptRecord(ReadOnlySpan<unsigned char> *encrypted, Span<unsigned char> *destination);

		SkillBMD *ParseSkill(ReadOnlySpan<unsigned char> *record);

		unsigned int GenerateChecksum(ReadOnlySpan<unsigned char> *buffer);

	protected:
		std::unordered_map<int, SkillBMD*> Read(std::vector<unsigned char> &buffer) override;
	};
}
