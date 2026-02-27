#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include <string>
#include "stringhelper.h"

using namespace MUnique::OpenMU::Network::Packets; // For CharacterClassNumber
using namespace Client::Main::Core::Utilities;

namespace Client::Main::Core::Models
{
	/// <summary>
	/// Enumeration defining the types of objects that can be in the scope of the player.
	/// </summary>
	enum class ScopeObjectType
	{
		Player, // Represents another player character
		Npc, // Represents a Non-Player Character, like a shop keeper or quest giver
		Monster, // Represents a Monster, an enemy character
		Item, // Represents an Item dropped on the ground
		Money // Represents Zen, the in-game currency, dropped on the ground
	};

	/// <summary>
	/// Abstract base class for all objects that can be in the player's scope.
	/// Provides common properties and methods for all scope objects.
	/// </summary>
	class ScopeObject
	{
	private:
		unsigned short Id = 0;
		unsigned short RawId = 0;
		unsigned char PositionX = 0;
		unsigned char PositionY = 0;
		DateTime LastUpdate = DateTime::UtcNow;

		// Properties

		/// <summary>
		/// Gets the masked identifier of the scope object. This ID is used as a key in the scope management.
		/// </summary>
	public:
		unsigned short getId() const;
		void setId(unsigned short value);

		/// <summary>
		/// Gets the original raw identifier of the scope object as received from the server.
		/// </summary>
		unsigned short getRawId() const;
		void setRawId(unsigned short value);

		/// <summary>
		/// Gets or sets the X-coordinate of the object's position on the map.
		/// </summary>
		unsigned char getPositionX() const;
		void setPositionX(unsigned char value);

		/// <summary>
		/// Gets or sets the Y-coordinate of the object's position on the map.
		/// </summary>
		unsigned char getPositionY() const;
		void setPositionY(unsigned char value);

		/// <summary>
		/// Gets the type of the scope object. Must be implemented by derived classes.
		/// </summary>
		virtual ScopeObjectType getObjectType() const = 0;

		/// <summary>
		/// Gets or sets the timestamp of the last update received for this scope object.
		/// </summary>
		DateTime getLastUpdate() const;
		void setLastUpdate(DateTime value);

		// Constructors

		/// <summary>
		/// Initializes a new instance of the <see cref="ScopeObject"/> class.
		/// </summary>
		/// <param name="maskedId">The masked identifier of the scope object.</param>
		/// <param name="rawId">The raw identifier of the scope object.</param>
		/// <param name="x">The X-coordinate of the object's position.</param>
		/// <param name="y">The Y-coordinate of the object's position.</param>
	protected:
		ScopeObject(unsigned short maskedId, unsigned short rawId, unsigned char x, unsigned char y);

		// Methods

		/// <inheritdoc />
	public:
		std::wstring ToString();
	};

	/// <summary>
	/// Represents a player character object within the scope.
	/// Inherits from <see cref="ScopeObject"/> and adds player-specific properties.
	/// </summary>
	class PlayerScopeObject : public ScopeObject
	{
	private:
		std::wstring Name;
		CharacterClassNumber *Class;
		ReadOnlyMemory<unsigned char> *AppearanceData;

		// Properties
	public:
		std::wstring getName() const;
		void setName(const std::wstring &value);
		CharacterClassNumber *getClass() const;
		void setClass(CharacterClassNumber *value);
		ReadOnlyMemory<unsigned char> *getAppearanceData() const;
		void setAppearanceData(ReadOnlyMemory<unsigned char> *value);

		ScopeObjectType getObjectType() const override;

		// Constructors
		PlayerScopeObject(unsigned short maskedId, unsigned short rawId, unsigned char x, unsigned char y, const std::wstring &name, CharacterClassNumber *cls = CharacterClassNumber::DarkWizard, ReadOnlyMemory<unsigned char> *appearanceData = nullptr);

		void Reset(unsigned short maskedId, unsigned short rawId, unsigned char x, unsigned char y, const std::wstring &name, CharacterClassNumber *cls, ReadOnlyMemory<unsigned char> *appearanceData);

