//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "MonsterObject.h"
#include "../Core/Utilities/NpcInfoAttribute.h"
#include "Effects/BloodStainEffect.h"
#include "../Constants.h"

using namespace Client::Data::BMD;
using namespace Client::Main::Controllers;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects
{

	bool MonsterObject::getBlood() const
	{
		return Blood;
	}

	void MonsterObject::setBlood(bool value)
	{
		Blood = value;
	}

	unsigned short MonsterObject::getLastAttackTargetId() const
	{
		return LastAttackTargetId;
	}

	void MonsterObject::setLastAttackTargetId(unsigned short value)
	{
		LastAttackTargetId = value;
	}

	std::unordered_set<int> MonsterObject::getNoneBlendMeshes() const
	{
		return NoneBlendMeshes;
	}

	void MonsterObject::setNoneBlendMeshes(const std::unordered_set<int> &value)
	{
		NoneBlendMeshes = value;
	}

	std::wstring MonsterObject::getDisplayName() const
	{
		if (!_cachedDisplayName.empty())
		{
			return _cachedDisplayName;
		}

//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
		auto attr = static_cast<NpcInfoAttribute*>(GetType()->GetCustomAttributes(typeof(NpcInfoAttribute), inherit: false).FirstOrDefault());
		std::wstring tempVar = attr.getDisplayName();
		_cachedDisplayName = attr == nullptr ? L"" : (tempVar != nullptr) ? tempVar : WalkerObject::getDisplayName();
		return _cachedDisplayName;
	}

	MonsterObject::MonsterObject() : WalkerObject()
	{
		setInteractive(true);
		setAnimationSpeed(6.0f);
	}

	void MonsterObject::StartDeathFade(float duration)
	{
		if (_isFading)
		{
			return;
		}

		// Ensure the monster stops moving while the death animation plays
		StopMovement();
		setInteractive(false); // prevent dead monsters from blocking selection
		_isFading = true;
		_fadeDuration = std::max(1.5f, duration);
		_fadeTimer = 0.0f;
		_startZ = getPosition()->Z;

		if (getBlood() && getWorld() != nullptr)
		{
			auto stain = new Effects::BloodStainEffect();
			Vector3 tempVar(getPosition()->X, getPosition()->Y, getWorld()->getTerrain()->RequestTerrainHeight(getPosition()->X, getPosition()->Y) + Effects::BloodStainEffect::GroundOffset);
			stain->setPosition(&tempVar);
			getWorld()->getObjects()->Add(stain);
			_ = stain->Load();

//C# TO C++ CONVERTER TODO TASK: A 'delete stain' statement was not added since stain was passed to a method or constructor. Handle memory management manually.
		}
	}

	bool MonsterObject::getIsDead() const
	{
		return _isFading;
	}

	void MonsterObject::Update(GameTime *gameTime)
	{
		bool wasMoving = getIsMoving();

		// Apply fading BEFORE base.Update so buffers/shaders see updated alpha/color this frame
		if (_isFading)
		{
			setRenderShadow(false);
			// Also disable shadows for all equipment (weapons, shields, etc.)
			for (auto child : getChildren())
			{
				ModelObject *modelChild = dynamic_cast<ModelObject*>(child);
				if (modelChild != nullptr)
				{
					modelChild->setRenderShadow(false);
				}
			}
			_fadeTimer += static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);
			float p = MathHelper::Clamp(_fadeTimer / _fadeDuration, 0.0f, 1.0f);

			// Smooth fade (ease-out)
			float alpha = 1.0f - p * p; // quadratic ease-out
			setAlpha(MathHelper::Clamp(alpha, 0.0f, 1.0f));

			// Also darken body color for shader paths that ignore alpha
			unsigned char shade = static_cast<unsigned char>(255 * getAlpha());
			Color tempVar(shade, shade, shade, static_cast<unsigned char>(255));
			setColor(&tempVar);
			InvalidateBuffers();

			// Compute terrain height to sink under ground reliably
			float groundZ = getWorld() == nullptr ? nullptr : ((getWorld()->getTerrain() == nullptr ? nullptr : getWorld()->getTerrain()->RequestTerrainHeight(getPosition()->X, getPosition()->Y)) != nullptr) ? (getWorld()->getTerrain() == nullptr ? nullptr : getWorld()->getTerrain()->RequestTerrainHeight(getPosition()->X, getPosition()->Y)) : _startZ;
			float targetZ = groundZ - SinkBelowGround;

			// Start sinking after a short delay for better readability
			constexpr float sinkStart = 0.3f; // start sinking after 30% of fade time
			float sinkP = p <= sinkStart ? 0.0f : (p - sinkStart) / (1.0f - sinkStart);
			// Ease-in sink for natural fall
			float sinkEase = sinkP * sinkP;
			float newZ = MathHelper::Lerp(_startZ, targetZ, sinkEase);
			Vector3 tempVar2(getPosition()->X, getPosition()->Y, newZ);
			setPosition(&tempVar2);

			if (p >= 1.0f)
			{
				_isFading = false;
				getWorld() == nullptr ? nullptr : getWorld()->RemoveObject(this);
				delete this;
				return;
			}
		}

		WalkerObject::Update(gameTime);


		// If the monster just stopped moving
		if (wasMoving && !getIsMoving() && !getIsOneShotPlaying())
		{
			// Transition to idle animation if appropriate
			if (getCurrentAction() == static_cast<int>(MonsterActionType::Walk) || getCurrentAction() == static_cast<int>(MonsterActionType::Run))
			{
				PlayAction(static_cast<unsigned char>(MonsterActionType::Stop1));
			}

			// Play idle sound once
			if (getCurrentAction() == static_cast<int>(MonsterActionType::Stop1) && _lastActionForIdleSound != getCurrentAction())
			{
				OnIdle();
				_lastActionForIdleSound = getCurrentAction();
			}
		}
		// If the monster just started moving
		else if (!wasMoving && getIsMoving())
		{
			OnStartWalk();
			_lastActionForIdleSound = -1;
		}
		// If still moving, reset idle sound flag
		else if (getIsMoving())
		{
			_lastActionForIdleSound = -1;
		}
		// If idle and sound not yet played
		else
		{
			if (!getIsOneShotPlaying() && getCurrentAction() == static_cast<int>(MonsterActionType::Stop1) && _lastActionForIdleSound != getCurrentAction())
			{
				OnIdle();
				_lastActionForIdleSound = getCurrentAction();
			}
		}
	}

	void MonsterObject::DrawAfter(GameTime *gameTime)
	{
		WalkerObject::DrawAfter(gameTime);
		DrawNameplate();
	}

	void MonsterObject::DrawHoverName()
	{
		// Monster nameplates are drawn persistently; skip hover-only name rendering.
	}

	void MonsterObject::OnIdle()
	{
		// Base does nothing; override to play idle sound.
	}

	void MonsterObject::OnStartWalk()
	{
		// Base does nothing; override to play walk sound.
	}

	void MonsterObject::OnPerformAttack(int attackType)
	{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
