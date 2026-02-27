#include "ElfLala.h"
#include "../../MuGame.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Controls::UI::Game;
using namespace Client::Main::Networking;
using namespace Client::Main::Scenes;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::NPCS
{

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *ElfLala::Load()
	{
		setExtraHeight(90.0f);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"NPC/ElfWizard01.bmd")));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await NPCObject::Load();
	}

	void ElfLala::Update(GameTime *gameTime)
	{
		NPCObject::Update(gameTime);

		if (!getVisible())
		{
			return;
		}

		if (FPSCounter::getInstance()->RandFPSCheck(125))
		{
			Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
			SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/nHarp.wav", getPosition(), listenerPosition);
			setCurrentAction(getCurrentAction() == 0 ? 1 : 0);
		}
	}

	void ElfLala::HandleClick()
	{
		auto svc = MuGame::getNetwork() == nullptr ? nullptr : MuGame::getNetwork()->GetCharacterService();
		if (svc != nullptr)
		{
			_ = svc->SendTalkToNpcRequestAsync(getNetworkId());
		}
	}

	void ElfLala::DrawMesh(int mesh)
	{
		// For wings (mesh 1)
		if (mesh == 1)
		{
			auto gd = getGraphicsDevice();
			auto originalDepth = gd->DepthStencilState;
			auto noWriteDepth = new DepthStencilState();
			noWriteDepth->DepthBufferEnable = true;
			noWriteDepth->DepthBufferWriteEnable = false;
			gd->DepthStencilState = noWriteDepth;

			// Call base implementation
			NPCObject::DrawMesh(mesh);

			// Restore original state
			gd->DepthStencilState = originalDepth;

//C# TO C++ CONVERTER TODO TASK: A 'delete noWriteDepth' statement was not added since noWriteDepth was assigned to another object. Handle memory management manually.
		}
		else
		{
			// Normal rendering for other meshes
			NPCObject::DrawMesh(mesh);
		}
	}
}
