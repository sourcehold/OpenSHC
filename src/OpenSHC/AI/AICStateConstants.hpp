/**
  Game balance constants used by AICState (AI/AICState/*.cpp).
  Written by hand: the values are the literals of the original, collected here so they are easy to find and change.
  The per-character AIC values (setAICParameters*.cpp) are not here: each of those files already is the one place
  that lists a character's settings by name.
*/

#pragma once

namespace OpenSHC {
namespace AI {

    // checkTribeActivityPercentages, aiGiveOuterPatrolCommand, aiChoiceAttForceRallyPercentage,
    // processAttForceRallyPercentage, percentageNonMovingTribesGTEAICSpecified, digNearestMoat: percentages of a
    // tribe's units doing something. A tribe with more than ATAP_BUSY_ABOVE percent moving, shooting or fighting is
    // busy; one with fewer than ATAP_RALLIED_BELOW percent moving has stopped (rallied); moat diggers with more than
    // ATAP_DIGGING_MOAT_ABOVE percent digging get no new dig order
    typedef enum AITribeActivityPercentage {
        ATAP_BUSY_ABOVE = 10,
        ATAP_RALLIED_BELOW = 20,
        ATAP_DIGGING_MOAT_ABOVE = 80
    } AITribeActivityPercentage;

    // destroyAnyBuildingInCategory, destroyBuildingIfNoWorker, destroyHouse, tryDestroyWoodcutterHut: when the AI
    // demolishes its own buildings. Refund percentage of the building cost; an unmanned building goes once its lost
    // worker penalty reaches AIDM_UNMANNED_PENALTY; a hovel only with more than AIDM_HOVEL_MIN_POPULATION people and
    // more than AIDM_HOVEL_MIN_AVERAGE_PEASANTS idle peasants on average; the woodcutter hut with the longest path
    // only with more than AIDM_WOODCUTTER_MIN_WOOD wood, at least AIDM_WOODCUTTER_MIN_IDLE_BUILDINGS buildings without
    // labourers and a path of at least AIDM_WOODCUTTER_MIN_PATH_LENGTH
    typedef enum AIDemolition {
        AIDM_REFUND_PERCENTAGE = 50,
        AIDM_UNMANNED_PENALTY = 20,
        AIDM_HOVEL_MIN_POPULATION = 8,
        AIDM_HOVEL_MIN_AVERAGE_PEASANTS = 20,
        AIDM_WOODCUTTER_MIN_WOOD = 20,
        AIDM_WOODCUTTER_MIN_IDLE_BUILDINGS = 2,
        AIDM_WOODCUTTER_MIN_PATH_LENGTH = 25
    } AIDemolition;

    // aiRecruitEngineers, aiRecruitEngineerForOilDuty, recruitHarrassingSiegeEngines: gold the AI needs before it
    // recruits an engineer, and the pitch it plans to buy when its oil smelter and stockpile have none
    typedef enum AIEngineerRecruitment { AIER_MIN_GOLD = 30, AIER_OIL_DUTY_PITCH_TO_BUY = 4 } AIEngineerRecruitment;

    // aiGiveRaidInstructions: raid cooldown set once a raid tribe has a building to attack
    typedef enum AIRaidOrders { AIRO_COOLDOWN = 100 } AIRaidOrders;

    // aiRecruitSortieRangedUnits, commandSortieRangedTribe: the ranged sortie wants SortieUnitRangedMin plus the enemy
    // encounter counter divided by ASRT_ENCOUNTER_DIVISOR troops; the counter is capped at ASRT_MAX_ENCOUNTER_COUNTER;
    // the troops are gathered again once the sortie tribe is more than ASRT_REGATHER_MARGIN short of the player's
    // ranged sortie troops
    typedef enum AISortieTroops {
        ASRT_ENCOUNTER_DIVISOR = 2,
        ASRT_MAX_ENCOUNTER_COUNTER = 50,
        ASRT_REGATHER_MARGIN = 5
    } AISortieTroops;

