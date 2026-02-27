//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "SkillDefinitions.h"

namespace Client::Data::BMD
{

std::unordered_map<int, int> SkillDefinitions::SkillAnimations = BuildSkillAnimations();
std::unordered_map<int, std::wstring> SkillDefinitions::SkillSounds = BuildSkillSounds();

	SkillType SkillDefinitions::GetSkillType(int skillId)
	{
		std::any type;
		return SkillTypes::TryGetValue(skillId, type) ? type : SkillType::Target;
	}

	int SkillDefinitions::GetSkillAnimation(int skillId)
	{
		TValue animId;
		std::unordered_map<int, int>::const_iterator SkillAnimations_iterator = SkillAnimations.find(skillId);
		return SkillAnimations_iterator != SkillAnimations.end() ? animId : -1;
		animId = SkillAnimations_iterator->second;
	}

//C# TO C++ CONVERTER WARNING: Nullable reference types have no equivalent in C++:
//ORIGINAL LINE: public static string? GetSkillSound(int skillId)
	std::wstring SkillDefinitions::GetSkillSound(int skillId)
	{
		TValue soundPath;
		std::unordered_map<int, std::wstring>::const_iterator SkillSounds_iterator = SkillSounds.find(skillId);
		return SkillSounds_iterator != SkillSounds.end() ? soundPath : L"";
		soundPath = SkillSounds_iterator->second;
	}

	std::unordered_map<int, int> SkillDefinitions::BuildSkillAnimations()
	{
		auto map = std::unordered_map<int, int>();

//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//		void Add(int skillId, int animationId)
	//			{
	//				if (!map.TryAdd(skillId, animationId))
	//				{
	//					// Prefer the first mapping we encountered (matches Main 5.2 behaviour).
	//					return;
	//				}
	//			}

		// WARRIOR/KNIGHT SKILLS
		Add(22, 63); // Cyclone → PlayerAttackSkillSword4
		Add(19, 62); // Falling Slash → PlayerAttackSkillWheel
		Add(43, 71); // Death Stab → PlayerAttackDeathstab
		Add(41, 65); // Twisting Slash → PlayerAttackSkillWheel
		Add(42, 66); // Rageful Blow → PlayerAttackSkillFuryStrike

		// WIZARD/SUMMONER SKILLS
		Add(6, 151); // Teleport → PlayerSkillTeleport
		Add(10, 154); // HellFire → PlayerSkillHell
		Add(13, 154); // Cometfall → PlayerSkillHell
		Add(14, 153); // Inferno → PlayerSkillInferno
		Add(40, 152); // Nova → PlayerSkillFlash
		Add(63, 172); // Summon → PlayerSkillSummon
		Add(214, 168); // Drain Life → PlayerSkillDrainLife
		Add(215, 160); // Chain Lightning → PlayerSkillChainLightning
		Add(219, 156); // Sleep → PlayerSkillSleep
		Add(230, 185); // Lightning Shock → PlayerSkillLightningShock
		Add(221, 156); // Weakness → PlayerSkillSleep
		Add(222, 156); // Innovation → PlayerSkillSleep
		Add(218, 166); // Berserker → PlayerSkillSleep

		// DARK LORD SKILLS
		Add(78, 184); // Fire Scream → PlayerSkillFlamestrike
		Add(232, 176); // Strike of Destruction → PlayerSkillBlowOfDestruction
		Add(64, 71); // Increase Critical Damage → PlayerSkillVitality
		Add(65, 71); // Electric Spike → PlayerSkillVitality
		Add(56, 146); // Power Slash → PlayerAttackTwoHandSwordTwo
		Add(57, 65); // Spiral Slash → PlayerAttackSkillWheel

		// ELF SKILLS
		Add(234, 246); // Recovery → PlayerRecoverSkill
		Add(46, 178); // Starfall → PlayerSkillMultishotBowStand
		Add(235, 178); // Multi-Shot → PlayerSkillMultishotBowStand

		// RAGE FIGHTER SKILLS
		Add(260, 247); // Killing Blow → PlayerSkillThrust
		Add(261, 248); // Beast Uppercut → PlayerSkillStamp
		Add(262, 249); // Chain Drive → PlayerSkillGiantswing
		Add(263, 250); // Dark Side → PlayerSkillDarksideReady
		Add(264, 252); // Dragon Roar → PlayerSkillDragonkick
		Add(265, 253); // Dragon Slasher → PlayerSkillDragonlore
		Add(270, 254); // Phoenix Shot → PlayerSkillPhoenixShot
		Add(48, 255); // Swell Life → PlayerSkillAttUpOurforces

		// SPECIAL SKILLS
		Add(67, 140); // Stun → PlayerAttackStun
		Add(76, 102); // Plasma Storm → PlayerFenrirSkill
		Add(565, 257); // Blood Howling → PlayerSkillBloodHowling

		return map;
	}

