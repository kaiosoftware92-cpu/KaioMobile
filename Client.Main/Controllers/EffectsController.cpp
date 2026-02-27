#include "EffectsController.h"

using namespace Client::Main::Objects;

namespace Client::Main::Controllers
{

	WorldObject *EffectsController::getOwner() const
	{
		return Owner;
	}

	std::vector<WorldObject*> EffectsController::getActiveEffects() const
	{
		return ActiveEffects;
	}
}
