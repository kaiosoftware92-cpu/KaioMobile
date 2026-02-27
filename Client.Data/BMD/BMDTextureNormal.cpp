#include "BMDTextureNormal.h"

namespace Client::Data::BMD
{

	std::wstring BMDTextureNormal::ToString()
	{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to 'ToString':
		return StringHelper::formatSimple(L"Node: {0}, Normal: {1}, BindVertex: {2}", Node, Normal.ToString(), BindVertex);
	}
}
