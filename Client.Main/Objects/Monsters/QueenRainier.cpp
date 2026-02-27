#include "QueenRainier.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{

	QueenRainier::QueenRainier()
	{
		setBlendMesh(-2); // Use full blending like other semi-transparent monsters
		setBlendMeshLight(0.7f); // Reduced light for more subtle blending
		setAlpha(0.85f); // Slightly transparent for better blending with environment
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *QueenRainier::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster52.bmd")));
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

	void QueenRainier::OnIdle()
	{
		MonsterObject::OnIdle();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mRainner1.wav", getPosition(), listenerPosition); // Sound 171
	}

	void QueenRainier::OnPerformAttack(int attackType)
	{
		MonsterObject::OnPerformAttack(attackType);
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mRainnerAttack1.wav", getPosition(), listenerPosition); // Sound 172
	}

	void QueenRainier::OnDeathAnimationStart()
	{
		MonsterObject::OnDeathAnimationStart();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mRainnerDie.wav", getPosition(), listenerPosition); // Sound 173
	}
}
