#include "Hanzo.h"
#include "../../MuGame.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Controls::UI::Game;
using namespace Client::Main::Models;
using namespace Client::Main::Networking;
using namespace Client::Main::Objects::Effects;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::NPCS
{

	bool Hanzo::getCanRepair() const
	{
		return true;
	}

const std::vector<unsigned short> Hanzo::Sequence = {0, 1, 2};

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *Hanzo::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(L"NPC/Smith01.bmd"));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await NPCObject::Load();

		ResetSequence();
	}

	void Hanzo::HandleClick()
	{
		auto svc = MuGame::getNetwork() == nullptr ? nullptr : MuGame::getNetwork()->GetCharacterService();
		if (svc != nullptr)
		{
			_ = svc->SendTalkToNpcRequestAsync(getNetworkId());
		}
	}

	void Hanzo::Update(GameTime *gameTime)
	{
		NPCObject::Update(gameTime);

		if (!getVisible())
		{
			return;
		}

		if (getCurrentAction() == 0)
		{
			// On the first frame after switching back to idle, CurrentFrame can still
			// reflect the previous action (one-shot). Prime _lastFrame and skip SFX
			// trigger evaluation to avoid double-playing the sound.
			if (_lastFrame < 0)
			{
				_lastFrame = getCurrentFrame();
				return;
			}

			bool wrapped = (_lastFrame >= 0) && (getCurrentFrame() < _lastFrame);
			if (!wrapped && _lastFrame < 4 && getCurrentFrame() >= 4)
			{
				Vector3 *listenerPosition = (static_cast<WalkableWorldControl*>(getWorld()))->getWalker()->getPosition();
				SoundController::getInstance()->PlayBufferWithAttenuation(L"Sound/nBlackSmith.wav", getPosition(), listenerPosition, 2000.0f, false);
			}

			if (!wrapped && _lastFrame < 4 && getCurrentFrame() >= 4)
			{
				int quantity = _rng->Next(10, 15);
				for (int i = 0; i < quantity; i++)
				{
					Vector3 tempVar(1, 0.5f, 0);
					auto sparkle = ElfBuffSparkle::Rent(Vector3::Zero, 1.0f, 1.5f, std::make_optional(&tempVar)); // yellow-red
					getChildren()->Add(sparkle);
					Vector3 tempVar2(0, -70, 90);
					sparkle->setPosition(&tempVar2);
					sparkle->setScale(sparkle->getScale() * 3.0f);
					sparkle->setAlpha(sparkle->getAlpha() * 2.0f);
					if (sparkle->getStatus() == GameControlStatus::NonInitialized)
					{
						_ = sparkle->Load();
					}
				}
			}

			_lastFrame = getCurrentFrame();
		}
		else
		{
			_lastFrame = -1;
		}

		if (getCurrentAction() == 0 && !getIsOneShotPlaying())
		{
			_idleSecondsRemaining -= static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);
			if (_idleSecondsRemaining <= 0.0f)
			{
				PlayStepOne();
			}
		}
	}

	void Hanzo::ResetSequence()
	{
		_loopsTarget = _rng->Next(4, 7); // 4..6

		float secondsPerLoop;
		if (!_animationController->TryGetActionDurationSeconds(Sequence[0], secondsPerLoop))
		{
			secondsPerLoop = 1.0f;
		}

		_idleSecondsRemaining = secondsPerLoop * _loopsTarget;
		PlayAction(Sequence[0]);
	}

	void Hanzo::PlayStepOne()
	{
		_animationController->PlayOneShot(Sequence[1], Sequence[0], [&] () {PlayStepTwo();});
	}

	void Hanzo::PlayStepTwo()
	{
		_animationController->PlayOneShot(Sequence[2], Sequence[0], [&] () {ResetSequence();});
	}
}
