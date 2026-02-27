#pragma once

using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controllers
{
	class UPSCounter
	{
	private:
		static UPSCounter *Instance;
		double WorldTime = 0;
		double UPS = 0;
		double UPS_AVG = 0;

	public:
		static UPSCounter *getInstance();
		static void setInstance(UPSCounter *value);

	private:
		bool _timeInit = false;
		double _startTime = 0;
		double _lastTime = 0;
		int _frameCount = 0;

	public:
		double getWorldTime() const;
		void setWorldTime(double value);
		double getUPS() const;
		void setUPS(double value);
		double getUpsAvg() const;
		void setUpsAvg(double value);


		void CalcUPS(GameTime *gameTime);
	};

}
