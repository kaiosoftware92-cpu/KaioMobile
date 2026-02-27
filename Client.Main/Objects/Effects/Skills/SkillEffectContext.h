#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects { class WalkerObject; }

using namespace Client::Main::Controls;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Effects::Skills
{
	/// <summary>
	/// Context data passed to skill visual effects when spawning.
	/// </summary>
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to the C# readonly struct:
//ORIGINAL LINE: public readonly struct SkillEffectContext
	class SkillEffectContext
	{
		/// <summary>
		/// The caster (player/monster) who used the skill.
		/// </summary>
	public:
		{
		WalkerObject *getCaster() const;
