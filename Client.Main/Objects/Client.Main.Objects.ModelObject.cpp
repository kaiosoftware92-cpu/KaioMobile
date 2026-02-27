//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "Client.Main.Objects.ModelObject.h"
#include "WalkerObject.h"
#include "MonsterObject.h"
#include "../Models/MonsterActionType.h"
#include "NPCObject.h"
#include "../MuGame.h"
#include "../Constants.h"
#include "DroppedItemObject.h"

using namespace Client::Data::BMD;
using namespace Client::Main::Content;
using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Objects::Wings;
using namespace Microsoft::Xna::Framework;
using namespace Client::Data::Texture;
using namespace Client::Main::Graphics;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Client::Main::Controllers;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Controls;

namespace Client::Main::Objects
{

ILoggerFactory *ModelObject::AppLoggerFactory;

	bool ModelObject::LocalAnimationState::Equals(LocalAnimationState other)
	{
		return ActionIndex == other.ActionIndex && Frame0 == other.Frame0 && Frame1 == other.Frame1 && MathF::Abs(InterpolationFactor - other.InterpolationFactor) < 0.001f;
	}

	bool ModelObject::LocalAnimationState::Equals(std::any obj)
	{
		LocalAnimationState other = dynamic_cast<LocalAnimationState>(obj);
		return other != nullptr && Equals(other);
	}

	int ModelObject::LocalAnimationState::GetHashCode()
	{
		return HashCode->Combine(ActionIndex, Frame0, Frame1, InterpolationFactor);
	}

	void ModelObject::Animation(GameTime *gameTime)
	{
		if (getLinkParentAnimation() || getModel() == nullptr ? nullptr : getModel()->getActions().empty() || getModel()->getActions().empty())
		{
			return;
		}

		int currentActionIndex = Math::Clamp(getCurrentAction(), 0, getModel()->getActions().size() - 1);
		auto action = getModel()->getActions()[currentActionIndex];
		if (action == nullptr)
		{
			return; // Skip animation if action is null
		}

		int totalFrames = std::max(action->getLockPositions() ? action->getNumAnimationKeys() - 1 : action->getNumAnimationKeys(), 1);
		float delta = static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);

		// Detect death action for walkers to clamp on second-to-last key
		bool isDeathAction = false;
		if (dynamic_cast<WalkerObject*>(this) != nullptr)
		{
			if (dynamic_cast<PlayerObject*>(this) != nullptr)
			{
				auto pa = static_cast<PlayerAction>(currentActionIndex);
				isDeathAction = pa == PlayerAction::PlayerDie1 || pa == PlayerAction::PlayerDie2;
			}
			else if (dynamic_cast<MonsterObject*>(this) != nullptr)
			{
				isDeathAction = currentActionIndex == static_cast<int>(Client::Main::Models::MonsterActionType::Die);
			}
			else if (dynamic_cast<NPCObject*>(this) != nullptr)
			{
				auto pa = static_cast<PlayerAction>(currentActionIndex);
				isDeathAction = pa == PlayerAction::PlayerDie1 || pa == PlayerAction::PlayerDie2;
			}
		}

		if (totalFrames == 1 && !getContinuousAnimation())
		{
			if (_priorActionIndex != currentActionIndex)
			{
				GenerateBoneMatrix(currentActionIndex, 0, 0, 0);
				_priorActionIndex = currentActionIndex;
				InvalidateBuffers(BUFFER_FLAG_ANIMATION);
			}
			setCurrentFrame(0);
			return;
		}

		if (_priorActionIndex != currentActionIndex)
		{
			_blendFromAction = _priorActionIndex;
			_blendFromTime = _animTime;
			_blendElapsed = 0.0f;
			_isBlending = true;
			_animTime = 0.0;

			// _blendFromBones is pre-allocated in LoadContent - no need to allocate here
		}

		_animTime += delta * (action->getPlaySpeed() == 0 ? 1.0f : action->getPlaySpeed()) * getAnimationSpeed();
		double framePos;

		if (isDeathAction || getHoldOnLastFrame())
		{
			int endIdx = std::max(0, totalFrames - 2);
			_animTime = std::min(_animTime, endIdx + 0.0001f);
			framePos = _animTime;
		}
		else
		{
			WalkerObject *walker = dynamic_cast<WalkerObject*>(this);
			if (walker != nullptr && walker->getIsOneShotPlaying())
			{
				int endIdx = std::max(0, totalFrames - 1);
				if (_animTime >= endIdx)
				{
					_animTime = endIdx;
					framePos = _animTime;
					walker->NotifyOneShotAnimationCompleted();
				}
				else
				{
					framePos = _animTime;
				}
			}
			else
			{
				framePos = _animTime % totalFrames;
			}
		}

		int f0 = static_cast<int>(framePos);
		int f1 = (f0 + 1) % totalFrames;
		float t = static_cast<float>(framePos - f0);
		setCurrentFrame(f0);

		GenerateBoneMatrix(currentActionIndex, f0, f1, t);

		if (_isBlending)
		{
			_blendElapsed += delta;
			float blendFactor = MathHelper::Clamp(_blendElapsed / _blendDuration, 0.0f, 1.0f);

			if (_blendFromAction >= 0 && !_blendFromBones.empty())
			{
				auto prevAction = getModel()->getActions()[_blendFromAction];
				_blendFromTime += delta * (prevAction->getPlaySpeed() == 0 ? 1.0f : prevAction->getPlaySpeed()) * getAnimationSpeed();
				int prevTotal = std::max(prevAction->getNumAnimationKeys(), 1);
				double pf = _blendFromTime % prevTotal;
				int pf0 = static_cast<int>(pf);
				int pf1 = (pf0 + 1) % prevTotal;
				float pt = static_cast<float>(pf - pf0);
				ComputeBoneMatrixTo(_blendFromAction, pf0, pf1, pt, _blendFromBones);

				// blending
				for (int i = 0; i < getBoneTransform().size(); i++)
				{
					Matrix::Lerp(_blendFromBones[i], getBoneTransform()[i], blendFactor, getBoneTransform()[i]);
				}
			}

			if (blendFactor >= 1.0f)
			{
				_isBlending = false;
				_blendFromAction = -1;
			}

			InvalidateBuffers(BUFFER_FLAG_ANIMATION);
		}

		_priorActionIndex = currentActionIndex;
	}

	void ModelObject::GenerateBoneMatrix(int actionIdx, int frame0, int frame1, float t)
	{
		auto bones = getModel() == nullptr ? std::vector<BMDTextureBone*>() : getModel()->getBones();

		if (bones.empty() || bones.empty())
		{
			// Reset animation cache for invalid models

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
