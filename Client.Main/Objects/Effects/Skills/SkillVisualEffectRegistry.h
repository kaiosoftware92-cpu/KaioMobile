#pragma once

#include <unordered_map>
#include <vector>
#include <stdexcept>
#include <any>
#include <optional>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects::Effects::Skills { class ISkillVisualEffect; }
namespace Client::Main::Objects { class WorldObject; }
namespace Client::Main::Objects::Effects::Skills { class SkillEffectContext; }

#nullable enable
using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Extensions::Logging;

namespace Client::Main::Objects::Effects::Skills
{
	/// <summary>
	/// Registry for skill visual effects. Auto-discovers effect classes decorated with
	/// <see cref="SkillVisualEffectAttribute"/> at startup.
	/// </summary>
	class SkillVisualEffectRegistry final
	{
	private:
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private static readonly Dictionary<ushort, ISkillVisualEffect> _effects = new();
		static std::unordered_map<unsigned short, ISkillVisualEffect*> _effects;
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private static readonly System.Nullable<ILogger> _logger;
		static std::optional<ILogger*> _logger;
		static bool _initialized;

	private:
		class StaticConstructor
		{
		public:
			StaticConstructor();
		};

	private:
		static SkillVisualEffectRegistry::StaticConstructor staticConstructor;


		/// <summary>
		/// Initializes the registry by discovering all effect classes.
		/// Call this once during game startup.
		/// </summary>
	public:
		static void Initialize();

		/// <summary>
		/// Tries to spawn a visual effect for the given skill.
		/// </summary>
		/// <param name="skillId">The skill ID.</param>
		/// <param name="context">The effect context with caster, target, and world.</param>
		/// <param name="effect">The spawned effect, or null if no effect registered.</param>
		/// <returns>True if an effect was spawned, false otherwise.</returns>
//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: public static bool TrySpawn(ushort skillId, SkillEffectContext context, out WorldObject? effect)
		static bool TrySpawn(unsigned short skillId, SkillEffectContext context, WorldObject *&effect);

		/// <summary>
		/// Checks if a visual effect is registered for the given skill.
		/// </summary>
		static bool HasEffect(unsigned short skillId);

		/// <summary>
		/// Gets all registered skill IDs with visual effects.
		/// </summary>
		static std::vector<unsigned short> GetRegisteredSkillIds();

	private:
		static void DiscoverEffects();
	};
}
