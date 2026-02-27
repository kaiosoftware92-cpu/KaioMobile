#include "GoldenTitan.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Extensions;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{

	GoldenTitan::GoldenTitan()
	{
		setRenderShadow(true);
		setScale(1.8f); // Set according to C++ Setting_Monster
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *GoldenTitan::Load()
	{
		// Model Loading Type: 39 -> File Number: 39 + 1 = 40
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster40.bmd"))); // Titan's model
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();

		// Apply intense golden glow effect
		this->SetGoldGlow(2.5f);

		// C++: Models[MODEL_MONSTER01+Type].BoneHead = 28; (Titan's bone head)
	}

	void GoldenTitan::OnIdle()
	{
		MonsterObject::OnIdle();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mDarkKnight1.wav", getPosition(), (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition());
	}

	void GoldenTitan::OnPerformAttack(int attackType)
	{
		MonsterObject::OnPerformAttack(attackType);
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mDarkKnightAttack1.wav", getPosition(), (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition());
	}

	void GoldenTitan::OnDeathAnimationStart()
	{
		MonsterObject::OnDeathAnimationStart();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mDarkKnightDie.wav", getPosition(), (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition());
	}
}
