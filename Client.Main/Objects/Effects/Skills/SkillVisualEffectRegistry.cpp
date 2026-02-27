#include "SkillVisualEffectRegistry.h"
#include "ISkillVisualEffect.h"
#include "../../../MuGame.h"
#include "../../WorldObject.h"
#include "SkillEffectContext.h"

using namespace Client::Main::Core::Utilities;
using namespace Microsoft::Extensions::Logging;

namespace Client::Main::Objects::Effects::Skills
{

std::unordered_map<unsigned short, ISkillVisualEffect*> SkillVisualEffectRegistry::_effects;
std::optional<ILogger*> SkillVisualEffectRegistry::_logger;
bool SkillVisualEffectRegistry::_initialized = false;

	SkillVisualEffectRegistry::StaticConstructor::StaticConstructor()
	{
		_logger = MuGame::getAppLoggerFactory() == nullptr ? std::nullopt : MuGame::getAppLoggerFactory()->CreateLogger(L"SkillVisualEffectRegistry");
	}

SkillVisualEffectRegistry::StaticConstructor SkillVisualEffectRegistry::staticConstructor;

	void SkillVisualEffectRegistry::Initialize()
	{
		if (_initialized)
		{
			return;
		}

		_initialized = true;
		DiscoverEffects();
	}

//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: public static bool TrySpawn(ushort skillId, SkillEffectContext context, out WorldObject? effect)
	bool SkillVisualEffectRegistry::TrySpawn(unsigned short skillId, SkillEffectContext context, WorldObject *&effect)
	{
		if (!_initialized)
		{
			Initialize();
		}

		TValue factory;
		std::unordered_map<unsigned short, ISkillVisualEffect*>::const_iterator _effects_iterator = _effects.find(skillId);
		if (_effects_iterator != _effects.end())
		{
			factory = _effects_iterator->second;
			try
			{
				effect = factory->CreateEffect(context);
				if (effect != nullptr)
				{
					!_logger ? nullptr : _logger.LogDebug(L"Spawned visual effect for skill {SkillId}: {EffectType}", skillId, effect->GetType()->Name);
					return true;
				}
			}
			catch (const std::runtime_error &ex)
			{
				!_logger ? nullptr : _logger.LogError(ex, L"Error creating visual effect for skill {SkillId}", skillId);
			}
		}
		else
		{
			factory = _effects_iterator->second;
		}

		effect = nullptr;
		return false;
	}

	bool SkillVisualEffectRegistry::HasEffect(unsigned short skillId)
	{
		if (!_initialized)
		{
			Initialize();
		}

		return _effects.find(skillId) != _effects.end();
	}

	std::vector<unsigned short> SkillVisualEffectRegistry::GetRegisteredSkillIds()
	{
		if (!_initialized)
		{
			Initialize();
		}

		return _effects.Keys;
	}

	void SkillVisualEffectRegistry::DiscoverEffects()
	{
		auto assembly = Assembly::GetExecutingAssembly();
		int registered = 0;

		auto effectTypes = assembly->GetTypes().Where([&] (std::any t)
		{
			return !t::IsAbstract && !t::IsInterface;
		})->Where([&] (std::any t)
		{
			typeof(ISkillVisualEffect)->IsAssignableFrom(t);
		})->Where([&] (std::any t)
		{
			t::GetCustomAttributes<SkillVisualEffectAttribute*>().Any();
		});

		for (auto type : *effectTypes)
		{
			try
			{
				auto instance = std::any_cast<ISkillVisualEffect*>(Activator::CreateInstance(type))!;
				auto attributes = type->GetCustomAttributes<SkillVisualEffectAttribute*>();

				for (auto attr : *attributes)
				{
					if (_effects.TryAdd(attr->SkillId, instance))
					{
						registered++;
						!_logger ? nullptr : _logger.LogTrace(L"Registered skill effect: {SkillId} => {Type}", attr->SkillId, type->Name);
					}
					else
					{
						!_logger ? nullptr : _logger.LogWarning(L"Duplicate skill effect for ID {SkillId}: {Type} (already registered)", attr->SkillId, type->Name);
					}
				}
			}
			catch (const std::runtime_error &ex)
			{
				!_logger ? nullptr : _logger.LogError(ex, L"Failed to instantiate skill effect: {Type}", type->Name);
			}
		}

		!_logger ? nullptr : _logger.LogInformation(L"Registered {Count} skill visual effects.", registered);
	}
}
