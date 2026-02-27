#pragma once

#include "../EffectObject.h"
#include <vector>
#include <functional>
#include <optional>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects::Effects { class TrailSample; }

using namespace Client::Data::BMD;
using namespace Client::Main::Controllers;
using namespace Client::Main::Graphics;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{
	class WeaponTrailEffect : public EffectObject
	{
	private:
		std::function<Vector3*()> SamplePoint;

		static constexpr int MaxSamples = 24;
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly List<TrailSample> _samples = new(MaxSamples);
		std::vector<TrailSample> _samples = std::vector<TrailSample>(MaxSamples);
		const std::vector<VertexPositionColor*> _vertices = std::vector<VertexPositionColor*>(MaxSamples * 2);
		const std::vector<short> _indices = std::vector<short>((MaxSamples - 1) * 6);

		Vector3 *_localTipOffset = Vector3::Zero;
		Vector4 *_startColor = new Vector4(0.82f, 0.92f, 1.0f, 0.16f);
		Vector4 *_endColor = new Vector4(0.82f, 0.92f, 1.0f, 0.0f);

		float _trailDuration = 0.18f;
		float _minDistance = 4.5f;
		float _minDistanceSq = 4.5f * 4.5f;
		float _maxSampleInterval = 0.035f;
		float _baseWidth = 2.5f;
		float _maxWidth = 8.0f;
		float _widthFromSpeed = 0.006f;
		float _alphaFromSpeed = 0.0006f;
		float _timeSinceLastSample = 0;

		bool _hasLast = false;
		Vector3 *_lastPosition;

	public:
		virtual ~WeaponTrailEffect()
		{
			delete _localTipOffset;
			delete _startColor;
			delete _endColor;
			delete _lastPosition;
		}

		std::function<Vector3*()> getSamplePoint() const;
		void setSamplePoint(std::function<Vector3*()> value);

	private:
		class TrailSample
		{
		public:
			Vector3 *Position;
			float Width = 0;
			float Age = 0;
			float AlphaScale = 0;
			virtual ~TrailSample()
			{
				delete Position;
			}

		};

	public:
		WeaponTrailEffect();

		void SetTrailColor(Color *baseColor);

		void ResetTrail();

		/// <summary>
		/// Optional tuning for trail visuals without affecting defaults used by weapons.
		/// </summary>
		void ConfigureStyle(std::optional<float> &duration = std::nullopt, std::optional<float> &minDistance = std::nullopt, std::optional<float> &maxSampleInterval = std::nullopt, std::optional<float> &baseWidth = std::nullopt, std::optional<float> &maxWidth = std::nullopt, std::optional<float> &widthFromSpeed = std::nullopt, std::optional<float> &alphaFromSpeed = std::nullopt, std::optional<float> &startAlpha = std::nullopt, std::optional<float> &endAlpha = std::nullopt);

		void SetTipFromModel(BMD *model);

		void Update(GameTime *gameTime) override;

	private:
		Vector3 *SampleCurrent();

		void AddSample(Vector3 *position, float speed);

	public:
		void DrawAfter(GameTime *gameTime) override;

	private:
		int BuildVertices(Camera *camera);
	};
}
