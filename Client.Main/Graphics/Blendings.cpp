#include "Blendings.h"

using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Graphics
{

BlendState *const Blendings::Additive = BlendState::Additive;
BlendState *const Blendings::AlphaBlend = BlendState::AlphaBlend;
BlendState *const Blendings::NonPremultiplied = BlendState::NonPremultiplied;
BlendState *const Blendings::Opaque = BlendState::Opaque;
}
