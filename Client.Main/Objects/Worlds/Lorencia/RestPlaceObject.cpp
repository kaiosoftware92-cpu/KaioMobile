#include "RestPlaceObject.h"
#include "../../../Constants.h"
#include "../../../Controls/WalkableWorldControl.h"

using namespace Client::Data::BMD;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects::Worlds::Lorencia
{

BMD *const RestPlaceObject::_dummyBmd = new BMD();

	RestPlaceObject::RestPlaceObject()
	{
		setInteractive(true);
		BoundingBox tempVar(new Vector3(-25, -25, 0), new Vector3(25, 25, 200));
		setBoundingBoxLocal(&tempVar);
	}

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *RestPlaceObject::Load()
	{
		setModel(_dummyBmd);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await ModelObject::LoadContent();

		setStatus(GameControlStatus::Ready);
		targetTile = new Vector2(static_cast<int>(getPosition()->X / Constants::TERRAIN_SCALE), static_cast<int>(getPosition()->Y / Constants::TERRAIN_SCALE));
	}

	void RestPlaceObject::OnClick()
	{
		ModelObject::OnClick();

		PlayerObject *player = dynamic_cast<PlayerObject*>(control::Walker);
		Controls::WalkableWorldControl *control = dynamic_cast<Controls::WalkableWorldControl*>(getWorld());
		if (control != nullptr && player != nullptr)
		{
			player->setIsResting(false);
			player->setRestPlaceTarget(std::nullopt);
			hasTriggeredRestAnimation = false;
			isWaitingForPlayerArrival = true;
			targetPlayer = player;
			control->getWalker()->MoveTo(targetTile);
		}
	}

	void RestPlaceObject::Update(GameTime *gameTime)
	{
		ModelObject::Update(gameTime);

		if (isWaitingForPlayerArrival && targetPlayer != nullptr)
		{
			float distance = Vector2::Distance(targetPlayer->getLocation(), targetTile);
			if (distance < 0.1f && !targetPlayer->getIsMoving() && !hasTriggeredRestAnimation)
			{
				hasTriggeredRestAnimation = true;
				isWaitingForPlayerArrival = false;

				targetPlayer->setIsResting(true);
				targetPlayer->setRestPlaceTarget(std::make_optional(targetTile));
				targetPlayer->setDirection(DirectionExtensions::GetDirectionFromAngle(this->getAngle()->Z));

				targetPlayer = nullptr;
			}
			else if (distance > 5.0f || (!targetPlayer->getIsMoving() && distance > 1.0f))
			{
				isWaitingForPlayerArrival = false;
				hasTriggeredRestAnimation = false;
				targetPlayer = nullptr;
			}
		}
	}

	void RestPlaceObject::Draw(GameTime *gameTime)
	{
		DrawBoundingBox3D();
	}
}
