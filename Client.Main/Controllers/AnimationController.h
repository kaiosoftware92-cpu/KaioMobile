#pragma once

#include <vector>
#include <functional>
#include <optional>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Data::BMD { class BMDTextureAction; }

using namespace Client::Main::Models;
using namespace Client::Main::Objects;
using namespace Client::Main::Objects::Player;

namespace Client::Main::Controllers
{
	enum class AnimationType
	{
		Idle,
		Walk,
		Attack,
		Skill,
		Emote,
		Death,
		Rest,
		Sit,
		Appear
	};

	class AnimationController final
	{
	private:
		WalkerObject *const _owner;

	private:
		enum class AnimationTimerMode
		{
			None,
			OneShotBackup,
			DeathHold
		};

	private:
		std::optional<unsigned short> _currentOneShot;
		bool _oneShotEnded = false;
		bool _serverControlled = false;
//C# TO C++ CONVERTER TODO TASK: 'volatile' has a different meaning in C++:
//ORIGINAL LINE: private volatile bool _forceReturnToIdle;
		bool _forceReturnToIdle = false;
		std::optional<unsigned short> _returnActionOverride;
		std::function<void()> _onOneShotComplete;
		AnimationTimerMode _timerMode = AnimationTimerMode::None;
		float _timerRemaining = 0;
		unsigned short _timerAction = 0;

		static constexpr float DEATH_HOLD = 3.0f;
		static constexpr float BACKUP_MARGIN = 0.1f;

	public:
		AnimationController(WalkerObject *owner);

		bool getIsOneShotPlaying() const;

		void NotifyAnimationCompleted();

		bool TryGetActionDurationSeconds(unsigned short actionIndex, float &durationSeconds);

		bool PlayOneShot(unsigned short actionIndex, unsigned short returnActionIndex, std::function<void()> onCompleted = nullptr);

		void PlayAnimation(unsigned short idx, bool fromServer = false);

		void PlayAnimation(unsigned short idx);

		void Reset();

	private:
		void StartBackupTimer(unsigned short idx);

		/* ----------------------------------------------------------------- */
		/*  DEATH – max 3 s                                                  */
		/* ----------------------------------------------------------------- */
		void StartDeathTimer(unsigned short idx);

		/* ----------------------------------------------------------------- */
		/*  IDLE                                                   */
		/* ----------------------------------------------------------------- */
		void ReturnToIdle();

		bool TryGetDuration(unsigned short idx, float &duration);

	public:
		void Update(float deltaSeconds);

	private:
		void ArmTimer(AnimationTimerMode mode, unsigned short actionIdx, float duration);

		void ClearTimer();

		static bool IsReturnable(AnimationType t);

		bool AllowWhenDead(AnimationType t);

