#include "Vepar.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{

	Vepar::Vepar()
	{
		setRenderShadow(true);
		setScale(1.0f); // Set according to C++ Setting_Monster
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *Vepar::Load()
	{
		// Model Loading Type: 34 -> File Number: 34 + 1 = 35
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster35.bmd")));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();

		// Specific PlaySpeed adjustment from C++ Setting_Monster
		if (getModel() == nullptr ? nullptr :!getModel()->getActions().empty())
		{
			constexpr int ATTACK1_INDEX = static_cast<int>(MonsterActionType::Attack1);
			constexpr int ATTACK2_INDEX = static_cast<int>(MonsterActionType::Attack2);
			if (ATTACK1_INDEX < getModel()->getActions().size() && getModel()->getActions()[ATTACK1_INDEX] != nullptr)
			{
				getModel()->getActions()[ATTACK1_INDEX]->PlaySpeed = 0.5f;
			}
			if (ATTACK2_INDEX < getModel()->getActions().size() && getModel()->getActions()[ATTACK2_INDEX] != nullptr)
			{
				getModel()->getActions()[ATTACK2_INDEX]->PlaySpeed = 0.5f;
			}
		}
		// C++: b->BoneHead = 20;//인어
	}

	void Vepar::OnIdle()
	{
		MonsterObject::OnIdle();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mBepar1.wav", getPosition(), listenerPosition);
		// SoundController.Instance.PlayBufferWithAttenuation("Sound/mBepar2.wav", Position, listenerPosition);
	}

	void Vepar::OnPerformAttack(int attackType)
	{
		MonsterObject::OnPerformAttack(attackType);
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mGolemAttack1.wav", getPosition(), listenerPosition);
		// Index 3 -> Sound 104
	}

	void Vepar::OnDeathAnimationStart()
	{
		MonsterObject::OnDeathAnimationStart();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mBepar2.wav", getPosition(), listenerPosition); // Index 4 -> Sound 133
	}
}
