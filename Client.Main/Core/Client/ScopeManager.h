#pragma once

#include <string>
#include <vector>
#include <stack>
#include <limits>
#include <optional>
#include <mutex>
#include "stringhelper.h"
#include "stringbuilder.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace Client::Main::Core::Client { class CharacterState; }

using namespace Microsoft::Extensions::Logging;
using namespace Client::Main::Core::Models; // For ScopeObject and derived types
using namespace Client::Main::Core::Utilities;
using namespace MUnique::OpenMU::Network::Packets;

namespace Client::Main::Core::Client
{
	/// <summary>
	/// Manages objects that are currently within the player's scope of view or interaction range.
	/// This class is responsible for tracking players, NPCs, items, and money that are visible to the client.
	/// </summary>
	class ScopeManager
	{
	private:
		ILogger<ScopeManager*> *const _logger;
		CharacterState *const _characterState; // Needed for position-based calculations to determine proximity
		ConcurrentDictionary<unsigned short, ScopeObject*> *const _objectsInScope = new ConcurrentDictionary<unsigned short, ScopeObject*>(); // Thread-safe dictionary to store objects in scope, using masked IDs as keys
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly Stack<PlayerScopeObject> _playerPool = new();
		std::stack<PlayerScopeObject*> _playerPool = std::stack<PlayerScopeObject*>();
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly Stack<NpcScopeObject> _npcPool = new();
		std::stack<NpcScopeObject*> _npcPool = std::stack<NpcScopeObject*>();
//C# TO C++ CONVERTER WARNING: C++ has no equivalent to a 'readonly' collection which allows modification of internal state:
//ORIGINAL LINE: private readonly Stack<MoneyScopeObject> _moneyPool = new();
		std::stack<MoneyScopeObject*> _moneyPool = std::stack<MoneyScopeObject*>();
		std::mutex _poolLock;

		/// <summary>
		/// Initializes a new instance of the <see cref="ScopeManager"/> class.
		/// </summary>
		/// <param name="loggerFactory">The logger factory used to create a logger for this scope manager.</param>
		/// <param name="characterState">The character state which provides information about the player's current status and position.</param>
	public:
		virtual ~ScopeManager()
		{
			delete _logger;
			delete _characterState;
			delete _objectsInScope;
		}

		ScopeManager(ILoggerFactory *loggerFactory, CharacterState *characterState);

		/// <summary>
		/// Adds or updates a player object in the scope.
		/// If a player with the same masked ID already exists, its information is updated; otherwise, a new player is added.
		/// </summary>
		/// <param name="maskedId">The masked ID of the player.</param>
		/// <param name="rawId">The raw ID of the player.</param>
		/// <param name="x">The X-coordinate of the player's position.</param>
		/// <param name="y">The Y-coordinate of the player's position.</param>
		/// <param name="name">The name of the player.</param>
		void AddOrUpdatePlayerInScope(unsigned short maskedId, unsigned short rawId, unsigned char x, unsigned char y, const std::wstring &name);

		/// <summary>
		/// Adds or updates an NPC object in the scope.
		/// If an NPC with the same masked ID already exists, its information is updated; otherwise, a new NPC is added.
		/// </summary>
		/// <param name="maskedId">The masked ID of the NPC.</param>
		/// <param name="rawId">The raw ID of the NPC.</param>
		/// <param name="x">The X-coordinate of the NPC's position.</param>
		/// <param name="y">The Y-coordinate of the NPC's position.</param>
		/// <param name="typeNumber">The type number of the NPC.</param>
		/// <param name="name">The optional name of the NPC.</param>
		void AddOrUpdateNpcInScope(unsigned short maskedId, unsigned short rawId, unsigned char x, unsigned char y, unsigned short typeNumber, const std::wstring &name = L"");

		/// <summary>
		/// Adds or updates an item object in the scope.
		/// If an item with the same masked ID already exists, its information is updated; otherwise, a new item is added.
		/// </summary>
		/// <param name="maskedId">The masked ID of the item.</param>
		/// <param name="rawId">The raw ID of the item.</param>
		/// <param name="x">The X-coordinate of the item's position.</param>
		/// <param name="y">The Y-coordinate of the item's position.</param>
		/// <param name="itemData">The raw data of the item.</param>
		void AddOrUpdateItemInScope(unsigned short maskedId, unsigned short rawId, unsigned char x, unsigned char y, ReadOnlySpan<unsigned char> *itemData);

		/// <summary>
		/// Adds or updates money object in the scope.
		/// If money with the same masked ID already exists, its information is updated; otherwise, new money is added.
		/// </summary>
		/// <param name="maskedId">The masked ID of the money.</param>
		/// <param name="rawId">The raw ID of the money.</param>
		/// <param name="x">The X-coordinate of the money's position.</param>
		/// <param name="y">The Y-coordinate of the money's position.</param>
		/// <param name="amount">The amount of money.</param>
		void AddOrUpdateMoneyInScope(unsigned short maskedId, unsigned short rawId, unsigned char x, unsigned char y, unsigned int amount);

