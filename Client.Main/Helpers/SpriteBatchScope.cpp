#include "SpriteBatchScope.h"

using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Helpers
{

std::stack<SavedState> SpriteBatchScope::_stack;

	bool SpriteBatchScope::getBatchIsBegun()
	{
		return _stack.size() > 0;
	}

//C# TO C++ CONVERTER TODO TASK: Throw expressions are not converted by C# to C++ Converter:
//ORIGINAL LINE: public SpriteBatchScope(SpriteBatch batch, SpriteSortMode sort = SpriteSortMode.Deferred, BlendState blend = null, SamplerState sampler = null, DepthStencilState depth = null, RasterizerState raster = null, Effect effect = null, System.Nullable<Matrix> transform = null)
	SpriteBatchScope::SpriteBatchScope(SpriteBatch *batch, SpriteSortMode *sort, BlendState *blend, SamplerState *sampler, DepthStencilState *depth, RasterizerState *raster, Effect *effect, std::optional<Matrix*> &transform) : _batch((batch != nullptr) ? batch : throw std::invalid_argument("batch")), _myState(SavedState(sort, (blend != nullptr) ? blend : BlendState::AlphaBlend, (sampler != nullptr) ? sampler : Controllers::GraphicsManager::GetQualitySamplerState(), depth, raster, effect, transform)), _prevDepth(gd::DepthStencilState), _prevRaster(gd::RasterizerState), _prevSampler(gd::SamplerStates[0]), _active(true)
	{

		auto gd = batch->GraphicsDevice;



		if (_stack.size() > 0)
		{
			_stack.top().End(_batch);
		}

		_myState.Begin(_batch);
		_stack.push(_myState);
	}

	SpriteBatchScope::~SpriteBatchScope()
	{
		delete _batch;
		delete _prevDepth;
		delete _prevRaster;
		delete _prevSampler;
		if (!_active)
		{
			return;
		}

		_stack.pop().End(_batch);

		auto gd = _batch->GraphicsDevice;

		// Restore all states
		gd->DepthStencilState = _prevDepth;
		gd->RasterizerState = _prevRaster;
		gd->SamplerStates[0] = _prevSampler;

		if (_stack.size() > 0)
		{
			_stack.top().Begin(_batch);
		}
	}

	SpriteBatchScope::SavedState::SavedState(SpriteSortMode *sort, BlendState *blend, SamplerState *sampler, DepthStencilState *depth, RasterizerState *raster, Effect *effect, std::optional<Matrix*> &transform) : Sort(sort), Blend(blend), Sampler(sampler), Depth(depth), Raster(raster), Effect(effect), Transform(transform)
	{
	}

	void SpriteBatchScope::SavedState::Begin(SpriteBatch *batch) const
	{
		batch->Begin(Sort, Blend, Sampler, Depth, Raster, Effect, Transform);
	}

	void SpriteBatchScope::SavedState::End(SpriteBatch *batch) const
	{
		batch->End();
	}
}