		// Methods
		std::wstring ToString();
	};

	/// <summary>
	/// Represents a Non-Player Character (NPC) or Monster object within the scope.
	/// Inherits from <see cref="ScopeObject"/> and adds NPC-specific properties.
	/// </summary>
	class NpcScopeObject : public ScopeObject // Also used for Monsters, as they share similar properties
	{
	private:
		std::wstring Name;
		unsigned short TypeNumber = 0;
		unsigned char Direction = 0;

		// Properties

		/// <summary>
		/// Gets or sets the name of the NPC, can be null or empty if the NPC has no specific name.
		/// </summary>
	public:
		std::wstring getName() const;
		void setName(const std::wstring &value);

		/// <summary>
		/// Gets or sets the type number of the NPC, identifying its specific kind.
		/// </summary>
		unsigned short getTypeNumber() const;
		void setTypeNumber(unsigned short value);
		unsigned char getDirection() const;
		void setDirection(unsigned char value);

		/// <inheritdoc />
		ScopeObjectType getObjectType() const override;

		// Constructors

		/// <summary>
		/// Initializes a new instance of the <see cref="NpcScopeObject"/> class.
		/// </summary>
		/// <param name="maskedId">The masked identifier of the NPC scope object.</param>
		/// <param name="rawId">The raw identifier of the NPC scope object.</param>
		/// <param name="x">The X-coordinate of the NPC's position.</param>
		/// <param name="y">The Y-coordinate of the NPC's position.</param>
		/// <param name="typeNumber">The type number of the NPC.</param>
		/// <param name="name">The optional name of the NPC.</param>
		NpcScopeObject(unsigned short maskedId, unsigned short rawId, unsigned char x, unsigned char y, unsigned short typeNumber, const std::wstring &name = L"");

		void Reset(unsigned short maskedId, unsigned short rawId, unsigned char x, unsigned char y, unsigned short typeNumber, const std::wstring &name = L"");

		// Methods

		/// <inheritdoc />
		std::wstring ToString();
	};

	/// <summary>
	/// Represents an Item object dropped on the ground within the scope.
	/// Inherits from <see cref="ScopeObject"/> and adds item-specific properties.
	/// </summary>
	class ItemScopeObject : public ScopeObject
	{
	private:
		std::wstring ItemDescription;
		ReadOnlyMemory<unsigned char> *ItemData;

		// Properties

		/// <summary>
		/// Gets the description of the item, usually its name and basic attributes.
		/// </summary>
	public:
		std::wstring getItemDescription() const;

		/// <summary>
		/// Gets the original item data as received from the server.
		/// </summary>
		ReadOnlyMemory<unsigned char> *getItemData() const;

		/// <inheritdoc />
		ScopeObjectType getObjectType() const override;

		// Constructors

		/// <summary>
		/// Initializes a new instance of the <see cref="ItemScopeObject"/> class.
		/// </summary>
		/// <param name="maskedId">The masked identifier of the item scope object.</param>
		/// <param name="rawId">The raw identifier of the item scope object.</param>
		/// <param name="x">The X-coordinate of the item's position.</param>
		/// <param name="y">The Y-coordinate of the item's position.</param>
		/// <param name="itemData">The raw data of the item.</param>
		ItemScopeObject(unsigned short maskedId, unsigned short rawId, unsigned char x, unsigned char y, ReadOnlySpan<unsigned char> *itemData);

		// Methods

		/// <inheritdoc />
		std::wstring ToString();
	};

	/// <summary>
	/// Represents a Money (Zen) object dropped on the ground within the scope.
	/// Inherits from <see cref="ScopeObject"/> and adds money-specific properties.
	/// </summary>
	class MoneyScopeObject : public ScopeObject
	{
	private:
		unsigned int Amount = 0;

		// Properties

		/// <summary>
		/// Gets or sets the amount of money (Zen) this object represents.
		/// </summary>
	public:

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
