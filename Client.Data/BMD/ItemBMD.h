#pragma once

#include <string>
#include <vector>

namespace Client::Data::BMD
{
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [StructLayout(LayoutKind.Sequential, Pack = 1, CharSet = CharSet.Ansi)] public struct ItemBMD
	class ItemBMD
	{
	public:
		int ItemIndex = 0;
		unsigned short ItemSubGroup = 0;
		unsigned short ItemSubIndex = 0;
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [MarshalAs(UnmanagedType.ByValTStr, SizeConst = 260)] public string szModelFolder;
		std::wstring szModelFolder;
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [MarshalAs(UnmanagedType.ByValTStr, SizeConst = 260)] public string szModelName;
		std::wstring szModelName;
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [MarshalAs(UnmanagedType.ByValArray, SizeConst = 64)] public byte[] szItemName;
		std::vector<unsigned char> szItemName;
		unsigned char KindA = 0;
		unsigned char KindB = 0;
		unsigned char Type = 0;
		unsigned char TwoHands = 0;
		unsigned short DropLevel = 0;
		unsigned short Slot = 0;
		unsigned short SkillIndex = 0;
		unsigned char Width = 0;
		unsigned char Height = 0;
		unsigned short DamageMin = 0;
		unsigned short DamageMax = 0;
		unsigned short DefenseRate = 0;
		//public byte GAP_1;
		unsigned short Defense = 0;
		unsigned short MagicResistance = 0;
		unsigned char AttackSpeed = 0;
		unsigned char WalkSpeed = 0;
		unsigned char Durability = 0;
		unsigned char MagicDur = 0;
		unsigned short GAP_2 = 0;
		int MagicPower = 0;
		int CombatPower = 0;
		unsigned short ReqStr = 0;
		unsigned short ReqDex = 0;
		unsigned short ReqEne = 0;
		unsigned short ReqVit = 0;
		unsigned short ReqCmd = 0;
		unsigned short ReqLvl = 0;
		int ItemValue = 0;
		int Money = 0;
		unsigned char SetAttr = 0;
		unsigned char DW = 0;
		unsigned char DK = 0;
		unsigned char FE = 0;
		unsigned char MG = 0;
		unsigned char DL = 0;
		unsigned char SU = 0;
		unsigned char RF = 0;
		unsigned char GL = 0;
		unsigned char RW = 0;
		unsigned char SL = 0;
		unsigned char GC = 0;
		unsigned char KM = 0;
		unsigned char LM = 0;
		unsigned char IK = 0;
		unsigned char AL = 0; //alchemist
		unsigned char Resist_0 = 0;
		unsigned char Resist_1 = 0;
		unsigned char Resist_2 = 0;
		unsigned char Resist_3 = 0;
		unsigned char Resist_4 = 0;
		unsigned char Resist_5 = 0;
		unsigned char Resist_6 = 0;
		unsigned char Dump = 0;
		unsigned char Transaction = 0;
		unsigned char PersonalStore = 0;
		unsigned char Warehouse = 0;
		unsigned char SellNpc = 0;
		unsigned char Expensive = 0;
		unsigned char Repair = 0;
		unsigned char Overlap = 0;
		unsigned char PcFlag = 0;
		unsigned char MuunFlag = 0;
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [MarshalAs(UnmanagedType.ByValArray, SizeConst = 19)] public byte[] leftover;
		std::vector<unsigned char> leftover;
	};
}
