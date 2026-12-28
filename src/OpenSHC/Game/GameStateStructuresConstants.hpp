/**
  Game balance constants used by GameStateStructures (Game/GameStateStructures/*.cpp).
  Written by hand: the values are the literals of the original, collected here so they are easy to find and change.
*/

#pragma once

namespace OpenSHC {
namespace Game {

    // calculateTaxBribeExpenseForPlayer, calculateTaxIncomeForPlayer, updateTaxing, getNumberToDisplayBribeIncome,
    // getNumberToDisplayPlayerTaxIncome: the weekly bribe is (TGR_BRIBE_BASE_STEP - taxStep) and the weekly tax
    // (taxStep - 1) per TGR_PEASANTS_DIVISOR peasants; the weekly amounts are accumulated and divided by
    // TGR_ACCUMULATOR_DIVISOR into the gold paid or received each month
    typedef enum TaxGoldRate {
        TGR_BRIBE_BASE_STEP = 5,
        TGR_PEASANTS_DIVISOR = 2,
        TGR_ACCUMULATOR_DIVISOR = 10
    } TaxGoldRate;

    // calculateTaxIncomeForPlayer: percentage of the tax income in a skirmish, by the advantage setting
    typedef enum TaxIncomeAdvantagePercentage {
        TIAP_AI_SMALL_ADVANTAGE = 150,
        TIAP_AI_LARGE_ADVANTAGE = 250,
        TIAP_HUMAN_LARGE_ADVANTAGE = 150,
        TIAP_HUMAN_SMALL_ADVANTAGE = 120
    } TaxIncomeAdvantagePercentage;

    // checkKeepEnclosed: the zone around the campfire counts as an enclosed castle when it has at least KEZS_MINIMUM
    // tiles, at most KEZS_MAX_SHARE_NUMERATOR / KEZS_MAX_SHARE_DENOMINATOR of all reachable tiles, and no more
    // tiles than the limit for the map size
    typedef enum KeepEnclosedZoneSize {
        KEZS_MINIMUM = 300,
        KEZS_MAX_SHARE_NUMERATOR = 3,
        KEZS_MAX_SHARE_DENOMINATOR = 4,
        KEZS_MAX_MAP_160 = 8000,
        KEZS_MAX_MAP_200 = 10000,
        KEZS_MAX_MAP_300 = 20000,
        KEZS_MAX_MAP_400 = 25000
    } KeepEnclosedZoneSize;

    // computeAleCoverage: the ale coverage percentage is the working inns times this, divided by the population
    // (one inn serves 30 people)
    typedef enum AleCoverage { ALEC_PERCENTAGE_POINTS_PER_INN = 3000 } AleCoverage;

    // resetCountsAndStatistics, updateAleRate: the ale rate of a player, initially and once it has a keep and a
    // campfire
    typedef enum AleRate { ALER_INITIAL = 30, ALER_WITH_KEEP_AND_CAMPGROUND = 36 } AleRate;

    // computeArmySizeLimit: troop limit per player outside the campaign, ASZL_TOTAL_FOR_ALL_PLAYERS divided by the
    // living players minus ASZL_DEDUCTION_PER_PLAYER
    typedef enum ArmySizeLimit {
        ASZL_UNLIMITED = 10000,
#ifdef OPENSHC_EXTREME
        // Crusader Extreme's armies share 9900 units
        ASZL_TOTAL_FOR_ALL_PLAYERS = 9900,
#else
        ASZL_TOTAL_FOR_ALL_PLAYERS = 2400,
#endif
        ASZL_DEDUCTION_PER_PLAYER = 40
    } ArmySizeLimit;

    // computePopulationStatistics, handleActivateTacticalPowers: the tactical powers bar fills by one per tick up to
    // TPWR_BAR_MAXIMUM, a power costs TPWR_COST_PER_LEVEL times (power + 1), and a gold donation is paid out at
    // most TPWR_GOLD_PAID_PER_TICK at a time
    typedef enum TacticalPowers {
        TPWR_BAR_MAXIMUM = 7000,
        TPWR_COST_PER_LEVEL = 636,
        TPWR_GOLD_PAID_PER_TICK = 10
    } TacticalPowers;

