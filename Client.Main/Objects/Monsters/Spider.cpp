#include "Spider.h"
#include "../../Controls/WalkableWorldControl.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{

	Spider::Spider()
	{
		setScale(0.4f);
		setRenderShadow(true);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *Spider::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster10.bmd")));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();

		if (getModel() != nullptr && !getModel()->getActions().empty())
		{
			constexpr int MONSTER_ACTION_WALK = static_cast<int>(MonsterActionType::Walk); // 2
			if (MONSTER_ACTION_WALK < getModel()->getActions().size() && getModel()->getActions()[MONSTER_ACTION_WALK] != nullptr)
			{
				getModel()->getActions()[MONSTER_ACTION_WALK]->PlaySpeed = 1.2f;
			}
		}
	}

	void Spider::PlaySpiderSound()
	{
		Vector3 *listenerPosition = (static_cast<Controls::WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mSpider1.wav", getPosition(), listenerPosition);
	}

	void Spider::OnIdle()
	{
		MonsterObject::OnIdle();
		PlaySpiderSound();
	}

	void Spider::OnStartWalk()
	{
		MonsterObject::OnStartWalk();
		// PlaySpiderSound();
	}

	void Spider::OnPerformAttack(int attackType)
	{
		MonsterObject::OnPerformAttack(attackType);
		PlaySpiderSound();
	}

	void Spider::OnReceiveDamage()
	{
		MonsterObject::OnReceiveDamage();
		PlaySpiderSound();
	}

	void Spider::OnDeathAnimationStart()
	{
		MonsterObject::OnDeathAnimationStart();
		PlaySpiderSound();
	}
}
