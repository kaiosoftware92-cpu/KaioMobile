#include "Charon.h"
#include "../../MuGame.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Objects::Effects;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::NPCS
{

	Charon::Charon()
	{
		Lightning2Effect *tempVar = new Lightning2Effect();
		tempVar->setScale(1.2f);
		getChildren()->Add(_ligh1 = tempVar);
		Lightning2Effect *tempVar2 = new Lightning2Effect();
		tempVar2->setScale(1.2f);
		getChildren()->Add(_ligh2 = tempVar2);

//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar2' statement was not added since tempVar2 was passed to a method or constructor. Handle memory management manually.
//C# TO C++ CONVERTER TODO TASK: A 'delete tempVar' statement was not added since tempVar was passed to a method or constructor. Handle memory management manually.
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *Charon::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"NPC/DevilNpc01.bmd")));
		setRenderShadow(true);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await NPCObject::Load();
	}

	void Charon::Update(GameTime *gameTime)
	{
		NPCObject::Update(gameTime);

		if (!getVisible())
		{
			return;
		}

		auto luminosity = static_cast<float>(std::sin(gameTime->TotalGameTime.TotalSeconds * 0.002f)) * 0.35f + 0.65f;
		auto light = new Vector3(luminosity, luminosity, luminosity);

		Vector3 tempVar(-5.0f, -10.0f, 10.0f);
		_ligh2->setPosition(getBoneTransform()[20]->Translation + &tempVar);
		_ligh1->setPosition(_ligh2->getPosition());
		_ligh2->setLight(light);
		_ligh1->setLight(_ligh2->getLight());

		auto rotation1 = static_cast<float>(FPSCounter::getInstance()->getWorldTime() / 50.0f);
		auto rotation2 = static_cast<float>(-FPSCounter::getInstance()->getWorldTime() / 50.0f);

		Vector3 tempVar2(rotation1, rotation1, rotation1);
		_ligh1->setAngle(&tempVar2);
		Vector3 tempVar3(rotation2, rotation2, rotation2);
		_ligh2->setAngle(&tempVar3);

		delete light;
	}

	void Charon::HandleClick()
	{
		auto svc = MuGame::getNetwork() == nullptr ? nullptr : MuGame::getNetwork()->GetCharacterService();
		if (svc != nullptr)
		{
			_ = svc->SendTalkToNpcRequestAsync(getNetworkId());
		}
	}
}
