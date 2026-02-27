#pragma once

#include <string>
#include <unordered_map>
#include <unordered_set>
#include "tangible_filesystem.h"

using namespace Client::Main::Content;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

private:
namespace *Client;

class VehicleObject : public ModelObject
{
private:
	float RiderHeightOffset = 0.0f;
	float AnimationSpeedMultiplier = 1.0f;

	// Default vehicle animation indices (some vehicles override via VehicleDefinition)
public:
	static constexpr int DefaultAnimationIdle = 0;
	static constexpr int DefaultAnimationRun = 2;
	static constexpr int DefaultAnimationSkill = 4;

	// Vehicle IDs that have root motion in their run animation and need position locking
private:
	static readonly std::unordered_set<int> VehiclesWithRootMotion = new()
	{
		7, 8, 27, 28, 22, 23, 30, 31, // Rippen Ride
	}

	short itemIndex = -1;
public:
	short getItemIndex() const;
	void setItemIndex(short value);

	/// <summary>
	/// The vertical offset to apply to the rider when mounted on this vehicle.
	/// Retrieved from VehicleDefinition when the vehicle is loaded.
	/// </summary>
	float getRiderHeightOffset() const;
	void setRiderHeightOffset(float value);

	/// <summary>
	/// The animation speed multiplier for this vehicle.
	/// Retrieved from VehicleDefinition when the vehicle is loaded.
	/// </summary>
	float getAnimationSpeedMultiplier() const;
	void setAnimationSpeedMultiplier(float value);
private:
	float idleAnimationSpeedMultiplier = 1.0f;
	float runAnimationSpeedMultiplier = 1.0f;
	float skillAnimationSpeedMultiplier = 1.0f;
	int idleActionIndex = DefaultAnimationIdle;
	int runActionIndex = DefaultAnimationRun;
	int skillActionIndex = DefaultAnimationSkill;
	std::unordered_map<int, float> actionPlaySpeedOverrides;

public:
	VehicleObject();

private:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: private async Task OnChangeIndex()
	Task *OnChangeIndex();

	/// <summary>
	/// Applies the AnimationSpeedMultiplier to all animations for this vehicle.
	/// </summary>
	void ApplyAnimationSpeedMultiplier();

	/// <summary>
	/// Forces LockPositions on all animations for vehicles that have root motion baked in.
	/// This prevents the vehicle from drifting ahead during run animations.
	/// </summary>
	void ApplyPositionLockToAnimations();

public:
//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *Load() override;

	void Update(GameTime *gameTime) override;

	/// <summary>
	/// Sets the vehicle animation based on rider state.
	/// </summary>
	void SetRiderAnimation(bool isMoving, bool isUsingSkill = false);

	void Draw(GameTime *gameTime) override;

	void DrawAfter(GameTime *gameTime) override;
};
