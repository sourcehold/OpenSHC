/**
  Game balance constants used by TroopValueState (Map/Units/TroopValueState/*.cpp).
  Written by hand: the values are the literals of the original, collected here so they are easy to find and change.
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {

        // ifNecessaryThrowOilAutomatically, queueOilThrowForIdleArchers: when an engineer holding an oil pot throws it
        typedef enum AutomaticOilThrow {
            // above this height the engineer looks further
            AOT_HIGH_GROUND_HEIGHT = 110,
            // ifNecessaryThrowOilAutomatically: search radius in tiles, and the nearest enemy's furthest micro distance
            AOT_RADIUS = 4,
            AOT_RADIUS_HIGH_GROUND = 5,
            AOT_MAX_ENEMY_MICRO_DISTANCE = 80,
            AOT_TICKS_BETWEEN_CHECKS = 8,
            // ifNecessaryThrowOilAutomatically: outside the aggressive stance a group of at most AOT_SMALL_GROUP_COUNT
            // enemies is ignored while its troop value is below AOT_SMALL_GROUP_MIN_VALUE
            AOT_SMALL_GROUP_COUNT = 3,
            AOT_SMALL_GROUP_MIN_VALUE = 20,
            // queueOilThrowForIdleArchers: the AI's engineers, and the enemies they need in range
            AOT_AI_RADIUS = 3,
            AOT_AI_RADIUS_HIGH_GROUND = 5,
            AOT_AI_MIN_TROOP_VALUE = 10,
            AOT_AI_MIN_TROOP_COUNT = 2
        } AutomaticOilThrow;

        // assignMacemenAndKnightsNotFromPlayer1ToTribes: units per AI macemen or knights tribe, by how many there are
        typedef enum MeleeAttackTribeSize {
            MATS_MACEMEN_LARGE_ARMY = 40,
            MATS_MACEMEN_PER_TRIBE_LARGE_ARMY = 10,
            MATS_MACEMEN_MEDIUM_ARMY = 20,
            MATS_MACEMEN_PER_TRIBE_MEDIUM_ARMY = 8,
            MATS_MACEMEN_PER_TRIBE_SMALL_ARMY = 5,
            MATS_KNIGHTS_LARGE_ARMY = 18,
            MATS_KNIGHTS_PER_TRIBE_LARGE_ARMY = 6,
            MATS_KNIGHTS_MEDIUM_ARMY = 12,
            MATS_KNIGHTS_PER_TRIBE_MEDIUM_ARMY = 4,
            MATS_KNIGHTS_PER_TRIBE_SMALL_ARMY = 2
        } MeleeAttackTribeSize;

        // computeAttackWaveTroopComposition: the AI's army size classes (fewer attack tribes than the value); each
        // class has its own table of how many tribes may take each role
        typedef enum AttackWaveSizeTier {
            AWST_VERY_SMALL = 6,
            AWST_SMALL = 10,
            AWST_MEDIUM = 20,
            AWST_LARGE = 30
        } AttackWaveSizeTier;

        // limits on how many tribes take a role in an attack wave
        typedef enum AttackWaveRoleLimit {
            // computeAttackWaveTroopComposition: tribes sent at the enemy lord
            AWRL_LORD_ATTACK_TRIBES = 3,
            // assignBehaviorTypeToNearbyTribes: tribes that get the behaviour in one call
            AWRL_NEARBY_TRIBES_PER_ASSIGNMENT = 5,
            // executeDelayedAttackWaveTargetAssignment: attack tribes needed before the people are attacked
            AWRL_DELAYED_PEOPLE_ATTACK_MIN_TRIBES = 10
        } AttackWaveRoleLimit;

        // executeAttackWaveTargetAssignment: a role joins the attack once the target assignment has run more rounds
        // than this, after the rounds reserved for the catapults
        typedef enum AttackRoleStartRound {
            ARSR_LORD = 2,
            ARSR_TOWN = 2,
            ARSR_MOAT = 2,
            ARSR_LADDERS = 2,
            ARSR_GATE = 3,
            ARSR_SIEGE_ENGINES = 3,
            ARSR_KNIGHTS_AT_GATE = 3,
            ARSR_WALL_HACKING = 4,
            ARSR_MOAT_FILLING = 4,
            // on a siege map the archer points wait this many rounds longer
            ARSR_SIEGE_MAP_ARCHER_POINTS_DELAY = 5,
            // rounds added to the catapults' reservation when the attack zone is small
            ARSR_SMALL_ZONE_EXTRA_RESERVED = 10
        } AttackRoleStartRound;

        // executeAttackWaveTargetAssignment: ladder tribes sent, by the number of scale points, once the AI has more
        // than LDTC_MIN_LADDERMEN laddermen
        typedef enum LadderTribeCount {
            LDTC_MIN_LADDERMEN = 5,
            LDTC_FEW_SCALE_POINTS = 2,
            LDTC_TRIBES_FEW_SCALE_POINTS = 1,
            LDTC_SOME_SCALE_POINTS = 6,
            LDTC_TRIBES_SOME_SCALE_POINTS = 2,
            LDTC_MANY_SCALE_POINTS = 12,
            LDTC_TRIBES_MANY_SCALE_POINTS = 3,
            LDTC_TRIBES_MOST_SCALE_POINTS = 4
        } LadderTribeCount;

        // recomputeAttackInfo, executeAttackWaveTargetAssignment: an attack zone smaller than this is a small one
        typedef enum AttackZoneSize { AZSZ_SMALL = 3000 } AttackZoneSize;

        // recomputeAttackInfo: heights that decide where an attack spot is
        typedef enum AttackSpotHeight {
            // a tile is reachable from a neighbour at most this much higher or lower
            ASHT_MAX_STEP_HEIGHT = 16,
            // a wall tile counts when it stands more than this above the ground
            ASHT_MIN_WALL_HEIGHT = 20
        } AttackSpotHeight;

        // computeSiegeSpotScores: the furthest path cost (from the attacker's camp) at which a siege spot is used
        typedef enum SiegeSpotMaxPathCost {
            // wall hacking is not used when the nearest wall is this far, and walls more than
            // SSPC_HACK_BEYOND_NEAREST further than the nearest are not used
            SSPC_HACK_NEAREST = 50,
            SSPC_HACK_BEYOND_NEAREST = 15,
            SSPC_SCALE = 5,
            SSPC_WIDE = 5,
            // gates up to SSPC_GATE_NEAR, or up to SSPC_GATE_FAR when no gate is that near
            SSPC_GATE_NEAR = 10,
            SSPC_GATE_FAR = 20
        } SiegeSpotMaxPathCost;

        // computeSiegeSpotScores: a moat spot's score is its path cost times a weight that grows with the cost; spots
        // further than MSCW_TIER_6_MAX_COST are not used
        typedef enum MoatSpotCostWeight {
            MSCW_TIER_1_MAX_COST = 10,
            MSCW_TIER_2_MAX_COST = 15,
            MSCW_TIER_2_WEIGHT = 2,
            MSCW_TIER_3_MAX_COST = 20,
            MSCW_TIER_3_WEIGHT = 3,
            MSCW_TIER_4_MAX_COST = 25,
            MSCW_TIER_4_WEIGHT = 4,
            MSCW_TIER_5_MAX_COST = 50,
            MSCW_TIER_5_WEIGHT = 5,
            MSCW_TIER_6_MAX_COST = 70,
            MSCW_TIER_6_WEIGHT = 6
        } MoatSpotCostWeight;

        // findEnemyWalls, calculateTile2MoatValueClosestToUnit, findEnemyBuildingsClosestToUnit: how much a target's
        // score adds to its distance when the AI picks the nearest one
        typedef enum AttackTargetScoreWeight {
            ATSW_WALL = 8,
            ATSW_MOAT = 8,
            // multiplies how far the town target's score is below 100
            ATSW_TOWN = 2
        } AttackTargetScoreWeight;

        // scanForArcherPoints: the smallest distance in tiles between two archer points, by the previous scan's count
        typedef enum ArcherPointSpacing {
            APSP_RADIUS_NO_PREVIOUS_COUNT = 8,
            APSP_COUNT_1 = 2,
            APSP_RADIUS_BELOW_COUNT_1 = 5,
            APSP_COUNT_2 = 4,
            APSP_RADIUS_BELOW_COUNT_2 = 6,
            APSP_COUNT_3 = 8,
            APSP_RADIUS_BELOW_COUNT_3 = 7,
            APSP_COUNT_4 = 20,
            APSP_RADIUS_BELOW_COUNT_4 = 8,
            APSP_RADIUS_MANY = 10
        } ArcherPointSpacing;

        // scanForSupportPoints: the smallest distance in tiles between two support points
        typedef enum SupportPointSpacing { SPSP_RADIUS = 8 } SupportPointSpacing;

        // scanForSiegeTentPoints: a siege tent needs flat ground around it and room from the next tent point
        typedef enum SiegeTentSpot {
            // the largest height difference to the centre for the eight neighbours, and for their neighbours
            STSP_MAX_HEIGHT_DIFFERENCE_NEAR = 6,
            STSP_MAX_HEIGHT_DIFFERENCE_FAR = 8,
            STSP_SPACING_RADIUS = 6
        } SiegeTentSpot;

        // assignTribeToSupportPoint, claimArcherAttackPoint, placeSiegeTentAtAttackAngle, placeTunnelEntrances:
        // cooldown of a support, archer or tent point after a tribe claimed it
        typedef enum AttackPointClaim { APCL_COOLDOWN = 3 } AttackPointClaim;

        // recountAttackTroopValue, initializeAttackWaveSlot: the AI recounts its attack troops every this many calls
        typedef enum TroopRecount { TRCT_INTERVAL = 16 } TroopRecount;

        // recountAttackTroopValue: the attack force is too weak when the player's army is more than
        // AFTW_ENEMY_SIZE_MULTIPLIER times the AI's, the AI has fewer than AFTW_MAX_AI_TROOPS troops (fewer than
        // AFTW_MAX_AI_TROOPS_DIFFICULTY_0 on difficulty 0) and players 2 to 5 together have a troop value below
        // AFTW_MIN_AI_TROOP_VALUE
        typedef enum AttackForceTooWeak {
            AFTW_ENEMY_SIZE_MULTIPLIER = 3,
            AFTW_MAX_AI_TROOPS = 6,
            AFTW_MAX_AI_TROOPS_DIFFICULTY_0 = 3,
            AFTW_MIN_AI_TROOP_VALUE = 30
        } AttackForceTooWeak;

        // trySendKnightTribeToAttack, trySendMacemenTribeToAttack: AI tick cycles before the first knights or macemen
        // tribe is sent; knights wait ETAD_KNIGHTS_WITHOUT_SIEGE cycles while the player has no siege weapons
        typedef enum EliteTribeAttackDelay {
            ETAD_KNIGHTS = 10,
            ETAD_KNIGHTS_WITHOUT_SIEGE = 100,
            ETAD_MACEMEN = 4
        } EliteTribeAttackDelay;

        // attack wave timing
        typedef enum AttackWaveTiming {
            // aiControlNonSkirmishUnitMovement: ticks the AI holds back after all its waves ended
            AWTM_HOLD_BACK_TICKS = 600,
            // aiControlNonSkirmishUnitMovement: a too weak wave ends once it is older than this
            AWTM_WEAK_WAVE_MAX_AGE = 10,
            // executeDelayedAttackWaveTargetAssignment: ticks between two target assignments
            AWTM_DELAYED_REASSIGN_TICKS = 400,
            // initializeOrAdvanceAttackWave: a wave starts while this many of its tribes are still not idle
            AWTM_GATHER_STRAGGLERS = 5
        } AttackWaveTiming;

        // updateTribeBehaviorBasedOnBehaviorType: AI tribe behaviour timing
        typedef enum AITribeBehaviorTiming {
            // a tribe marching to its attack vector turns aggressive when its path is shorter than this
            ATBT_AGGRESSIVE_PATH_STEPS = 25,
            // ticks between two checks whether an idle tribe is blocked
            ATBT_UNBLOCK_CHECK_TICKS = 30
        } AITribeBehaviorTiming;

        // search distances in tiles of the AI's attacking tribes
        typedef enum AISearchDistance {
            // decideAndExecuteTribeAttackAction: an enemy building or unit to attack, then a tile to attack from,
            // tried at three distances
            AISD_ENEMY_BUILDING = 15,
            AISD_ENEMY_UNIT = 10,
            AISD_ATTACK_TILE_NEAR = 6,
            AISD_ATTACK_TILE_MIDDLE = 30,
            AISD_ATTACK_TILE_FAR = 50,
            // moveTribeToReachableNearbyTile, sendAttackingPatrolTribeToComputedDestination: a reachable tile near the
            // castle, tried at three distances
            AISD_CASTLE_TILE_NEAR = 12,
            AISD_CASTLE_TILE_MIDDLE = 30,
            AISD_CASTLE_TILE_FAR = 50,
            // moveTowardsParticularUnits, moveTribeToNearbyGatehouse: the most threatening enemy, or a gatehouse
            AISD_THREAT_NEAR = 80,
            AISD_THREAT_FAR = 200,
            AISD_GATEHOUSE_NEAR = 80,
            AISD_GATEHOUSE_FAR = 200
        } AISearchDistance;

        // commandUnitsToMoveToKeep, recomputeTotalTroopValueOfTroopsNearKeep: distances in tiles around the AI's keep
        typedef enum KeepDefenceDistance {
            // units closer than this to the keep are gathered there
            KDD_GATHER_DISTANCE = 30,
            // troops at most this far from the campground count as near the keep
            KDD_TROOPS_NEAR_CAMPGROUND = 40
        } KeepDefenceDistance;

        // shouldLightPitchBasedOnTroopValue, giveLightPitchInstructionToUnitClosestToPitch: the AI lights a pitch
        // ditch when the enemies within PTLT_ENEMY_TROOPS_RADIUS are worth more than PTLT_ENEMY_TO_OWN_RATIO times its
        // own troops within PTLT_OWN_TROOPS_RADIUS
        typedef enum PitchLighting {
            PTLT_OWN_TROOPS_RADIUS = 10,
            PTLT_ENEMY_TROOPS_RADIUS = 6,
            PTLT_ENEMY_TO_OWN_RATIO = 2,
            // an archer lights it only within this squared tile distance (50 tiles)
            PTLT_ARCHER_MAX_DISTANCE_SQUARED = 2500
        } PitchLighting;

        // registerSpottedEnemyTile, processSpottedEnemyTiles: ticks a spotted enemy tile is remembered
        typedef enum SpottedEnemyTile { SETL_COUNTDOWN = 100 } SpottedEnemyTile;

    } // namespace Units
} // namespace Map
} // namespace OpenSHC
