#pragma once

#include <vector>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Data::BMD { class BMDTexCoord; }

namespace Client::Data::BMD
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [StructLayout(LayoutKind.Sequential, Pack = 4)] public struct BMDTriangle
	class BMDTriangle
	{
	public:
		unsigned char Polygon = 0;

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [MarshalAs(UnmanagedType.ByValArray, SizeConst = 4)] public short[] VertexIndex;
		std::vector<short> VertexIndex;

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [MarshalAs(UnmanagedType.ByValArray, SizeConst = 4)] public short[] NormalIndex;
		std::vector<short> NormalIndex;

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [MarshalAs(UnmanagedType.ByValArray, SizeConst = 4)] public short[] TexCoordIndex;
		std::vector<short> TexCoordIndex;

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [MarshalAs(UnmanagedType.ByValArray, SizeConst = 4)] public BMDTexCoord[] LightMapCoord;
		std::vector<BMDTexCoord> LightMapCoord;

		short LightMapIndexes = 0;
	};
}
