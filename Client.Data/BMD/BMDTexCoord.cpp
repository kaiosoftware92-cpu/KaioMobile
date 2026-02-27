#include "BMDTexCoord.h"

namespace Client::Data::BMD
{

	std::wstring BMDTexCoord::ToString()
	{
		return StringHelper::formatSimple(L"U: {0}, V: {1}", U, V);
	}
}
