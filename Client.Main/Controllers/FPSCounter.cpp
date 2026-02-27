#include "FPSCounter.h"
#include "../MuGame.h"

using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controllers
{

FPSCounter *FPSCounter::Instance = new FPSCounter();

	FPSCounter *FPSCounter::getInstance()
	{
		return Instance;
	}

	void FPSCounter::setInstance(FPSCounter *value)
	{
		Instance = value;
	}

	double FPSCounter::getWorldTime() const
	{
		return WorldTime;
	}

	void FPSCounter::setWorldTime(double value)
	{
		WorldTime = value;
	}

	double FPSCounter::getFPS() const
	{
		return FPS;
	}

	void FPSCounter::setFPS(double value)
	{
		FPS = value;
	}

	double FPSCounter::getFpsAvg() const
	{
		return FPS_AVG;
	}

	void FPSCounter::setFpsAvg(double value)
	{
		FPS_AVG = value;
	}

	float FPSCounter::getFpsAnimationFactor() const
	{
		return FPS_ANIMATION_FACTOR;
	}

	void FPSCounter::setFpsAnimationFactor(float value)
	{
		FPS_ANIMATION_FACTOR = value;
	}

	bool FPSCounter::RandFPSCheck(int referenceFrames)
	{
		double animationFactor = std::min(1.0, static_cast<double>(getFpsAnimationFactor()));

		double randValue = MuGame::getRandom()->NextDouble();

		double chance = referenceFrames == 1 ? animationFactor : (1.0 / referenceFrames) * animationFactor;

		return randValue <= chance;
	}

	void FPSCounter::CalcFPS(GameTime *gameTime)
	{
		if (!_timeInit)
		{
			_startTime = gameTime->TotalGameTime.TotalMilliseconds;
			_timeInit = true;
		}

		_frameCount++;
		setWorldTime(gameTime->TotalGameTime.TotalMilliseconds);

		double differenceMs = getWorldTime() - _lastTime;
		if (differenceMs <= 0)
		{
			setFPS(0.01);
		}
		else
		{
			setFPS(1000 / differenceMs);
		}

		setFpsAnimationFactor(std::min(static_cast<float>(REFERENCE_FPS / getFPS()), 2.5f));

		double diffSinceStart = getWorldTime() - _startTime;
		if (diffSinceStart > 2000.0 || _frameCount > 25)
		{
			setFpsAvg((1000.0 * _frameCount) / diffSinceStart);
			_startTime = getWorldTime();
			_frameCount = 0;
		}

		_lastTime = getWorldTime();
	}
}
