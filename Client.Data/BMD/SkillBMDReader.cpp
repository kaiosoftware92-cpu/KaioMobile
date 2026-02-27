#include "SkillBMDReader.h"
#include "SkillBMD.h"

namespace Client::Data::BMD
{

	void SkillBMDReader::DecryptRecord(ReadOnlySpan<unsigned char> *encrypted, Span<unsigned char> *destination)
	{
		for (auto i = 0; i < encrypted->Length; i++)
		{
			destination[i] = static_cast<unsigned char>(encrypted[i] ^ BuxCode[i % BuxCode.size()]);
		}
	}

	SkillBMD *SkillBMDReader::ParseSkill(ReadOnlySpan<unsigned char> *record)
	{
		auto skill = new SkillBMD();

		auto nameSpan = record->Slice(0, NameLength);
		auto nullIndex = nameSpan->find(static_cast<unsigned char>(0));
		if (nullIndex < 0)
		{
			nullIndex = NameLength;
		}

		skill->setName(StringHelper::trimEnd(Encoding::UTF8->GetString(nameSpan->Slice(0, nullIndex))));

		auto offset = NameLength;

		skill->setRequiredLevel(BinaryPrimitives::ReadUInt16LittleEndian(record->Slice(offset, sizeof(unsigned short))));
		offset += sizeof(unsigned short);

		skill->setDamage(BinaryPrimitives::ReadUInt16LittleEndian(record->Slice(offset, sizeof(unsigned short))));
		offset += sizeof(unsigned short);

		skill->setManaCost(BinaryPrimitives::ReadUInt16LittleEndian(record->Slice(offset, sizeof(unsigned short))));
		offset += sizeof(unsigned short);

		skill->setAbilityGaugeCost(BinaryPrimitives::ReadUInt16LittleEndian(record->Slice(offset, sizeof(unsigned short))));
		offset += sizeof(unsigned short);

		skill->setDistance(BinaryPrimitives::ReadUInt32LittleEndian(record->Slice(offset, sizeof(unsigned int))));
		offset += sizeof(unsigned int);

		skill->setDelay(BinaryPrimitives::ReadInt32LittleEndian(record->Slice(offset, sizeof(int))));
		offset += sizeof(int);

		skill->setRequiredEnergy(BinaryPrimitives::ReadInt32LittleEndian(record->Slice(offset, sizeof(int))));
		offset += sizeof(int);

		skill->setRequiredLeadership(BinaryPrimitives::ReadUInt16LittleEndian(record->Slice(offset, sizeof(unsigned short))));
		offset += sizeof(unsigned short);

		skill->setMasteryType(record[offset++]);
		skill->setSkillUseType(record[offset++]);

		skill->setSkillBrand(BinaryPrimitives::ReadUInt32LittleEndian(record->Slice(offset, sizeof(unsigned int))));
		offset += sizeof(unsigned int);

		skill->setKillCount(record[offset++]);

		record->Slice(offset, SkillBMD::MaxDutyClass)->CopyTo(skill->getRequireDutyClass());
		offset += SkillBMD::MaxDutyClass;

		record->Slice(offset, SkillBMD::MaxClass)->CopyTo(skill->getRequireClass());
		offset += SkillBMD::MaxClass;

		skill->setSkillRank(record[offset++]);

		skill->setMagicIcon(BinaryPrimitives::ReadUInt16LittleEndian(record->Slice(offset, sizeof(unsigned short))));
		offset += sizeof(unsigned short);

		auto typeValue = record[offset++];
		skill->setType(typeValue <= static_cast<unsigned char>(TypeSkill::FriendlySkill) ? static_cast<TypeSkill>(typeValue): TypeSkill::None);

		offset++; // padding byte before Strength

		skill->setRequiredStrength(BinaryPrimitives::ReadInt32LittleEndian(record->Slice(offset, sizeof(int))));
		offset += sizeof(int);

		skill->setRequiredDexterity(BinaryPrimitives::ReadInt32LittleEndian(record->Slice(offset, sizeof(int))));
		offset += sizeof(int);

		skill->setItemSkill(record[offset++]);
		skill->setIsDamage(record[offset++] != 0);
		skill->setEffect(BinaryPrimitives::ReadUInt16LittleEndian(record->Slice(offset, sizeof(unsigned short))));

//C# TO C++ CONVERTER TODO TASK: A 'delete skill' statement was not added since skill was used in a 'return' or 'throw' statement.
		return skill;
	}

	unsigned int SkillBMDReader::GenerateChecksum(ReadOnlySpan<unsigned char> *buffer)
	{
		if (buffer->Length < sizeof(unsigned int))
		{
			return 0;
		}

		auto key = static_cast<unsigned int>(ChecksumKey);
		auto result = key << 9;

		for (auto offset = 0; offset <= buffer->Length - sizeof(unsigned int); offset += sizeof(unsigned int))
		{
			auto value = BinaryPrimitives::ReadUInt32LittleEndian(buffer->Slice(offset, sizeof(unsigned int)));
			auto index = (offset / sizeof(unsigned int)) + ChecksumKey;

			if ((index & 1) == 0)
			{
				result ^= value;
			}
			else
			{
				result += value;
			}

			if ((offset % 16) == 0)
			{
				result ^= static_cast<unsigned int>((key + result) >> (((offset / sizeof(unsigned int)) % 8) + 1));
			}
		}

		return result;
	}

	std::unordered_map<int, SkillBMD*> SkillBMDReader::Read(std::vector<unsigned char> &buffer)
	{
		if (buffer.size() < RecordSize)
		{
			throw InvalidDataException(StringHelper::formatSimple(L"Skill buffer is too small ({0} bytes).", buffer.size()));
		}

		auto skills = std::unordered_map<int, SkillBMD*>();

		auto dataLength = std::min(buffer.size(), RecordSize * MaxSkills);
		auto dataSpan = buffer.AsSpan(0, dataLength);

		if (buffer.size() >= RecordSize * MaxSkills + sizeof(unsigned int))
		{
			auto storedChecksum = BinaryPrimitives::ReadUInt32LittleEndian(buffer.AsSpan(RecordSize * MaxSkills, sizeof(unsigned int)));
			auto computedChecksum = GenerateChecksum(dataSpan);

			if (storedChecksum != 0 && storedChecksum != computedChecksum)
			{
				throw InvalidDataException(std::wstring::Format(L"Skill file checksum mismatch. stored=0x{0:X8}, computed=0x{1:X8}", storedChecksum, computedChecksum));
			}
		}

		auto recordCount = std::min(MaxSkills, dataLength / RecordSize);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'stackalloc' in C++:
		Span<unsigned char> *decrypted = stackalloc unsigned char[RecordSize];

		for (auto index = 0; index < recordCount; index++)
		{
			auto recordSpan = dataSpan->Slice(index * RecordSize, RecordSize);
			DecryptRecord(recordSpan, decrypted);

			auto skill = ParseSkill(decrypted);
			if (!StringHelper::isEmptyOrWhiteSpace(skill->getName()))
			{
				skills[index] = skill;
			}
		}

		return skills;
	}
}
