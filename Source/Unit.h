#ifndef _PLANITIA_UNIT_H_
#define _PLANITIA_UNIT_H_

#include "GameTypes.h"
#include "raylib.h"

// Lightweight sim unit (adapted from classic PlanitiaUnit - no D3D).
// Walker jobs use UnitState (Idle/Move/GatherFood/...) - not Geist StateMachine
// (that system is for Title/Main/Options screens).
struct Unit
{
	int m_Id = -1;
	UnitType m_Type = UnitType::None;
	UnitState m_State = UnitState::Idle;
	int m_Team = -1; // player slot 0..3

	Vector3 m_Pos{};
	Vector3 m_Target{};
	bool m_HasTarget = false;
	float m_VelY = 0.0f; // airborne vertical velocity (earthquake toss, etc.)

	float m_Speed = 1.5f;

	bool IsAirborne() const { return m_VelY != 0.0f; }
	float m_HitPoints = 10.0f;
	float m_MaxHitPoints = 10.0f;
	float m_AttackPower = 1.0f;
	float m_AttackRange = 1.5f;
	float m_AttackCooldown = 0.0f;

	int m_VillageId = -1; // owning village unit id (walkers)
	int m_MasterId = -1;  // general id for military units
	int m_JobTimer = 0;   // ticks remaining on current work step
	int m_EatTimer = 150; // ticks until this walker eats from the village bucket
	int m_LifetimeTicks = 0; // FX powers (lightning/flamestrike/...) die when this hits 0
	float m_VelX = 0.0f;
	float m_VelZ = 0.0f;

	// Status ticks. 0 means the effect is off. Hero ignores Oakskin and Bloodlust.
	int m_OakskinTicks = 0;
	int m_CelerityTicks = 0;
	int m_BloodlustTicks = 0;
	int m_PlagueTicks = 0;
	int m_HypnotizeTicks = 0;
	int m_HomeTeam = -1; // team to restore when Hypnotize ends
	bool m_Armageddon = false; // hunts the nearest enemy; does not follow the general
	UnitState m_NextState = UnitState::Idle; // state to enter when Move arrives
	bool m_CarryFood = false;
	int m_FoodCarried = 0; // amount delivered on SupplyFood (blessed = 2x)
	float m_AnimTimer = 0.0f;
	int m_Facing = 7; // 0=SW,1=W,2=NW,3=N,4=NE,5=E,6=SE,7=S (U7 walk slots)

	// Village-only fields (ignored for other types).
	int m_FoodBucket = 0;
	int m_VillageSize = 0; // 0 = house (4 farms), 1 = manor (8 farms)
	int m_VillagerCount = 0;
	bool m_HasExpanded = false; // unused: parents may found multiple neighbors

	bool IsFx() const
	{
		return m_Type == UnitType::Lightning
			|| m_Type == UnitType::Flamestrike
			|| m_Type == UnitType::Earthquake
			|| m_Type == UnitType::Flamering
			|| m_Type == UnitType::Volcano
			|| m_Type == UnitType::Tornado
			|| m_Type == UnitType::Meteor;
	}

	bool IsAlive() const { return m_State != UnitState::Dead && m_HitPoints > 0.0f; }
	bool IsMilitary() const
	{
		return m_Type == UnitType::Archer
			|| m_Type == UnitType::Warrior
			|| m_Type == UnitType::Barbarian
			|| m_Type == UnitType::General;
	}
	// Cap of 100: walkers + army. General / Hero do not count.
	bool CountsTowardPopulation() const
	{
		return m_Type == UnitType::Walker
			|| m_Type == UnitType::Archer
			|| m_Type == UnitType::Warrior
			|| m_Type == UnitType::Barbarian;
	}
	bool IsWalker() const { return m_Type == UnitType::Walker; }
	bool IsVillage() const { return m_Type == UnitType::Village; }
};

#endif