    // aiRecruitUnits: units recruited per recruit turn (with and without a RecruitInterval, normally and on the
    // extreme trail, and while nervous); while nervous DefTotal is multiplied by AIRM_NERVOUS_DEF_TOTAL_MULTIPLIER and
    // a missing weapon or armour is bought AIRM_NERVOUS_EQUIPMENT_TO_BUY at a time
    typedef enum AIRecruitment {
        AIRM_COUNT_WITH_INTERVAL = 1,
        AIRM_COUNT_WITHOUT_INTERVAL = 2,
        AIRM_EXTREME_COUNT_WITH_INTERVAL = 2,
        AIRM_EXTREME_COUNT_WITHOUT_INTERVAL = 3,
        AIRM_NERVOUS_COUNT = 4,
        AIRM_NERVOUS_DEF_TOTAL_MULTIPLIER = 4,
        AIRM_NERVOUS_EQUIPMENT_TO_BUY = 5
    } AIRecruitment;

    // aiRecruitUnits, getCurrentDesiredAttackRaidUnitCount: on the extreme trail the defensive and raiding troop
    // counts are multiplied by AETF_NUMERATOR / AETF_DENOMINATOR
    typedef enum AIExtremeTrailTroopFactor { AETF_NUMERATOR = 4, AETF_DENOMINATOR = 3 } AIExtremeTrailTroopFactor;

    // aiRequiresExtraOxtethers: no more ox tethers from AOXT_MAX_OXTETHERS on; otherwise another one is wanted for the
    // quarry with the most stone per tether once that is more than AOXT_STONE_PER_TETHER
    typedef enum AIOxTethers { AOXT_MAX_OXTETHERS = 10, AOXT_STONE_PER_TETHER = 20 } AIOxTethers;

    // aiShouldAttackOrWaitForTeamCoordination, setAttackCoordinationLevel: an AI waits at most AACO_MAX_PATIENCE
    // checks for its team; its willingness to coordinate is AttCoordinationPreference plus AACO_WILLINGNESS_PER_WAVE
    // per attack wave, capped at AACO_MAX_WILLINGNESS percent, and the full coordination level is chosen below the
    // willingness divided by AACO_FULL_COORDINATION_DIVISOR
    typedef enum AIAttackCoordination {
        AACO_MAX_PATIENCE = 48,
        AACO_WILLINGNESS_PER_WAVE = 4,
        AACO_MAX_WILLINGNESS = 90,
        AACO_FULL_COORDINATION_DIVISOR = 2
    } AIAttackCoordination;

    // aiShouldAttackOrWaitForTeamCoordination, setCurrentAttackStrength: troops added to AttForceBase for an attack
    // wave. Nothing is added against a target with a troop value of at most AAST_WEAK_TARGET_TROOP_VALUE; otherwise
    // AAST_PER_WAVE per wave so far (AAST_RICH_PER_WAVE with more than AAST_RICH_GOLD gold), at most
    // AAST_MAX_RANDOM_STRENGTH in all
    typedef enum AIAttackStrength {
        AAST_WEAK_TARGET_TROOP_VALUE = 100,
        AAST_RICH_GOLD = 10000,
        AAST_RICH_PER_WAVE = 7,
        AAST_PER_WAVE = 5,
        AAST_MAX_RANDOM_STRENGTH = 200
    } AIAttackStrength;

    // setCurrentAttackRaidParameter: the random part of a raid. None with less than ARSZ_POOR_GOLD gold, multiplied
    // by ARSZ_RICH_MULTIPLIER from ARSZ_RICH_GOLD gold on; against a target with less than ARSZ_POOR_TARGET_GOLD gold
    // the raid shrinks by RaidUnitsBase divided by ARSZ_POOR_TARGET_DIVISOR instead
    typedef enum AIRaidSize {
        ARSZ_POOR_GOLD = 1000,
        ARSZ_RICH_GOLD = 5000,
        ARSZ_RICH_MULTIPLIER = 2,
        ARSZ_POOR_TARGET_GOLD = 500,
        ARSZ_POOR_TARGET_DIVISOR = 2
    } AIRaidSize;

    // aiShouldBuildWoodcutter: no further woodcutter hut with at least AWCL_MANY_HUTS huts while at most
    // AWCL_MANY_HUTS_WOOD_AT_MOST wood is available on the map, nor with AWCL_SOME_HUTS while at most
    // AWCL_SOME_HUTS_WOOD_AT_MOST is
    typedef enum AIWoodcutterLimit {
        AWCL_MANY_HUTS = 6,
        AWCL_MANY_HUTS_WOOD_AT_MOST = 90,
        AWCL_SOME_HUTS = 3,
        AWCL_SOME_HUTS_WOOD_AT_MOST = 30
    } AIWoodcutterLimit;

