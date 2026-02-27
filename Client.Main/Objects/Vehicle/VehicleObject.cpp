//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "VehicleObject.h"
#include "VehicleDatabase.h"
#include "VehicleDefinition.h"

using namespace Client::Main::Content;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

short VehicleObject::getItemIndex() const
{
	return itemIndex;
}

void VehicleObject::setItemIndex(short value)
{
	if (itemIndex == value)
	{
		return;
	}
	itemIndex = value;
	_ = OnChangeIndex();
}

float VehicleObject::getRiderHeightOffset() const
{
	return RiderHeightOffset;
}

void VehicleObject::setRiderHeightOffset(float value)
{
	RiderHeightOffset = value;
}

float VehicleObject::getAnimationSpeedMultiplier() const
{
	return AnimationSpeedMultiplier;
}

void VehicleObject::setAnimationSpeedMultiplier(float value)
{
	AnimationSpeedMultiplier = value;
}

VehicleObject::VehicleObject()
{
	RenderShadow = true;
	IsTransparent = true;
	AffectedByTransparency = true;
	BlendState = BlendState::AlphaBlend;
	BlendMesh = -1;
	BlendMeshState = BlendState::Additive;
	Alpha = 1.0f;
	LinkParentAnimation = false;
	AnimationSpeed = 25.0f;
}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task OnChangeIndex()
Task *VehicleObject::OnChangeIndex()
{
	if (getItemIndex() < 0)
	{
		Model = nullptr;
		setRiderHeightOffset(0.0f);
		setAnimationSpeedMultiplier(1.0f);
		idleAnimationSpeedMultiplier = 1.0f;
		runAnimationSpeedMultiplier = 1.0f;
		skillAnimationSpeedMultiplier = 1.0f;
		idleActionIndex = DefaultAnimationIdle;
		runActionIndex = DefaultAnimationRun;
		skillActionIndex = DefaultAnimationSkill;
		actionPlaySpeedOverrides = std::unordered_map<int, float>();
		return;
	}
	VehicleDefinition *riderDefinition = VehicleDatabase::GetVehicleDefinition(itemIndex);
	if (riderDefinition == nullptr)
	{
		return;
	}

	// Store configuration from definition
	setRiderHeightOffset(riderDefinition->getRiderHeightOffset());
	setAnimationSpeedMultiplier(riderDefinition->getAnimationSpeedMultiplier());
	AnimationSpeed = riderDefinition->getAnimationSpeed();
	idleAnimationSpeedMultiplier = riderDefinition->getIdleAnimationSpeedMultiplier();
	runAnimationSpeedMultiplier = riderDefinition->getRunAnimationSpeedMultiplier();
	skillAnimationSpeedMultiplier = riderDefinition->getSkillAnimationSpeedMultiplier();
	idleActionIndex = riderDefinition->getIdleActionIndex();
	runActionIndex = riderDefinition->getRunActionIndex();
	skillActionIndex = riderDefinition->getSkillActionIndex();
	actionPlaySpeedOverrides = riderDefinition->getActionPlaySpeedOverrides();

	std::wstring modelPath = riderDefinition->getTexturePath();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
	Model = await BMDLoader::getInstance()->Prepare(FileSystem::combine(L"Skill", modelPath));

	if (Model == nullptr)
	{
		Status = GameControlStatus::Error;
	}
	else
	{
		if (Status == GameControlStatus::Error)
		{
			Status = GameControlStatus::Ready;
		}

		// Apply animation speed multiplier to all actions
		ApplyAnimationSpeedMultiplier();

		// For vehicles with root motion in their animations, lock positions to prevent drifting
		if (VehiclesWithRootMotion->Contains(itemIndex))
		{
			ApplyPositionLockToAnimations();
		}
	}
}

void VehicleObject::ApplyAnimationSpeedMultiplier()
{
	if (Model == nullptr ? nullptr : Model->Actions == nullptr)
	{
		return;
	}

	if (!actionPlaySpeedOverrides.empty() && actionPlaySpeedOverrides.size() > 0)
	{
		for (auto kvp : actionPlaySpeedOverrides)
		{
			int index = kvp.Key;
			if (index < 0 || index >= Model->Actions->Length)
			{
				continue;
			}

			auto action = Model->Actions[index];
			if (action == nullptr)
			{
				continue;
			}

			action->PlaySpeed = kvp.Value;
		}
		return;
	}

	bool hasCustomMultiplier = getAnimationSpeedMultiplier() != 1.0f || idleAnimationSpeedMultiplier != 1.0f || runAnimationSpeedMultiplier != 1.0f || skillAnimationSpeedMultiplier != 1.0f;
	if (!hasCustomMultiplier)
	{
		return;
	}

	for (int i = 0; i < Model->Actions->Length; i++)
	{
		auto action = Model->Actions[i];
		if (action == nullptr)
		{
			continue;
		}

		float multiplier = getAnimationSpeedMultiplier();
		if (i == idleActionIndex)
		{
			multiplier *= idleAnimationSpeedMultiplier;
		}
		else if (i == runActionIndex)
		{
			multiplier *= runAnimationSpeedMultiplier;
		}
		else if (i == skillActionIndex)
		{
			multiplier *= skillAnimationSpeedMultiplier;
		}

		if (multiplier != 1.0f)
		{
			action->PlaySpeed *= multiplier;
		}
	}
}

void VehicleObject::ApplyPositionLockToAnimations()
{
	if (Model == nullptr ? nullptr : Model->Actions == nullptr)
	{
		return;
	}

	for (auto action : Model->Actions)
	{
		if (action != nullptr && !action->LockPositions)
		{
			action->LockPositions = true;
		}
	}
}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
