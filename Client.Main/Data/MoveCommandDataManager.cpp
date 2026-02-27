//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "MoveCommandDataManager.h"
#include "../Constants.h"

using namespace Client::Main::Models;

namespace Client::Main::Data
{

const std::vector<unsigned char> MoveCommandDataManager::MovereqXorKey = {0xFC, 0xCF, 0xAB};
MoveCommandDataManager *MoveCommandDataManager::_instance;

	MoveCommandDataManager *MoveCommandDataManager::getInstance()
	{
		return _instance = return (_instance != nullptr) ? _instance : new MoveCommandDataManager();
	}

	MoveCommandDataManager::MovereqRecord::MovereqRecord(int index, const std::wstring &main, const std::wstring &sub, int requiredLevel, int requiredMaxLevel, int requiredZen, int gate)
	{
		Index = index;
		Main = main;
		Sub = sub;
		RequiredLevel = requiredLevel;
		RequiredMaxLevel = requiredMaxLevel;
		RequiredZen = requiredZen;
		Gate = gate;
	}

	int MoveCommandDataManager::MovereqRecord::getIndex() const
	{
		return Index;
	}

	std::wstring MoveCommandDataManager::MovereqRecord::getMain() const
	{
		return Main;
	}

	std::wstring MoveCommandDataManager::MovereqRecord::getSub() const
	{
		return Sub;
	}

	int MoveCommandDataManager::MovereqRecord::getRequiredLevel() const
	{
		return RequiredLevel;
	}

	int MoveCommandDataManager::MovereqRecord::getRequiredMaxLevel() const
	{
		return RequiredMaxLevel;
	}

	int MoveCommandDataManager::MovereqRecord::getRequiredZen() const
	{
		return RequiredZen;
	}

	int MoveCommandDataManager::MovereqRecord::getGate() const
	{
		return Gate;
	}

	MoveCommandDataManager::MoveCommandDataManager()
	{
		LoadData();
	}

	void MoveCommandDataManager::LoadData()
	{
		if (!TryLoadFromMovereq(_moveCommands))
		{
			_moveCommands = BuildMoveCommandInfos(DefaultMovereqRecords);
		}

		_moveCommands = _moveCommands.OrderBy([&] (std::any m)
		{
			m::RequiredLevel;
		})->ThenBy([&] (std::any m)
		{
			m::DisplayName;
		})->ToList();
	}

	std::vector<MoveCommandInfo> MoveCommandDataManager::GetMoveCommandDataList()
	{
		return _moveCommands.ToList();
	}

	bool MoveCommandDataManager::TryLoadFromMovereq(std::vector<MoveCommandInfo> &moveCommands)
	{
		moveCommands = std::vector<MoveCommandInfo>();

		try
		{
			auto movereqPath = FileSystem::combine(Constants::DataPath, L"Local", L"movereq.bmd");
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using var fileStream = new FileStream(movereqPath, FileMode.Open, FileAccess.Read);
			{
				auto fileStream = FileStream(movereqPath, FileMode::Open, FileAccess::Read);;
				auto records = LoadMovereqRecords(fileStream);
				moveCommands = BuildMoveCommandInfos(records);
				return moveCommands.size() > 0;
			}
		}
		catch (...)
		{
			moveCommands = std::vector<MoveCommandInfo>();
			return false;
		}
	}

	std::vector<MovereqRecord> MoveCommandDataManager::LoadMovereqRecords(System::IO::Stream *stream)
	{
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using var reader = new BinaryReader(stream, Encoding.UTF8, leaveOpen: false);
		{
			auto reader = BinaryReader(stream, Encoding::UTF8, leaveOpen: false);;
			auto count = reader.ReadInt32();
			auto records = std::vector<MovereqRecord>(std::max(0, count));
        
			for (auto i = 0; i < count; i++)
			{
				auto buffer = reader.ReadBytes(MovereqRecordSize);
				if (buffer.size() != MovereqRecordSize)
				{
					break;
				}
        
				ApplyMovereqXor(buffer);
        
				auto index = BitConverter::ToInt32(buffer, 0);
				auto main = ReadMovereqString(buffer, 4, 32);
				auto sub = ReadMovereqString(buffer, 36, 32);
				auto requiredLevel = BitConverter::ToInt32(buffer, 68);
				auto requiredMaxLevel = BitConverter::ToInt32(buffer, 72);
				auto requiredZen = BitConverter::ToInt32(buffer, 76);
				auto gate = BitConverter::ToInt32(buffer, 80);
        
				records.push_back(MovereqRecord(index, main, sub, requiredLevel, requiredMaxLevel, requiredZen, gate));
			}
        
			return records;
		}
	}

	std::vector<MoveCommandInfo> MoveCommandDataManager::BuildMoveCommandInfos(std::vector<MovereqRecord> &records)
	{
		auto moveCommands = std::vector<MoveCommandInfo>();

		for (auto record : records)
		{
			if (StringHelper::isEmptyOrWhiteSpace(record.getMain()))
			{
				continue;
			}

			if (record.getMain().StartsWith(L"/move ", StringComparison::OrdinalIgnoreCase))
			{
				continue;
			}

			auto displayBase = StringHelper::isEmptyOrWhiteSpace(record.getSub()) ? record.getMain() : record.getSub();
			auto displayName = BuildDisplayName(displayBase);
			auto normalizedIndex = NormalizeWarpIndex(record);

			MoveCommandInfo tempVar = MoveCommandInfo();
			tempVar.Index = normalizedIndex;
			tempVar.ServerMapName = record.getMain();
			tempVar.DisplayName = displayName;
			tempVar.RequiredLevel = record.getRequiredLevel();
			tempVar.RequiredZen = record.getRequiredZen();
			tempVar.IsEventMap = IsEventMap(record.getIndex());
			moveCommands.push_back(tempVar);
		}

		return moveCommands;
	}

	void MoveCommandDataManager::ApplyMovereqXor(std::vector<unsigned char> &buffer)
	{
		for (auto i = 0; i < buffer.size(); i++)
		{
			buffer[i] ^= MovereqXorKey[i % MovereqXorKey.size()];
		}
	}

	std::wstring MoveCommandDataManager::ReadMovereqString(std::vector<unsigned char> &buffer, int offset, int length)
	{
		auto span = new ReadOnlySpan<unsigned char>(buffer, offset, length);
		auto end = span->find(static_cast<unsigned char>(0));
		if (end < 0)
		{
			end = length;
		}

		delete span;
		return Encoding::UTF8->GetString(buffer, offset, end);
	}

	std::wstring MoveCommandDataManager::BuildDisplayName(const std::wstring &rawName)
	{
		if (StringHelper::isEmptyOrWhiteSpace(rawName))
		{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