    // aiUpdateTaxesAndRations: food levels up to which the AI gives less rations (at critical, low and high
    // popularity), and the tax setting it will not lower taxes below, by its idle peasants
    typedef enum AITaxesAndRations {
        ATXR_CRITICAL_NORMAL_RATIONS_MAX_FOOD = 4,
        ATXR_CRITICAL_EXTRA_RATIONS_MAX_FOOD = 8,
        ATXR_LOW_NORMAL_RATIONS_MAX_FOOD = 10,
        ATXR_HIGH_NO_RATIONS_MAX_FOOD = 10,
        ATXR_MANY_PEASANTS = 15,
        ATXR_SOME_PEASANTS = 10,
        ATXR_MANY_PEASANTS_MIN_TAXES = 6,
        ATXR_SOME_PEASANTS_MIN_TAXES = 5,
        ATXR_FEW_PEASANTS_MIN_TAXES = 4
    } AITaxesAndRations;

    // buyRequiredGoods, requestGoods: goods the AI cannot afford are requested from its allies times
    // AGRQ_AMOUNT_MULTIPLIER; food is only requested with less than AGRQ_FOOD_BELOW food
    typedef enum AIGoodsRequest { AGRQ_AMOUNT_MULTIPLIER = 2, AGRQ_FOOD_BELOW = 5 } AIGoodsRequest;

    // buyRequiredGoods, hasNotEnoughSupplies, updateAIStrengthState: short of supplies (among other cases, at
    // most ASSH_MAX_POPULARITY popularity with no gold and no food) the AI wants ASSH_WOOD wood and counts down from
    // ASSH_DESTROY_COUNTDOWN, demolishing a category of buildings at each of the other values
    typedef enum AISupplyShortage {
        ASSH_MAX_POPULARITY = 25,
        ASSH_WOOD = 20,
        ASSH_DESTROY_COUNTDOWN = 8,
        ASSH_DESTROY_FEAR_FACTOR_BUILDINGS = 8,
        ASSH_DESTROY_WORKSHOPS = 7,
        ASSH_DESTROY_MILITARY_BUILDINGS = 6,
        ASSH_DESTROY_RESOURCE_BUILDINGS = 5,
        ASSH_DESTROY_FARMS = 4
    } AISupplyShortage;

    // chooseRandomBuildingIDFromPlayersArrayOfBuildings: a roll of 0 to 7 picks the target priority list; up to
    // ATBC_SET3_MAX_ROLL the third, up to ATBC_SET2_MAX_ROLL the second, above that the first
    typedef enum AITargetBuildingChoice { ATBC_SET3_MAX_ROLL = 1, ATBC_SET2_MAX_ROLL = 3 } AITargetBuildingChoice;

    // computeNervousness: the AI becomes nervous when the troop value near its keep exceeds the enemy troop value plus
    // a margin; the margin grows with the enemy troop value, tier by tier
    typedef enum AINervousness {
        ANRV_TIER1_ENEMY_BELOW = 50,
        ANRV_TIER1_MARGIN = -20,
        ANRV_TIER2_ENEMY_BELOW = 100,
        ANRV_TIER2_MARGIN = 0,
        ANRV_TIER3_ENEMY_BELOW = 200,
        ANRV_TIER3_MARGIN = 20,
        ANRV_TIER4_ENEMY_BELOW = 400,
        ANRV_TIER4_MARGIN = 100,
        ANRV_TIER5_ENEMY_BELOW = 600,
        ANRV_TIER5_MARGIN = 200,
        ANRV_TIER6_ENEMY_BELOW = 800,
        ANRV_TIER6_MARGIN = 300,
        ANRV_TIER7_MARGIN = 500
    } AINervousness;

    // decideOnTribeAttackLocation: a tribe looks for a path into the castle every AAPC_MIN_INTERVAL plus 0 to
    // AAPC_RANDOM_INTERVAL - 1 checks, fixed per tribe by its seed
    typedef enum AIAttackPathCheck { AAPC_RANDOM_INTERVAL = 6, AAPC_MIN_INTERVAL = 7 } AIAttackPathCheck;

