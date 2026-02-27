#include "PhoenixOfDarkness.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{

	PhoenixOfDarkness::PhoenixOfDarkness()
	{
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *PhoenixOfDarkness::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster56.bmd")));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();

		// Specific PlaySpeed adjustment from C++ OpenMonsterModel
		if (getModel() == nullptr ? nullptr :!getModel()->getActions().empty())
		{
			constexpr int MONSTER_ACTION_DIE = static_cast<int>(MonsterActionType::Die);
			if (MONSTER_ACTION_DIE < getModel()->getActions().size() && getModel()->getActions()[MONSTER_ACTION_DIE] != nullptr)
			{
				getModel()->getActions()[MONSTER_ACTION_DIE]->PlaySpeed = 0.22f;
			}
		}
	}

	void PhoenixOfDarkness::OnIdle()
	{
		MonsterObject::OnIdle();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mPhoenix1.wav", getPosition(), listenerPosition); // Sound 183
	}

	void PhoenixOfDarkness::OnPerformAttack(int attackType)
	{
		MonsterObject::OnPerformAttack(attackType);
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mPhoenixAttack1.wav", getPosition(), listenerPosition); // Sound 185
	}
}