    // handleActivateTacticalPowers: number of units a reinforcement power spawns
    typedef enum TacticalPowerUnitCount {
        TPUC_SPEARMEN_AND_MACEMEN = 20,
        TPUC_ARCHERS = 15,
        TPUC_FIRE_THROWERS = 12,
        TPUC_ENGINEERS = 14,
        TPUC_KNIGHTS = 10
    } TacticalPowerUnitCount;

    // handleActivateTacticalPowers: the healing power, the gold donation (TPEF_GOLD_MINIMUM plus a random amount
    // below TPEF_GOLD_RANDOM_RANGE) and the two damage powers (power 0 and power 7)
    typedef enum TacticalPowerEffect {
        TPEF_HEAL_RADIUS = 6,
        TPEF_HEAL_AMOUNT = 8000,
        TPEF_GOLD_RANDOM_RANGE = 1500,
        TPEF_GOLD_MINIMUM = 1000,
        TPEF_SMALL_STRIKE_RADIUS = 6,
        TPEF_SMALL_STRIKE_DAMAGE = 6000,
        TPEF_LARGE_STRIKE_RADIUS = 9,
        TPEF_LARGE_STRIKE_DAMAGE = 18000
    } TacticalPowerEffect;

    // getBuyPrice, getBuyPriceForOneUnit, getSalePriceOfGood, getSalesPrice, getSellPrice: the market prices are
    // listed for this many goods
    typedef enum TradeLot { TRDL_GOODS_PER_PRICE = 5 } TradeLot;

    // getSellResourceAmount: how many goods one sale moves, by the stock: everything below SBS_SELL_ALL_BELOW,
    // otherwise the amount of the first stock limit the stock is below
    typedef enum SellBatchSize {
        SBS_SELL_ALL_BELOW = 5,
        SBS_SMALL_STOCK_LIMIT = 50,
        SBS_SMALL_STOCK_AMOUNT = 5,
        SBS_MEDIUM_STOCK_LIMIT = 100,
        SBS_MEDIUM_STOCK_AMOUNT = 10,
        SBS_LARGE_STOCK_LIMIT = 200,
        SBS_LARGE_STOCK_AMOUNT = 20,
        SBS_HUGE_STOCK_AMOUNT = 50
    } SellBatchSize;

    // getWallTilesThatCanBeBuilt: wall tiles per stone or wood, the most tiles one placement can build, and the
    // tiles available when building is free
    typedef enum WallTiles { WLT_PER_RESOURCE = 2, WLT_MAX_PER_PLACEMENT = 250, WLT_FREE_BUILDING = 100 } WallTiles;

    // despawnPeasantOrWorker: when no idle peasant is left, the worker with the highest priority leaves first
    typedef enum DespawnPriority {
        DSPP_DAIRY_FARMER = 1,
        DSPP_APPLE_FARMER = 2,
        DSPP_HUNTER = 3,
        DSPP_WHEAT_FARMER = 4,
        DSPP_MILLER = 5,
        DSPP_BAKER = 6,
        DSPP_WOODCUTTER = 7,
        DSPP_QUARRY_MASON = 8,
        DSPP_QUARRY_WORKER = 9,
        DSPP_TRANSPORT_MINER = 10,
        DSPP_MINER = 11,
        DSPP_PITCHMAN = 12,
        DSPP_HOPS_FARMER = 14,
        DSPP_FLETCHER = 15,
        DSPP_POLETURNER = 16,
        DSPP_SMITH = 17,
        DSPP_ARMORER = 18,
        DSPP_TANNER = 19,
        DSPP_BREWER = 20,
        DSPP_INNKEEPER = 21,
        DSPP_PRIEST = 22,
        DSPP_HEALER = 23
    } DespawnPriority;

    // migrateGameStateForMapVersion, setVariousGameStateToInitialValues, pickRandomAccessibleSignpostEntry: the
    // default no-build distance around signposts, and the zone size above which a signpost counts as reachable
    typedef enum SignpostRules {
        SPR_DEFAULT_NO_BUILD_DISTANCE = 30,
        SPR_REACHABLE_ZONE_SIZE_ABOVE = 10000
    } SignpostRules;

    // migrateGameStateForMapVersion, resetVariousCountsAndStatisticsAndStartGoodsAndResources: start values of the
    // AI hold-back ticks and the countdown of the nervous AI video
    typedef enum AIPlayerTimers {
        AIPT_HOLD_BACK_TICKS_START = -1000,
        AIPT_NERVOUS_BIK_COUNTDOWN_START = 48
    } AIPlayerTimers;

