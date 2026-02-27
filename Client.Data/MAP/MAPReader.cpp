#include "MAPReader.h"
#include "TerrainMapping.h"
#include "../FileCryptor.h"

namespace Client::Data::MAP
{

	TerrainMapping MapReader::Read(std::vector<unsigned char> &buffer)
	{
		if (buffer.size() > 4 && buffer[0] == L'M' && buffer[1] == L'A' && buffer[2] == L'P' && buffer[3] == 1)
		{
			auto enc = std::vector<unsigned char>(buffer.size() - 4);
			std::copy_n(buffer.begin() + 4, enc.size(), enc.begin());
			buffer = ModulusCryptor::ModulusCryptor::Decrypt(enc);
		}
		else
		{
			buffer = FileCryptor::Decrypt(buffer);
		}

//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using var br = new BinaryReader(new MemoryStream(buffer));
		{
			MemoryStream tempVar(buffer);
			auto br = BinaryReader(&tempVar);;
        
			auto terrainMapping = br.ReadStruct<TerrainMapping>();
        
			return terrainMapping;
		}
	}
}
