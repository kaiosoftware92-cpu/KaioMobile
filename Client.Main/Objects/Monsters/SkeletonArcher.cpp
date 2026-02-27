#include "SkeletonArcher.h"
#include "../../Controls/WalkableWorldControl.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Core::Utilities;

namespace Client::Main::Objects::Monsters
{

	SkeletonArcher::SkeletonArcher()
	{
		setScale(1.1f); // Set according to C++ Setting_Monster
		setRenderShadow(true);
		setAnimationSpeed(25.0f); // Uses Player.bmd animations, needs player animation speed
		_rightHandWeapon = new WeaponObject();
		_rightHandWeapon->setLinkParentAnimation(false);
		_rightHandWeapon->setParentBoneLink(33);
		getChildren()->Add(_rightHandWeapon);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *SkeletonArcher::Load()
	{
		// Uses player model with a specific appearance subtype
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		auto skeletonModel = await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"Skill/Skeleton02.bmd"));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		auto playerModel = await BMDLoader::getInstance()->Prepare(L"Player/Player.bmd");

		if (skeletonModel != nullptr && playerModel != nullptr)
		{
//C# TO C++ CONVERTER TODO TASK: There is no C++ equivalent to the C# 'typeof' operator:
			int count = Enum::GetValues(typeof(MonsterActionType))->Length;
			auto map = _actionMap::ToDictionary([&] (std::any p)
			{
				(int)p.Key;
			}, [&] (std::any p)
			{
				(int)p.Value;
			});

			skeletonModel->Actions = BuildActionArray(playerModel, count, map);
			skeletonModel->Bones = BuildBoneArray(playerModel, count, map);
		}

		setModel(skeletonModel);

		auto item = ItemDatabase::GetItemDefinition(4, 2); // Elven Bow
		if (item != nullptr)
		{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
			_rightHandWeapon->setModel(await BMDLoader::getInstance()->Prepare(item->TexturePath));
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();
		// No specific sounds assigned in C++ for this SubType
	}

	void SkeletonArcher::OnStartWalk()
	{
		MonsterObject::OnStartWalk();
		auto listenerPosition = (static_cast<Controls::WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mBone1.wav", getPosition(), listenerPosition);
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mBone2.wav", getPosition(), listenerPosition);
	}

	void SkeletonArcher::OnReceiveDamage()
	{
		MonsterObject::OnReceiveDamage();
		auto listenerPosition = (static_cast<Controls::WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
		SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/mBone2.wav", getPosition(), listenerPosition);
	}
