#include "OZGReader.h"
#include "../BinaryReaderExtensions.h"

namespace Client::Data::Texture
{

	std::vector<unsigned char> OZGReader::Read(std::vector<unsigned char> &buffer)
	{
		buffer = ModulusCryptor::ModulusCryptor::Decrypt(buffer);

//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using var ms = new MemoryStream(buffer);
		{
			auto ms = MemoryStream(buffer);;
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using var br = new BinaryReader(ms);
			{
				auto br = BinaryReader(ms);;
    
				auto type = Client::Data::BinaryReaderExtensions::ReadString(br, 3);
				auto version = br.ReadByte();
				auto size = br.ReadInt32();
    
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using var uncompressed = new MemoryStream();
				{
					auto uncompressed = MemoryStream();;
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using var dec = new ZLibStream(ms, CompressionMode.Decompress);
					{
						auto dec = ZLibStream(ms, CompressionMode::Decompress);;
						dec.CopyTo(uncompressed);
            
						auto rawData = uncompressed.ToArray();
            
						return rawData;
					}
				}
			}
		}
	}
}
