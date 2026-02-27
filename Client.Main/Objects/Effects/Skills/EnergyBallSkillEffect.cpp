#include "EnergyBallSkillEffect.h"
#include "../../WorldObject.h"
#include "SkillEffectContext.h"
#include "../ScrollOfEnergyBallEffect.h"

using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Objects::Player;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Effects::Skills
{

//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: public WorldObject? CreateEffect(SkillEffectContext context)
	WorldObject *EnergyBallSkillEffect::CreateEffect(SkillEffectContext context)
	{
		if (context.getCaster() == nullptr || context.getWorld() == nullptr)
		{
			return nullptr;
		}

		auto caster = context.getCaster();
		auto world = context.getWorld();
		unsigned short targetId = context.getTargetId();

		Vector3 *startPosition;
		PlayerObject *player = dynamic_cast<PlayerObject*>(caster);
		Matrix handMatrix;
		if (player != nullptr && player->TryGetHandWorldMatrix(false, handMatrix))
		{
			startPosition = handMatrix::Translation + new Vector3(0.0f, 0.0f, 20.0f);
		}
		else
		{
			startPosition = caster->getWorldPosition()->Translation + Vector3::UnitZ * 80.0f;
		}

		Vector3 *targetPosition;
		std::any target;
		if (targetId != 0 && world->TryGetWalkerById(targetId, target))
		{
			targetPosition = target::WorldPosition::Translation + Vector3::UnitZ * 80.0f;
		}
		else
		{
			targetPosition = caster->getWorldPosition()->Translation + Vector3::UnitZ * 80.0f;
		}

		return new ScrollOfEnergyBallEffect(startPosition, targetPosition);
	}
}