    // hasNoTroopsOrAllAreDiggers: after ATLC_BREACHED_BACKUP_TICKS ticks of a breached attack (ATLC_BACKUP_TICKS
    // otherwise) only the backup troops divided by ATLC_LATE_BACKUP_DIVISOR are counted; with at most ATLC_FEW_TROOPS
    // troops and mostly diggers the attack has no troops left
    typedef enum AITroopsLeftCheck {
        ATLC_BREACHED_BACKUP_TICKS = 16,
        ATLC_BACKUP_TICKS = 12,
        ATLC_LATE_BACKUP_DIVISOR = 8,
        ATLC_FEW_TROOPS = 4
    } AITroopsLeftCheck;

    // moveAttackingUnitsToNextRallyPoint, sendUnitsToAttackBreachedCastle: distances at which a tribe counts as
    // arrived (in tiles); with an enemy at most AARD_ENEMY_NEAR away it does not move on to the next rally point
    typedef enum AIArrivalDistance {
        AARD_RALLY_POINT_REACHED = 5,
        AARD_ENEMY_NEAR = 96,
        AARD_ATTACK_VECTOR_REACHED = 4
    } AIArrivalDistance;

    // randomlySelectAttackUnitTypeToRecruit: engineers wanted per attack wave (up to AttMaxEngineers), and the number
    // of moats the target must own before diggers are recruited
    typedef enum AIAttackUnitNeeds { AAUN_ENGINEERS_PER_WAVE = 4, AAUN_MIN_TARGET_MOATS = 5 } AIAttackUnitNeeds;

    // recomputeAIPathCostToAttackedKeep: border distance around the attacked keep, by the AI zone path distance to it
    typedef enum AIAttackBorderDistance {
        AABD_FAR_PATH_ABOVE = 120,
        AABD_FAR = 98,
        AABD_MEDIUM_PATH_ABOVE = 90,
        AABD_MEDIUM = 70,
        AABD_NEAR = 50
    } AIAttackBorderDistance;

    // recruitHarrassingSiegeEngines: gold needed, the most engineers working on harassing siege engines, the engineers
    // the tribe needs before a tent is placed, and the recruit turns the AI waits after each step. UpdateEngineer
    // removes the engineers of an AI player above AHSE_MAX_ENGINEERS
    typedef enum AIHarassingSiegeEngines {
        AHSE_MIN_GOLD = 500,
        AHSE_MAX_ENGINEERS = 20,
        AHSE_ENGINEERS_NEEDED = 2,
        AHSE_RECRUIT_TIMEOUT = 8
    } AIHarassingSiegeEngines;

    // removeOrganismsAndSetMoveDestinationPairs: added to the minimum hack path cost passed on to
    // setMoveDestinationPairs; the Sultan keeps a smaller distance than all other AIs
    typedef enum AIApproachExtraDistance { AAED_SULTAN = 8, AAED_OTHER = 20 } AIApproachExtraDistance;

    // selectAttackTarget, setTargetForTribeBasedOnTargetChoiceLogic: the balanced target choice takes the player with
    // the fewest points: population times ABTS_POPULATION_WEIGHT, plus troop value, plus gold divided by
    // ABTS_GOLD_DIVISOR, plus distance times ABTS_DISTANCE_WEIGHT
    typedef enum AIBalancedTargetScore {
        ABTS_POPULATION_WEIGHT = 5,
        ABTS_GOLD_DIVISOR = 100,
        ABTS_DISTANCE_WEIGHT = 2
    } AIBalancedTargetScore;

    // sellExcessGoods: nervous with less than AEXG_LOW_GOLD gold, the AI keeps its food divided by
    // AEXG_NERVOUS_FOOD_DIVISOR and up to AEXG_NERVOUS_WEAPONS_KEPT weapons and sells everything else; at critical
    // popularity it keeps all food, sells all weapons and keeps everything else divided by AEXG_CRITICAL_DIVISOR
    typedef enum AIExcessGoods {
        AEXG_LOW_GOLD = 500,
        AEXG_NERVOUS_FOOD_DIVISOR = 4,
        AEXG_NERVOUS_WEAPONS_KEPT = 10000,
        AEXG_CRITICAL_DIVISOR = 4
    } AIExcessGoods;

