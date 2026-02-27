#include "GoldenArcher.h"

using namespace Client::Main::Content;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Monsters;
using namespace Client::Main::Extensions;

namespace Client::Main::Objects::NPCS
{

	GoldenArcher::GoldenArcher()
	{
		setAnimationSpeed(25.0f); // Uses Player.bmd animations, needs player animation speed
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *GoldenArcher::Load()
	{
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

//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await MonsterObject::Load();
		setCurrentAction(static_cast<int>(PlayerAction::PlayerStopMale));

		this->SetGoldGlow(0.8f);
	}
