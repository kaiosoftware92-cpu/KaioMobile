#pragma once

#include <vector>

using namespace Client::Main::Objects;

namespace Client::Main::Controllers
{
	class EffectsController(WorldObject owner)
	{
	private:
		WorldObject *Owner = owner;
		std::vector<WorldObject*> ActiveEffects = [];

	public:
		WorldObject *getOwner() const;

		std::vector<WorldObject*> getActiveEffects() const;
	};
}
