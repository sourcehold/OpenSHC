/**
  Game balance constants used by UnitsState (Map/Units/UnitsState/*.cpp).
  Written by hand: the values are the literals of the original, collected here so they are easy to find and change.
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {

        // processEntityDamageToUnit: damage the cloud of a poisoned cow deals, by the unit's distance in tiles
        typedef enum PoisonCloudDamage {
            PCD_SAME_TILE = 400,
            PCD_ADJACENT_TILE = 200,
            PCD_FURTHER_AWAY = 150
        } PoisonCloudDamage;

        // processEntityDamageToUnit: percentage of the poison cloud damage left, by the owner's number of healers
        typedef enum PoisonCloudHealerPercentage {
            PCHP_THREE_OR_MORE_HEALERS = 40,
            PCHP_TWO_HEALERS = 60,
            PCHP_ONE_HEALER = 80
        } PoisonCloudHealerPercentage;

        // processEntityDamageToUnit: height of a unit above its altitude that a projectile can hit
        typedef enum ProjectileHitHeight {
            PHH_TREBUCHET_ON_ITS_TILE = 80,
            PHH_TREBUCHET_NEARBY = 40,
            PHH_SIEGE_TOWER = 80,
            PHH_CATAPULT = 50,
            PHH_PORTABLE_SHIELD = 90,
            PHH_BATTERING_RAM = 40,
            PHH_MANGONEL = 70,
            PHH_BALLISTA = 42,
            PHH_FIRE_BALLISTA = 42,
            PHH_DEFAULT = 42
        } ProjectileHitHeight;

        // processEntityDamageToUnit: divisors applied to arrow, stone and bolt damage
        typedef enum MissileDamageDivisor {
            MDD_LADDERMAN_HOLDING_LADDER = 4,
            MDD_SIEGE_ENGINE = 2
        } MissileDamageDivisor;

        // processEntityDamageToUnit: damage of a flying cow (thrown by a trebuchet or catapult)
        typedef enum FlyingCowDamage { FCD_LORD = 50, FCD_PORTABLE_SHIELD = 50, FCD_OTHER = 500 } FlyingCowDamage;

        // processEntityDamageToUnit: damage of a mangonel shot, by target
        typedef enum MangonelDamage {
            MD_LORD = 50,
            MD_PORTABLE_SHIELD = 1500,
            MD_BALLISTA = 1000,
            MD_FIRE_BALLISTA = 1000,
            MD_MANGONEL = 500,
            MD_CATAPULT = 5000,
            MD_TREBUCHET = 5000,
            MD_BATTERING_RAM = 10000,
            MD_SIEGE_TOWER = 10000,
            MD_OTHER = 30000
        } MangonelDamage;

        // processEntityDamageToUnit: damage of a ballista bolt (tower ballista and fire ballista), by target
        typedef enum BallistaDamage {
            BD_LORD = 50,
            BD_PORTABLE_SHIELD = 500,
            BD_BALLISTA = 2000,
            BD_MANGONEL = 2000,
            BD_FIRE_BALLISTA = 2000,
            BD_CATAPULT = 2500,
            BD_TREBUCHET = 4000,
            BD_BATTERING_RAM = 20000,
            BD_SIEGE_TOWER = 20000,
            BD_OTHER = 10000,
            // a fire ballista's bolt deals this fraction of the damage above
            BD_FIRE_BALLISTA_BOLT_NUMERATOR = 2,
            BD_FIRE_BALLISTA_BOLT_DENOMINATOR = 3
        } BallistaDamage;

        // processEntityDamageToUnit: damage of any other siege projectile (catapult and trebuchet stones)
        typedef enum SiegeProjectileDamage {
            SPD_LORD = 50,
            SPD_OTHER = 30000,
            // more damage than this from one siege projectile kills the unit outright
            SPD_INSTANT_KILL_ABOVE = 20000
        } SiegeProjectileDamage;

        // processEntityDamageToUnit: a projectile whose starting height is more than SFA_HEIGHT_DIFFERENCE below its
        // target height (a shot from above) has its damage divided
        typedef enum ShotFromAbove {
            SFA_HEIGHT_DIFFERENCE = 30,
            SFA_ENGINEER_CARRYING_DIVISOR = 20,
            SFA_BALLISTA_DIVISOR = 2,
            SFA_OTHER_DIVISOR = 3
        } ShotFromAbove;

        // processEntityDamageToUnit: how long a unit and its tribe remember being shot at
        typedef enum UnderFire {
            UF_UNIT_COUNTER_LIMIT = 1000,
            UF_UNIT_COUNTER_PER_HIT = 200,
            UF_TRIBE_RECENTLY_ATTACKED_TICKS = 100
        } UnderFire;

        // processEntityDamageToUnit: added to DAT_GameCore.battleIntensityAccumulator per projectile hit
        typedef enum BattleIntensity { BI_PER_PROJECTILE_HIT = 50 } BattleIntensity;

        // processFireDamageToUnit: damage fire deals to a unit, by the unit's type
        typedef enum FireDamage {
            FDMG_LORD = 25,
            FDMG_FIREFIGHTER = 1,
            FDMG_FIRE_THROWER = 10,
            FDMG_OTHER = 100,
            // divides the damage when the caller asks for half the damage
            FDMG_HALF_DAMAGE_DIVISOR = 2
        } FireDamage;

        // computeDamageFearFactorBonus: the damage a player's troops deal is
        // (fearFactorLevel + FFDM_LEVEL_OFFSET) * FFDM_PERCENT_PER_LEVEL percent of the base damage
        typedef enum FearFactorDamage { FFDM_LEVEL_OFFSET = 20, FFDM_PERCENT_PER_LEVEL = 5 } FearFactorDamage;

        // nonEuroRecruit: gold paid to turn a peasant into this unit
        typedef enum RecruitGoldCost {
            RCGC_ENGINEER = 30,
            RCGC_TUNNELER = 30,
            RCGC_LADDERMAN = 4,
            RCGC_MONK = 10,
            RCGC_ARABIAN_ARCHER = 75,
            RCGC_SLAVE = 5,
            RCGC_SLINGER = 12,
            RCGC_ASSASSIN = 60,
            RCGC_HORSE_ARCHER = 80,
            RCGC_ARABIAN_SWORDSMAN = 80,
            RCGC_FIRE_THROWER = 100
        } RecruitGoldCost;

        // spawnUnit: stones a newly built catapult or trebuchet carries. An AI player gets more in a campaign or
        // scenario game (GM_SOLITARY)
        typedef enum SiegeStoneAmmunition {
            SSAM_CATAPULT_HUMAN = 20,
            SSAM_CATAPULT_AI_SOLITARY_GAME = 40,
            SSAM_CATAPULT_AI_OTHER = 20,
            SSAM_TREBUCHET_HUMAN = 20,
            SSAM_TREBUCHET_AI_SOLITARY_GAME = 40,
            SSAM_TREBUCHET_AI_OTHER = 20
        } SiegeStoneAmmunition;

        // getRemainingRequiredEngineers: engineers needed to man each siege engine. A siege tent needs the larger
        // number when bit 1 of the unit's fixed random number is set
        typedef enum RequiredEngineers {
            REQE_TREBUCHET = 3,
            REQE_CATAPULT = 2,
            REQE_SIEGE_TOWER = 4,
            REQE_BATTERING_RAM = 4,
            REQE_PORTABLE_SHIELD = 1,
            REQE_MANGONEL = 2,
            REQE_BALLISTA = 2,
            REQE_FIRE_BALLISTA = 2,
            REQE_SIEGE_TENT_LARGER = 3,
            REQE_SIEGE_TENT = 2
        } RequiredEngineers;

        // setUnitValues: ticks before a newly placed animal (other than a war dog) may hunt
        typedef enum AnimalHuntCooldown { ANHC_INITIAL_TICKS = 500 } AnimalHuntCooldown;

        // holdBackAllAIPlayers: ticks every AI player is held back from attacking
        typedef enum AIHoldBack { AIHB_ALL_AI_PLAYERS_TICKS = 100000 } AIHoldBack;

        // calculateUnitMovementSpeed: walking up to a higher tile. A unit more than UPHM_STEP_UP_ABOVE below the
        // tile steps straight onto it; otherwise it climbs by the _CLIMB height per update and its movement delay
        // grows by the _SLOWDOWN ticks. The _RUN_UP values are set as movementRunUpTime
        typedef enum UphillMovement {
            UPHM_STEP_UP_ABOVE = 16,
            UPHM_STEEP = 12,
            UPHM_STEEP_CLIMB = 4,
            UPHM_STEEP_SLOWDOWN = 5,
            UPHM_STEEP_RUN_UP = 12,
            UPHM_MEDIUM = 8,
            UPHM_MEDIUM_CLIMB = 4,
            UPHM_MEDIUM_SLOWDOWN = 4,
            UPHM_MEDIUM_RUN_UP = 8,
            UPHM_GENTLE = 4,
            UPHM_GENTLE_CLIMB = 3,
            UPHM_GENTLE_SLOWDOWN = 3,
            UPHM_SLIGHT = 2,
            UPHM_SLIGHT_CLIMB = 2,
            UPHM_SLIGHT_SLOWDOWN = 1
        } UphillMovement;

        // calculateUnitMovementSpeed: walking down to a lower tile. A unit more than DNHM_STEP_DOWN_ABOVE above
        // the tile steps straight down; otherwise it descends by the _DESCENT height per update
        typedef enum DownhillMovement {
            DNHM_STEP_DOWN_ABOVE = 16,
            DNHM_STEEP = 12,
            DNHM_STEEP_DESCENT = 4,
            DNHM_MEDIUM = 8,
            DNHM_MEDIUM_DESCENT = 3,
            DNHM_GENTLE = 4,
            DNHM_GENTLE_DESCENT = 2
        } DownhillMovement;

        // calculateUnitMovementSpeed: wading through a moat or marsh and a ford. The unit sinks by the _SINK depth
        // per update up to the _MAX_DEPTH, and its movement delay grows by the _SLOWDOWN ticks; in a moat that
        // depends on how deep it already is. Leaving the water it rises by WADM_LEAVING_WATER_RISE per update
        typedef enum WadingMovement {
            WADM_MOAT_MAX_DEPTH = 24,
            WADM_MOAT_SINK = 4,
            WADM_MOAT_SHALLOW_BELOW = 5,
            WADM_MOAT_SHALLOW_SLOWDOWN = 3,
            WADM_MOAT_MEDIUM_BELOW = 10,
            WADM_MOAT_MEDIUM_SLOWDOWN = 4,
            WADM_MOAT_DEEP_SLOWDOWN = 6,
            WADM_FORD_MAX_DEPTH = 16,
            WADM_FORD_SINK = 4,
            WADM_FORD_SLOWDOWN = 2,
            WADM_LEAVING_WATER_RISE = 8,
            WADM_LEAVING_WATER_SLOWDOWN = 3
        } WadingMovement;

        // processUnitMove: movement timings
        typedef enum UnitMovementTiming {
            // a unit's extra move delay shrinks by this much per move
            UMVT_MOVE_DELAY_DECAY = 2,
            // ticks a unit waits before giving up on a blocked path
            UMVT_BLOCKED_WAIT_TICKS = 40,
            // tileScanCountdown of a tower a unit has just stepped onto
            UMVT_TOWER_SCAN_COUNTDOWN = 100
        } UnitMovementTiming;

        // updateUnits: a unit stuck on a tile it cannot be on is moved away once it is at least this many ticks old
        typedef enum StuckUnitRescue { STUR_MIN_AGE_TICKS = 1000 } StuckUnitRescue;

        // recomputeUnitStandingHeight: height a unit stands above the terrain on a structure. Passing through a
        // gatehouse puts it STHT_GATEHOUSE_PASSAGE_DEPTH below the gatehouse top, unless that leaves it below
        // STHT_GATEHOUSE_PASSAGE_MIN_HEIGHT. On a drawbridge it stands at STHT_DRAWBRIDGE in total
        typedef enum StandingHeight {
            STHT_STAIRS = 12,
            STHT_GATEHOUSE_PASSAGE_DEPTH = 90,
            STHT_GATEHOUSE_PASSAGE_MIN_HEIGHT = 8,
            STHT_GATEHOUSE_TOP = 40,
            STHT_WALL = 4,
            STHT_BUILDING = 2,
            STHT_DRAWBRIDGE = 8
        } StandingHeight;

        // processMeleeInitiation: a unit looks for someone to fight once its closest enemy is this close
        // (micro units). Units with a state based speed look furthest, selectable units further than the rest
        typedef enum MeleeEngageDistance {
            MEGD_WITH_STATE_SPEED = 270,
            MEGD_SELECTABLE = 150,
            MEGD_OTHER = 50
        } MeleeEngageDistance;

        // processMeleeInitiation, getEnemyUnitIDNearby: largest height difference across which units fight in
        // melee. findNearestEnemyAndHeadTowardsIt: largest height difference between an enemy and the tile a
        // unit would attack it from
        typedef enum MeleeReach {
            MLRH_MAX_HEIGHT_DIFFERENCE = 32,
            MLRH_APPROACH_MAX_HEIGHT_DIFFERENCE = 16
        } MeleeReach;

        // processMeleeInitiation: with more units than this on the map (or in multiplayer) a stalked unit only
        // looks for a fight every 16th tick. computeDistanceToNearestEnemyForLegacyMissions: with more units than
        // this the distance is not computed
        typedef enum LargeBattleUnitCount { LBUC_MANY_UNITS = 100 } LargeBattleUnitCount;

        // findNearestEnemyAndHeadTowardsIt: how far (micro units) a unit of a defensive or aggressive tribe goes
        // after an enemy
        typedef enum MeleeChaseRange { MCHR_DEFENSIVE = 40, MCHR_AGGRESSIVE = 200 } MeleeChaseRange;

        // findNearestEnemyAndHeadTowardsIt: lookForEnemy counts up from a negative value to 0 before the unit
        // searches again. A unit sent somewhere waits at least ESPA_MINIMUM ticks; chasing an enemy it waits
        // ESPA_CHASE_BASE minus the enemy's distance; with no reachable enemy it waits ESPA_UNREACHABLE
        typedef enum EnemySearchPause {
            ESPA_MINIMUM = -50,
            ESPA_CHASE_BASE = -30,
            ESPA_UNREACHABLE = -8
        } EnemySearchPause;

        // findNearestEnemyAndHeadTowardsIt: the random vision bonus added to an enemy's distance is divided by
        // the _DIVISOR while the player has fewer enemies than the _BELOW count
        typedef enum EnemyVisionScatter {
            EVSC_FEW_ENEMIES_BELOW = 5,
            EVSC_FEW_ENEMIES_DIVISOR = 5,
            EVSC_SOME_ENEMIES_BELOW = 15,
            EVSC_SOME_ENEMIES_DIVISOR = 2
        } EnemyVisionScatter;

        // findNearestEnemyAndHeadTowardsIt: score of a melee target, lower is preferred. Starts as the distance;
        // fighting enemies cost per attacker and are skipped above MTSC_MAX_ATTACKERS, enemies hunted by several
        // units cost per hunter and are skipped from MTSC_MAX_HUNTERS. By type the score is then divided
        // (_DIVISOR), raised (_PENALTY) or scaled (score * _FACTOR + _BIAS); the enemy already chased is halved
        typedef enum MeleeTargetScore {
            MTSC_PER_ATTACKER = 50,
            MTSC_FIGHTING_MULTIPLIER = 2,
            MTSC_MAX_ATTACKERS = 2,
            MTSC_PER_HUNTER = 50,
            MTSC_MAX_HUNTERS = 3,
            MTSC_LORD_DIVISOR = 4,
            MTSC_SIEGE_PENALTY = 25,
            MTSC_MELEE_FACTOR = 2,
            MTSC_MELEE_BIAS = 100,
            MTSC_PEASANT_FACTOR = 8,
            MTSC_PEASANT_BIAS = 200,
            MTSC_OTHER_FACTOR = 4,
            MTSC_OTHER_BIAS = 200,
            MTSC_CHASED_DIVISOR = 2
        } MeleeTargetScore;

        // findClosestAnimalStoreResult, findClosestEnemyByAreaAndRange: added to a target's distance for every
        // unit already hunting it
        typedef enum HuntTargetScore { HUTS_PER_HUNTER = 3 } HuntTargetScore;

        // findAndAttackNearbyEnemyLaddermanInPosition: a ladderman someone already goes for counts as this much
        // further away, and is marked as targeted for this many ticks
        typedef enum LaddermanTargeting {
            LDTG_ALREADY_TARGETED_PENALTY = 10,
            LDTG_TARGETED_TICKS = 25
        } LaddermanTargeting;

        // acquireShootTarget, findNearestShootableDeer: heights above the shooter's and the target's feet between
        // which a clear line of sight is checked. The shooting units' Update<Unit> use the same heights to time a shot:
        // PAIM_SHOOTER_HEIGHT and PAIM_TARGET_UNIT_HEIGHT in UnitsConstants.hpp
        typedef enum TargetLineOfSightHeight { TLOS_SHOOTER = 30, TLOS_TARGET = 26 } TargetLineOfSightHeight;

        // acquireShootTarget: a shot longer than SHAE_LONG_SHOT_DISTANCE is aimed level; otherwise the shooter
        // aims down or up when it stands more than SHAE_HEIGHT_DIFFERENCE above or below the target
        typedef enum ShotAimElevation { SHAE_LONG_SHOT_DISTANCE = 100, SHAE_HEIGHT_DIFFERENCE = 70 } ShotAimElevation;

        // acquireShootTarget: score of a shooting target, lower is preferred. Starts as the distance plus a
        // penalty per shooter already aiming at it, then is scaled by the target's type as score * _FACTOR + _BIAS:
        // TIER1 are the targets a weapon is best against (siege engines, engineers, the lord), TIER2 the
        // ordinary ones and TIER3 (TIER2 times SHTP_TIER3_MULTIPLIER) the rest. Mangonels only pick non-siege
        // targets for an AI player. A target on an AI player's keep scores better, and a target nobody aims at
        // yet is taken when its score is below NUMERATOR / DENOMINATOR of the best one. Assassins are only seen
        // while an enemy is within SHTP_ASSASSIN_VISIBLE_WITHIN
        typedef enum ShootTargetPriority {
            SHTP_PER_SHOOTER = 50,
            SHTP_ASSASSIN_VISIBLE_WITHIN = 160,
            SHTP_MANGONEL_SELECTABLE_FACTOR = 3,
            SHTP_MANGONEL_SELECTABLE_BIAS = 100,
            SHTP_MANGONEL_OTHER_FACTOR = 5,
            SHTP_MANGONEL_OTHER_BIAS = 50,
            SHTP_MANGONEL_OTHER_MULTIPLIER = 2,
            SHTP_TIER1_FACTOR = 2,
            SHTP_TIER1_BIAS = 100,
            SHTP_TIER2_FACTOR = 5,
            SHTP_TIER2_BIAS = 200,
            SHTP_TIER3_MULTIPLIER = 2,
            SHTP_LADDERMAN_FACTOR = 7,
            SHTP_LADDERMAN_BIAS = 300,
            SHTP_ARCHER_BIAS = 75,
            SHTP_ON_AI_KEEP_DIVISOR = 3,
            SHTP_UNTARGETED_NUMERATOR = 3,
            SHTP_UNTARGETED_DENOMINATOR = 2
        } ShootTargetPriority;

        // findNearestShootableDeer: a hunter prefers deer further away than HUDS_PREFERRED_MIN_DISTANCE and
        // falls back to HUDS_FALLBACK_MIN_DISTANCE. Within HUDS_SHOT_CHECK_RANGE tiles the shot is checked and
        // must be no longer than HUDS_MAX_SHOT_DISTANCE
        typedef enum HunterDeerSearch {
            HUDS_PREFERRED_MIN_DISTANCE = 20,
            HUDS_FALLBACK_MIN_DISTANCE = 5,
            HUDS_SHOT_CHECK_RANGE = 54,
            HUDS_MAX_SHOT_DISTANCE = 432
        } HunterDeerSearch;

        // shootProjectile: height above the shooter's feet a projectile starts from (for arrows this limits their
        // range)
        typedef enum ProjectileLaunchHeight {
            PRLH_TREBUCHET = 130,
            PRLH_CATAPULT = 56,
            PRLH_MANGONEL = 64,
            PRLH_HORSE_ARCHER = 45,
            PRLH_OTHER_SHOOTER = 30,
            PRLH_BOILING_OIL = 12,
            PRLH_BALLISTA = 25
        } ProjectileLaunchHeight;

        // shootProjectile: ticks a tribe counts as having just fired
        typedef enum TribeShotFired { TRSF_COUNTDOWN_TICKS = 500 } TribeShotFired;

        // prepareProjectileTarget: a moving target is led by this percentage of the lead distance
        typedef enum ProjectileLead { PRLD_LEAD_PERCENTAGE = 133 } ProjectileLead;

        // prepareProjectileTarget: how far a siege shot can miss. Shooting down, the scatter is the _DOWNHILL value;
        // shooting up it is the height difference (half as much again above PRSC_STEEP_UPHILL_ABOVE) plus the
        // _UPHILL value, at most PRSC_MAX. A shot misses with a chance of scatter in PRSC_RANDOM_RANGE. Of eight
        // misses, those below PRSC_SIDEWAYS_BELOW go sideways (scatter / PRSC_SIDEWAYS_DIVISOR), those below
        // PRSC_HEIGHT_BELOW go too high or too low and the rest too high (scatter / PRSC_HEIGHT_DIVISOR plus the
        // _MIN_ offsets)
        typedef enum ProjectileScatter {
            PRSC_CATAPULT_BALLISTA_DOWNHILL = 20,
            PRSC_FIRE_BALLISTA_DOWNHILL = 10,
            PRSC_TREBUCHET_DOWNHILL = 50,
            PRSC_MANGONEL_DOWNHILL = 60,
            PRSC_STEEP_UPHILL_ABOVE = 75,
            PRSC_CATAPULT_BALLISTA_UPHILL = 40,
            PRSC_TREBUCHET_UPHILL = 60,
            PRSC_MANGONEL_UPHILL = 70,
            PRSC_MAX = 280,
            PRSC_RANDOM_RANGE = 300,
            PRSC_SIDEWAYS_BELOW = 2,
            PRSC_SIDEWAYS_DIVISOR = 4,
            PRSC_HEIGHT_BELOW = 6,
            PRSC_HEIGHT_DIVISOR = 6,
            PRSC_HEIGHT_MIN_OFFSET = 20,
            // a vertical miss goes up instead of down when the target is less than this above the miss offset
            PRSC_LOW_TARGET_HEIGHT = 8,
            PRSC_TOO_HIGH_MIN_OFFSET = 40
        } ProjectileScatter;

        // setRandomShootLocation: spread of a siege shot around its aim point (micro units). Along and across the
        // line of fire and in height the shot moves by (random % _RANDOM) - _SHIFT; a trebuchet only spreads along
        // the line on one shot in four, and a fire ballista only spreads upwards
        typedef enum SiegeShotSpread {
            SSPR_TREBUCHET_ALONG_RANDOM = 96,
            SSPR_TREBUCHET_ALONG_SHIFT = 48,
            SSPR_TREBUCHET_ACROSS_RANDOM = 96,
            SSPR_TREBUCHET_ACROSS_SHIFT = 48,
            SSPR_TREBUCHET_HEIGHT_SHIFT = 16,
            SSPR_TREBUCHET_HEIGHT_RANDOM = 32,
            SSPR_CATAPULT_ALONG_RANDOM = 128,
            SSPR_CATAPULT_ALONG_SHIFT = 96,
            SSPR_CATAPULT_ACROSS_RANDOM = 96,
            SSPR_CATAPULT_ACROSS_SHIFT = 48,
            SSPR_CATAPULT_HEIGHT_SHIFT = 48,
            SSPR_CATAPULT_HEIGHT_RANDOM = 64,
            SSPR_MANGONEL_ALONG_RANDOM = 224,
            SSPR_MANGONEL_ALONG_SHIFT = 112,
            SSPR_MANGONEL_ACROSS_RANDOM = 128,
            SSPR_MANGONEL_ACROSS_SHIFT = 64,
            SSPR_MANGONEL_HEIGHT_SHIFT = 64,
            SSPR_MANGONEL_HEIGHT_RANDOM = 128,
            SSPR_BALLISTA_ALONG_RANDOM = 32,
            SSPR_BALLISTA_ALONG_SHIFT = 24,
            SSPR_BALLISTA_ACROSS_RANDOM = 40,
            SSPR_BALLISTA_ACROSS_SHIFT = 20,
            SSPR_BALLISTA_HEIGHT_SHIFT = 20,
            SSPR_BALLISTA_HEIGHT_RANDOM = 40,
            SSPR_FIRE_BALLISTA_HEIGHT_RANDOM = 30,
            SSPR_OTHER_ALONG_RANDOM = 96,
            SSPR_OTHER_ALONG_SHIFT = 48,
            SSPR_OTHER_ACROSS_RANDOM = 80,
            SSPR_OTHER_ACROSS_SHIFT = 40,
            SSPR_OTHER_HEIGHT_SHIFT = 40,
            SSPR_OTHER_HEIGHT_RANDOM = 80
        } SiegeShotSpread;

        // harassBuildingsWithSiegeAI: target search of an AI siege engine. The _RANGE values are passed to
        // findBestAttackTargetTileWithHeightAndOwner as maxDistance, the _HEIGHT_MARGIN values as heightMargin and
        // the _ZONE_DISTANCE values as maxZoneDistance (in a campaign game the attack's minHackPathCost plus
        // SHAR_ZONE_DISTANCE_MARGIN). A wall higher than SHAR_MIN_WALL_HEIGHT above its ground is shot at
        // directly. After SHAR_FAILED_SEARCHES_BEFORE_MOVING failed searches a catapult or fire ballista moves;
        // a found tile is aimed SHAR_AIM_BELOW_TILE below its height, and a failed search waits SHAR_SEARCH_PAUSE
        typedef enum SiegeHarassment {
            SHAR_HEIGHT_MARGIN = 200,
            SHAR_CATAPULT_HEIGHT_MARGIN = 80,
            SHAR_MIN_WALL_HEIGHT = 30,
            SHAR_NEAR_ZONE_DISTANCE = 20,
            SHAR_ZONE_DISTANCE = 200,
            SHAR_FIRE_BALLISTA_RANGE = 52,
            SHAR_TREBUCHET_RANGE = 83,
            SHAR_OTHER_RANGE = 73,
            SHAR_ZONE_DISTANCE_MARGIN = 15,
            SHAR_FAILED_SEARCHES_BEFORE_MOVING = 16,
            SHAR_AIM_BELOW_TILE = 45,
            SHAR_SEARCH_PAUSE = -50
        } SiegeHarassment;

        // findTunnelTarget: how far a tunnel may reach, by the tunnelers guild's search attempt
        typedef enum TunnelSearchDistance {
            TUSD_ATTEMPT_1 = 20,
            TUSD_ATTEMPT_2 = 20,
            TUSD_ATTEMPT_3 = 40,
            TUSD_ATTEMPT_4 = 40,
            TUSD_ATTEMPT_5 = 80,
            TUSD_ATTEMPT_6 = 80
        } TunnelSearchDistance;

        // applyTunnelDamageAlongPathPlan: along a tunnel, ground lower than TUNC_LOW_GROUND_BELOW without a
        // building caves in (its height brush is changed by TUNC_CAVE_IN_HEIGHT_CHANGE); a building there takes
        // TUNC_BUILDING_DAMAGE
        typedef enum TunnelCollapse {
            TUNC_LOW_GROUND_BELOW = 16,
            TUNC_CAVE_IN_HEIGHT_CHANGE = -2,
            TUNC_BUILDING_DAMAGE = 5
        } TunnelCollapse;

        // isTowerTileOvercrowdedByCurrentPlayer: units a lookout tower (BT_TOWER1) holds; other towers and keeps
        // hold their width squared. From 1 / TWCR_CHECK_SELECTION_DIVISOR of that the selection is checked, and
        // it is too many when above TWCR_SELECTION_MULTIPLIER times the room left
        typedef enum TowerCrowding {
            TWCR_LOOKOUT_TOWER_CAPACITY = 5,
            TWCR_CHECK_SELECTION_DIVISOR = 2,
            TWCR_SELECTION_MULTIPLIER = 2
        } TowerCrowding;

        // recomputeTroopValuesForPlayer: troops within this distance of a player's campfire count towards its
        // team and enemy troop values
        typedef enum TroopValueRange { TRVR_AROUND_CAMPFIRE = 60 } TroopValueRange;

        // selectNewBlessingTarget: a priest blesses units of its owner within PRBL_RANGE that are not fully
        // blessed, preferring the least blessed; the distance divided by PRBL_DISTANCE_DIVISOR is added
        typedef enum PriestBlessing {
            PRBL_FULLY_BLESSED = 4000,
            PRBL_RANGE = 40,
            PRBL_DISTANCE_DIVISOR = -2
        } PriestBlessing;

    } // namespace Units
} // namespace Map
} // namespace OpenSHC