	public:
		AnimationType GetAnimationType(unsigned short actionIndex);

//C# TO C++ CONVERTER TODO TASK: 'switch expressions' are not converted by C# to C++ Converter:
//		private static AnimationType GetPlayerAnimationType(PlayerAction a) => a switch
//		{
//			PlayerAction.PlayerDie1 or PlayerAction.PlayerDie2 => AnimationType.Death,
//			PlayerAction.PlayerPoseMale1 or PlayerAction.PlayerPoseFemale1 => AnimationType.Rest,
//			PlayerAction.PlayerSit1 or PlayerAction.PlayerSitFemale1 => AnimationType.Sit,
//			PlayerAction.PlayerStopMale or PlayerAction.PlayerStopFemale or PlayerAction.PlayerStopSummoner or
//			PlayerAction.PlayerStopSword or PlayerAction.PlayerStopTwoHandSword or PlayerAction.PlayerStopTwoHandSwordTwo or
//			PlayerAction.PlayerStopSpear or PlayerAction.PlayerStopScythe or PlayerAction.PlayerStopBow or
//			PlayerAction.PlayerStopCrossbow or PlayerAction.PlayerStopWand or
//			PlayerAction.PlayerStopFly or PlayerAction.PlayerStopFlyCrossbow or
//			PlayerAction.PlayerStopRide or PlayerAction.PlayerStopRideWeapon or PlayerAction.PlayerStopRideHorse or
//			PlayerAction.PlayerDarklordStand or
//			PlayerAction.PlayerFenrirStand or PlayerAction.PlayerFenrirStandTwoSword or
//			PlayerAction.PlayerFenrirStandOneRight or PlayerAction.PlayerFenrirStandOneLeft or
//			PlayerAction.PlayerRageFenrirStand or PlayerAction.PlayerRageFenrirStandTwoSword or
//			PlayerAction.PlayerRageFenrirStandOneRight or PlayerAction.PlayerRageFenrirStandOneLeft or
//			PlayerAction.PlayerStopRagefighter or PlayerAction.PlayerIdle1Darkhorse or PlayerAction.PlayerIdle2Darkhorse
//																			   => AnimationType.Idle,
//
//			PlayerAction walkAction when walkAction >= PlayerAction.PlayerWalkMale && walkAction <= PlayerAction.PlayerWalkSwim
//																			   => AnimationType.Walk,
//			PlayerAction runAction when runAction >= PlayerAction.PlayerRun && runAction <= PlayerAction.PlayerRunSwim
//																			   => AnimationType.Walk,
//			PlayerAction.PlayerFly or PlayerAction.PlayerFlyCrossbow or
//			PlayerAction.PlayerRunRide or PlayerAction.PlayerRunRideWeapon or
//			PlayerAction.PlayerRunRideHorse or PlayerAction.PlayerDarklordWalk
//																			   => AnimationType.Walk,
//			PlayerAction fenrirRunAction when fenrirRunAction >= PlayerAction.PlayerFenrirRun && fenrirRunAction <= PlayerAction.PlayerFenrirRunOneLeftElf
//																			   => AnimationType.Walk,
//			PlayerAction fenrirWalkAction when fenrirWalkAction >= PlayerAction.PlayerFenrirWalk && fenrirWalkAction <= PlayerAction.PlayerFenrirWalkOneLeft
//																			   => AnimationType.Walk,
//			PlayerAction rageFenrirAction when rageFenrirAction >= PlayerAction.PlayerRageFenrirWalk && rageFenrirAction <= PlayerAction.PlayerRageFenrirRunOneLeft
//																			   => AnimationType.Walk,
//			PlayerAction.PlayerRageUniRun or PlayerAction.PlayerRageUniRunOneRight
//																			   => AnimationType.Walk,
//
//			PlayerAction.PlayerShock => AnimationType.Emote,
//			PlayerAction attackAction when attackAction >= PlayerAction.PlayerAttackFist && attackAction <= PlayerAction.PlayerAttackRideCrossbow
//																			   => AnimationType.Attack,
//			PlayerAction attackUpAction when attackUpAction >= PlayerAction.PlayerAttackBowUp && attackUpAction <= PlayerAction.PlayerAttackStun
//																			   => AnimationType.Attack,
//			PlayerAction.PlayerAttackTwoHandSwordTwo or
//			PlayerAction.PlayerAttackStrike or PlayerAction.PlayerAttackTeleport or
//			PlayerAction.PlayerAttackRideStrike or PlayerAction.PlayerAttackRideTeleport or
//			PlayerAction.PlayerAttackRideHorseSword or PlayerAction.PlayerAttackRideAttackFlash or
//			PlayerAction.PlayerAttackRideAttackMagic or PlayerAction.PlayerAttackDarkhorse or
//			PlayerAction.PlayerRageUniAttack or PlayerAction.PlayerRageUniAttackOneRight or
//			PlayerAction.PlayerRageFenrirAttackRight
//																			   => AnimationType.Attack,
//			PlayerAction fenrirAttackAction when fenrirAttackAction >= PlayerAction.PlayerFenrirAttack && fenrirAttackAction <= PlayerAction.PlayerFenrirAttackBow
//																			   => AnimationType.Attack,
//
//			PlayerAction.PlayerSkillHell or PlayerAction.PlayerSkillHellBegin or
//			PlayerAction.PlayerSkillHellStart or PlayerAction.PlayerAttackDeathstab => AnimationType.Skill,
//
//			PlayerAction action when action.ToString().Contains("Skill", StringComparison.Ordinal)
//				=> AnimationType.Skill,
//
//			PlayerAction.PlayerGreeting1 or PlayerAction.PlayerGoodbye1 or
//			PlayerAction.PlayerClap1 or PlayerAction.PlayerCheer1 or
//			PlayerAction.PlayerSee1 or PlayerAction.PlayerSeeFemale1 or
//			PlayerAction.PlayerWin1 or PlayerAction.PlayerWinFemale1 or
//			PlayerAction.PlayerSmile1 or PlayerAction.PlayerSmileFemale1 => AnimationType.Emote,
//			_ => AnimationType.Idle
//		};

//C# TO C++ CONVERTER TODO TASK: 'switch expressions' are not converted by C# to C++ Converter:
//		private static AnimationType GetMonsterAnimationType(MonsterActionType a) => a switch
//		{
//			MonsterActionType.Die => AnimationType.Death,
//			MonsterActionType.Stop1 or MonsterActionType.Stop2
//														=> AnimationType.Idle,
//			MonsterActionType.Walk or MonsterActionType.Run
//														=> AnimationType.Walk,
//			MonsterActionType.Attack1 or MonsterActionType.Attack2
//														=> AnimationType.Attack,
//			MonsterActionType.Shock => AnimationType.Emote,
//			MonsterActionType.Appear => AnimationType.Appear,
//			_ => AnimationType.Idle
//		};

	private:
		float CalcDuration(Client::Data::BMD::BMDTextureAction *act);

	public:
		~AnimationController();
	};

	class WalkerExt final
	{
	public:
		static bool IsAlive(WalkerObject *w);

		static unsigned short GetIdleAction(PlayerObject *p);
	};
}
