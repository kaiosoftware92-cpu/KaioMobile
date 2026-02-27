#pragma once

#include <string>

namespace Client::Main::Models
{
	class MoveCommandInfo
	{
	public:
		int Index = 0;
		std::wstring ServerMapName;
		std::wstring DisplayName;
		int RequiredLevel = 0;
		int RequiredZen = 0;
		bool CanMove = false;
		bool IsSelected = false;
		bool IsStrifeMap = false;
		bool IsEventMap = false;
	};
}
