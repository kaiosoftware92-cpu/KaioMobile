#pragma once

#include <string>
#include "stringhelper.h"

namespace Client::Data::BMD
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [StructLayout(LayoutKind.Sequential, Pack = 4)] public struct BMDTexCoord
	class BMDTexCoord
	{
	public:
		float U = 0;
		float V = 0;

		std::wstring ToString();
	};
}
