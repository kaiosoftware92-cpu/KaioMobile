#pragma once

namespace Client::Main::Models
{
	enum class HorizontalAlign
	{
		Left = 0,
		Center = 1,
		Right = 2
	};

	enum class VerticalAlign
	{
		Top = 0,
		Center = 1,
		Bottom = 2
	};

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [Flags] public enum ControlAlign
	enum class ControlAlign
	{
		None = 0,
		Top = 1 << 0,
		Bottom = 1 << 1,
		Left = 1 << 2,
		Right = 1 << 3,
		HorizontalCenter = 1 << 4,
		VerticalCenter = 1 << 5
	};
}
