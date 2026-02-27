#include "VehicleDefinition.h"

int VehicleDefinition::getId() const
{
	return Id;
}

void VehicleDefinition::setId(int value)
{
	Id = value;
}

std::wstring VehicleDefinition::getName() const
{
	return Name;
}

void VehicleDefinition::setName(const std::wstring &value)
{
	Name = value;
}

std::wstring VehicleDefinition::getTexturePath() const
{
	return TexturePath;
}

void VehicleDefinition::setTexturePath(const std::wstring &value)
{
	TexturePath = value;
}

float VehicleDefinition::getAnimationSpeed() const
{
	return AnimationSpeed;
}

void VehicleDefinition::setAnimationSpeed(float value)
{
	AnimationSpeed = value;
}

int VehicleDefinition::getIdleActionIndex() const
{
	return IdleActionIndex;
}

void VehicleDefinition::setIdleActionIndex(int value)
{
	IdleActionIndex = value;
}

int VehicleDefinition::getRunActionIndex() const
{
	return RunActionIndex;
}

void VehicleDefinition::setRunActionIndex(int value)
{
	RunActionIndex = value;
}

int VehicleDefinition::getSkillActionIndex() const
{
	return SkillActionIndex;
}

void VehicleDefinition::setSkillActionIndex(int value)
{
	SkillActionIndex = value;
}

float VehicleDefinition::getRiderHeightOffset() const
{
	return RiderHeightOffset;
}

void VehicleDefinition::setRiderHeightOffset(float value)
{
	RiderHeightOffset = value;
}

float VehicleDefinition::getAnimationSpeedMultiplier() const
{
	return AnimationSpeedMultiplier;
}

void VehicleDefinition::setAnimationSpeedMultiplier(float value)
{
	AnimationSpeedMultiplier = value;
}

float VehicleDefinition::getIdleAnimationSpeedMultiplier() const
{
	return IdleAnimationSpeedMultiplier;
}

void VehicleDefinition::setIdleAnimationSpeedMultiplier(float value)
{
	IdleAnimationSpeedMultiplier = value;
}

float VehicleDefinition::getRunAnimationSpeedMultiplier() const
{
	return RunAnimationSpeedMultiplier;
}

void VehicleDefinition::setRunAnimationSpeedMultiplier(float value)
{
	RunAnimationSpeedMultiplier = value;
}

float VehicleDefinition::getSkillAnimationSpeedMultiplier() const
{
	return SkillAnimationSpeedMultiplier;
}

void VehicleDefinition::setSkillAnimationSpeedMultiplier(float value)
{
	SkillAnimationSpeedMultiplier = value;
}

std::unordered_map<int, float> VehicleDefinition::getActionPlaySpeedOverrides() const
{
	return ActionPlaySpeedOverrides;
}

void VehicleDefinition::setActionPlaySpeedOverrides(const std::unordered_map<int, float> &value)
{
	ActionPlaySpeedOverrides = value;
}
