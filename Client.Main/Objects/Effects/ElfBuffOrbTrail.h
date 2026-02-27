#pragma once

#include "../EffectObject.h"
#include <vector>
#include <functional>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Objects::Effects { class TrailPoint; }

using namespace Client::Data::Texture;
using namespace Client::Main::Content;
using namespace Client::Main::Controllers;
using namespace Client::Main::Graphics;
using namespace Client::Main::Models;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Effects
{
	/// <summary>
	/// Smooth, round trail effect that renders overlapping circular sprites.
	/// Creates a comet-like tail that looks organic rather than flat/rectangular.
	/// Trail positions are stored relative to a reference point (owner) so the trail
	/// moves with the player.
	/// </summary>
	class ElfBuffOrbTrail : public EffectObject
	{
	private:
		std::function<Vector3*()> SamplePoint;
		std::function<Vector3*()> ReferencePoint;

		static constexpr int MaxPoints = 48;
		static constexpr float MinDistance = 2.0f;
		static constexpr float MinDistanceSq = MinDistance * MinDistance;
		static constexpr float MaxSampleInterval = 0.015f;

		const std::vector<TrailPoint> _points = std::vector<TrailPoint>(MaxPoints);
		Color *const _baseColor;
		const float _baseScale;
		const float _baseLifetime;
		const float _lifetimeJitter;
		int _pointCount = 0;
		int _headIndex = 0;
		float _timeSinceLastSample = 0;
		Vector3 *_lastOffset;
		bool _hasLastPosition = false;

		Texture2D *_texture;

		/// <summary>
		/// Returns the current position of the orb (world space).
		/// </summary>
	public:
		virtual ~ElfBuffOrbTrail()
		{
			delete _baseColor;
			delete _lastOffset;
			delete _texture;
		}

		std::function<Vector3*()> getSamplePoint() const;
		void setSamplePoint(std::function<Vector3*()> value);

		/// <summary>
		/// Returns the current position of the owner/player (world space).
		/// Trail points are stored as offsets from this reference so they move with the player.
		/// </summary>
		std::function<Vector3*()> getReferencePoint() const;
		void setReferencePoint(std::function<Vector3*()> value);

	private:
		class TrailPoint
		{
		public:
			Vector3 *Offset; // Offset from reference point, not absolute position
			float Age = 0;
			float Scale = 0;
			float Lifetime = 0;
			bool Active = false;
			virtual ~TrailPoint()
			{
				delete Offset;
			}

		};

	public:
		ElfBuffOrbTrail(Color *color, float scale = 1.0f);

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void Update(GameTime *gameTime) override;

	private:
		void AddPoint(Vector3 *offset);

	public:
		void Draw(GameTime *gameTime) override;

		void Clear();
	};
}
