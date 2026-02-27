#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "GameControl.h"
#include "../Constants.h"
#include <string>
#include <unordered_map>
#include <vector>
#include <deque>
#include <algorithm>
#include <any>
#include <typeinfo>
#include <optional>
#include <type_traits>
#include "stringhelper.h"
#include "tangible_filesystem.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Controls { class TerrainControl; }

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
	// Shared helper for reference comparison in comparers
	class ComparerHelper final
	{
	public:
		template<typename T>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [MethodImpl(MethodImplOptions.AggressiveInlining)] public static int CompareRefs<T>(T a, T b) where T : class
		static int CompareRefs(T a, T b)
		{
		static_assert(std::is_class<T>::value, L"T must be a class");
			if (ReferenceEquals(a, b))
			{
				return 0;
			}
			if (a is nullptr)
			{
				return -1;
			}
			if (b is nullptr)
			{
				return 1;
			}
			return RuntimeHelpers::GetHashCode(a)->CompareTo(RuntimeHelpers::GetHashCode(b));
		}
	};

	// Comparers for sorting world objects by depth
	class WorldObjectDepthAsc final : public IComparer<WorldObject*>
	{
	public:
		static WorldObjectDepthAsc *const Instance;

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [MethodImpl(MethodImplOptions.AggressiveInlining)] public int Compare(WorldObject a, WorldObject b)
		int Compare(WorldObject *a, WorldObject *b);
	};

	class WorldObjectDepthDesc final : public IComparer<WorldObject*>
	{
	public:
		static WorldObjectDepthDesc *const Instance;

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [MethodImpl(MethodImplOptions.AggressiveInlining)] public int Compare(WorldObject a, WorldObject b)
		int Compare(WorldObject *a, WorldObject *b);
	};

	// Optimized comparer that sorts by Model+Texture first, then depth
	// This minimizes state changes and improves GPU cache coherency
	class WorldObjectBatchOptimizedAsc final : public IComparer<WorldObject*>
	{
	public:
		static WorldObjectBatchOptimizedAsc *const Instance;

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [MethodImpl(MethodImplOptions.AggressiveInlining)] public int Compare(WorldObject a, WorldObject b)
		int Compare(WorldObject *a, WorldObject *b);
	};

	class WorldObjectBatchOptimizedDesc final : public IComparer<WorldObject*>
	{
	public:
		static WorldObjectBatchOptimizedDesc *const Instance;

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: [MethodImpl(MethodImplOptions.AggressiveInlining)] public int Compare(WorldObject a, WorldObject b)
		int Compare(WorldObject *a, WorldObject *b);
	};

	/// <summary>
	/// Base class for rendering and managing world objects in a game scene.
	/// </summary>
	class WorldControl : public GameControl
	{
	private:
		std::unordered_map<unsigned short, WalkerObject*> WalkerObjectsById = [];
		std::wstring BackgroundMusicPath;
		std::wstring AmbientSoundPath;
		TerrainControl *Terrain;
		short WorldIndex = 0;
		bool IsSunWorld = true;
		bool EnableShadows = true;
		ChildrenCollection<WorldObject*> *Objects = new ChildrenCollection<WorldObject*>(nullptr);
		std::vector<std::type_info> MapTileObjects = std::vector<std::type_info>(Constants::TERRAIN_SIZE);
		unsigned short MapId = 0;
		std::wstring Name;

		// --- Fields & Constants ---
		int _renderCounter = 0;
		DepthStencilState *_currentDepthState = DepthStencilState::Default;
		static DepthStencilState *const DepthStateDefault;
		static DepthStencilState *const DepthStateDepthRead;


//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly List<WorldObject> _solidBehind = [];
		std::vector<WorldObject*> _solidBehind = [];
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly List<WorldObject> _transparentObjects = [];
		std::vector<WorldObject*> _transparentObjects = [];
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly List<WorldObject> _solidInFront = [];
		std::vector<WorldObject*> _solidInFront = [];
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly List<WalkerObject> _walkers = [];
		std::vector<WalkerObject*> _walkers = [];
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly List<PlayerObject> _players = [];
		std::vector<PlayerObject*> _players = [];
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly List<MonsterObject> _monsters = [];
		std::vector<MonsterObject*> _monsters = [];
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly List<DroppedItemObject> _droppedItems = [];
		std::vector<DroppedItemObject*> _droppedItems = [];
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly Queue<WorldObject> _objectsToInitialize = [];
		std::deque<WorldObject*> _objectsToInitialize = [];
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly List<WorldObject> _visibleObjects = [];
		std::vector<WorldObject*> _visibleObjects = [];
		bool _dirtyVisibleObjects = true;

	public:
		std::unordered_map<unsigned short, WalkerObject*> getWalkerObjectsById() const;

	private:
		ILogger *_logger = ModelObject::getAppLoggerFactory() == nullptr ? nullptr : ModelObject::getAppLoggerFactory()->CreateLogger<WorldControl*>();

		// --- Properties ---

	public:
		std::wstring getBackgroundMusicPath() const;
		void setBackgroundMusicPath(const std::wstring &value);
		std::wstring getAmbientSoundPath() const;
		void setAmbientSoundPath(const std::wstring &value);

		TerrainControl *getTerrain() const;

		short getWorldIndex() const;
		void setWorldIndex(short value);
		bool getIsSunWorld() const;
		void setIsSunWorld(bool value);

		bool getEnableShadows() const;
		void setEnableShadows(bool value);

		ChildrenCollection<WorldObject*> *getObjects() const;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
