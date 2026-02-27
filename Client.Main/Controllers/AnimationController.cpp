//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "AnimationController.h"
#include "../MuGame.h"
#include "../../Client.Data/BMD/BMDTextureAction.h"

using namespace Client::Main::Models;
using namespace Client::Main::Objects;
using namespace Client::Main::Objects::Player;

namespace Client::Main::Controllers
{

	AnimationController::AnimationController(WalkerObject *owner) : _owner(owner)
	{
	}

	bool AnimationController::getIsOneShotPlaying() const
	{
		return _currentOneShot && !_oneShotEnded && !_forceReturnToIdle;
	}

	void AnimationController::NotifyAnimationCompleted()
	{
		if (_oneShotEnded || !_currentOneShot)
		{
			return;
		}

		// Debug.WriteLine($"[AnimCtrl] notification received → {_currentOneShot}");

		_forceReturnToIdle = true;

		ReturnToIdle();
	}

	bool AnimationController::TryGetActionDurationSeconds(unsigned short actionIndex, float &durationSeconds)
	{
		return TryGetDuration(actionIndex, durationSeconds);
	}

	bool AnimationController::PlayOneShot(unsigned short actionIndex, unsigned short returnActionIndex, std::function<void()> onCompleted)
	{
		auto kind = GetAnimationType(actionIndex);

		if (_currentOneShot && GetAnimationType(_currentOneShot.value()) == AnimationType::Death && kind != AnimationType::Death)
		{
			return false;
		}

		if (!AllowWhenDead(kind))
		{
			return false;
		}

		ClearTimer();
		_oneShotEnded = false;
		_forceReturnToIdle = false;

		_serverControlled = false;
		_currentOneShot = std::make_optional(actionIndex);
		_returnActionOverride = std::make_optional(returnActionIndex);
		_onOneShotComplete = onCompleted;

		_owner->setCurrentAction(actionIndex);
		_owner->InvalidateBuffers();

		float real;
		if (TryGetDuration(actionIndex, real))
		{
			ArmTimer(AnimationTimerMode::OneShotBackup, actionIndex, real + BACKUP_MARGIN);
		}
		else
		{
			ArmTimer(AnimationTimerMode::OneShotBackup, actionIndex, 0.5f);
		}
		return true;
	}

	void AnimationController::PlayAnimation(unsigned short idx, bool fromServer)
	{
		auto kind = GetAnimationType(idx);

		if (_currentOneShot && GetAnimationType(_currentOneShot.value()) == AnimationType::Death && kind != AnimationType::Death)
		{
			return;
		}

		if (!AllowWhenDead(kind))
		{
			return;
		}

		ClearTimer();
		_oneShotEnded = false;
		_forceReturnToIdle = false;

		_serverControlled = fromServer;
		_owner->setCurrentAction(idx);
		_owner->InvalidateBuffers();

		if (IsReturnable(kind))
		{
			_currentOneShot = std::make_optional(idx);
			StartBackupTimer(idx);
		}
		else if (kind == AnimationType::Death)
		{
			_currentOneShot = std::make_optional(idx);
			StartDeathTimer(idx);
		}
		else
		{
			_currentOneShot = std::nullopt;
		}
	}

	void AnimationController::PlayAnimation(unsigned short idx)
	{
		PlayAnimation(idx, false);
	}

	void AnimationController::Reset()
	{
		// Cancel any running timers
		ClearTimer();

		// Reset all state variables
		_oneShotEnded = false;
		_forceReturnToIdle = false;
		_currentOneShot = std::nullopt;
		_serverControlled = false;
		_returnActionOverride = std::nullopt;
		_onOneShotComplete = nullptr;

		// Force return to idle animation
		if (_owner->getStatus() != GameControlStatus::Disposed)
		{
	//C# TO C++ CONVERTER TODO TASK: 'switch expressions' are not converted by C# to C++ Converter:
	//				ushort idle = _owner switch
	//				{
	//					PlayerObject p => p.GetCorrectIdleAction(),
	//					_ => (ushort)MonsterActionType.Stop1
	//				};

			_owner->setCurrentAction(idle);
			_owner->InvalidateBuffers();
		}
	}

	void AnimationController::StartBackupTimer(unsigned short idx)
	{
		float real;
		if (!TryGetDuration(idx, real))
		{
			return;
		}
		float wait = real + BACKUP_MARGIN;

		ArmTimer(AnimationTimerMode::OneShotBackup, idx, wait);
	}

	void AnimationController::StartDeathTimer(unsigned short idx)
	{
		float anim;
		if (!TryGetDuration(idx, anim))
		{
			anim = 0;
		}
		float hold = std::min(anim + DEATH_HOLD, DEATH_HOLD);

		ArmTimer(AnimationTimerMode::DeathHold, idx, hold);
	}

	void AnimationController::ReturnToIdle()
	{
		// Debug.WriteLine($"[AnimCtrl] ReturnToIdle called");

		_oneShotEnded = true;
		_forceReturnToIdle = true;

		// Anuluj wszelkie timery
		ClearTimer();

		if (_owner->getStatus() == GameControlStatus::Disposed)
		{
			return;
		}
		if (GetAnimationType(static_cast<unsigned short>(_owner->getCurrentAction())) == AnimationType::Death && !_owner->IsAlive())
		{
			return;
		}

		unsigned short idle;
		if (_returnActionOverride)
		{
			idle = _returnActionOverride.value();
		}
		else
		{
	//C# TO C++ CONVERTER TODO TASK: 'switch expressions' are not converted by C# to C++ Converter:
	//				idle = _owner switch
	//				{
	//					PlayerObject p => p.GetCorrectIdleAction(),
	//					_ => (ushort)MonsterActionType.Stop1
	//				};
		}

		// Debug.WriteLine($"[AnimCtrl] Setting idle action: {_owner.CurrentAction} → {idle}");
		_owner->setCurrentAction(idle);
		_owner->InvalidateBuffers();

		_currentOneShot = std::nullopt;
		_serverControlled = false;

		auto cb = _onOneShotComplete;
		_onOneShotComplete = nullptr;
		_returnActionOverride = std::nullopt;
		cb == nullptr ? nullptr : cb->Invoke();
	}


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
