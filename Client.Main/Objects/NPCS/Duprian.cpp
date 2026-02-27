#include "Duprian.h"

using namespace Client::Main::Content;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::NPCS
{

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *Duprian::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(std::wstring::Format(L"NPC/duprian.bmd")));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await NPCObject::Load();

		// Increase animation speed for more dynamic NPC behavior
		if (getAnimationSpeed() > 0)
		{
			setAnimationSpeed(getAnimationSpeed() * ANIMATION_SPEED_MULTIPLIER);
		}

		ResetSequence();
	}

	void Duprian::HandleClick()
	{
	}

	void Duprian::Update(GameTime *gameTime)
	{
		NPCObject::Update(gameTime);

		if (!getVisible())
		{
			return;
		}

		if (getCurrentAction() == 0 && !getIsOneShotPlaying())
		{
			_idleSecondsRemaining -= static_cast<float>(gameTime->ElapsedGameTime.TotalSeconds);
			if (_idleSecondsRemaining <= 0.0f)
			{
				PlayRandomGesture();
			}
		}
	}

	void Duprian::ResetSequence()
	{
		_loopsTarget = _rng->Next(4, 7); // 4..6
		PlayAction(0);

		float secondsPerLoop;
		if (!_animationController->TryGetActionDurationSeconds(0, secondsPerLoop))
		{
			secondsPerLoop = 1.0f;
		}

		_idleSecondsRemaining = secondsPerLoop * _loopsTarget;
	}

	void Duprian::PlayRandomGesture()
	{
		unsigned short action = static_cast<unsigned short>(_rng->Next(2) + 1);
		_animationController->PlayOneShot(action, 0, [&] () {ResetSequence();});
	}
}