    // processFoodConsumption: the food clock advances by FDC_CLOCK_SPEED_PER_PEASANT per peasant (AI players at
    // FDC_AI_SPEED_PERCENTAGE), scaled by the rations, and one food item is eaten each time it passes
    // FDC_CLOCK_PER_FOOD_ITEM; the food storage level counts the stock in steps of FDC_TICKS_PER_STORAGE_LEVEL
    typedef enum FoodConsumption {
        FDC_CLOCK_SPEED_PER_PEASANT = 3,
        FDC_AI_SPEED_PERCENTAGE = 60,
        FDC_SMALL_RATIONS_DIVISOR = 2,
        FDC_EXTRA_RATIONS_NUMERATOR = 3,
        FDC_EXTRA_RATIONS_DENOMINATOR = 2,
        FDC_DOUBLE_RATIONS_MULTIPLIER = 2,
        FDC_CLOCK_PER_FOOD_ITEM = 15000,
        FDC_TICKS_PER_STORAGE_LEVEL = 800
    } FoodConsumption;

    // processPeasantSpawnAndDespawnCycle, resetVariousCountsAndStatisticsAndStartGoodsAndResources: a peasant arrives
    // when the clock is full (and fewer than PSCL_MAX_WAITING_PEASANTS wait at the campfire) and one leaves when it
    // is empty (and more than PSCL_MIN_PEOPLE_TO_LEAVE peasants and workers remain); either resets it to
    // PSCL_RESET. In the campaign a population above PSCL_SOLITARY_LARGE_POPULATION uses the slower clock table
    typedef enum PeasantSpawnClock {
        PSCL_FULL = 4000,
        PSCL_RESET = 2000,
        PSCL_MAX_WAITING_PEASANTS = 24,
        PSCL_MIN_PEOPLE_TO_LEAVE = 4,
        PSCL_SOLITARY_LARGE_POPULATION = 100
    } PeasantSpawnClock;

    // processUnitLossStatistic: troops killed by fire count for this fraction in the weighted kill statistic
    typedef enum KillScore { KSC_FIRE_KILL_DIVISOR = 4 } KillScore;

    // resetVariousCountsAndStatisticsAndStartGoodsAndResources: the starting gold multiplier on the extreme trail
    typedef enum StartingGoldMultiplier { STGM_EXTREME_TRAIL = 3 } StartingGoldMultiplier;

    // setVariousGameStateToInitialValues: initial tree spread interval
    typedef enum TreeSpread { TRSP_INITIAL_INTERVAL = 5 } TreeSpread;

    // updateCrowding: crowding of a player with a population but no housing
    typedef enum HousingCrowding { CRWD_WITHOUT_HOUSING = 150 } HousingCrowding;

    // spawnChicken: chickens wanted around the food buildings, by the total food: CHKC_*_CHICKENS below each food
    // limit, otherwise the food per CHKC_POPULATION_MULTIPLIER peasants plus CHKC_PLENTY_FOOD_BASE, at most
    // CHKC_MAXIMUM
    typedef enum ChickenCount {
        CHKC_FEW_FOOD_LIMIT = 10,
        CHKC_FEW_FOOD_CHICKENS = 1,
        CHKC_LITTLE_FOOD_LIMIT = 20,
        CHKC_LITTLE_FOOD_CHICKENS = 2,
        CHKC_SOME_FOOD_LIMIT = 30,
        CHKC_SOME_FOOD_CHICKENS = 3,
        CHKC_POPULATION_MULTIPLIER = 2,
        CHKC_PLENTY_FOOD_BASE = 3,
        CHKC_MAXIMUM = 10,
        CHKC_JOKE_CHICKEN_SPAM = 100
    } ChickenCount;

    // spawnDrunkard: the most drunkards an inn sends out at once, by the working population
    typedef enum DrunkardLimit {
        DRKL_SMALL_WORKFORCE_LIMIT = 20,
        DRKL_SMALL_WORKFORCE = 1,
        DRKL_MEDIUM_WORKFORCE_LIMIT = 50,
        DRKL_MEDIUM_WORKFORCE = 2,
        DRKL_LARGE_WORKFORCE_LIMIT = 100,
        DRKL_LARGE_WORKFORCE = 3,
        DRKL_HUGE_WORKFORCE = 4
    } DrunkardLimit;

