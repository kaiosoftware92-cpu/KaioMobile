#pragma once

#include <typeinfo>
#include "stringhelper.h"

using namespace Client::Main::Controls;
using namespace Client::Main::Controls::UI;
using namespace Client::Main::Controllers;
using namespace Client::Main::Graphics;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Worlds::SelectWrold;
using namespace Client::Main::Scenes::SelectCharacter;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace Microsoft::Xna::Framework::Input;

namespace Client::Main::Worlds
{
	class SelectWorld : public WorldControl
	{
	private:
		Vector3 *const _characterDisplayPosition = new Vector3(14000, 12295, 250);
		Vector3 *const _characterDisplayAngle = new Vector3(0, 0, MathHelper::ToRadians(90));
		ILogger<SelectWorld*> *_logger;
		CharacterSelectionController *_controller;

	public:
		virtual ~SelectWorld()
		{
			delete _characterDisplayPosition;
			delete _characterDisplayAngle;
			delete _logger;
			delete _controller;
		}

		Vector3 *getCharacterDisplayPosition() const;
		Vector3 *getCharacterDisplayAngle() const;

		SelectWorld();

		void SetController(CharacterSelectionController *controller);

	protected:
		void CreateMapTileObjects() override;

	public:
		void AfterLoad() override;

		void Update(GameTime *time) override;

		void Draw(GameTime *gameTime) override;
	};
}
