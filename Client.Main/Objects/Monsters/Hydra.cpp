#include "Hydra.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{

	Hydra::Hydra()
	{
		setRenderShadow(true);
		setScale(1.0f); // Set according to C++ Setting_Monster
		setBlendMeshLight(0.0f);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *Hydra::Load()
	{
		// Model Loading Type: 37 -> File Number: 37 + 1 = 38
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster38.bmd")));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();

		// Specific PlaySpeed adjustments from C++ Setting_Monster
		if (getModel() == nullptr ? nullptr :!getModel()->getActions().empty())
		{
			// C++: PlaySpeed *= 0.4f for actions Stop1 to Die (except Die itself) if Type == 37
			// Apply if needed based on action indices

			constexpr int ATTACK1_INDEX = static_cast<int>(MonsterActionType::Attack1);
			constexpr int ATTACK2_INDEX = static_cast<int>(MonsterActionType::Attack2);
			constexpr int DIE_INDEX = static_cast<int>(MonsterActionType::Die);

			if (ATTACK1_INDEX < getModel()->getActions().size() && getModel()->getActions()[ATTACK1_INDEX] != nullptr)
			{
				getModel()->getActions()[ATTACK1_INDEX]->PlaySpeed = 0.15f;
			}
			if (ATTACK2_INDEX < getModel()->getActions().size() && getModel()->getActions()[ATTACK2_INDEX] != nullptr)
			{
				getModel()->getActions()[ATTACK2_INDEX]->PlaySpeed = 0.15f;
			}
			if (DIE_INDEX < getModel()->getActions().size() && getModel()->getActions()[DIE_INDEX] != nullptr)
			{
				getModel()->getActions()[DIE_INDEX]->PlaySpeed = 0.2f;
			}

			SetActionSpeed(MonsterActionType::Attack1, 0.15f);
			SetActionSpeed(MonsterActionType::Attack2, 0.15f);
			SetActionSpeed(MonsterActionType::Die, 0.2f);
			SetActionSpeed(MonsterActionType::Stop1, 0.25f * 0.4f);
			SetActionSpeed(MonsterActionType::Walk, 0.34f * 0.4f);
			SetActionSpeed(MonsterActionType::Shock, 0.5f * 0.4f);
		}
	}

	void Hydra::OnIdle()
	{
		MonsterObject::OnIdle();
		_isAttacking = false;
		setHiddenMesh(5); // Hide mesh 5 when not attacking
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mHydra1.wav", getPosition(), listenerPosition); // Index 0 -> Sound 141
	}

	void Hydra::OnPerformAttack(int attackType)
	{
		MonsterObject::OnPerformAttack(attackType);
		_isAttacking = true;
		setHiddenMesh(-1); // Show all meshes during attack
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mHydraAttack1.wav", getPosition(), listenerPosition); // Index 2 -> Sound 142
	}

	bool Hydra::IsBlendMesh(int mesh)
	{
		// Mesh 5 visible only during attacks
		if (mesh == 5)
		{
			return _isAttacking;
		}

		return MonsterObject::IsBlendMesh(mesh);
	}

	void Hydra::OnDeathAnimationStart()
	{
		MonsterObject::OnDeathAnimationStart();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mHydra1.wav", getPosition(), listenerPosition); // Index 4 -> Sound 141
	}
}
