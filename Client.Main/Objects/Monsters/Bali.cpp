#include "Bali.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{

	Bali::Bali()
	{
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *Bali::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster33.bmd")));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();

		// Specific PlaySpeed adjustments from C++ OpenMonsterModel
		if (getModel() == nullptr ? nullptr :!getModel()->getActions().empty())
		{
			constexpr int ATTACK3_INDEX = static_cast<int>(MonsterActionType::Attack3);
			constexpr int ATTACK4_INDEX = static_cast<int>(MonsterActionType::Attack4);
			constexpr int APPEAR_INDEX = static_cast<int>(MonsterActionType::Appear);
			constexpr int RUN_INDEX = static_cast<int>(MonsterActionType::Run);

			if (ATTACK3_INDEX < getModel()->getActions().size() && getModel()->getActions()[ATTACK3_INDEX] != nullptr)
			{
				getModel()->getActions()[ATTACK3_INDEX]->PlaySpeed = 0.4f;
			}
			if (ATTACK4_INDEX < getModel()->getActions().size() && getModel()->getActions()[ATTACK4_INDEX] != nullptr)
			{
				getModel()->getActions()[ATTACK4_INDEX]->PlaySpeed = 0.4f;
			}
			if (APPEAR_INDEX < getModel()->getActions().size() && getModel()->getActions()[APPEAR_INDEX] != nullptr)
			{
				getModel()->getActions()[APPEAR_INDEX]->PlaySpeed = 0.4f;
			}
			if (RUN_INDEX < getModel()->getActions().size() && getModel()->getActions()[RUN_INDEX] != nullptr)
			{
				getModel()->getActions()[RUN_INDEX]->PlaySpeed = 0.4f;
			}
		}
		// C++: b->BoneHead = 6;
	}

	void Bali::OnIdle()
	{
		MonsterObject::OnIdle();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mBali1.wav", getPosition(), listenerPosition); // Sound 126
		// Consider adding logic for Sound 127 (mBali2.wav) if desired
	}

	void Bali::OnPerformAttack(int attackType)
	{
		MonsterObject::OnPerformAttack(attackType);
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		if (attackType == 1)
		{
			SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mBaliAttack1.wav", getPosition(), listenerPosition); // Sound 128
		}
		else
		{
			SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mBaliAttack2.wav", getPosition(), listenerPosition); // Sound 129
		}
	}

	void Bali::OnDeathAnimationStart()
	{
		MonsterObject::OnDeathAnimationStart();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mBali2.wav", getPosition(), listenerPosition); // Sound 127
	}
}
