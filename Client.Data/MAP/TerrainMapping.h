#pragma once

#include <vector>

namespace Client::Data::MAP
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [StructLayout(LayoutKind.Sequential, Pack = 4)] public struct TerrainMapping
	class TerrainMapping
	{
	public:
		unsigned char Version = 0;
		unsigned char MapNumber = 0;
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [MarshalAs(UnmanagedType.ByValArray, SizeConst = Constants.TERRAIN_SIZE * Constants.TERRAIN_SIZE)] public byte[] Layer1;
		std::vector<unsigned char> Layer1;
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [MarshalAs(UnmanagedType.ByValArray, SizeConst = Constants.TERRAIN_SIZE * Constants.TERRAIN_SIZE)] public byte[] Layer2;
		std::vector<unsigned char> Layer2;
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [MarshalAs(UnmanagedType.ByValArray, SizeConst = Constants.TERRAIN_SIZE * Constants.TERRAIN_SIZE)] public byte[] Alpha;
		std::vector<unsigned char> Alpha;
	};
}