    // planToBuyWhenLowOnResourceAndSnoozeBuildings: when the AI snoozes building types and plans to buy what it lacks.
    // With fewer than ARSH_FEW_PEOPLE people and unmanned farms or more than ARSH_MANY_WOODCUTTERS woodcutters no
    // quarries; with that, at least ARSH_ENOUGH_WOOD wood and less than ARSH_LITTLE_FOOD food no woodcutters; no wells
    // with all farms unmanned and less than ARSH_LOW_GOLD gold. After more than the ARSH_NO_*_TURNS turns without a
    // resource its workshops are snoozed and ARSH_*_TO_BUY of it is bought
    typedef enum AIResourceShortage {
        ARSH_FEW_PEOPLE = 10,
        ARSH_MANY_WOODCUTTERS = 2,
        ARSH_ENOUGH_WOOD = 20,
        ARSH_LITTLE_FOOD = 8,
        ARSH_LOW_GOLD = 500,
        ARSH_NO_WOOD_TURNS = 36,
        ARSH_NO_IRON_TURNS = 36,
        ARSH_NO_COWS_TURNS = 36,
        ARSH_NO_FLOUR_TURNS = 36,
        ARSH_NO_HOPS_TURNS = 72,
        ARSH_NO_ALE_TURNS = 72,
        ARSH_WOOD_TO_BUY = 5,
        ARSH_IRON_TO_BUY = 2,
        ARSH_FLOUR_TO_BUY = 2,
        ARSH_HOPS_TO_BUY = 2
    } AIResourceShortage;

    // playAnger1BikFromPlayer, playAnger2BikFromPlayerToPlayer, playNervous1BikFromPlayer, playNervous2BikFromPlayer,
    // playRequestHelpBikFromPlayer, playThanksBikFromPlayerToPlayer, playVictory2BikFromPlayerToPlayer,
    // sendAITauntResponse: how long an AI waits before repeating a message, in weekly AI turns, or in milliseconds of
    // real time for the _MS values
    typedef enum AIMessageCooldown {
        AMCD_ANGER2 = 96,
        AMCD_NERVOUS1 = 48,
        AMCD_NERVOUS2 = 48,
        AMCD_REQUEST_HELP = 48,
        AMCD_VICTORY2 = 48,
        AMCD_ANGER1_MS = 600000,
        AMCD_THANKS_MS = 1200000,
        AMCD_TAUNT_RESPONSE_DELAY_MS = 2000
    } AIMessageCooldown;

    // shouldNotBeBuildingHovel: above a population cap of AHVB_MIN_POPULATION_CAP the AI builds no hovel while it has
    // room left, at least AHVB_ENOUGH_PEASANTS idle peasants, or less than AHVB_MIN_POPULARITY popularity
    typedef enum AIHovelBuilding {
        AHVB_MIN_POPULATION_CAP = 12,
        AHVB_ENOUGH_PEASANTS = 5,
        AHVB_MIN_POPULARITY = 5000
    } AIHovelBuilding;

    // shouldNotBuildKillingPits: the most killing pits an AI builds
    typedef enum AIKillingPits { AKLP_MAX_KILLING_PITS = 100 } AIKillingPits;

    // shouldWaitWithBuildingAPositiveFearFactor, shouldWaitWithBuildingNegativeFearFactor: build attempts an AI skips
    // between two good-things or bad-things buildings; bad things are only built from AFFB_BAD_THINGS_MIN_POPULARITY on
    typedef enum AIFearFactorBuildingDelay {
        AFFB_GOOD_THINGS_DELAY = 200,
        AFFB_BAD_THINGS_DELAY = 100,
        AFFB_BAD_THINGS_MIN_POPULARITY = 5000
    } AIFearFactorBuildingDelay;

    // teamIsWeakRelativeToEnemy: team strength, in percent of the enemy's, from which the team counts as strong enough.
    // An already nervous AI calms down from the ATWK_CALM_* values, another one becomes nervous below the
    // ATWK_NERVOUS_* values (and only against at least ATWK_MIN_ENEMY_RANGED_VALUE of ranged troops); the thresholds
    // are lower with an enclosed keep and higher during the first ATWK_EARLY_GAME_TICKS ticks
    typedef enum AITeamWeakness {
        ATWK_EARLY_GAME_TICKS = 12000,
        ATWK_CALM_ENCLOSED = 70,
        ATWK_CALM_EARLY = 300,
        ATWK_CALM = 100,
        ATWK_MIN_ENEMY_RANGED_VALUE = 100,
        ATWK_NERVOUS_ENCLOSED = 50,
        ATWK_NERVOUS_EARLY = 250,
        ATWK_NERVOUS = 75
    } AITeamWeakness;

