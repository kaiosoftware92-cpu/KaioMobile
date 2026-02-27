#include "Yeti.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{

	Yeti::Yeti()
	{
		setRenderShadow(true);
		setScale(1.1f); // Set according to C++ Setting_Monster
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *Yeti::Load()
	{
		// Model Loading Type: 12 -> File Number: 12 + 1 = 13
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster13.bmd")));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();

		// Specific PlaySpeed adjustment from C++ OpenMonsterModel
		if (getModel() == nullptr ? nullptr :!getModel()->getActions().empty())
		{
			constexpr int MONSTER_ACTION_WALK = static_cast<int>(MonsterActionType::Walk);
			if (MONSTER_ACTION_WALK < getModel()->getActions().size() && getModel()->getActions()[MONSTER_ACTION_WALK] != nullptr)
			{
				SetActionSpeed(MonsterActionType::Walk, 0.3f);
			}
		}
		// C++: Models[MODEL_YETI].BoneHead = 20; (Additional info)
	}

	void Yeti::OnIdle()
	{
		MonsterObject::OnIdle();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mYeti1.wav", getPosition(), listenerPosition); // Index 0 -> Sound 68
	}

	void Yeti::OnPerformAttack(int attackType)
	{
		MonsterObject::OnPerformAttack(attackType);
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mYetiAttack1.wav", getPosition(), listenerPosition); // Index 2 -> Sound 70
	}

	void Yeti::OnDeathAnimationStart()
	{
		MonsterObject::OnDeathAnimationStart();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mYetiDie.wav", getPosition(), listenerPosition); // Index 4 -> Sound 71
	}
}
