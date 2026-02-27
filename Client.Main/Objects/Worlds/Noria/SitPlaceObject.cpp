#include "SitPlaceObject.h"
#include "../../../Constants.h"
#include "../../../Controls/WalkableWorldControl.h"

using namespace Client::Data;
using namespace Client::Main::Content;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Worlds::Noria
{

	SitPlaceObject::SitPlaceObject()
	{
		setInteractive(true);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *SitPlaceObject::Load()
	{
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(StringHelper::formatSimple(L"Object4/Object0{0}.bmd", getType() + 1)));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();
		targetTile = new Vector2(static_cast<int>(getPosition()->X / Constants::TERRAIN_SCALE), static_cast<int>(getPosition()->Y / Constants::TERRAIN_SCALE));

	}

	void SitPlaceObject::OnClick()
	{
		ModelObject::OnClick();

		Controls::WalkableWorldControl *control = dynamic_cast<Controls::WalkableWorldControl*>(getWorld());
		if (control != nullptr && control->getWalker() != nullptr)
		{
			isActivated = true;
			// Disable sitting state before moving
			PlayerObject *player = dynamic_cast<PlayerObject*>(control->getWalker());
			if (player != nullptr)
			{
				player->setIsSitting(false);
			}
			control->getWalker()->MoveTo(targetTile);
		}
	}

	void SitPlaceObject::Update(GameTime *gameTime)
	{
		ModelObject::Update(gameTime);

		Controls::WalkableWorldControl *control = dynamic_cast<Controls::WalkableWorldControl*>(getWorld());
		if (isActivated && control != nullptr && control->getWalker() != nullptr)
		{
			// Calculate the distance from the walker's current location to the target tile
			float distance = Vector2::Distance(control->getWalker()->getLocation(), targetTile);
			if (distance < 0.1f)
			{
				isActivated = false;
				PlayerObject *player = dynamic_cast<PlayerObject*>(control->getWalker());
				if (player != nullptr)
				{
					player->setIsSitting(true);
					player->setSitPlaceTarget(std::make_optional(targetTile));
					player->setDirection(DirectionExtensions::GetDirectionFromAngle(this->getAngle()->Z));
				}
			}

		}
	}
}
