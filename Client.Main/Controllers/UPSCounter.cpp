#include "UPSCounter.h"

using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controllers
{

UPSCounter *UPSCounter::Instance = new UPSCounter();

	UPSCounter *UPSCounter::getInstance()
	{
		return Instance;
	}

	void UPSCounter::setInstance(UPSCounter *value)
	{
		Instance = value;
	}

	double UPSCounter::getWorldTime() const
	{
		return WorldTime;
	}

	void UPSCounter::setWorldTime(double value)
	{
		WorldTime = value;
	}

	double UPSCounter::getUPS() const
	{
		return UPS;
	}

	void UPSCounter::setUPS(double value)
	{
		UPS = value;
	}

	double UPSCounter::getUpsAvg() const
	{
		return UPS_AVG;
	}

	void UPSCounter::setUpsAvg(double value)
	{
		UPS_AVG = value;
	}

	void UPSCounter::CalcUPS(GameTime *gameTime)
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
			setUPS(0.01);
		}
		else
		{
			setUPS(1000 / differenceMs);
		}

		double diffSinceStart = getWorldTime() - _startTime;
		if (diffSinceStart > 2000.0 || _frameCount > 25)
		{
			setUpsAvg((1000.0 * _frameCount) / diffSinceStart);
			_startTime = getWorldTime();
			_frameCount = 0;
		}

		_lastTime = getWorldTime();
	}
}
