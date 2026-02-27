#pragma once

using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Graphics
{
	class Blendings final
	{
		// Standard MonoGame Blend States
	public:
		static BlendState *const Additive;
		static BlendState *const AlphaBlend;
		static BlendState *const NonPremultiplied;
		static BlendState *const Opaque;

		// Custom Blend States
		static readonly BlendState Negative = new()
		{
			ColorSourceBlend = Blend->Zero, ColorDestinationBlend = Blend->InverseSourceColor, AlphaSourceBlend = Blend->Zero, AlphaDestinationBlend = Blend->InverseSourceColor
		}

		static readonly BlendState DarkBlendState = new()
		{
			ColorSourceBlend = Blend->Zero, ColorDestinationBlend = Blend->InverseSourceColor, AlphaSourceBlend = Blend->Zero, AlphaDestinationBlend = Blend->InverseSourceAlpha
		}

		static readonly BlendState Alpha = new()
		{
			ColorSourceBlend = Blend->SourceAlpha, ColorDestinationBlend = Blend->InverseSourceAlpha, AlphaSourceBlend = Blend->SourceAlpha, AlphaDestinationBlend = Blend->InverseSourceAlpha
		}

		static readonly BlendState ShadowBlend = new()
		{
			ColorSourceBlend = Blend->SourceAlpha, ColorDestinationBlend = Blend->InverseSourceAlpha, AlphaSourceBlend = Blend->One, AlphaDestinationBlend = Blend->One, ColorBlendFunction = BlendFunction->Add, AlphaBlendFunction = BlendFunction::Max
		}

		static readonly BlendState ColorState = new()
		{
			ColorBlendFunction = BlendFunction->Add, ColorSourceBlend = Blend->DestinationAlpha, ColorDestinationBlend = Blend->InverseSourceAlpha, AlphaBlendFunction = BlendFunction->Add, AlphaSourceBlend = Blend->Zero, AlphaDestinationBlend = Blend->One,
		}

		static BlendState MultiplyBlend = new()
		{
			ColorSourceBlend = Blend->Zero, ColorDestinationBlend = Blend->SourceColor, AlphaSourceBlend = Blend->Zero, AlphaDestinationBlend = Blend->One
		}

		static BlendState InverseDestinationBlend = new()
		{
			ColorSourceBlend = Blend->InverseDestinationColor, ColorDestinationBlend = Blend->One, AlphaSourceBlend = Blend->One, AlphaDestinationBlend = Blend->One, BlendFactor = Color::White
		}
	};
}
