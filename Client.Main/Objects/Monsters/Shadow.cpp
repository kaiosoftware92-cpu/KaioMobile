#include "Shadow.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Graphics;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Monsters
{

	ShadowMonster::ShadowMonster()
	{
		setRenderShadow(false);
		setScale(1.2f); // Set according to C++ Setting_Monster
		setAlpha(0.7f); // Default transparency
		setBlendState(Blendings::Alpha);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *ShadowMonster::Load()
	{
		// Model Loading Type: 28 -> File Number: 28 + 1 = 29
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster29.bmd")));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();

		// Specific PlaySpeed adjustment from C++ OpenMonsterModel
		if (getModel() == nullptr ? nullptr :!getModel()->getActions().empty())
		{
			constexpr int MONSTER_ACTION_WALK = static_cast<int>(MonsterActionType::Walk);
			if (MONSTER_ACTION_WALK < getModel()->getActions().size() && getModel()->getActions()[MONSTER_ACTION_WALK] != nullptr)
			{
				SetActionSpeed(MonsterActionType::Walk, 0.3f);
				// C++: Models[MODEL_MONSTER01+Type].BoneHead = 5;
			}
		}
	}

	void ShadowMonster::OnIdle()
	{
		MonsterObject::OnIdle();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mShadow1.wav", getPosition(), listenerPosition); // Index 0 -> Sound 113
	}

	void ShadowMonster::OnPerformAttack(int attackType)
	{
		MonsterObject::OnPerformAttack(attackType);
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mShadowAttack1.wav", getPosition(), listenerPosition); // Index 2 -> Sound 115
	}

	void ShadowMonster::OnDeathAnimationStart()
	{
		MonsterObject::OnDeathAnimationStart();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mShadowDie.wav", getPosition(), listenerPosition); // Index 4 -> Sound 117
	}
}
