#pragma once

#include <unordered_map>
#include <vector>
#include "tangible_filesystem.h"

using namespace Client::Data::BMD;
using namespace Client::Main::Models;

namespace Client::Main::Data
{
	class GateTeleport
	{
	private:
		unsigned short Index = 0;
		BMDGate Source;
		BMDGate Target;

	public:
		unsigned short getIndex() const;
		void setIndex(unsigned short value);
		BMDGate getSource() const;
		void setSource(BMDGate value);
		BMDGate getTarget() const;
		void setTarget(BMDGate value);
	};
	class GateDataManager
	{
	private:
		static GateDataManager *_instance;
	public:
		static GateDataManager *getInstance();

	private:
		std::vector<BMDGate> _gates;

		std::unordered_map<unsigned char, std::vector<BMDGate>> _gatesByMap = [];

	public:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public async Task LoadData()
		Task *LoadData();

		GateTeleport *GetTeleport(unsigned char mapId, unsigned char x, unsigned char y);
	};
}
