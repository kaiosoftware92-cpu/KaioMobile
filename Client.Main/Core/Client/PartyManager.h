#pragma once

#include <string>
#include <vector>
#include "tangible_event.h"

using namespace Microsoft::Extensions::Logging;

namespace Client::Main::Core::Client
{
	class PartyMemberInfo
	{
	private:
		unsigned short Id = 0;
		unsigned char Index = 0;
		std::wstring Name;
		unsigned char MapId = 0;
		unsigned char PositionX = 0;
		unsigned char PositionY = 0;
		unsigned int CurrentHealth = 0;
		unsigned int MaximumHealth = 0;

	public:
		unsigned short getId() const;
		void setId(unsigned short value);
		unsigned char getIndex() const;
		void setIndex(unsigned char value);
		std::wstring getName() const;
		void setName(const std::wstring &value);
		unsigned char getMapId() const;
		void setMapId(unsigned char value);
		unsigned char getPositionX() const;
		void setPositionX(unsigned char value);
		unsigned char getPositionY() const;
		void setPositionY(unsigned char value);
		unsigned int getCurrentHealth() const;
		void setCurrentHealth(unsigned int value);
		unsigned int getMaximumHealth() const;
		void setMaximumHealth(unsigned int value);
		float getHealthPercentage() const;
	};

	class PartyManager
	{
	private:
		ILogger<PartyManager*> *const _logger;
		ConcurrentDictionary<unsigned char, PartyMemberInfo*> *const _partyMembers = new ConcurrentDictionary<unsigned char, PartyMemberInfo*>();

	public:
		TangibleEvent<System.Action> *PartyUpdated = new TangibleEvent<System.Action>();

		virtual ~PartyManager()
		{
			delete _logger;
			delete _partyMembers;
		}

		PartyManager(ILoggerFactory *loggerFactory);

		IReadOnlyCollection<PartyMemberInfo*> *GetPartyMembers();

		void UpdatePartyList(std::vector<PartyMemberInfo*> &members);

		void RemoveMember(unsigned char index);

		void UpdateMemberHealth(unsigned char index, float healthPercentage);

		void UpdateMemberPosition(unsigned short id, unsigned char x, unsigned char y);

		void UpdateMemberMap(unsigned short id, unsigned short newMapId);

		void ClearParty();

	private:
		void OnPartyUpdated();

	public:
		bool IsPartyActive();

		bool IsMember(unsigned short id);

		float GetHealthPercentage(unsigned short id);
	};
}
