#pragma once

#include "WalkerObject.h"
#include "Client.Main.Objects.ModelObject.h"
#include <string>
#include <unordered_set>
#include <vector>
#include <algorithm>
#include <optional>
#include "stringhelper.h"

using namespace Client::Data::BMD;
using namespace Client::Main::Controllers;
using namespace Client::Main::Helpers;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Player;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace Microsoft::Xna::Framework::Graphics;

namespace Client::Main::Objects
{
	class MonsterObject : public WalkerObject
	{
	private:
		bool Blood = true;
		unsigned short LastAttackTargetId = 0;
		std::unordered_set<int> NoneBlendMeshes = std::unordered_set<int>();

		// --- Fields ---
		int _lastActionForIdleSound = -1;
		bool _isFading = false;
		float _fadeTimer = 0.0f;
		float _fadeDuration = 3.5f; // longer fade for smoother disappearance
		float _startZ = 0;
		static constexpr float SinkBelowGround = 30.0f; // how deep to sink below terrain surface
		static constexpr float NameplateHeightOffset = 20.0f;

		float _healthFraction = 1.0f;
		bool _hasHealthFraction = false;
		std::wstring _cachedDisplayName;

		/// <summary>
		/// Determines whether a blood stain should be spawned when the monster dies.
		/// </summary>
	public:
		virtual ~MonsterObject()
		{
			delete _logger;
		}

		bool getBlood() const;
		void setBlood(bool value);

		/// <summary>
		/// Last target id received from server animation packets (used for attack effects).
		/// </summary>
		unsigned short getLastAttackTargetId() const;
		void setLastAttackTargetId(unsigned short value);

		/// <summary>
		/// Set of mesh indices that should NOT use blending (equivalent to NoneBlendMesh = true in original code).
		/// </summary>
		std::unordered_set<int> getNoneBlendMeshes() const;
		void setNoneBlendMeshes(const std::unordered_set<int> &value);

		/// <summary>
		/// Gets the monster's display name defined by <see cref="NpcInfoAttribute"/>.
		/// </summary>
		std::wstring getDisplayName() const override;

		// --- Constructors ---
		MonsterObject();

		void StartDeathFade(float duration = 3.5f);

		/// <summary>
		/// Indicates whether the monster is in its death fade stage.
		/// While true the monster should no longer be considered alive.
		/// </summary>
		bool getIsDead() const;

		// --- Public Methods ---
		void Update(GameTime *gameTime) override;

		void DrawAfter(GameTime *gameTime) override;

		void DrawHoverName() override;

		// --- Protected Virtual Methods for Overriding ---

		/// <summary>
		/// Called when the monster enters idle state.
		/// </summary>
	protected:
		virtual void OnIdle();

		/// <summary>
		/// Called when the monster starts walking.
		/// </summary>
		virtual void OnStartWalk();

		/// <summary>
		/// Called when the monster performs an attack.
		/// </summary>
		/// <param name="attackType">Attack variation index.</param>
	public:
		virtual void OnPerformAttack(int attackType = 1);

		/// <summary>
		/// Called when the monster receives damage.
		/// </summary>
		virtual void OnReceiveDamage();

		/// <summary>
		/// Minimal health/shield update shim to accept server-provided fractions.
		/// Triggers damage reactions and death fade when health reaches zero.
		/// </summary>
		void UpdateHealthFractions(std::optional<float> &healthFraction, std::optional<float> &shieldFraction, std::optional<unsigned int> &healthDamage = std::nullopt, std::optional<unsigned int> &shieldDamage = std::nullopt);

	private:
		void DrawNameplate();

		/// <summary>
		/// Called when the monster’s death animation starts.
		/// </summary>
	public:
		virtual void OnDeathAnimationStart();

		// --- Helper method for setting speed ---
	protected:
		bool IsValidAction(int actionIndex);

		void SetActionSpeed(MonsterActionType actionType, float speed);

		static std::vector<BMDTextureAction*> BuildActionArray(BMD *srcModel, int dstCount, IReadOnlyDictionary<int, int> *map);

		/// <summary>
		/// Returns base PlaySpeed for player actions used by monsters.
		/// Values mirror PlayerObject.InitializeActionSpeeds() and base attack speeds.
		/// </summary>
	private:
		static float GetPlayerActionBaseSpeed(int playerActionIndex);

	protected:
		static std::vector<BMDTextureBone*> BuildBoneArray(BMD *srcModel, int actionCount, IReadOnlyDictionary<int, int> *map);

		ILogger *_logger = ModelObject::getAppLoggerFactory() == nullptr ? nullptr : ModelObject::getAppLoggerFactory()->CreateLogger<MonsterObject*>();

		/// <summary>
		/// Override to support NoneBlendMeshes functionality from original code.
		/// </summary>
		bool IsBlendMesh(int mesh) override;
	};
}
