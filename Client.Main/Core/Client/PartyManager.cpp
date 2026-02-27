#include "PartyManager.h"
#include "../../MuGame.h"

using namespace Microsoft::Extensions::Logging;

namespace Client::Main::Core::Client
{

	unsigned short PartyMemberInfo::getId() const
	{
		return Id;
	}

	void PartyMemberInfo::setId(unsigned short value)
	{
		Id = value;
	}

	unsigned char PartyMemberInfo::getIndex() const
	{
		return Index;
	}

	void PartyMemberInfo::setIndex(unsigned char value)
	{
		Index = value;
	}

	std::wstring PartyMemberInfo::getName() const
	{
		return Name;
	}

	void PartyMemberInfo::setName(const std::wstring &value)
	{
		Name = value;
	}

	unsigned char PartyMemberInfo::getMapId() const
	{
		return MapId;
	}

	void PartyMemberInfo::setMapId(unsigned char value)
	{
		MapId = value;
	}

	unsigned char PartyMemberInfo::getPositionX() const
	{
		return PositionX;
	}

	void PartyMemberInfo::setPositionX(unsigned char value)
	{
		PositionX = value;
	}

	unsigned char PartyMemberInfo::getPositionY() const
	{
		return PositionY;
	}

	void PartyMemberInfo::setPositionY(unsigned char value)
	{
		PositionY = value;
	}

	unsigned int PartyMemberInfo::getCurrentHealth() const
	{
		return CurrentHealth;
	}

	void PartyMemberInfo::setCurrentHealth(unsigned int value)
	{
		CurrentHealth = value;
	}

	unsigned int PartyMemberInfo::getMaximumHealth() const
	{
		return MaximumHealth;
	}

	void PartyMemberInfo::setMaximumHealth(unsigned int value)
	{
		MaximumHealth = value;
	}

	float PartyMemberInfo::getHealthPercentage() const
	{
		return getMaximumHealth() > 0 ? static_cast<float>(getCurrentHealth()) / getMaximumHealth() : 0;
	}

	PartyManager::PartyManager(ILoggerFactory *loggerFactory) : _logger(loggerFactory->CreateLogger<PartyManager*>())
	{
	}

	IReadOnlyCollection<PartyMemberInfo*> *PartyManager::GetPartyMembers()
	{
		return _partyMembers->Values->OrderBy([&] (std::any p)
		{
			p::Index;
		})->ToList();
	}

	void PartyManager::UpdatePartyList(std::vector<PartyMemberInfo*> &members)
	{
		_logger->LogDebug(L"Updating party list with {Count} members.", members.size());
		_partyMembers->Clear();
		for (auto member : members)
		{
			if (_partyMembers->TryAdd(member->getIndex(), member))
			{
				_logger->LogDebug(L"Added party member '{Name}' at index {Index} with ID {Id:X4}", member->getName(), member->getIndex(), member->getId());
			}
			else
			{
				_logger->LogWarning(L"Failed to add party member {Name} at index {Index}", member->getName(), member->getIndex());
			}
		}
		OnPartyUpdated();
	}

	void PartyManager::RemoveMember(unsigned char index)
	{
		TValue member;
		if (_partyMembers->TryRemove(index, member))
		{
			_logger->LogDebug(L"Removed party member '{Name}' at index {Index}", member == nullptr ? nullptr : member->Name, index);
			OnPartyUpdated();
		}
	}

	void PartyManager::UpdateMemberHealth(unsigned char index, float healthPercentage)
	{
		TValue member;
		if (_partyMembers->TryGetValue(index, member))
		{
			unsigned int newHealth = static_cast<unsigned int>(member::MaximumHealth * healthPercentage);
			if (member::CurrentHealth != newHealth)
			{
				member->CurrentHealth = newHealth;
				OnPartyUpdated();
			}
		}
	}

	void PartyManager::UpdateMemberPosition(unsigned short id, unsigned char x, unsigned char y)
	{
		auto member = _partyMembers->Values->FirstOrDefault([&] (std::any m)
		{
			return m->Id == id;
		});
		if (member != nullptr)
		{
			if (member->PositionX != x || member->PositionY != y)
			{
				member->PositionX = x;
				member->PositionY = y;
				OnPartyUpdated();
			}
		}
	}

	void PartyManager::UpdateMemberMap(unsigned short id, unsigned short newMapId)
	{
		auto member = _partyMembers->Values->FirstOrDefault([&] (std::any m)
		{
			return m->Id == id;
		});
		if (member != nullptr)
		{
			if (member->MapId != newMapId)
			{
				member->MapId = static_cast<unsigned char>(newMapId);
				OnPartyUpdated();
			}
		}
	}

	void PartyManager::ClearParty()
	{
		if (_partyMembers->IsEmpty)
		{
			return;
		}
		_partyMembers->Clear();
		OnPartyUpdated();
	}

	void PartyManager::OnPartyUpdated()
	{
		_logger->LogTrace(L"Invoking PartyUpdated event.");
		MuGame::ScheduleOnMainThread([&] ()
		{
			return PartyUpdated == nullptr ? nullptr : PartyUpdated::Invoke();
		});
	}

	bool PartyManager::IsPartyActive()
	{
		return _partyMembers->Count > 1;
	}

	bool PartyManager::IsMember(unsigned short id)
	{
		return _partyMembers->Values->Any([&] (std::any m)
		{
			return m->Id == id;
		});
	}

	float PartyManager::GetHealthPercentage(unsigned short id)
	{
		auto member = _partyMembers->Values->FirstOrDefault([&] (std::any m)
		{
			return m->Id == id;
		});
		return member == nullptr ? nullptr : (member->HealthPercentage != nullptr) ? member->HealthPercentage : 0.0f;
	}
}
