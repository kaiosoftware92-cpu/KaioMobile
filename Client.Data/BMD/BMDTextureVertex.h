#pragma once

#include <string>
#include "stringhelper.h"

namespace Client::Data::BMD
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [StructLayout(LayoutKind.Sequential, Pack = 4)] public struct BMDTextureVertex
	class BMDTextureVertex
	{
	public:
		short Node = 0;
		Vector3 Position;

		std::wstring ToString();
	};
}
