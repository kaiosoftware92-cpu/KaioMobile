//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "MapDatabase.h"

namespace Client::Main::Core::Utilities
{

std::unordered_map<unsigned short, std::wstring> MapDatabase::MapNames = InitializeMapData();

	std::unordered_map<unsigned short, std::wstring> MapDatabase::InitializeMapData()
	{
		// Based on the provided map initializer names and common map IDs
		return std::unordered_map<unsigned short, std::wstring>
		{
			{0, L"Lorencia"},
			{1, L"Dungeon"},
			{2, L"Devias"},
			{3, L"Noria"},
			{4, L"Lost Tower"},
			{5, L"Exile"},
			{6, L"Arena"},
			{7, L"Atlans"},
			{8, L"Tarkan"},
			{9, L"Devil Square"},
			{10, L"Icarus"},
			{11, L"Blood Castle 1"},
			{12, L"Blood Castle 2"},
			{13, L"Blood Castle 3"},
			{14, L"Blood Castle 4"},
			{15, L"Blood Castle 5"},
			{16, L"Blood Castle 6"},
			{17, L"Blood Castle 7"},
			{18, L"Chaos Castle 1"},
			{19, L"Chaos Castle 2"},
			{20, L"Chaos Castle 3"},
			{21, L"Chaos Castle 4"},
			{22, L"Chaos Castle 5"},
			{23, L"Chaos Castle 6"},
			{24, L"Kalima 1"},
			{25, L"Kalima 2"},
			{26, L"Kalima 3"},
			{27, L"Kalima 4"},
			{28, L"Kalima 5"},
			{29, L"Kalima 6"},
			{30, L"Valley of Loren"},
			{31, L"Land of Trial"},
			{32, L"Devil Square"},
			{33, L"Aida"},
			{34, L"Crywolf"},
			{36, L"Kalima 7"},
			{37, L"Kantru1"},
			{38, L"Kantru2"},
			{39, L"Kantru3"},
			{40, L"Silent"},
			{41, L"T42"},
			{42, L"T43"},
			{45, L"Illusion Temple"},
			{46, L"Illusion Temple 2"},
			{47, L"Illusion Temple 3"},
			{48, L"Illusion Temple 4"},
			{49, L"Illusion Temple 5"},
			{50, L"Elbeland 2"},
			{51, L"Elbeland"},
			{52, L"Blood Castle"},
			{53, L"Chaos Castle 7"},
			{56, L"(null)"},
			{57, L"Raklion"},
			{58, L"Buhwajang"},
			{62, L"Santa"},
			{63, L"Vulcanus"},
			{64, L"Terrain64"},
			{65, L"65_Doppelganger1"},
			{66, L"66_Doppelganger2"},
			{67, L"67_Doppelganger3"},
			{68, L"68_Doppelganger4"},
			{69, L"69_ImperialGuardian1"},
			{70, L"70_ImperialGuardian2"},
			{71, L"71_ImperialGuardian3"},
			{72, L"72_ImperialGuardian4"},
			{79, L"Loren Market"},
			{80, L"80_Karutan1"},
			{81, L"81_Karutan2"},
			{82, L"82_Doppelganger_Renewal"},
			{91, L"91_Acheron"},
			{92, L"91_Acheron"},
			{95, L"95_Debenter"},
			{96, L"96_Debenter_ArcaBattle"},
			{97, L"97_ChaosCastleSurvival"},
			{98, L"98_IllussionTempleLeague"},
			{99, L"99_IllussionTempleLeague2"},
			{100, L"100_UrkMontain"},
			{102, L"102_TormentedSquare"},
			{110, L"110_Nars"},
			{112, L"112_Ferea"},
			{113, L"113_NixieLake"},
			{114, L"114_Terrain115"},
			{115, L"115_Terrain116"},
			{116, L"DeepDugeon1"},
			{117, L"DeepDugeon2"},
			{118, L"DeepDugeon3"},
			{119, L"DeepDugeon4"},
			{120, L"DeepDugeon5"},
			{121, L"PlaceOfQualification"},
			{122, L"SwampOfDarkness"},
			{123, L"KuberaMine1"},
			{124, L"KuberaMine1"},
			{125, L"KuberaMine1"},
			{126, L"KuberaMine1"},
			{127, L"KuberaMine1"},

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
