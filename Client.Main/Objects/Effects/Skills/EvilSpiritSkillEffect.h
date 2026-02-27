#pragma once

#include "ISkillVisualEffect.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects { class WorldObject; }
namespace Client::Main::Objects::Effects::Skills { class SkillEffectContext; }
namespace Client::Main::Objects { class WalkerObject; }

#nullable enable
using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Effects::Skills
{
	/// <summary>
	/// Factory for Evil Spirit skill visual effect (Skill ID 9).
	/// Creates spirit bolts that move in 4 directions (90° intervals) with trailing effects.
	/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [SkillVisualEffect(9)] public sealed class EvilSpiritSkillEffect : ISkillVisualEffect
	class EvilSpiritSkillEffect final : public ISkillVisualEffect
	{
	public:
//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: public WorldObject? CreateEffect(SkillEffectContext context)
		WorldObject *CreateEffect(SkillEffectContext context) override;

	private:
//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: private static WalkerObject? FindTargetById(WalkableWorldControl world, ushort targetId)
		static WalkerObject *FindTargetById(WalkableWorldControl *world, unsigned short targetId);
	};
}
