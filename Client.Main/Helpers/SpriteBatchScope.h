#pragma once

#include <stack>
#include <optional>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Helpers { class SavedState; }

using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Helpers
{
	/// <summary>
	/// Manages nested SpriteBatch.Begin/End calls, preserving and restoring all parameters.
	/// </summary>
	class SpriteBatchScope : public IDisposable
	{
	private:
		SpriteBatch *const _batch;
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private static readonly Stack<SavedState> _stack = new();
		static std::stack<SavedState> _stack;

		const SavedState _myState;
		DepthStencilState *const _prevDepth;
		RasterizerState *const _prevRaster;
		SamplerState *const _prevSampler; // NEW
		const bool _active;

		/// <summary>
		/// True if there is currently an open SpriteBatch (anywhere in the stack).
		/// </summary>
	public:
		static bool getBatchIsBegun();

//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public SpriteBatchScope(SpriteBatch batch, SpriteSortMode sort = SpriteSortMode.Deferred, BlendState blend = null, SamplerState sampler = null, DepthStencilState depth = null, RasterizerState raster = null, Effect effect = null, System.Nullable<Matrix> transform = null)
		SpriteBatchScope(SpriteBatch *batch, SpriteSortMode *sort = SpriteSortMode::Deferred, BlendState *blend = nullptr, SamplerState *sampler = nullptr, DepthStencilState *depth = nullptr, RasterizerState *raster = nullptr, Effect *effect = nullptr, std::optional<Matrix*> &transform = std::nullopt);

		~SpriteBatchScope();

		/// <summary>
		/// Holds all parameters necessary to Begin/End a SpriteBatch with the same settings.
		/// </summary>
	private:
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to the C# readonly struct:
//ORIGINAL LINE: private readonly struct SavedState
		class SavedState
		{
		public:
			SpriteSortMode *const Sort;
			BlendState *const Blend;
			SamplerState *const Sampler;
			DepthStencilState *const Depth;
			RasterizerState *const Raster;
			Effect *const Effect;
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: public readonly System.Nullable<Matrix> Transform;
			std::optional<Matrix*> Transform;

			virtual ~SavedState()
			{
				delete Sort;
				delete Blend;
				delete Sampler;
				delete Depth;
				delete Raster;
				delete Effect;
			}

			SavedState(SpriteSortMode *sort, BlendState *blend, SamplerState *sampler, DepthStencilState *depth, RasterizerState *raster, Effect *effect, std::optional<Matrix*> &transform);

			void Begin(SpriteBatch *batch) const;

			void End(SpriteBatch *batch) const;

			SavedState() : Sort(nullptr), Blend(nullptr), Sampler(nullptr), Depth(nullptr), Raster(nullptr), Effect(nullptr), Transform(std::nullopt)
			{
			}
		};

		SpriteBatchScope() : _batch(nullptr), _myState(Client::Main::Helpers::SpriteBatchScope::SavedState()), _prevDepth(nullptr), _prevRaster(nullptr), _prevSampler(nullptr), _active(false)
		{
		}
	};
}
