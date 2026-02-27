#pragma once

#include <string>
#include <unordered_map>

private:
namespace *Client;

class VehicleDefinition
{
private:
	int Id = 0;
	std::wstring Name;
	std::wstring TexturePath;
	float AnimationSpeed = 25.0f;
	int IdleActionIndex = 0;
	int RunActionIndex = 2;
	int SkillActionIndex = 4;
	float RiderHeightOffset = 0.0f;
	float AnimationSpeedMultiplier = 1.0f;
	float IdleAnimationSpeedMultiplier = 1.0f;
	float RunAnimationSpeedMultiplier = 1.0f;
	float SkillAnimationSpeedMultiplier = 1.0f;
	std::unordered_map<int, float> ActionPlaySpeedOverrides;

public:
	int getId() const;
	void setId(int value);
	std::wstring getName() const;
	void setName(const std::wstring &value);
	std::wstring getTexturePath() const;
	void setTexturePath(const std::wstring &value);

	/// <summary>
	/// Base animation speed for this vehicle (multiplies action PlaySpeed).
	/// Default is 25f to match player/vehicle baseline.
	/// </summary>
	float getAnimationSpeed() const;
	void setAnimationSpeed(float value);

	/// <summary>
	/// Action indices for this vehicle model (as in SourceMain5.2 mount SetAction indices).
	/// </summary>
	int getIdleActionIndex() const;
	void setIdleActionIndex(int value);
	int getRunActionIndex() const;
	void setRunActionIndex(int value);
	int getSkillActionIndex() const;
	void setSkillActionIndex(int value);

	/// <summary>
	/// Vertical offset (Z-axis) applied to the rider when mounted on this vehicle.
	/// Positive values raise the rider, negative values lower them.
	/// Default is 0 (no offset).
	/// </summary>
	float getRiderHeightOffset() const;
	void setRiderHeightOffset(float value);

	/// <summary>
	/// Multiplier for the vehicle's animation speed.
	/// Values greater than 1.0 speed up the animation, less than 1.0 slow it down.
	/// Default is 1.0 (normal speed).
	/// </summary>
	float getAnimationSpeedMultiplier() const;
	void setAnimationSpeedMultiplier(float value);

	/// <summary>
	/// Per-action animation speed multipliers for idle/run/skill actions.
	/// These multiply AnimationSpeedMultiplier for the specific action index.
	/// </summary>
	float getIdleAnimationSpeedMultiplier() const;
	void setIdleAnimationSpeedMultiplier(float value);
	float getRunAnimationSpeedMultiplier() const;
	void setRunAnimationSpeedMultiplier(float value);
	float getSkillAnimationSpeedMultiplier() const;
	void setSkillAnimationSpeedMultiplier(float value);

	/// <summary>
	/// Absolute PlaySpeed overrides per action index (mirrors SourceMain5.2 mount "Velocity" values).
	/// When provided, overrides take precedence over multipliers.
	/// </summary>
	std::unordered_map<int, float> getActionPlaySpeedOverrides() const;
	void setActionPlaySpeedOverrides(const std::unordered_map<int, float> &value);
};
