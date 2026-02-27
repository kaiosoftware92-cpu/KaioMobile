#include "CWSReader.h"
#include "CameraWalkScript.h"
#include "WayPoint.h"

namespace Client::Data::CWS
{

	CameraWalkScript *CWSReader::Read(std::vector<unsigned char> &buffer)
	{
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using var br = new BinaryReader(new MemoryStream(buffer));
		{
			MemoryStream tempVar(buffer);
			auto br = BinaryReader(&tempVar);;
        
			auto sign = br.ReadUInt32();
        
			if (sign != 0x00535743)
			{
				throw FileLoadException(StringHelper::formatSimple(L"Invalid file type. Expected magic number {0}, Received: {1}.", MagicNumber, sign));
			}
        
			auto size = br.ReadInt32();
        
			auto wps = br.ReadStructArray<WayPoint>(size);
        
			CameraWalkScript *tempVar2 = new CameraWalkScript();
			tempVar2->setWayPoints(wps);

//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar2' statement was not added since tempVar2 was used in a 'return' or 'throw' statement.
			return tempVar2;
		}
	}
}
