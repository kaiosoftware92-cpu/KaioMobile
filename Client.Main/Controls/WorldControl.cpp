//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "WorldControl.h"
#include "TerrainControl.h"
#include "../MuGame.h"
#include "../Objects/WorldObjectFactory.h"
#include "UI/Game/BloodCastleTimeControl.h"
#include "WalkableWorldControl.h"
#include "../Helpers/SpriteBatchScope.h"

using namespace Client::Data::ATT;
using namespace Client::Data::CAP;
using namespace Client::Data::OBJS;
using namespace Client::Main::Controllers;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Graphics;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Client::Main::Objects;
using namespace Client::Main::Objects::Effects;
using namespace Client::Main::Objects::Player;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Controls
{

WorldObjectDepthAsc *const WorldObjectDepthAsc::Instance = new WorldObjectDepthAsc();

	int WorldObjectDepthAsc::Compare(WorldObject *a, WorldObject *b)
	{
		int cmp = a->getDepth().CompareTo(b->getDepth());
		if (cmp != 0)
		{
			return cmp;
		}

		// Tie-break for deterministic ordering (prevents flicker when many objects share the same depth).
		return a->NetworkId->CompareTo(b->NetworkId);
	}

WorldObjectDepthDesc *const WorldObjectDepthDesc::Instance = new WorldObjectDepthDesc();

	int WorldObjectDepthDesc::Compare(WorldObject *a, WorldObject *b)
	{
		int cmp = b->getDepth().CompareTo(a->getDepth());
		if (cmp != 0)
		{
			return cmp;
		}

		// Tie-break for deterministic ordering (prevents flicker when many objects share the same depth).
		return b->NetworkId->CompareTo(a->NetworkId);
	}

WorldObjectBatchOptimizedAsc *const WorldObjectBatchOptimizedAsc::Instance = new WorldObjectBatchOptimizedAsc();

	int WorldObjectBatchOptimizedAsc::Compare(WorldObject *a, WorldObject *b)
	{
		ModelObject *mb = dynamic_cast<ModelObject*>(b);
		ModelObject *ma = dynamic_cast<ModelObject*>(a);
		if (ma != nullptr && mb != nullptr)
		{
			// Prioritize by texture and blend state to minimize state changes
			int texCmp = ComparerHelper::CompareRefs(ma->GetSortTextureHint(), mb->GetSortTextureHint());
			if (texCmp != 0)
			{
				return texCmp;
			}

			int blendCmp = ComparerHelper::CompareRefs(ma->getBlendState(), mb->getBlendState());
			if (blendCmp != 0)
			{
				return blendCmp;
			}

			int modelCmp = ComparerHelper::CompareRefs(ma->getModel(), mb->getModel());
			if (modelCmp != 0)
			{
				return modelCmp;
			}
		}

		// Then by depth for correct rendering order
		int depthCmp = a->getDepth().CompareTo(b->getDepth());
		if (depthCmp != 0)
		{
			return depthCmp;
		}

		return a->NetworkId->CompareTo(b->NetworkId);
	}

WorldObjectBatchOptimizedDesc *const WorldObjectBatchOptimizedDesc::Instance = new WorldObjectBatchOptimizedDesc();

	int WorldObjectBatchOptimizedDesc::Compare(WorldObject *a, WorldObject *b)
	{
		ModelObject *mb = dynamic_cast<ModelObject*>(b);
		ModelObject *ma = dynamic_cast<ModelObject*>(a);
		if (ma != nullptr && mb != nullptr)
		{
			// Prioritize by texture and blend state to minimize state changes
			int texCmp = ComparerHelper::CompareRefs(ma->GetSortTextureHint(), mb->GetSortTextureHint());
			if (texCmp != 0)
			{
				return texCmp;
			}

			int blendCmp = ComparerHelper::CompareRefs(ma->getBlendState(), mb->getBlendState());
			if (blendCmp != 0)
			{
				return blendCmp;
			}

			int modelCmp = ComparerHelper::CompareRefs(ma->getModel(), mb->getModel());
			if (modelCmp != 0)
			{
				return modelCmp;
			}
		}

		// Then by depth (descending) for correct rendering order
		int depthCmp = b->getDepth().CompareTo(a->getDepth());
		if (depthCmp != 0)
		{
			return depthCmp;
		}

		return b->NetworkId->CompareTo(a->NetworkId);
	}

DepthStencilState *const WorldControl::DepthStateDefault = DepthStencilState::Default;
DepthStencilState *const WorldControl::DepthStateDepthRead = DepthStencilState::DepthRead;

	std::unordered_map<unsigned short, WalkerObject*> WorldControl::getWalkerObjectsById() const
	{
		return WalkerObjectsById;
	}

	std::wstring WorldControl::getBackgroundMusicPath() const
	{
		return BackgroundMusicPath;
	}

	void WorldControl::setBackgroundMusicPath(const std::wstring &value)
	{
		BackgroundMusicPath = value;
	}

	std::wstring WorldControl::getAmbientSoundPath() const
	{
		return AmbientSoundPath;
	}

	void WorldControl::setAmbientSoundPath(const std::wstring &value)
	{
		AmbientSoundPath = value;
	}

	TerrainControl *WorldControl::getTerrain() const
	{
		return Terrain;
	}

	short WorldControl::getWorldIndex() const
	{
		return WorldIndex;
	}

	void WorldControl::setWorldIndex(short value)
	{
		WorldIndex = value;
	}

	bool WorldControl::getIsSunWorld() const
	{
		return IsSunWorld;
	}

	void WorldControl::setIsSunWorld(bool value)
	{
		IsSunWorld = value;
	}

	bool WorldControl::getEnableShadows() const
	{
		return EnableShadows;
	}

	void WorldControl::setEnableShadows(bool value)
	{
		EnableShadows = value;
	}

	ChildrenCollection<WorldObject*> *WorldControl::getObjects() const
	{
		return Objects;
	}

	void WorldControl::setObjects(ChildrenCollection<WorldObject*> *value)
	{
		Objects = value;
	}

	IReadOnlyList<WalkerObject*> *WorldControl::getWalkers() const
	{
		return _walkers;
	}

	IReadOnlyList<PlayerObject*> *WorldControl::getPlayers() const
	{
		return _players;
	}

	IReadOnlyList<MonsterObject*> *WorldControl::getMonsters() const
	{
		return _monsters;
	}

	IReadOnlyList<DroppedItemObject*> *WorldControl::getDroppedItems() const
	{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
