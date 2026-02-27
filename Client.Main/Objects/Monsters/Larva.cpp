#include "Larva.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{

	Larva::Larva()
	{
		setRenderShadow(true);
		setScale(0.6f); // Set according to C++ Setting_Monster
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *Larva::Load()
	{
		// Model Loading Type: 6 -> File Number: 6 + 1 = 7
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster07.bmd")));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();

		// Specific PlaySpeed adjustment from C++
		if (getModel() == nullptr ? nullptr :!getModel()->getActions().empty())
		{
			constexpr int MONSTER_ACTION_WALK = static_cast<int>(MonsterActionType::Walk);
			if (MONSTER_ACTION_WALK < getModel()->getActions().size() && getModel()->getActions()[MONSTER_ACTION_WALK] != nullptr)
			{
				getModel()->getActions()[MONSTER_ACTION_WALK]->PlaySpeed = 0.6f;
			}
		}
	}

	void Larva::OnIdle()
	{
		MonsterObject::OnIdle();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mLarva1.wav", getPosition(), listenerPosition); // Index 0 -> Sound 30
	}

	void Larva::OnPerformAttack(int attackType)
	{
		MonsterObject::OnPerformAttack(attackType);
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mLarva1.wav", getPosition(), listenerPosition); // Index 2 -> Sound 30
	}

	void Larva::OnDeathAnimationStart()
	{
		MonsterObject::OnDeathAnimationStart();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mLarva2.wav", getPosition(), listenerPosition); // Index 4 -> Sound 31
	}
}
