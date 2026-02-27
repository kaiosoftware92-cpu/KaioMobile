#include "LightningSkillEffect.h"
#include "../../WorldObject.h"
#include "SkillEffectContext.h"
#include "../ScrollOfLightningEffect.h"

using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Objects::Player;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Effects::Skills
{

//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: public WorldObject? CreateEffect(SkillEffectContext context)
	WorldObject *LightningSkillEffect::CreateEffect(SkillEffectContext context)
	{
		if (context.getCaster() == nullptr || context.getWorld() == nullptr)
		{
			return nullptr;
		}

		auto caster = context.getCaster();
		auto world = context.getWorld();
		unsigned short targetId = context.getTargetId();

		// Capture caster's hand position at spawn time (locked source)
		Vector3 *lockedSource;
		PlayerObject *player = dynamic_cast<PlayerObject*>(caster);
		Matrix handMatrix;
		if (player != nullptr && player->TryGetHandWorldMatrix(false, handMatrix))
		{
			lockedSource = handMatrix::Translation;
		}
		else
		{
			lockedSource = caster->getWorldPosition()->Translation + Vector3::UnitZ * 80.0f;
		}

		// Source provider returns locked position
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//		Vector3 SourceProvider()
	//			{
	//				return lockedSource;
	//			}

		// Target provider follows the target (or falls back to caster position)
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//		Vector3 TargetProvider()
	//			{
	//				if (targetId != 0 && world.TryGetWalkerById(targetId, out var target))
	//					return target.WorldPosition.Translation + Vector3.UnitZ * 80f;
	//
	//				return caster.WorldPosition.Translation + Vector3.UnitZ * 80f;
	//			}

		// Note: Don't call Load() here - caller adds to world first, then loads
		return new ScrollOfLightningEffect(SourceProvider, TargetProvider);
	}
}
