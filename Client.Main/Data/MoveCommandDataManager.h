#pragma once

#include <string>
#include <vector>
#include <cctype>
#include "stringhelper.h"
#include "stringbuilder.h"
#include "tangible_filesystem.h"

using namespace Client::Main::Models;

namespace Client::Main::Data
{
	class MoveCommandDataManager
	{
	private:
		static constexpr int MovereqRecordSize = 84;
		static const std::vector<unsigned char> MovereqXorKey;

		static MoveCommandDataManager *_instance;
	public:
		static MoveCommandDataManager *getInstance();

	private:
		std::vector<MoveCommandInfo> _moveCommands;

	private:
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to the C# readonly struct:
//ORIGINAL LINE: private readonly struct MovereqRecord
		class MovereqRecord
		{
		private:
			int Index = 0;
			std::wstring Main;
			std::wstring Sub;
			int RequiredLevel = 0;
			int RequiredMaxLevel = 0;
			int RequiredZen = 0;
			int Gate = 0;

		public:
			MovereqRecord(int index, const std::wstring &main, const std::wstring &sub, int requiredLevel, int requiredMaxLevel, int requiredZen, int gate);

			int getIndex() const;
			std::wstring getMain() const;
			std::wstring getSub() const;
			int getRequiredLevel() const;
			int getRequiredMaxLevel() const;
			int getRequiredZen() const;
			int getGate() const;

			MovereqRecord() = default;
		};

	private:
		MoveCommandDataManager();

		void LoadData();

	public:
		std::vector<MoveCommandInfo> GetMoveCommandDataList();

	private:
		static bool TryLoadFromMovereq(std::vector<MoveCommandInfo> &moveCommands);

		static std::vector<MovereqRecord> LoadMovereqRecords(System::IO::Stream *stream);

		static std::vector<MoveCommandInfo> BuildMoveCommandInfos(std::vector<MovereqRecord> &records);

		static void ApplyMovereqXor(std::vector<unsigned char> &buffer);

		static std::wstring ReadMovereqString(std::vector<unsigned char> &buffer, int offset, int length);

		static std::wstring BuildDisplayName(const std::wstring &rawName);

		static std::wstring InsertSpacesBeforeDigits(const std::wstring &value);

		static bool IsEventMap(int index);

		static int NormalizeWarpIndex(MovereqRecord record);

		static readonly std::vector<MovereqRecord> DefaultMovereqRecords = new()
		{
			MovereqRecord(1, L"Arena", L"Arena", 50, 400, 2000, 50), MovereqRecord(2, L"Lorencia", L"Lorencia", 1, 400, 2000, 17), MovereqRecord(3, L"Noria", L"Noria", 10, 400, 2000, 27), MovereqRecord(4, L"Devias", L"Devias", 20, 400, 2000, 22), MovereqRecord(5, L"Devias2", L"Devias2", 20, 400, 2500, 72), MovereqRecord(6, L"Devias3", L"Devias3", 20, 400, 3000, 73), MovereqRecord(7, L"Devias4", L"Devias4", 20, 400, 3500, 74), MovereqRecord(8, L"Dungeon", L"Dungeon", 30, 400, 3000, 2), MovereqRecord(9, L"Dungeon2", L"Dungeon2", 40, 400, 3500, 6), MovereqRecord(10, L"Dungeon3", L"Dungeon3", 50, 400, 4000, 10), MovereqRecord(11, L"Atlans", L"Atlans", 70, 220, 4000, 49), MovereqRecord(12, L"Atlans2", L"Atlans2", 80, 220, 4500, 75), MovereqRecord(13, L"Atlans3", L"Atlans3", 90, 220, 5000, 76), MovereqRecord(14, L"LostTower", L"LostTower", 50, 400, 5000, 42), MovereqRecord(15, L"LostTower2", L"LostTower2", 50, 400, 5500, 31), MovereqRecord(16, L"LostTower3", L"LostTower3", 50, 400, 6000, 33), MovereqRecord(17, L"LostTower4", L"LostTower4", 60, 400, 6500, 35), MovereqRecord(18, L"LostTower5", L"LostTower5", 60, 400, 7000, 37), MovereqRecord(19, L"LostTower6", L"LostTower6", 70, 400, 7500, 39), MovereqRecord(20, L"LostTower7", L"LostTower7", 70, 400, 8000, 41), MovereqRecord(21, L"Tarkan", L"Tarkan", 140, 400, 8000, 57), MovereqRecord(22, L"Tarkan2", L"Tarkan2", 140, 400, 8500, 77), MovereqRecord(23, L"Icarus", L"Icarus", 170, 400, 10000, 63), MovereqRecord(25, L"Aida1", L"Aida1", 150, 400, 8500, 119), MovereqRecord(26, L"Crywolf", L"Crywolf Fortress", 300, 400, 15000, 401), MovereqRecord(27, L"Aida2", L"Aida2", 150, 400, 8500, 140), MovereqRecord(28, L"KanturuRuins1", L"Kanturu_ruin1", 160, 400, 9000, 138), MovereqRecord(29, L"KanturuRuins2", L"Kanturu_ruin2", 160, 400, 9000, 141), MovereqRecord(30, L"KanturuRelics", L"Kanturu_Remain", 230, 400, 12000, 139), MovereqRecord(31, L"Elveland", L"Elbeland", 10, 400, 2000, 267), MovereqRecord(32, L"Elveland2", L"Elbeland2", 10, 400, 2500, 268), MovereqRecord(33, L"PeaceSwamp", L"Swamp_of_Calmness", 400, 400, 15000, 273), MovereqRecord(34, L"LaCleon", L"Raklion", 280, 400, 15000, 287), MovereqRecord(42, L"Vulcanus", L"Vulcanus", 30, 400, 15000, 294), MovereqRecord(43, L"Elveland3", L"Elbeland3", 10, 400, 3000, 269), MovereqRecord(44, L"LorenMarket", L"LorenMarket", 200, 400, 18000, 407), MovereqRecord(45, L"KanturuRuins3", L"Kanturu_ruin_island", 160, 400, 15000, 334), MovereqRecord(46, L"Karutan1", L"Karutan1", 170, 400, 13000, 335), MovereqRecord(47, L"Karutan2", L"Karutan2", 170, 400, 14000, 344), MovereqRecord(48, L"Raklion", L"LaCleon", 280, 400, 15000, 406), MovereqRecord(131, L"Barracks", L"Barracks of Balgass", 300, 400, 15000, 402), MovereqRecord(132, L"Land of Trials", L"Land_of_Trials", 300, 400, 10000, 405), MovereqRecord(133, L"Refuge", L"Balgass Refuge", 300, 400, 20000, 403), MovereqRecord(134, L"ForLosingZen Lorencia", L"Silent Map?", 1, 400, 20000000, 408), MovereqRecord(135, L"LaCleon2", L"LaCleon", 300, 400, 15000, 409), MovereqRecord(136, L"Kalima7", L"Kalima 7", 300, 400, 15000, 404),
		}
	};
}