    // spawnMotherOrChild: mothers and children only appear while no enemy troops are near (in single player
    // skirmish: until the enemy troop value exceeds FMSP_ENEMY_TROOP_VALUE_UNSAFE, again once it is at most
    // FMSP_ENEMY_TROOP_VALUE_SAFE), up to FMSP_MAX_MOTHERS_AND_CHILDREN; children need a popularity of at least
    // FMSP_MIN_POPULARITY_FOR_CHILDREN percent and come every 1 to FMSP_CHILD_COUNTDOWN_RANDOM_RANGE checks
    typedef enum FamilySpawn {
        FMSP_ENEMY_TROOP_VALUE_UNSAFE = 100,
        FMSP_ENEMY_TROOP_VALUE_SAFE = 40,
        FMSP_MAX_MOTHERS_AND_CHILDREN = 75,
        FMSP_CHILD_COUNTDOWN_RANDOM_RANGE = 3,
        FMSP_MIN_POPULARITY_FOR_CHILDREN = 50
    } FamilySpawn;

    // spawnPoisonCloudsAroundBuilding: tries PCSP_PLACEMENT_ATTEMPTS random spots up to PCSP_SPREAD_HALF tiles from
    // the building and spawns between 6 and 10 clouds there (the cloud index runs from a random start, the remainder
    // of PCSP_CLOUD_START_RANGE minus PCSP_CLOUD_START_OFFSET, up to PCSP_CLOUD_INDEX_END)
    typedef enum PoisonCloudSpawn {
        PCSP_PLACEMENT_ATTEMPTS = 20,
        PCSP_SPREAD_RANGE = 30,
        PCSP_SPREAD_HALF = 15,
        PCSP_CLOUD_START_RANGE = 5,
        PCSP_CLOUD_START_OFFSET = 2,
        PCSP_CLOUD_INDEX_END = 8
    } PoisonCloudSpawn;

    // updateFearFactorProductivity: productivity percentage of the workers, by the fear factor level (bad things
    // make the level negative)
    typedef enum FearFactorProductivity {
        FFPR_BAD_THINGS_5 = 150,
        FFPR_BAD_THINGS_4 = 140,
        FFPR_BAD_THINGS_3 = 130,
        FFPR_BAD_THINGS_2 = 120,
        FFPR_BAD_THINGS_1 = 110,
        FFPR_NEUTRAL = 100,
        FFPR_GOOD_THINGS_1 = 90,
        FFPR_GOOD_THINGS_2 = 80,
        FFPR_GOOD_THINGS_3 = 70,
        FFPR_GOOD_THINGS_4 = 60,
        FFPR_GOOD_THINGS_5 = 50
    } FearFactorProductivity;

    // updatePopularity: limits of the popularity (stored in hundredths of a percent); a castle with at most
    // POPL_SMALL_POPULATION people and less than POPL_SMALL_POPULATION_LOW_POPULARITY is set to
    // POPL_SMALL_POPULATION_POPULARITY
    typedef enum PopularityLimits {
        POPL_MAXIMUM = 10000,
        POPL_SMALL_POPULATION = 3,
        POPL_SMALL_POPULATION_LOW_POPULARITY = 5000,
        POPL_SMALL_POPULATION_POPULARITY = 7500
    } PopularityLimits;

    // updatePopularity: weekly popularity change from food, by the rations, plus a bonus for the food variety
    typedef enum FoodPopularityEffect {
        FPE_NO_POPULATION = 200,
        FPE_NO_FOOD = -200,
        FPE_NO_RATIONS = -200,
        FPE_SMALL_RATIONS = -100,
        FPE_EXTRA_RATIONS = 100,
        FPE_DOUBLE_RATIONS = 200,
        FPE_TWO_FOOD_TYPES = 25,
        FPE_THREE_FOOD_TYPES = 50,
        FPE_FOUR_FOOD_TYPES = 75
    } FoodPopularityEffect;

    // updatePopularity: weekly popularity change from crowding, the percentage of the population over the housing
    // capacity: the penalty of the first limit the crowding is at or below
    typedef enum CrowdingPopularityEffect {
        CPE_NOT_CROWDED_LIMIT = 100,
        CPE_SLIGHTLY_CROWDED_LIMIT = 120,
        CPE_SLIGHTLY_CROWDED = -50,
        CPE_CROWDED_LIMIT = 140,
        CPE_CROWDED = -100,
        CPE_VERY_CROWDED_LIMIT = 160,
        CPE_VERY_CROWDED = -150,
        CPE_OVERCROWDED_LIMIT = 180,
        CPE_OVERCROWDED = -200,
        CPE_EXTREMELY_OVERCROWDED = -250
    } CrowdingPopularityEffect;

