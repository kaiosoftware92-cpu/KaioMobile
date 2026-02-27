#pragma once

using namespace Microsoft::Xna::Framework;

namespace Client::Main::Controllers
{
	class FPSCounter
	{
	private:
		static FPSCounter *Instance;
		double WorldTime = 0;
		double FPS = 0;
		double FPS_AVG = 0;
		float FPS_ANIMATION_FACTOR = 0;

	public:
		static FPSCounter *getInstance();
		static void setInstance(FPSCounter *value);

	private:
		bool _timeInit = false;
		double _startTime = 0;
		double _lastTime = 0;
		int _frameCount = 0;

	public:
		double getWorldTime() const;
		void setWorldTime(double value);
		double getFPS() const;
		void setFPS(double value);
		double getFpsAvg() const;
		void setFpsAvg(double value);
		float getFpsAnimationFactor() const;
		void setFpsAnimationFactor(float value);

	private:
		static constexpr float REFERENCE_FPS = 25.0f;

	public:
		bool RandFPSCheck(int referenceFrames);

		void CalcFPS(GameTime *gameTime);
	};

}
