#include "FurnitureObject.h"
#include "../../../Constants.h"
#include "../../../Controls/WalkableWorldControl.h"

using namespace Client::Data;
using namespace Client::Main::Content;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects::Worlds::Lorencia
{

	FurnitureObject::FurnitureObject()
	{
		setLightEnabled(true);
		setInteractive(true);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *FurnitureObject::Load()
	{
		auto idx = std::to_wstring(getType() - static_cast<unsigned short>(ModelType::Furniture01) + 1)->PadLeft(2, L'0');
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		setModel(await BMDLoader::getInstance()->Prepare(StringHelper::formatSimple(L"Object1/Furniture{0}.bmd", idx)));
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::Load();
		targetTile = new Vector2(static_cast<int>(getPosition()->X / Constants::TERRAIN_SCALE), static_cast<int>(getPosition()->Y / Constants::TERRAIN_SCALE));
	}

	void FurnitureObject::OnClick()
	{
		ModelObject::OnClick();

		Controls::WalkableWorldControl *control = dynamic_cast<Controls::WalkableWorldControl*>(getWorld());
		if (control != nullptr && control->getWalker() != nullptr && (getType() == 145 || getType() == 146))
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

	void FurnitureObject::Update(GameTime *gameTime)
	{
		ModelObject::Update(gameTime);

		Controls::WalkableWorldControl *control = dynamic_cast<Controls::WalkableWorldControl*>(getWorld());
		if (isActivated && control != nullptr && control->getWalker() != nullptr && (getType() == 145 || getType() == 146))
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
					if (getType() != 146)
					{
						player->setDirection(DirectionExtensions::GetDirectionFromAngle(this->getAngle()->Z));
					}
				}
			}

		}
	}

	void FurnitureObject::Draw(GameTime *gameTime)
	{
		ModelObject::Draw(gameTime);
	}
}
