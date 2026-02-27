#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
class VehicleDefinition;

private:
namespace *Client;

class VehicleDatabase final
{
public:
	static IReadOnlyDictionary<int, VehicleDefinition*> *const VehicleList;

	static VehicleDefinition *GetVehicleDefinition(int index);
};
