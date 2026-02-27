#include "ItemBMDReader.h"
#include "ItemBMD.h"

using namespace NVorbis::Contracts;

namespace Client::Data::BMD
{

	std::vector<ItemBMD> ItemBMDReader::Read(std::vector<unsigned char> &buffer)
	{
		std::vector<ItemBMD> items = [];
		auto len = buffer.size();
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using var br = new BinaryReader(new MemoryStream(buffer));
		{
			MemoryStream tempVar(buffer);
			auto br = BinaryReader(&tempVar);;
			auto itemCount = br.ReadInt32();
			auto BytesPerItem = (len - 8) / itemCount; //len minus 4 bytes item count and 4 bytes crc at the end
			while (br.BaseStream->Position != br.BaseStream->Length - 4) //ignore last 4 bytes that is crc
			{
				auto itemBytes = br.ReadBytes(BytesPerItem);
				XOR3(itemBytes);
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using var itemReader = new BinaryReader(new MemoryStream(itemBytes));
				{
					MemoryStream tempVar2(itemBytes);
					auto itemReader = BinaryReader(&tempVar2);;
					auto item = itemReader.ReadStruct<ItemBMD>();
					items.push_back(item);
				}
			}
			return items;
		}
	}

	void ItemBMDReader::XOR3(std::vector<unsigned char> &data)
	{
		std::vector<unsigned char> XOR_3_KEY = {0xFC, 0xCF, 0xAB};
		for (int i = 0; i < data.size(); i++)
		{
			data[i] ^= XOR_3_KEY[i % 3];
		}
	}
}
