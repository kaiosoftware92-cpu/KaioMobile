#include "CursorObject.h"

using namespace Client::Main::Objects::Effects;
using namespace Microsoft::Xna::Framework;

namespace Client::Main::Objects
{

//C# TO C++ CONVERTER TODO TASK: There is no equivalent in C++ to the 'async' keyword:
//ORIGINAL LINE: public override async Task Load()
	Task *CursorObject::Load()
	{
		setScale(0.7f);
		MoveTargetPostEffectObject tempVar();
		getChildren()->Add(&tempVar);
//C# TO C++ CONVERTER TODO TASK: There is no equivalent to 'await' in C++:
		await WorldObject::Load();
	}

	void CursorObject::Update(GameTime *gameTime)
	{
		if (_visibleTime > 0)
		{
			_visibleTime -= gameTime->ElapsedGameTime.Milliseconds;
			setAlpha(_visibleTime / 1500.0f);
		}
		else if (!getHidden())
		{
			setHidden(true);
		}

		WorldObject::Update(gameTime);
	}

	void CursorObject::OnPositionChanged()
	{
		WorldObject::OnPositionChanged();
		setHidden(false);
		_visibleTime = 1500.0f;
		setAlpha(1.0f);
	}
}
