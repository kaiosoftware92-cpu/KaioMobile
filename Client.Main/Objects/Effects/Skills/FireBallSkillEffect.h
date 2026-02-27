#pragma once

#include "ISkillVisualEffect.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects { class WorldObject; }
namespace Client::Main::Objects::Effects::Skills { class SkillEffectContext; }

#nullable enable
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Objects::Player;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Effects::Skills
{
	/// <summary>
	/// Factory for Fire Ball skill visual effect (Skill ID 4 - Scroll of Fire Ball).
	/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [SkillVisualEffect(4)] public sealed class FireBallSkillEffect : ISkillVisualEffect
	class FireBallSkillEffect final : public ISkillVisualEffect
	{
	public:
//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: public WorldObject? CreateEffect(SkillEffectContext context)
		WorldObject *CreateEffect(SkillEffectContext context) override;
	};
}
