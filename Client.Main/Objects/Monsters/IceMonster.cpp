#include "IceMonster.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{

	IceMonster::IceMonster()
	{
		setRenderShadow(true);
		setScale(1.0f); // Default
		setBlendMesh(-2); // Use full blending like other semi-transparent monsters
		setBlendMeshLight(0.7f); // Reduced light for more subtle blending
		setAlpha(0.85f); // Slightly transparent for better blending with environment
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *IceMonster::Load()
	{
		// Model Loading Type: 15 -> File Number: 15 + 1 = 16
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster16.bmd")));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();
		// No specific PlaySpeed adjustments mentioned
		// C++: Models[MODEL_MONSTER01+Type].BoneHead = 19; (Additional info)
	}

	void IceMonster::OnIdle()
	{
		MonsterObject::OnIdle();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mIceMonster1.wav", getPosition(), listenerPosition);
		// SoundController.Instance.PlayBufferWithAttenuation("Sound/mIceMonster2.wav", Position, listenerPosition);
	}

	void IceMonster::OnPerformAttack(int attackType)
	{
		MonsterObject::OnPerformAttack(attackType);
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mIceMonster1.wav", getPosition(), listenerPosition);
		// Index 3 -> Sound 50
	}

	void IceMonster::OnDeathAnimationStart()
	{
		MonsterObject::OnDeathAnimationStart();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mIceMonsterDie.wav", getPosition(), listenerPosition);
	}
}