    // updatePopularity: weekly popularity change from the tax setting (bribe level 3 is the largest bribe, tax level
    // 1 the lowest tax); a bribe that can not be paid counts as no taxes
    typedef enum TaxPopularityEffect {
        TXPE_UNPAID_BRIBE = 25,
        TXPE_BRIBE_LEVEL_3 = 175,
        TXPE_BRIBE_LEVEL_2 = 125,
        TXPE_BRIBE_LEVEL_1 = 75,
        TXPE_NO_TAXES = 25,
        TXPE_TAX_LEVEL_1 = -50,
        TXPE_TAX_LEVEL_2 = -100,
        TXPE_TAX_LEVEL_3 = -150,
        TXPE_TAX_LEVEL_4 = -200,
        TXPE_TAX_LEVEL_5 = -300,
        TXPE_TAX_LEVEL_6 = -400,
        TXPE_TAX_LEVEL_7 = -500,
        TXPE_TAX_LEVEL_8 = -600
    } TaxPopularityEffect;

    // updatePopularity: weekly popularity change while a fair runs and during the scenario events (lions, bandits
    // and fire are subtracted, marriage and jester added)
    typedef enum EventPopularityEffect {
        EVPE_FAIR = 400,
        EVPE_LIONS = 75,
        EVPE_BANDITS = 125,
        EVPE_FIRE = 50,
        EVPE_MARRIAGE = 200,
        EVPE_JESTER = 50
    } EventPopularityEffect;

    // updatePopularity: weekly popularity bonus from religion, by the percentage of blessed people: the bonus of the
    // first limit the percentage is at or below, plus a bonus for having a church and a cathedral
    typedef enum ReligionPopularityEffect {
        RLPE_NO_BONUS_LIMIT = 24,
        RLPE_LEVEL_1_LIMIT = 49,
        RLPE_LEVEL_1 = 50,
        RLPE_LEVEL_2_LIMIT = 74,
        RLPE_LEVEL_2 = 100,
        RLPE_LEVEL_3_LIMIT = 94,
        RLPE_LEVEL_3 = 150,
        RLPE_LEVEL_4 = 200,
        RLPE_CHURCH = 25,
        RLPE_CATHEDRAL = 50
    } ReligionPopularityEffect;

    // updatePopularity: weekly popularity bonus from ale, by the ale coverage percentage: the bonus of the highest
    // level whose minimum the coverage reaches
    typedef enum AlePopularityEffect {
        ALPE_LEVEL_1_MINIMUM = 25,
        ALPE_LEVEL_1 = 50,
        ALPE_LEVEL_2_MINIMUM = 50,
        ALPE_LEVEL_2 = 100,
        ALPE_LEVEL_3_MINIMUM = 75,
        ALPE_LEVEL_3 = 150,
        ALPE_LEVEL_4_MINIMUM = 100,
        ALPE_LEVEL_4 = 200
    } AlePopularityEffect;

    // updatePopularity: weekly popularity change per fear factor level
    typedef enum FearFactorPopularityEffect { FFPE_PER_LEVEL = 25 } FearFactorPopularityEffect;

    // updatePopularity: weekly popularity penalty during the plague, by how long the healers have been active: the
    // penalty of the first limit the activity is at or below, nothing above the last
    typedef enum PlaguePopularityEffect {
        PLPE_NO_HEALERS = -150,
        PLPE_ACTIVITY_1_LIMIT = 5,
        PLPE_ACTIVITY_1 = -125,
        PLPE_ACTIVITY_2_LIMIT = 10,
        PLPE_ACTIVITY_2 = -100,
        PLPE_ACTIVITY_3_LIMIT = 15,
        PLPE_ACTIVITY_3 = -75,
        PLPE_ACTIVITY_4_LIMIT = 20,
        PLPE_ACTIVITY_4 = -50,
        PLPE_ACTIVITY_5_LIMIT = 25,
        PLPE_ACTIVITY_5 = -25
    } PlaguePopularityEffect;

} // namespace Game
} // namespace OpenSHC
