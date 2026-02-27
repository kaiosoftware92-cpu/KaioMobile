#pragma once

#include <unordered_map>
#include <cmath>
#include <functional>
#include <optional>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Scenes { class GameScene; }
namespace Client::Main::Core::Client { class SkillEntryState; }

using namespace Client::Data::ATT;
using namespace Client::Main::Controls;
using namespace Client::Main::Controls::UI::Game::Skills;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Objects;
using namespace Client::Main::Objects::Player;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Input;

namespace Client::Main::Scenes
{
	class GameSceneSkillController final
	{
	private:
		static constexpr unsigned short TeleportSkillId = 6;
		static constexpr unsigned short TwisterSkillId = 8;
		static constexpr unsigned short HellFireSkillId = 10;
		static constexpr unsigned short InfernoSkillId = 14;
		static constexpr unsigned short EvilSpiritSkillId = 9;

		GameScene *const _scene;
		SkillQuickSlot *const _skillQuickSlot;
		ILogger *const _logger;
		const std::function<bool(PlayerObject*)> _isDuelAttackTarget;

		Core::Client::SkillEntryState *_pendingSkill;
		unsigned short _pendingSkillTargetId = 0;
		Vector2 *_pendingSkillTargetLocation;
		bool _pendingSkillHasLocation = false;
		unsigned int _pendingSkillRange = 0;
		bool _pendingSkillIsArea = false;
		bool _pendingSkillTargetIsPlayer = false;
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly Dictionary<ushort, double> _nextSkillAllowedMs = new();
		std::unordered_map<unsigned short, double> _nextSkillAllowedMs = std::unordered_map<unsigned short, double>();
		unsigned char _nextAreaSkillAnimationCounter = 0;

	public:
		virtual ~GameSceneSkillController()
		{
			delete _scene;
			delete _skillQuickSlot;
			delete _logger;
			delete _pendingSkill;
			delete _pendingSkillTargetLocation;
		}

		GameSceneSkillController(GameScene *scene, SkillQuickSlot *skillQuickSlot, ILogger *logger, std::function<bool(PlayerObject*)> isDuelAttackTarget);

		void Update();

		void ClearPending();

		void HandleRightClickSkillUsage();

	private:
		WalkerObject *GetHoveredSkillTarget();

		bool IsMouseOverUi();

		static bool IsAreaSkill(unsigned short skillId);

		bool IsInSkillRange(Vector2 *targetLocation, unsigned int allowedRange);

		void QueueSkillCast(Core::Client::SkillEntryState *skill, WalkerObject *target, unsigned int allowedRange, bool isAreaSkill);

		void UpdatePendingSkill();

		void ClearPendingSkill();

		void MoveHeroTowardsTarget(Vector2 *targetLocation, bool force);

		bool UseSkillOnTarget(Core::Client::SkillEntryState *skill, MonsterObject *target);

		bool UseSkillOnPlayerTarget(Core::Client::SkillEntryState *skill, PlayerObject *target);

		bool UseAreaSkill(Core::Client::SkillEntryState *skill, unsigned short extraTargetId = 0, std::optional<Vector2*> &targetLocationOverride = std::nullopt);

		void QueueAreaSkillCast(Core::Client::SkillEntryState *skill, Vector2 *targetLocation, unsigned int allowedRange);

		bool TryBeginSkillCast(Core::Client::SkillEntryState *skill, PlayerObject *hero);

		bool TryConsumeSkillDelay(unsigned short skillId);

		static double GetNowMs();

		unsigned char NextAreaSkillAnimationCounter();
	};
}
