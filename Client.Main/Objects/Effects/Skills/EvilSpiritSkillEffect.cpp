#include "EvilSpiritSkillEffect.h"
#include "../../WorldObject.h"
#include "SkillEffectContext.h"
#include "../../WalkerObject.h"
#include "../ScrollOfEvilSpiritEffect.h"

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Effects::Skills
{

//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: public WorldObject? CreateEffect(SkillEffectContext context)
	WorldObject *EvilSpiritSkillEffect::CreateEffect(SkillEffectContext context)
	{
		if (context.getCaster() == nullptr || context.getWorld() == nullptr)
		{
			return nullptr;
		}

		// Calculate target angle from caster to target position
		float targetAngle = 0.0f;
		Vector3 *casterPos = context.getCaster()->getWorldPosition()->Translation;

		if (context.getTargetPosition())
		{
			Vector3 *targetPos = context.getTargetPosition().value();
			Vector2 *direction = new Vector2(targetPos->X - casterPos->X, targetPos->Y - casterPos->Y);

			if (direction->LengthSquared() > 0.01f)
			{
				targetAngle = MathHelper::ToDegrees(MathF::Atan2(direction->Y, direction->X));
			}

			delete direction;
		}
		else if (context.getTargetId() != 0)
		{
			// Try to find the target walker by ID
//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: WalkerObject? target = FindTargetById(context.World, context.TargetId);
			WalkerObject *target = FindTargetById(context.getWorld(), context.getTargetId());
			if (target != nullptr)
			{
				Vector3 *targetPos = target->getWorldPosition()->Translation;
				Vector2 *direction = new Vector2(targetPos->X - casterPos->X, targetPos->Y - casterPos->Y);

				if (direction->LengthSquared() > 0.01f)
				{
					targetAngle = MathHelper::ToDegrees(MathF::Atan2(direction->Y, direction->X));
				}

				delete direction;
			}
		}
		else
		{
			// Use caster's facing direction if no target
			targetAngle = context.getCaster()->getAngle()->Z;
		}

		return new ScrollOfEvilSpiritEffect(context.getCaster(), targetAngle);
	}

//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: private static WalkerObject? FindTargetById(WalkableWorldControl world, ushort targetId)
	WalkerObject *EvilSpiritSkillEffect::FindTargetById(WalkableWorldControl *world, unsigned short targetId)
	{
		// Check monsters
		for (auto monster : *world->getMonsters())
		{
			if (monster == nullptr ? nullptr : monster->getNetworkId() == targetId)
			{
				return monster;
			}
		}

		// Check players
		for (auto player : *world->getPlayers())
		{
			if (player == nullptr ? nullptr : player->NetworkId == targetId)
			{
				return player;
			}
		}

		return nullptr;
	}
}
