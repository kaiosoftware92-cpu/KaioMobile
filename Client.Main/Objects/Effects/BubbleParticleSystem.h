#pragma once

#include "../EffectObject.h"
#include <string>
#include <vector>
#include <cmath>
#include "stringbuilder.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Graphics;
using namespace Client::Main::Helpers;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{
	class BubbleParticleSystem : public EffectObject
	{
		// Each bubble info. Using a struct avoids heap allocations
	private:
		class Bubble
		{
		public:
			Vector3 *BasePosition; // Original spawn position (used for oscillation)
			Vector3 *Position; // Current position
			float Speed = 0; // Vertical speed
			float Size = 0; // Diameter of the bubble
			float Life = 0; // How long the bubble has existed
			float MaxLife = 0; // Max lifetime before reset

			// Horizontal oscillation parameters
			float SwayAmplitude = 0; // Maximum offset in the horizontal axis
			float SwayFrequency = 0; // Frequency of oscillation
			float SwayPhase = 0; // Phase offset for oscillation
			virtual ~Bubble()
			{
				delete BasePosition;
				delete Position;
			}

		};

	private:
		const std::vector<Bubble> _bubbles = std::vector<Bubble>(MAX_BUBBLES);
		Random *const _rnd = new Random();

		// Texture for the bubble (PNG with transparency)
		Texture2D *_bubbleTexture;

		// Adjusted parameters
		static constexpr int MAX_BUBBLES = 20; // Fewer bubbles for a cleaner effect
		static constexpr float MIN_SPEED = 10.0f;
		static constexpr float MAX_SPEED = 50.0f;
		static constexpr float MIN_SIZE = 5.0f; // Larger bubbles
		static constexpr float MAX_SIZE = 10.0f;
		static constexpr float MIN_LIFE = 15.0f; // Longer lifetime
		static constexpr float MAX_LIFE = 25.0f;

	public:
		virtual ~BubbleParticleSystem()
		{
			delete _rnd;
			delete _bubbleTexture;
		}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void Update(GameTime *gameTime) override;

		void Draw(GameTime *gameTime) override;

		void DrawAfter(GameTime *gameTime) override;

	private:
		void DrawBoundingBox2D();

		void DrawBubbleBillboard(Bubble bubble);

		static void SyncBubbleTransform(Bubble &bubble);

		Bubble CreateBubble(bool randomizeLife = false);
	};
}