    // updateAIPlayerState: an attack is called off after AATM_MAX_ATTACK_TICKS; without siege engines the assault delay
    // counter jumps to AATM_NO_SIEGE_ASSAULT_DELAY; the wall assault orders are renewed every
    // AATM_WALL_ASSAULT_INTERVAL ticks; a retreat ends after AATM_MAX_RETREAT_TICKS
    typedef enum AIAttackTiming {
        AATM_MAX_ATTACK_TICKS = 200,
        AATM_NO_SIEGE_ASSAULT_DELAY = 100,
        AATM_WALL_ASSAULT_INTERVAL = 4,
        AATM_MAX_RETREAT_TICKS = 20
    } AIAttackTiming;

    // updateAIStrengthState: the strength score from gold, population, food and troops, the scores up to which the AI
    // feels weak and default (above it feels strong), and the ticks at the start of a game in which it only recruits
    // defensive troops
    typedef enum AIStrengthScore {
        ASSC_GOLD_MEDIUM = 200,
        ASSC_GOLD_HIGH = 2000,
        ASSC_GOLD_MEDIUM_POINTS = 1,
        ASSC_GOLD_HIGH_POINTS = 2,
        ASSC_POPULATION_MEDIUM = 15,
        ASSC_POPULATION_HIGH = 40,
        ASSC_POPULATION_MEDIUM_POINTS = 1,
        ASSC_POPULATION_HIGH_POINTS = 2,
        ASSC_FOOD_MEDIUM = 20,
        ASSC_FOOD_HIGH = 200,
        ASSC_FOOD_MEDIUM_POINTS = 1,
        ASSC_FOOD_HIGH_POINTS = 2,
        ASSC_TROOPS_MEDIUM = 8,
        ASSC_TROOPS_HIGH = 40,
        ASSC_TROOPS_MEDIUM_POINTS = 2,
        ASSC_TROOPS_HIGH_POINTS = 4,
        ASSC_WEAK_MAX = 2,
        ASSC_DEFAULT_MAX = 7,
        ASSC_DEFENSIVE_ONLY_TICKS = 4800
    } AIStrengthScore;

    // updateAIStrengthState: a nervous AI stays nervous for ANAC_DURATION monthly turns. Above ANAC_LOW_GOLD gold it
    // shares its gold divided by ANAC_SHARE_DIVISOR with its team every other turn, once it has more than
    // ANAC_SHARE_GOLD and its team is at most ANAC_SHARE_MAX_TEAM_STRENGTH percent as strong as the enemy; with less
    // gold it demolishes buildings while the counter is at most ANAC_DEMOLISH_FROM
    typedef enum AINervousActions {
        ANAC_DURATION = 8,
        ANAC_LOW_GOLD = 500,
        ANAC_SHARE_GOLD = 2500,
        ANAC_SHARE_MAX_TEAM_STRENGTH = 20,
        ANAC_SHARE_DIVISOR = 10,
        ANAC_DEMOLISH_FROM = 7,
        // unreachable: the test for ANAC_DEMOLISH_FROM comes first
        ANAC_DEMOLISH_RESOURCES_FROM = 5
    } AINervousActions;

    // useAITribe_0x12_toPlaceSiegeTentsAndAssignEngineers, useAITribe_0xe_toPlaceTunnels: strategic distance to the
    // enemy castle at which siege tents and tunnels are placed
    typedef enum AISiegeStrategicDistance { ASSD_SIEGE_TENT = 60, ASSD_TUNNEL = 50 } AISiegeStrategicDistance;

    // aiCommandTribe12AggressiveApproach: castle distances tried in turn for the aggressive approach tile
    typedef enum AIAggressiveApproachDistance {
        AAAD_FIRST = 200,
        AAAD_SECOND = 150,
        AAAD_THIRD = 100,
        AAAD_LAST = 50
    } AIAggressiveApproachDistance;

    // aiCreateSiegeUnits: defensive siege engines are only built at a slot's first ADSE_MAX_LOCATIONS locations
    typedef enum AIDefensiveSiegeEngines { ADSE_MAX_LOCATIONS = 3 } AIDefensiveSiegeEngines;

} // namespace AI
} // namespace OpenSHC
