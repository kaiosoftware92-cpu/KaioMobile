#pragma once

#include <string>

namespace Client::Data::LANG
{
	//TODO: needs work
	class Skill
	{
	public:
		int Id = 0;
		std::wstring Name;

		int Level = 0;
		int Damage = 0;
		int ManaCost = 0;
		int AGCost = 0;
		int Distance = 0;
		int Delay = 0;
		int ReqEne = 0;
		int ReqStr = 0;
		int ReqDex = 0;
		int ReqVit = 0;
		int ReqCmd = 0;
		int ElementalType = 0; //according to mulgd src this is elemental type, but has only values either 0 or 6
		int UseType = 0;
		int Value1 = 0;
		int BaseSkill = 0;
		int ReqKillCount = 0;
		int Status1 = 0;
		int Status2 = 0;
		int Status3 = 0;
		int DW = 0;
		int DK = 0;
		int FE = 0;
		int MG = 0;
		int DL = 0;
		int SU = 0;
		int RF = 0;
		int GL = 0;
		int RW = 0;
		int SL = 0;
		int GC = 0;
		int KM = 0;
		int LM = 0;
		int IK = 0;
		int AL = 0; //alchemist

		int Value2 = 0;
		int Value3 = 0;
		int Value4 = 0;
		int Value5 = 0;
		int Value39 = 0;
		int Value40 = 0;
		int Value41 = 0;
		int Value42 = 0;
		int Value43 = 0;
		int Value44 = 0;
		int BuffIcon = 0;
		int Animation = 0;
		int Value47 = 0;
		int Value48 = 0;
		int Value49 = 0;
		int Value50 = 0;
		int Value51 = 0;
		int ScalingStat = 0;
		int ScalingStatValue = 0;
		int ScalingStat2 = 0;
		int ScalingStat2Value = 0;
		int ImprintDMG = 0;
		int Value57 = 0;
		int Value58 = 0;
	};
}
