#pragma once

#include <unordered_map>
#include <unordered_set>
#include <vector>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects::Effects { class ElfBuffMistEmitter; }
namespace Client::Main::Objects::Effects { class ElfBuffOrbitingLight; }
namespace Client::Main::Objects { class WorldObject; }

using namespace Client::Main;
using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Scenes;
using namespace Client::Main::Objects;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Effects
{
	/// <summary>
	/// Manages hand-attached mist emitters and orbiting light trails for the Elf Soldier NPC buff.
	/// </summary>
	class ElfBuffEffectManager
	{
	private:
		static ElfBuffEffectManager *Instance;

	public:
		static ElfBuffEffectManager *getInstance();
		static void setInstance(ElfBuffEffectManager *value);

	private:
		class BuffVisualSet final
		{
		public:
			ElfBuffMistEmitter *getLeft() const;

		void HandleBuff(unsigned char effectId, unsigned short playerId, bool isActive);

	private:
		void Attach(unsigned short playerId);

	public:
		void EnsureBuffsForPlayer(unsigned short playerId);

	private:
		void Detach(unsigned short playerId);

		ElfBuffMistEmitter *CreateEmitter(PlayerObject *target, int boneIndex, Vector3 *offset);

		std::vector<ElfBuffOrbitingLight*> CreateOrbits(PlayerObject *target);

		static void RemoveObject(WorldObject *obj);

		static bool IsAlive(WorldObject *obj);

		static bool AreAlive(std::vector<ElfBuffOrbitingLight*> &orbits);
		};