		/// <summary>
		/// Removes an object from the scope based on its masked ID.
		/// </summary>
		/// <param name="maskedId">The masked ID of the object to remove.</param>
		/// <returns><c>true</c> if the object was successfully removed; otherwise, <c>false</c>.</returns>
		bool RemoveObjectFromScope(unsigned short maskedId);

		/// <summary>
		/// Tries to update the position of an object in the scope.
		/// </summary>
		/// <param name="maskedId">The masked ID of the object to update.</param>
		/// <param name="x">The new X-coordinate.</param>
		/// <param name="y">The new Y-coordinate.</param>
		/// <returns><c>true</c> if the object's position was updated; otherwise, <c>false</c> if the object was not found in scope.</returns>
		bool TryUpdateScopeObjectPosition(unsigned short maskedId, unsigned char x, unsigned char y);

		// ---------- Pools ----------
	private:
		PlayerScopeObject *RentPlayer(unsigned short maskedId, unsigned short rawId, unsigned char x, unsigned char y, const std::wstring &name);

		NpcScopeObject *RentNpc(unsigned short maskedId, unsigned short rawId, unsigned char x, unsigned char y, unsigned short typeNumber, const std::wstring &name);

		MoneyScopeObject *RentMoney(unsigned short maskedId, unsigned short rawId, unsigned char x, unsigned char y, unsigned int amount);

		void ReturnScopeObject(ScopeObject *obj);

		/// <summary>
		/// Checks if the scope contains an object with the specified masked ID.
		/// </summary>
		/// <param name="maskedId">The masked ID to check for.</param>
		/// <returns><c>true</c> if an object with the given ID is in the scope; otherwise, <c>false</c>.</returns>
	public:
		bool ScopeContains(unsigned short maskedId);

		/// <summary>
		/// Gets all objects in the scope of a specific type.
		/// </summary>
		/// <param name="type">The <see cref="ScopeObjectType"/> to filter by.</param>
		/// <returns>An enumerable collection of <see cref="ScopeObject"/> of the specified type.</returns>
		std::vector<ScopeObject*> GetScopeItems(ScopeObjectType type);

		/// <summary>
		/// Gets a scope object by its masked ID.
		/// </summary>
		/// <param name="maskedId">The masked ID of the object to retrieve.</param>
		/// <returns>The scope object if found, otherwise <c>null</c>.</returns>
		ScopeObject *GetScopeObjectByMaskedId(unsigned short maskedId);

		/// <summary>
		/// Clears only dropped items and money from scope during map transitions.
		/// This handles cases where server doesn't send OutOfScope packets for items during warp.
		/// </summary>
		void ClearDroppedItemsFromScope();

		/// <summary>
		/// Clears the scope, removing all objects. Optionally keeps the player's own character in scope.
		/// </summary>
		/// <param name="clearSelf">If set to <c>true</c>, clears even the player's own character from scope. Default is <c>false</c>.</param>
		void ClearScope(bool clearSelf = false);

		/// <summary>
		/// Gets a formatted string representation of all objects currently in scope.
		/// </summary>
		/// <returns>A string that lists all objects in scope, using their <see cref="ScopeObject.ToString()"/> representation.</returns>
		std::wstring GetScopeListDisplay();

		/// <summary>
		/// Tries to get the name of a scope object based on its raw ID.
		/// </summary>
		/// <param name="rawId">The raw ID of the object.</param>
		/// <param name="name">When this method returns, contains the name of the object, or <c>null</c> if the object is not found or has no name.</param>
		/// <returns><c>true</c> if the object's name was successfully retrieved; otherwise, <c>false</c>.</returns>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in C++:
//ORIGINAL LINE: public bool TryGetScopeObjectName(ushort rawId, [System.Diagnostics.CodeAnalysis.MaybeNullWhen(false)] out string name)
		bool TryGetScopeObjectName(unsigned short rawId, std::wstring &name);

		/// <summary>
		/// Finds the raw ID of the nearest pickupable item (Item or Money) in scope.
		/// </summary>
		/// <param name="outOfRange">Set to true if an item was found but is out of pickup range.</param>
		/// <returns>The raw ID of the nearest pickupable item, or <c>null</c> if no items or money are in pickup range.</returns>
		std::optional<unsigned short> FindNearestPickupItemRawId(bool &outOfRange);

		/// <summary>
		/// Finds the raw ID of the nearest pickupable item (Item or Money) in scope.
		/// </summary>
		/// <returns>The raw ID of the nearest pickupable item, or <c>null</c> if no items or money are in pickup range.</returns>
		std::optional<unsigned short> FindNearestPickupItemRawId();

		/// <summary>
		/// Calculates the squared distance between two points.
		/// </summary>
		/// <param name="x1">The X-coordinate of the first point.</param>
		/// <param name="y1">The Y-coordinate of the first point.</param>
		/// <param name="x2">The X-coordinate of the second point.</param>
		/// <param name="y2">The Y-coordinate of the second point.</param>
		/// <returns>The squared distance between the two points.</returns>
	private:
		static double DistanceSquared(double x1, double y1, double x2, double y2);
	};
}
