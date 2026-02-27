#include "Devil.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Effects;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Monsters
{

	Devil::Devil()
	{
		setRenderShadow(true);
		setScale(1.1f); // Set according to C++ Setting_Monster
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *Devil::Load()
	{
		// Model Loading Type: 26 -> File Number: 26 + 1 = 27
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Monster/Monster27.bmd")));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();
		// C++: Models[MODEL_MONSTER01+Type].BoneHead = 6;
	}

	void Devil::OnIdle()
	{
		MonsterObject::OnIdle();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mYeti1.wav", getPosition(), listenerPosition); // Index 0 -> Sound 105
	}

	void Devil::OnPerformAttack(int attackType)
	{
		MonsterObject::OnPerformAttack(attackType);
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		// Play one of the attack sounds (index 2 or 3)
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mSatanAttack1.wav", getPosition(), listenerPosition); // Index 2 -> Sound 22
		// SoundController.Instance.PlayBufferWithAttenuation("Sound/mWizardAttack2.wav", Position, listenerPosition); // Index 3 -> Sound 23

		not_Keyword *WalkableWorldControl = dynamic_cast<not_Keyword*>(getWorld());
		if (attackType != 2 || WalkableWorldControl != nullptr world)
		{
			return;
		}

		unsigned short targetId = getLastAttackTargetId();
		if (targetId == 0 || !world::TryGetWalkerById(targetId, _))
		{
			return;
		}

		int boneIndex = 0;
		Vector3 *localOffset = new Vector3(0.0f, 0.0f, 0.0f);

//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//		Vector3 SourceProvider()
	//			{
	//				var bones = GetBoneTransforms();
	//				if (bones != nullptr && boneIndex >= 0 && boneIndex < bones.Length)
	//				{
	//					Matrix boneWorld = bones[boneIndex] * WorldPosition;
	//					return Vector3.Transform(localOffset, boneWorld);
	//				}
	//
	//				return WorldPosition.Translation;
	//			}

//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//		Vector3 TargetProvider()
	//			{
	//				if (world.TryGetWalkerById(targetId, out var target))
	//					return target.WorldPosition.Translation + Vector3.UnitZ * 80f;
	//
	//				return WorldPosition.Translation + Vector3.UnitZ * 80f;
	//			}

		auto effect = new ScrollOfLightningEffect(SourceProvider, TargetProvider);
		world::Objects->Add(effect);
		_ = effect->Load();

//C# TO C++ CONVERTER TODO TASK: A 'delete effect' statement was not added since effect was passed to a method or constructor. Handle memory management manually.
		delete localOffset;
	}

	void Devil::OnDeathAnimationStart()
	{
		MonsterObject::OnDeathAnimationStart();
		Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mYetiDie.wav", getPosition(), listenerPosition); // Index 4 -> Sound 107
	}
}
