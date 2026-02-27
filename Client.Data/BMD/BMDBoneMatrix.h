#pragma once

#include <vector>

namespace Client::Data::BMD
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [StructLayout(LayoutKind.Sequential, Pack = 4)] public struct BMDBoneMatrix
	class BMDBoneMatrix
	{
	public:
		std::vector<Vector3> Position;
		std::vector<Vector3> Rotation;
		std::vector<Quaternion> Quaternion;
	};
}
