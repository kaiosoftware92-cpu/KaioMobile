//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "WorldObject.h"
#include "../MuGame.h"
#include "WalkerObject.h"
#include "../Constants.h"
#include "MonsterObject.h"
#include "NPCObject.h"
#include "Player/PlayerObject.h"

using namespace Client::Main::Controllers;
using namespace Client::Main::Controls;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Graphics;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Client::Main::Scenes;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;
using namespace static LEA::Symmetric::Lea;

namespace Client::Main::Objects
{

int WorldObject::TotalSkippedUpdates = 0;
int WorldObject::TotalUpdatesPerformed = 0;

	float WorldObject::getDepth() const
	{
		return getPosition()->Y + getPosition()->Z;
	}

	bool WorldObject::getAffectedByTransparency() const
	{
		return AffectedByTransparency;
	}

	void WorldObject::setAffectedByTransparency(bool value)
	{
		AffectedByTransparency = value;
	}

	bool WorldObject::getIsTransparent() const
	{
		return IsTransparent;
	}

	void WorldObject::setIsTransparent(bool value)
	{
		IsTransparent = value;
	}

	int WorldObject::getRenderOrder() const
	{
		return RenderOrder;
	}

	void WorldObject::setRenderOrder(int value)
	{
		RenderOrder = value;
	}

	DepthStencilState *WorldObject::getDepthState() const
	{
		return DepthState;
	}

	void WorldObject::setDepthState(DepthStencilState *value)
	{
		DepthState = value;
	}

const std::vector<int> WorldObject::BoundingBoxIndices = {0, 1, 1, 2, 2, 3, 3, 0, 4, 5, 5, 6, 6, 7, 7, 4, 0, 4, 1, 5, 2, 6, 3, 7};
int WorldObject::_globalFrameCounter = 0;
int WorldObject::_hoverFrame = -1;
int WorldObject::_hoverChecksThisFrame = 0;

	int WorldObject::getTotalSkippedUpdates()
	{
		return TotalSkippedUpdates;
	}

	void WorldObject::setTotalSkippedUpdates(int value)
	{
		TotalSkippedUpdates = value;
	}

	int WorldObject::getTotalUpdatesPerformed()
	{
		return TotalUpdatesPerformed;
	}

	void WorldObject::setTotalUpdatesPerformed(int value)
	{
		TotalUpdatesPerformed = value;
	}

int WorldObject::_lastResetTime = Environment::TickCount;

	std::wstring WorldObject::GetOptimizationStats()
	{
		int total = getTotalSkippedUpdates() + getTotalUpdatesPerformed();
		if (total == 0)
		{
			return L"No updates tracked yet";
		}

		float skipPercentage = (getTotalSkippedUpdates() / static_cast<float>(total)) * 100.0f;
		return std::wstring::Format(L"Updates: {0}, Skipped: {1} ({2:F1}%)", getTotalUpdatesPerformed(), getTotalSkippedUpdates(), skipPercentage);
	}

	bool WorldObject::getLinkParentAnimation() const
	{
		return LinkParentAnimation;
	}

	void WorldObject::setLinkParentAnimation(bool value)
	{
		LinkParentAnimation = value;
	}

	ChildrenCollection<WorldObject*> *WorldObject::getChildren() const
	{
		return Children;
	}

	void WorldObject::setChildren(ChildrenCollection<WorldObject*> *value)
	{
		Children = value;
	}

	WorldObject *WorldObject::getParent() const
	{
		return _parent;
	}

	void WorldObject::setParent(WorldObject *value)
	{
		if (_parent != value)
		{
			auto prev = _parent;
			_parent = value;
			OnParentChanged(value, prev);
		}
	}

	BoundingBox *WorldObject::getBoundingBoxLocal() const
	{
		return _boundingBoxLocal;
	}

	void WorldObject::setBoundingBoxLocal(BoundingBox *value)
	{
		if (_boundingBoxLocal != value)
		{
			_boundingBoxLocal = value;
			OnBoundingBoxLocalChanged();
		}
	}

	BoundingBox *WorldObject::getBoundingBoxWorld() const
	{
		return BoundingBoxWorld;
	}

	void WorldObject::setBoundingBoxWorld(BoundingBox *value)
	{
		BoundingBoxWorld = value;
	}

	GameControlStatus WorldObject::getStatus() const
	{
		return _status;
	}

	void WorldObject::setStatus(GameControlStatus value)
	{
		if (_status != value)
		{
			_status = value;
			OnStatusChanged();
		}
	}

	bool WorldObject::getHidden() const
	{
		return _hidden;
	}

	void WorldObject::setHidden(bool value)
	{
		if (_hidden != value)
		{
			_hidden = value;
			OnHiddenChanged();
		}
	}

	std::wstring WorldObject::getObjectName() const
	{
		return GetType()->Name;
	}

	std::wstring WorldObject::getDisplayName() const
	{
		return getObjectName();
	}

	BlendState *WorldObject::getBlendState() const
	{
		return BlendState;
	}

	void WorldObject::setBlendState(BlendState *value)
	{
		BlendState = value;
	}

	float WorldObject::getAlpha() const
	{
		return Alpha;
	}

	void WorldObject::setAlpha(float value)
	{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
