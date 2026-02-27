#include "GateDataManager.h"
#include "../Constants.h"

using namespace Client::Data::BMD;
using namespace Client::Main::Models;

namespace Client::Main::Data
{

	unsigned short GateTeleport::getIndex() const
	{
		return Index;
	}

	void GateTeleport::setIndex(unsigned short value)
	{
		Index = value;
	}

	BMDGate GateTeleport::getSource() const
	{
		return Source;
	}

	void GateTeleport::setSource(BMDGate value)
	{
		Source = value;
	}

	BMDGate GateTeleport::getTarget() const
	{
		return Target;
	}

	void GateTeleport::setTarget(BMDGate value)
	{
		Target = value;
	}

GateDataManager *GateDataManager::_instance;

	GateDataManager *GateDataManager::getInstance()
	{
		return _instance = return (_instance != nullptr) ? _instance : new GateDataManager();
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task LoadData()
	Task *GateDataManager::LoadData()
	{
		auto reader = new BMDGateReader();
		auto gatesPath = FileSystem::combine(Constants::DataPath, L"Gate.bmd");
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		_gates = await reader->Load(gatesPath);

		// Group gates by map for faster access
		_gatesByMap = _gates.GroupBy([&] (std::any g)
		{
			g::Map;
		})->ToDictionary([&] (std::any g)
		{
			g::Key;
		}, [&] (std::any g)
		{
			g->ToArray();
		});

		delete reader;
	}

	GateTeleport *GateDataManager::GetTeleport(unsigned char mapId, unsigned char x, unsigned char y)
	{
		auto gatesInMap = _gatesByMap.GetValueOrDefault(mapId);

		auto sourceGate = gatesInMap->FirstOrDefault([&] (std::any g)
		{
			return g->Flag == 1 && x >= g::X1 && x <= g::X2 && y >= g::Y1 && y <= g::Y2;
		});

		if (sourceGate->Flag == 0)
		{
			return nullptr;
		}

		auto targetGate = _gates[sourceGate->Target];

		auto index = Array::IndexOf(_gates, sourceGate);

		GateTeleport *tempVar = new GateTeleport();
		tempVar->setIndex(static_cast<unsigned short>(index));
		tempVar->setSource(sourceGate);
		tempVar->setTarget(targetGate);

//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar' statement was not added since tempVar was used in a 'return' or 'throw' statement.
		return tempVar;
	}
}
