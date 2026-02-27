#pragma once

#include "../EffectObject.h"
#include <string>
#include <vector>

using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Graphics;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{
	/// <summary>
	/// Simple sprite effect representing blood on the ground.
	/// </summary>
	class BloodStainEffect : public EffectObject
	{
	private:
		static constexpr float BaseSize = 40.0f;
		static constexpr float LifeTotal = 3.5f;
	public:
		static constexpr float GroundOffset = 70.0f;
	private:
		static constexpr float DepthBias = -0.00002f;

		static const std::vector<short> QuadIndices;
		const std::vector<VertexPositionTexture*> _quadVerts = std::vector<VertexPositionTexture*>(4);

		const std::wstring _texturePath;
		Texture2D *_texture;
		float _life = LifeTotal;

		/// <summary>
		/// Path to the blood texture.
		/// </summary>
	public:
		std::wstring getTexturePath() const;

		BloodStainEffect();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void Update(GameTime *gameTime) override;

		void Draw(GameTime *gameTime) override;

		virtual ~BloodStainEffect();

	private:
		static float RandomRange(Random *rand, float min, float max);
	};
}
