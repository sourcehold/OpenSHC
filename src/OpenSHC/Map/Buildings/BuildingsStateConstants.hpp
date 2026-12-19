/**
  Game balance constants used by BuildingsState (Map/Buildings/BuildingsState/*.cpp).
  Written by hand: the values are the literals of the original, collected here so they are easy to find and change.
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // getBuildingCost, getPriceForDisbandedUnitType: gold price of a unit (siege engines take theirs from the
        // building costs). getBuildingCost answers several units with one case and uses the first unit's price for
        // the group: pikemen for macemen, crossbowmen and tunnelers, swordsmen for knights, laddermen for the moat.
        typedef enum UnitGoldPrice {
            UGP_ARCHER = 12,
            UGP_SPEARMAN = 8,
            UGP_PIKEMAN = 20,
            UGP_MACEMAN = 20,
            UGP_CROSSBOWMAN = 20,
            UGP_SWORDSMAN = 40,
            UGP_KNIGHT = 40,
            UGP_LADDERMAN = 1,
            UGP_ENGINEER = 30,
            UGP_MONK = 10,
            UGP_TUNNELER = 20
        } UnitGoldPrice;

        // getBuildingCost, resourceGainForKillingPitAndPitchDitch: gold price of the traps and the brazier, which
        // replaces their building cost row (getBuildingCost uses the killing pit's price for the brazier too)
        typedef enum PlacementGoldCost { PGC_PITCH_DITCH = 2, PGC_KILLING_PIT = 5 } PlacementGoldCost;

        // getRequiredEngineerCountForSiegeBuilding, getRequiredEngineersCount, UpdateOutpostBuilding and the
        // Update<Engine>Building of the siege tents: engineers that operate a siege engine.
        // getRequiredEngineerCountForSiegeBuilding answers the catapult with the fire ballista's and the battering ram
        // with the siege tower's count, and SECR_NO_BUILDING when no building is given.
        // UnitsState::getRemainingRequiredEngineers: engineers still needed to man a siege engine unit; a siege tent
        // needs SECR_SIEGE_TENT_LARGER when bit 1 of the unit's fixed random number is set.
        // TribesState::giveTribeMoveInstruction, giveTribeAnInstruction: a siege engine moves only with its full crew
        // on board.
        typedef enum SiegeEngineCrew {
            SECR_NO_BUILDING = 2,
            SECR_FIRE_BALLISTA = 2,
            SECR_CATAPULT = 2,
            SECR_TREBUCHET = 3,
            SECR_SIEGE_TOWER = 4,
            SECR_BATTERING_RAM = 4,
            SECR_PORTABLE_SHIELD = 1,
            SECR_MANGONEL = 2,
            SECR_BALLISTA = 2,
            SECR_SIEGE_TENT = 2,
            SECR_SIEGE_TENT_LARGER = 3
        } SiegeEngineCrew;

        // harmWheatFarmsOfPlayer, harmHopFarmsOfPlayer, harmAppleFarmTreesOfPlayer, setDairyFarmCheeseCounter: the
        // farm disease events. The grow counters count up, so they are set back to a negative value; the dairy farm
        // brings in no new cow until its countdown has run out.
        typedef enum FarmDiseaseEvent {
            FDEV_WHEAT_GROW_COUNTER = -1200,
            FDEV_HOPS_GROW_COUNTER = -1800,
            FDEV_APPLE_TREE_STAGE_TRACKER = -1200,
            FDEV_MAD_COWS_NO_NEW_COW_TICKS = 1600
        } FarmDiseaseEvent;

        // growWheat, growHops: number of field tiles at a stage before the farmer starts harvesting or collecting
        typedef enum FarmHarvestThreshold {
            FHT_WHEAT_GROWN_TILES_TO_HARVEST = 12,
            FHT_WHEAT_CUT_TILES_TO_COLLECT_SHEAF = 4,
            FHT_HOPS_GROWN_TILES_TO_HARVEST = 6
        } FarmHarvestThreshold;

        // applyGateOrDrawbridgeOpenCloseChange, initializeGatePathfindingForOwner, updateGateDrawBridgeOpenCloseLogic:
        // automatic gatehouse operation. The open timers are ticks before the gate is operated automatically again;
        // an enemy closer than GAO_ENEMY_NEAR_DISTANCE (micro units, 8 per tile) closes the gate and keeps it closed
        // for GAO_KEEP_CLOSED_TICKS.
        typedef enum GateAutoOperation {
            GAO_OPENED_BY_DRAWBRIDGE_TICKS = 600,
            GAO_INITIAL_OPEN_TICKS = 2500,
            GAO_ENEMY_NEAR_DISTANCE = 200,
            GAO_KEEP_CLOSED_TICKS = 1200
        } GateAutoOperation;

        // setupBuildingData, extinguishBuildingFire: ticks during which a building cannot be set on fire
        typedef enum BuildingFireCooldown {
            BFC_NEW_BUILDING = 400,
            BFC_NEW_AI_BUILDING_IN_MULTIPLAYER = 2000,
            BFC_AFTER_EXTINGUISHED = 2000
        } BuildingFireCooldown;

        // updateBuildings: damage a burning building takes every BFDM_TICKS_BETWEEN_DAMAGE ticks (hovels, huts and
        // farms burn faster). The damage tick is the one where the load balancer modulo this value is 5.
        typedef enum BuildingFireDamage {
            BFDM_TICKS_BETWEEN_DAMAGE = 20,
            BFDM_DEFAULT = 1,
            BFDM_WOODEN_BUILDING = 4
        } BuildingFireDamage;

        // updateBuildings: a burning campground or parade ground loses one health per fire damage tick and goes out
        // below BGRD_GOES_OUT_BELOW, when its health is reset
        typedef enum BurningGround { BGRD_HEALTH = 500, BGRD_GOES_OUT_BELOW = 490 } BurningGround;

        // lightUpBuilding: minimum ticks between two "buildings are on fire" warnings
        typedef enum FireAlarm { FALM_TICKS_BETWEEN_WARNINGS = 800 } FireAlarm;

        // spreadFireRandomlyToBuildings: extra lottery weight of a very flammable building on top of the 1 every
        // flammable building has
        typedef enum FireSpreadWeight { FSW_VERY_FLAMMABLE_EXTRA = 4 } FireSpreadWeight;

        // processDamageFromKillingPit: damage a killing pit deals to the enemy unit that steps on it
        typedef enum KillingPitDamage { KPD_TO_UNIT = 18000 } KillingPitDamage;

        // recomputeAllFearFactors: every FFLV_POPULATION_PER_STEP peasants need one more good or bad thing for the next
        // fear factor level, which is capped at plus and minus FFLV_MAX
        typedef enum FearFactorLevel { FFLV_POPULATION_PER_STEP = 16, FFLV_MAX = 5 } FearFactorLevel;

        // processPlacementResourceLossForBuildingType: only every PDPC_TILES_PER_PITCH-th pitch ditch tile costs pitch
        typedef enum PitchDitchPitchCost { PDPC_TILES_PER_PITCH = 4 } PitchDitchPitchCost;

        // giveBackResourceForDestroyedBuilding: refunds. Siege That always refunds DBRF_SIEGE_THAT_PERCENTAGE percent;
        // an erased wall or wood tile gives back this many quarters of a stone or wood at a 100 percent refund.
        typedef enum DestroyedBuildingRefund {
            DBRF_SIEGE_THAT_PERCENTAGE = 100,
            DBRF_WALL_STONE_QUARTERS = 2,
            DBRF_WOOD_QUARTERS = 2
        } DestroyedBuildingRefund;

        // updateBuildings: an AI catapult or fire ballista that belongs to no attack wave is removed after this many
        // ticks
        typedef enum AISiegeEngineRemoval { AISR_AFTER_TICKS = 2400 } AISiegeEngineRemoval;

        // updateLordLadyJesterAndGhostUnits: population a solitary castle needs before a ghost haunts its shrine
        typedef enum ShrineGhost { SGH_MIN_POPULATION = 40 } ShrineGhost;

        // setupBuildingData, UpdateOutpostBuilding: an AI outpost keeps OPG_MIN_SIZE plus a random 0 to
        // OPG_RANDOM_RANGE - 1 units in its garrison, and checks it every OPG_TICKS_BETWEEN_CHECKS ticks
        typedef enum OutpostGarrison {
            OPG_MIN_SIZE = 6,
            OPG_RANDOM_RANGE = 2,
            OPG_TICKS_BETWEEN_CHECKS = 1200
        } OutpostGarrison;

        // findQuarryPileThatIsCloseAndHasMostStone: a pile with at least QPC_MIN_STONE_FOR_BONUS stone scores its
        // stone on top of its closeness, or only its stone / QPC_SMALL_PILE_DIVISOR up to QPC_FULL_BONUS_ABOVE stone
        typedef enum QuarryPileChoice {
            QPC_MIN_STONE_FOR_BONUS = 8,
            QPC_FULL_BONUS_ABOVE = 40,
            QPC_SMALL_PILE_DIVISOR = 2
        } QuarryPileChoice;

    } // namespace Buildings
} // namespace Map
} // namespace OpenSHC
