#include "LangMPRReader.h"

using namespace ICSharpCode::SharpZipLib::Zip;
using namespace static LEA::Symmetric::Lea;

namespace Client::Data::LANG
{

	ZipFile *LangMPRReader::Read(std::vector<unsigned char> &buffer)
	{
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using var br = new BinaryReader(new MemoryStream(buffer));
		{
			MemoryStream tempVar(buffer);
			auto br = BinaryReader(&tempVar);;
			auto zFileBytes = br.ReadBytes(buffer.size() - 4);
			auto crc = br.ReadUInt32();
			auto calculatedCrc = CalculateCRC(zFileBytes, zFileBytes->Length, 0x12dc);
        
			if (crc != calculatedCrc)
			{
				throw std::runtime_error(StringHelper::formatSimple(L"CRC Doesnt match, got {0} expected {1}", calculatedCrc, crc));
			}
			zFileBytes = Decrypt(zFileBytes);
			MemoryStream tempVar2(zFileBytes);
			ZipFile *zFile = new ZipFile(&tempVar2);
			zFile->Password = L"3q*#P<8ALZy*soC2&eHwrA^@=";
			zFile->UseZip64 = UseZip64::Off;

//C# TO C++ CONVERTER TODO TASK: A 'delete zFile' statement was not added since zFile was used in a 'return' or 'throw' statement.
			return zFile;
		}
	}

	unsigned int LangMPRReader::CalculateCRC(std::vector<unsigned char> &data, int Length, unsigned short wkey)
	{
		auto CRC = static_cast<unsigned int>(wkey << 9);

		for (int i = 0; i <= Length - 4; i += 4)
		{
			auto temp = BitConverter::ToUInt32(data.AsSpan(i, 4));
			if ((wkey + (i >> 2)) % 2 == 1)
			{
				CRC += temp;
			}
			else
			{
				CRC ^= temp;
			}

			if (i % 16 == 0)
			{
				CRC ^= (wkey + CRC) >> ((i >> 2) % 8) + 1;
			}
		}
		return CRC;
	}

	std::vector<unsigned char> LangMPRReader::Decrypt(std::vector<unsigned char> &data)
	{
		std::vector<unsigned char> buf = static_cast<std::vector<unsigned char>>(data.Clone());
		std::vector<unsigned char> XOR_3_KEY = {0xFC, 0xCF, 0xAB};
		for (int i = 0; i < buf.size(); i++)
		{
			buf[i] ^= XOR_3_KEY[i % 3];
			buf[i] ^= 0xDC;
		}
		return buf;
	}
}
