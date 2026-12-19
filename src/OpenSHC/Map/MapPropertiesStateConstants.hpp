/**
  Game balance constants used by MapPropertiesState (Map/MapPropertiesState/*.cpp).
  Written by hand: the values are the literals of the original, collected here so they are easy to find and change.
*/

#pragma once

namespace OpenSHC {
namespace Map {

    // computeMissionCompletionScore: points of the mission score (gold and population surplus count one point each)
    typedef enum MissionScore {
        // per unit of a goal's goods above the target, by resource
        MSNS_PER_SURPLUS_WOOD_OR_FOOD = 5,
        MSNS_PER_SURPLUS_WEAPON_OR_ARMOUR = 50,
        MSNS_PER_SURPLUS_IRON = 20,
        MSNS_PER_SURPLUS_OTHER = 10,
        // per month left before the deadline
        MSNS_PER_MONTH_REMAINING = 100,
        // per percent of the troop value that survived
        MSNS_PER_TROOP_SURVIVAL_PERCENT = 100
    } MissionScore;

    // processSingleplayerEvents: countdowns a scenario event starts on the player
    typedef enum EventCountdown {
        EVCD_PLAGUE = 24,
        EVCD_RABBIT_INFESTATION = 1200,
        EVCD_LIONS = 12,
        EVCD_BANDITS = 16,
        EVCD_MARRIAGE = 12,
        EVCD_JESTER = 48,
        EVCD_FIRE = 8
    } EventCountdown;

    // processSingleplayerEvents: the plague and lion events halve (divide by EVPL_EXCESS_DIVISOR) the popularity above
    // EVPL_POPULARITY_THRESHOLD (popularity is stored times 100)
    typedef enum EventPopularityLoss { EVPL_POPULARITY_THRESHOLD = 6000, EVPL_EXCESS_DIVISOR = 2 } EventPopularityLoss;

    // processSingleplayerEvents: a repeating event comes back after its interval plus a random part of up to
    // 1 / EVRP_RANDOM_DELAY_DIVISOR of it (none for intervals shorter than the divisor)
    typedef enum EventRepeat { EVRP_RANDOM_DELAY_DIVISOR = 4 } EventRepeat;

    // processSingleplayerEvents: scenario goals that count buildings
    typedef enum ScenarioGoalThreshold {
        SCGT_STAFFED_DAIRY_FARMS = 4,
        // staffed inns that have ale
        SCGT_SUPPLIED_INNS = 2
    } ScenarioGoalThreshold;

    // processSingleplayerEvents, spawnAttackWaveForPlayer: percentage of an invasion's troops that come, by difficulty
    // (0 to 3)
    typedef enum InvasionDifficultyPercentage {
        IVDP_EASY = 50,
        IVDP_NORMAL = 100,
        IVDP_HARD = 140,
        IVDP_VERY_HARD = 200
    } InvasionDifficultyPercentage;

    // processSingleplayerEvents, spawnAttackWaveForPlayer, spawnInvasionEventAttackWave: an invasion's troops of one
    // type are split into groups of at most about this many, one per map edge signpost in turn
    // (spawnInvasionEventAttackWave uses IVGS_DEFAULT for every type)
    typedef enum InvasionGroupSize {
        IVGS_DEFAULT = 10,
        IVGS_SLAVE = 20,
        IVGS_SLINGER = 20,
        IVGS_ASSASSIN = 2,
        IVGS_ARABIAN_SWORDSMAN = 8,
        IVGS_FIRETHROWER = 4
    } InvasionGroupSize;

    // importTradingCosts: timings of the trader
    typedef enum TraderTiming { TRDT_STAY_DURATION = 10, TRDT_SPAWN_INTERVAL = 6 } TraderTiming;

    // updateMilitaryCampaignMissionState: troops of the scripted attack waves of the military campaign missions
    typedef enum MilitaryCampaignWave {
        MCWV_MISSION_16_SPEARMEN = 5,
        MCWV_MISSION_16_ARABIAN_SWORDSMEN = 10,
        MCWV_MISSION_17_SLINGERS = 50,
        MCWV_MISSION_17_SLAVES = 20,
        MCWV_MISSION_19_ARABIAN_ARCHERS = 8,
        MCWV_MISSION_19_SLINGERS = 22
    } MilitaryCampaignWave;

    // updateMilitaryCampaignMissionState: enemy hits (mapAndTime.emenyHitArray) that move a military campaign mission
    // to its next stage
    typedef enum MilitaryCampaignHits {
        // summed over all players, before mission 16's attack waves start
        MCHT_MISSION_16_ENEMY_HITS = 8,
        // of player 3 in mission 19
        MCHT_MISSION_19_PLAYER_3_ENEMY_HITS = 15
    } MilitaryCampaignHits;

} // namespace Map
} // namespace OpenSHC
