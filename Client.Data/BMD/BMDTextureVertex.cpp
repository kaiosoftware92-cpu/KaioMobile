#include "BMDTextureVertex.h"

namespace Client::Data::BMD
{

	std::wstring BMDTextureVertex::ToString()
	{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to 'ToString':
		return StringHelper::formatSimple(L"Node: {0}, Position: {1}", Node, Position.ToString());
	}
}
