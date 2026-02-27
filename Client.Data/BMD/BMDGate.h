#pragma once

namespace Client::Data::BMD
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [StructLayout(LayoutKind.Sequential, Pack = 2)] public struct BMDGate
	class BMDGate
	{
	public:
		unsigned char Flag = 0;
		unsigned char Map = 0;
		unsigned char X1 = 0;
		unsigned char Y1 = 0;
		unsigned char X2 = 0;
		unsigned char Y2 = 0;
		unsigned short Target = 0;
		unsigned char Angle = 0;
		unsigned short Level = 0;
		unsigned short MaxLevel = 0;
	};
}
