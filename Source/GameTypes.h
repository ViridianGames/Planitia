#ifndef _PLANITIA_GAMETYPES_H_
#define _PLANITIA_GAMETYPES_H_

#include <cstdint>
#include <string>

constexpr int kMaxPlayers = 4;
constexpr float kSimTickMs = 33.0f;

enum class UnitType : uint8_t
{
	None = 0,
	Walker,
	Archer,
	Warrior,
	Barbarian,
	General,
	Village,
	Arrow,
	// FX / powers
	Lightning,
	Flamestrike,
	Earthquake,
	Flamering,
	Volcano,
	Tornado,
	Meteor,
	Hero,
	Count
};

enum class UnitState : uint8_t
{
	Idle = 0,
	Move,
	Attack,
	GatherFood,
	SupplyFood,
	FlattenLand,
	Build,
	Dead,
	Count
};

enum class PlayerAction : uint8_t
{
	Flatten = 0,
	Raise,
	Lower,
	Bless,
	Swamp,
	StoneRain,
	Lightning,
	Flamestrike,
	Earthquake,
	HealingLight,
	CreateArcher,
	CreateBarbarian,
	CreateWarrior,
	MoveGeneral,
	// Appended so existing lockstep/replay action bytes stay valid.
	Oakskin,
	Flamering,
	Celerity,
	Cleanse,
	Bloodlust,
	Tornado,
	Hypnotize,
	Meteor,
	Plague,
	Hero,
	Armageddon,
	Volcano,
	Count
};

// Populous-style exponential cast costs (shared mana pool, no per-spell charge
// toggles). Land tools stay tiny; disaster powers jump sharply.
inline float ManaCostFor(PlayerAction action)
{
	switch (action)
	{
	// Tier 0 — land tools (spamable)
	case PlayerAction::Flatten: return 0.025f;
	case PlayerAction::Raise:
	case PlayerAction::Lower: return 0.08f;

	// Tier 1 — cheap utility
	case PlayerAction::Bless: return 1.5f;

	// Tier 2 — light offense
	case PlayerAction::Lightning: return 5.0f;
	case PlayerAction::StoneRain: return 8.0f;

	// Tier 3 — mid disasters
	case PlayerAction::Earthquake: return 18.0f;
	case PlayerAction::HealingLight: return 28.0f;

	// Tier 4 — heavy
	case PlayerAction::Flamestrike: return 45.0f;
	case PlayerAction::Flamering: return 50.0f;
	case PlayerAction::Plague: return 48.0f;
	case PlayerAction::Tornado: return 55.0f;
	case PlayerAction::Volcano: return 60.0f;
	case PlayerAction::Meteor: return 70.0f;
	case PlayerAction::Swamp: return 90.0f;

	// Tier 5 — fight-enders. Armageddon takes a full bar (m_ManaMax is 100).
	case PlayerAction::Hero: return 80.0f;
	case PlayerAction::Armageddon: return 100.0f;

	// Buffs
	case PlayerAction::Celerity: return 8.0f;
	case PlayerAction::Cleanse: return 16.0f;
	case PlayerAction::Oakskin:
	case PlayerAction::Bloodlust: return 22.0f;
	case PlayerAction::Hypnotize: return 40.0f;

	case PlayerAction::CreateArcher:
	case PlayerAction::CreateBarbarian:
	case PlayerAction::CreateWarrior:
	case PlayerAction::MoveGeneral: return 0.0f;
	default: return 0.0f;
	}
}

inline const char* PlayerActionName(PlayerAction action)
{
	switch (action)
	{
	case PlayerAction::Flatten: return "Flatten";
	case PlayerAction::Bless: return "Bless Land";
	case PlayerAction::StoneRain: return "Stone Rain";
	case PlayerAction::Swamp: return "Swamp";
	case PlayerAction::Lightning: return "Lightning";
	case PlayerAction::Flamestrike: return "Flamestrike";
	case PlayerAction::Earthquake: return "Earthquake";
	case PlayerAction::HealingLight: return "Healing Rain";
	case PlayerAction::Oakskin: return "Oakskin";
	case PlayerAction::Flamering: return "Flamering";
	case PlayerAction::Celerity: return "Celerity";
	case PlayerAction::Cleanse: return "Cleanse";
	case PlayerAction::Bloodlust: return "Bloodlust";
	case PlayerAction::Tornado: return "Tornado";
	case PlayerAction::Hypnotize: return "Hypnotize";
	case PlayerAction::Meteor: return "Meteor";
	case PlayerAction::Plague: return "Plague";
	case PlayerAction::Hero: return "Hero";
	case PlayerAction::Armageddon: return "Armageddon";
	case PlayerAction::Volcano: return "Volcano";
	case PlayerAction::CreateArcher: return "Archer";
	case PlayerAction::CreateBarbarian: return "Barbarian";
	case PlayerAction::CreateWarrior: return "Swordsman";
	case PlayerAction::MoveGeneral: return "General Move";
	default: return "Action";
	}
}

inline const char* UnitTypeName(UnitType t)
{
	switch (t)
	{
	case UnitType::Walker: return "Walker";
	case UnitType::Archer: return "Archer";
	case UnitType::Warrior: return "Warrior";
	case UnitType::Barbarian: return "Barbarian";
	case UnitType::General: return "General";
	case UnitType::Village: return "Village";
	default: return "Unit";
	}
}

#endif
