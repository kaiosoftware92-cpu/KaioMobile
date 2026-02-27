#include "OBJReader.h"
#include "OBJ.h"
#include "../FileCryptor.h"

namespace Client::Data::OBJS
{

	OBJ *OBJReader::Read(std::vector<unsigned char> &buffer)
	{
		try
		{
			buffer = FileCryptor::Decrypt(buffer);

//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using var memoryStream = new MemoryStream(buffer);
			{
				auto memoryStream = MemoryStream(buffer);;
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using var br = new BinaryReader(memoryStream);
				{
					auto br = BinaryReader(memoryStream);;
    
					auto version = br.ReadByte();
					auto mapNumber = br.ReadByte();
					auto count = br.ReadInt16();
    
	//C# TO C++ CONVERTER TODO TASK: 'switch expressions' are not converted by C# to C++ Converter:
	//				IMapObject[] objects = version switch
	//				{
	//					0 => br.ReadStructArray<MapObjectV0>(count).Cast<IMapObject>().ToArray(),
	//					1 => br.ReadStructArray<MapObjectV1>(count).Cast<IMapObject>().ToArray(),
	//					2 => br.ReadStructArray<MapObjectV2>(count).Cast<IMapObject>().ToArray(),
	//					3 => br.ReadStructArray<MapObjectV3>(count).Cast<IMapObject>().ToArray(),
	//					4 => br.ReadStructArray<MapObjectV4>(count).Cast<IMapObject>().ToArray(),
	//					5 => br.ReadStructArray<MapObjectV5>(count).Cast<IMapObject>().ToArray(),
	//					_ => throw new NotImplementedException($"Version {version} not implemented"),
	//				};
    
					OBJ *tempVar = new OBJ();
					tempVar->setVersion(version);
					tempVar->setMapNumber(mapNumber);
					tempVar->setObjects(objects);

//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar' statement was not added since tempVar was used in a 'return' or 'throw' statement.
					return tempVar;
				}
			}
		}
		catch (const std::runtime_error &ex)
		{
			throw InvalidOperationException("Failed to read OBJ data.", ex);
		}
	}
}
