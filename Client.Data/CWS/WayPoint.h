#pragma once

namespace Client::Data::CWS
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [StructLayout(LayoutKind.Sequential, Pack = 4)] public struct WayPoint
	class WayPoint
	{
	public:
		int Index = 0;
		float CameraX = 0;
		float CameraY = 0;
		float CameraZ = 0;
		int Delay = 0;
		float CameraMoveAccel = 0;
		float CameraDistanceLevel = 0;
	};
}
