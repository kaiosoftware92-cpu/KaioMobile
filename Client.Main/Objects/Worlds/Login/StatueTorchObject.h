#pragma once

#include "../../Client.Main.Objects.ModelObject.h"
#include <cmath>
#include "stringhelper.h"

using namespace Client::Main::Content;
using namespace Client::Main::Controls;
using namespace Client::Main::Objects::Effects;
using namespace Client::Main::Objects::Particles;
using namespace Client::Main::Objects::Particles::Effects;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Extensions::Logging;

namespace Client::Main::Objects::Worlds::Login
{
	class StatueTorchObject : public ModelObject
	{
	private:
		static Random *const _random;

		ILogger *_logger = ModelObject::getAppLoggerFactory() == nullptr ? nullptr : ModelObject::getAppLoggerFactory()->CreateLogger<ModelObject*>();

		// The dynamic light source and unique properties for this torch instance.
		DynamicLight *_dynamicLight;
		float _timeOffset = 0;

		// A small height offset to place the light source where the flame is.
		float _flameHeight = 50.0f;

	public:
		StatueTorchObject();

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
		Task *Load() override;

		void Update(GameTime *gameTime) override;

		/// <summary>
		/// Updates the position and intensity of the dynamic light source.
		/// </summary>
	private:
		void UpdateDynamicLight(float intensity);

		/// <summary>
		/// Calculates the flickering brightness of the torch flame based on time.
		/// </summary>
		float CalculateBaseLuminosity(float time);

	public:
		virtual ~StatueTorchObject();
	};
}