	bool SkillDefinitions::IsAreaSkill(int skillId)
	{
		return GetSkillType(skillId) == SkillType::Area;
	}

	bool SkillDefinitions::IsTargetSkill(int skillId)
	{
		return GetSkillType(skillId) == SkillType::Target;
	}

	bool SkillDefinitions::IsSelfSkill(int skillId)
	{
		return GetSkillType(skillId) == SkillType::Self;
	}

	std::unordered_map<int, std::wstring> SkillDefinitions::BuildSkillSounds()
	{
		auto map = std::unordered_map<int, std::wstring>();

		// WARRIOR/KNIGHT SKILLS
		map[18] = L"Sound/sKnightDefense.wav"; // Defense (ID 18)
		map[19] = L"Sound/sKnightSkill1.wav"; // Falling Slash (ID 19)
		map[20] = L"Sound/sKnightSkill2.wav"; // Lunge (ID 20)
		map[21] = L"Sound/sKnightSkill3.wav"; // Uppercut (ID 21)
		map[22] = L"Sound/sKnightSkill4.wav"; // Cyclone (ID 22)
		map[41] = L"Sound/sKnightSkill4.wav"; // Twisting Slash (ID 41)

		// ELF SKILLS
		map[26] = L"Sound/sKnightDefense.wav"; // Healing (ID 26)
		map[24] = L"Sound/eRaidShoot.wav"; // Triple Shot (ID 24)

		// WIZARD SKILLS
		map[4] = L"Sound/sMagic.wav"; // Fireball (ID 4)
		map[11] = L"Sound/sMagic.wav"; // Power Wave (ID 11)
		map[3] = L"Sound/eThunder.wav"; // Lightning (ID 3)
		map[6] = L"Sound/eTelekinesis.wav"; // Teleport (ID 6)
		map[2] = L"Sound/eMeteorite.wav"; // Meteorite (ID 2)
		map[7] = L"Sound/sIce.wav"; // Ice (ID 7)
		map[1] = L"Sound/sEvil.wav"; // Poison (ID 1)
		map[5] = L"Sound/sFlame.wav"; // Flame (ID 5)
		map[8] = L"Sound/sTornado.wav"; // Twister (ID 8)
		map[9] = L"Sound/sEvil.wav"; // Evil Spirits (ID 9)
		map[10] = L"Sound/sHellFire.wav"; // Hellfire (ID 10)
		map[12] = L"Sound/sAquaFlash.wav"; // Aqua Beam (ID 12)
		map[13] = L"Sound/eExplosion.wav"; // Cometfall (ID 13)
		map[14] = L"Sound/sFlame.wav"; // Inferno (ID 14)
		map[15] = L"Sound/eTelekinesis.wav"; // Teleport Ally (ID 15)
		map[16] = L"Sound/eSoulBarrier.wav"; // Soul Barrier (ID 16)
		map[17] = L"Sound/sMagic.wav"; // Energy Ball (ID 17)

		// MIXED SKILLS
		map[52] = L"Sound/ePiercing.wav"; // Penetration (ID 52)
		map[51] = L"Sound/eIceArrow.wav"; // Ice Arrow (ID 51)
		map[49] = L"Sound/sKnightSkill1.wav"; // Fire Breath (ID 49)
		map[47] = L"Sound/eRidingSpear.wav"; // Impale (ID 47)
		map[48] = L"Sound/eSwellLife.wav"; // Greater Fortitude (ID 48)
		map[56] = L"Sound/eRaidShoot.wav"; // Raid (ID 56)

		// DARK LORD SKILLS
		map[62] = L"Sound/sDarkEarthQuake.wav"; // Earthshake (ID 62)
		map[61] = L"Sound/eFirebust.wav"; // Fire Burst (ID 61)
		map[78] = L"Sound/Darklord_firescream.wav"; // Fire Scream (ID 78)

		// SUMMONER SKILLS
		map[214] = L"Sound/SE_Ch_summoner_skill07_lifedrain.wav"; // Drain Life (ID 214)

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To subscribe to the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
