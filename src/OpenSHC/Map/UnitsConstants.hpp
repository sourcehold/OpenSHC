/**
  Game balance constants used by the free functions of Units (Map/Units/*.cpp, mostly the Update<Unit> functions).
  Written by hand: the values are the literals of the original, collected here so they are easy to find and change.
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {

        // UpdateArabianArcher, UpdateArabianSwordsman, UpdateAssassin, UpdateCatapult, UpdateCrossbowman,
        // UpdateCrusaderArcher, UpdateEngineer, UpdateFireBallista, UpdateFireThrower, UpdateHorseArcher, UpdateKnight,
        // UpdateLadderman, UpdateMaceman, UpdateMonk, UpdatePeasant, UpdatePikeman, UpdateShield, UpdateSiegeTower,
        // UpdateSlave, UpdateSlinger, UpdateSpearman, UpdateSwordsman, UpdateTunneler: a unit whose move order is still
        // delayed (moveInstructionSpeedDelayTracker, so that a group sets off together) by more than this many ticks
        // stands still
        typedef enum GroupMoveStartDelay { GMSD_STAND_STILL_ABOVE = 70 } GroupMoveStartDelay;

        // Update<Unit> of the military units and animals: distances to the closest enemy (closestEnemyMicroDistance).
        // CEDI_NEARBY: an enemy closer than this ends relaxed idling and AI hold back. CEDI_CLOSE: an alert unit idles
        // next to the enemy within this. CEDI_RANGED_ATTACK: archers, crossbowmen, slingers, horse archers and the fire
        // ballista shoot within this. CEDI_FIRE_THROWER_ATTACK and CEDI_SIEGE_ENGINE_ATTACK (ballista, fire ballista,
        // mangonel) likewise. CEDI_MELEE_ENGAGE: an assassin sneaks, a maceman charges (outside the solitary game) and
        // a monk stops idling within this. CEDI_ANIMAL_FRIGHTENED: deer and hunting dogs react to an enemy within this
        typedef enum ClosestEnemyDistance {
            CEDI_NEARBY = 400,
            CEDI_CLOSE = 96,
            CEDI_RANGED_ATTACK = 432,
            CEDI_FIRE_THROWER_ATTACK = 160,
            CEDI_SIEGE_ENGINE_ATTACK = 680,
            CEDI_MELEE_ENGAGE = 192,
            CEDI_ANIMAL_FRIGHTENED = 200
        } ClosestEnemyDistance;

        // Update<Unit> of the military units: a unit that has reached its destination looks for a target or for its
        // AI rally point once every this many ticks
        typedef enum UnitIdleCheckInterval { UICI_TICKS_BETWEEN_CHECKS = 40 } UnitIdleCheckInterval;

        // Update<Unit> of the military units: an AI unit attacking a wall (or a gatehouse or tower) gives up when the
        // path cost to it is more than the AI's cheapest attack path cost plus this margin
        typedef enum AIBuildingAttackGiveUp {
            ABAG_WALL_PATH_COST_MARGIN = 15,
            ABAG_GATE_OR_TOWER_PATH_COST_MARGIN = 10
        } AIBuildingAttackGiveUp;

        // Update<Unit> of the military units: damage per hit to a wall, to a gatehouse or tower and to any other
        // building. BDBU_ARCHER is the European archer. BDBU_BATTERING_RAM is the ram's damage per hit and
        // BDBU_TUNNEL_COLLAPSE the damage (direct and collateral) of a collapsing tunnel
        typedef enum BuildingDamageByUnit {
            BDBU_ARCHER_WALL = 2,
            BDBU_ARCHER_GATE_OR_TOWER = 1,
            BDBU_ARCHER_OTHER = 4,
            BDBU_CROSSBOWMAN_WALL = 2,
            BDBU_CROSSBOWMAN_GATE_OR_TOWER = 2,
            BDBU_CROSSBOWMAN_OTHER = 4,
            BDBU_SPEARMAN_WALL = 4,
            BDBU_SPEARMAN_GATE_OR_TOWER = 3,
            BDBU_SPEARMAN_OTHER = 8,
            BDBU_PIKEMAN_WALL = 6,
            BDBU_PIKEMAN_GATE_OR_TOWER = 4,
            BDBU_PIKEMAN_OTHER = 20,
            BDBU_MACEMAN_WALL = 6,
            BDBU_MACEMAN_GATE_OR_TOWER = 4,
            BDBU_MACEMAN_OTHER = 35,
            BDBU_SWORDSMAN_WALL = 10,
            BDBU_SWORDSMAN_GATE_OR_TOWER = 6,
            BDBU_SWORDSMAN_OTHER = 70,
            BDBU_KNIGHT_WALL = 10,
            BDBU_KNIGHT_GATE_OR_TOWER = 6,
            BDBU_KNIGHT_OTHER = 70,
            BDBU_MONK_WALL = 4,
            BDBU_MONK_GATE_OR_TOWER = 3,
            BDBU_MONK_OTHER = 20,
            BDBU_TUNNELER_WALL = 6,
            BDBU_TUNNELER_GATE_OR_TOWER = 4,
            BDBU_TUNNELER_OTHER = 20,
            BDBU_LORD_WALL = 10,
            BDBU_LORD_GATE_OR_TOWER = 6,
            BDBU_LORD_OTHER = 70,
            BDBU_ARABIAN_ARCHER_WALL = 2,
            BDBU_ARABIAN_ARCHER_GATE_OR_TOWER = 1,
            BDBU_ARABIAN_ARCHER_OTHER = 4,
            BDBU_SLINGER_WALL = 2,
            BDBU_SLINGER_GATE_OR_TOWER = 1,
            BDBU_SLINGER_OTHER = 4,
            BDBU_ASSASSIN_WALL = 10,
            BDBU_ASSASSIN_GATE_OR_TOWER = 6,
            BDBU_ASSASSIN_OTHER = 70,
            BDBU_HORSE_ARCHER_WALL = 2,
            BDBU_HORSE_ARCHER_GATE_OR_TOWER = 1,
            BDBU_HORSE_ARCHER_OTHER = 4,
            BDBU_ARABIAN_SWORDSMAN_WALL = 10,
            BDBU_ARABIAN_SWORDSMAN_GATE_OR_TOWER = 6,
            BDBU_ARABIAN_SWORDSMAN_OTHER = 70,
            BDBU_FIRE_THROWER_WALL = 2,
            BDBU_FIRE_THROWER_GATE_OR_TOWER = 1,
            BDBU_FIRE_THROWER_OTHER = 4,
            BDBU_BATTERING_RAM = 50,
            BDBU_TUNNEL_COLLAPSE = 10
        } BuildingDamageByUnit;

        // Update<Unit> of the shooting units: heights above the feet (or the aimed point) used for a shot. A shot at a
        // unit is timed by the line of sight between PAIM_SHOOTER_HEIGHT (PAIM_HORSE_ARCHER_SHOOTER_HEIGHT) and
        // PAIM_TARGET_UNIT_HEIGHT; the projectile is aimed PAIM_TARGET_POINT_HEIGHT above the target point
        // (PAIM_BALLISTA_TARGET_POINT_HEIGHT for a ballista, PAIM_BOILING_OIL_TARGET_HEIGHT for an engineer's boiling
        // oil). PAIM_DEFAULT_FLIGHT_TIME is passed to prepareProjectileTarget for a shot not timed by line of sight.
        // UnitsState::acquireShootTarget and findNearestShootableDeer check the line of sight between the same two
        // heights when they pick a target
        typedef enum ProjectileAim {
            PAIM_SHOOTER_HEIGHT = 30,
            PAIM_HORSE_ARCHER_SHOOTER_HEIGHT = 45,
            PAIM_TARGET_UNIT_HEIGHT = 26,
            PAIM_TARGET_POINT_HEIGHT = 30,
            PAIM_BALLISTA_TARGET_POINT_HEIGHT = 26,
            PAIM_BOILING_OIL_TARGET_HEIGHT = 10,
            PAIM_DEFAULT_FLIGHT_TIME = 200
        } ProjectileAim;

        // UpdateBallista, UpdateCatapult, UpdateFireBallista, UpdateFireThrower, UpdateMangonel, UpdateSlinger,
        // UpdateTrebuchet: ticks before a unit looks for a target again (stored negated in targetSearchCooldown) when
        // it found none or its target is out of range, when its building target is no longer valid, and while it waits
        // for its crew. RTD_INVALID_BUILDING_ATTEMPTS is how many target searches may find an invalid building target
        // before the unit waits RTD_INVALID_BUILDING_TICKS
        typedef enum RetargetDelay {
            RTD_NO_TARGET_TICKS = 40,
            RTD_FIRE_BALLISTA_NO_TARGET_TICKS = 60,
            RTD_INVALID_BUILDING_TICKS = 80,
            RTD_CREW_WAIT_TICKS = 200,
            RTD_INVALID_BUILDING_ATTEMPTS = 10
        } RetargetDelay;

        // UpdateBallista, UpdateBatteringRam, UpdateCatapult, UpdateFireBallista, UpdateMangonel, UpdateShield,
        // UpdateSiegeTower, UpdateTrebuchet: an engineer closer than this (micro units, on both axes) to a siege engine
        // counts as part of its crew
        typedef enum SiegeCrew { SCRW_ENGINEER_DISTANCE = 30 } SiegeCrew;

        // UpdateBallista, UpdateCatapult, UpdateFireBallista, UpdateFireThrower, UpdateMangonel, UpdateSlinger,
        // UpdateTrebuchet: attack range in tiles; a target point further away than this is given up
        typedef enum AttackRangeInTiles {
            ARIT_SLINGER = 22,
            ARIT_FIRE_THROWER = 11,
            ARIT_BALLISTA = 85,
            ARIT_CATAPULT = 75,
            ARIT_FIRE_BALLISTA = 54,
            ARIT_MANGONEL = 70,
            ARIT_TREBUCHET = 85
        } AttackRangeInTiles;

        // UpdateCatapult, UpdateFireBallista: an AI siege engine moving towards the enemy stops once the path cost of
        // its tile is at most SREP_CLOSE_ENOUGH_PATH_COST. Otherwise it searches for a cheaper tile in the radii
        // SREP_SEARCH_RADIUS_1 to _5 in turn, until a search gains more than SREP_MIN_COST_GAIN
        typedef enum SiegeReposition {
            SREP_CLOSE_ENOUGH_PATH_COST = 15,
            SREP_SEARCH_RADIUS_1 = 5,
            SREP_SEARCH_RADIUS_2 = 10,
            SREP_SEARCH_RADIUS_3 = 20,
            SREP_SEARCH_RADIUS_4 = 60,
            SREP_SEARCH_RADIUS_5 = 120,
            SREP_MIN_COST_GAIN = 2
        } SiegeReposition;

        // UpdateFireBallista, UpdateMangonel: radius in which an AI siege engine with no unit in range looks for an
        // enemy building to attack
        typedef enum SiegeBuildingSearchRadius {
            SBSR_FIRE_BALLISTA = 52,
            SBSR_MANGONEL = 68
        } SiegeBuildingSearchRadius;

        // UpdateCatapult: an AI catapult that has missed more shots, or hit its own side more often, than this moves
        // somewhere else
        typedef enum CatapultRelocation {
            CTRL_MISSED_SHOTS_LIMIT = 5,
            CTRL_FRIENDLY_HITS_LIMIT = 4
        } CatapultRelocation;

        // UpdateHorseArcher: ticks between a riding horse archer's checks for something to shoot
        typedef enum HorseArcherShooting { HRSA_CHECK_INTERVAL_TICKS = 100 } HorseArcherShooting;

        // UpdateLord: an AI lord shot at more than LRDB_AI_RETREAT_UNDER_FIRE times retreats; it goes to the
        // campfire when the enemy troops are weaker than the _SAFE_ values. Any lord retreats to the keep when more
        // than LRDB_DANGEROUS_ANIMALS_LIMIT war dogs and lions are on the map
        typedef enum LordBehaviour {
            LRDB_AI_RETREAT_UNDER_FIRE = 10,
            LRDB_SAFE_ENEMY_RANGED_TROOP_VALUE = 100,
            LRDB_SAFE_ENEMY_TROOP_VALUE = 200,
            LRDB_DANGEROUS_ANIMALS_LIMIT = 2
        } LordBehaviour;

        // UpdateLord: the killer of a lord takes this percentage of the victim's gold (at least LDLT_MIN_GOLD, at most
        // LDLT_MAX_GOLD) and of the victim's goods
        typedef enum LordLoot { LDLT_PERCENTAGE = 25, LDLT_MIN_GOLD = 500, LDLT_MAX_GOLD = 100000 } LordLoot;

        // UpdateAppleFarmer, UpdateArmorer, UpdateBaker, UpdateBlacksmith, UpdateBrewer, UpdateDairyFarmer,
        // UpdateFletcher, UpdateHopsFarmer, UpdateMiller, UpdatePitchman, UpdatePoleTurner, UpdateQuarryMason,
        // UpdateQuarryWorker, UpdateTanner, UpdateWheatFarmer, UpdateWoodcutter: countdown set on the workplace when
        // its worker dies
        typedef enum WorkplaceWorkerLoss { WPWL_COUNTDOWN_TICKS = 4000 } WorkplaceWorkerLoss;

        // Update<Worker>: goods a worker produces per work cycle, before the productivity bonus of
        // ComputeGoodsProduced. The hops farmer produces GPPC_HOPS_FARMER_SOLITARY in the solitary game
        typedef enum GoodsProducedPerCycle {
            GPPC_WOODCUTTER = 12,
            GPPC_QUARRY = 8,
            GPPC_IRON_MINER = 1,
            GPPC_PITCHMAN = 1,
            GPPC_APPLE_FARMER = 3,
            GPPC_DAIRY_FARMER = 3,
            GPPC_WHEAT_FARMER = 2,
            GPPC_HOPS_FARMER = 2,
            GPPC_HOPS_FARMER_SOLITARY = 1,
            GPPC_HUNTER = 6,
            GPPC_MILLER = 1,
            GPPC_BAKER = 8,
            GPPC_BREWER = 1,
            GPPC_FLETCHER = 1,
            GPPC_POLE_TURNER = 1,
            GPPC_BLACKSMITH = 1,
            GPPC_TANNER = 1,
            GPPC_ARMORER = 1
        } GoodsProducedPerCycle;

        // ComputeGoodsProduced: productivity percentage added in every game mode but the solitary one
        typedef enum GoodsProductionBonus { GDPB_NON_SOLITARY_PRODUCTIVITY = 50 } GoodsProductionBonus;

        // UpdateArmorer, UpdateBlacksmith, UpdateBrewer, UpdateFletcher, UpdatePoleTurner, UpdateTanner,
        // UpdateWoodcutter: ticks a workshop worker works on one item, and a woodcutter saws one plank
        typedef enum WorkshopWorkTicks { WSWT_WORKSHOP_ITEM = 30, WSWT_WOODCUTTER_PLANK = 48 } WorkshopWorkTicks;

        // UpdateAppleFarmer, UpdateHopsFarmer, UpdateWoodcutter, UpdateQuarryWorker, UpdateOx: apples and hops picked
        // before a farmer goes back, chops after which a tree falls (one more than this), and the stone an ox carries
        // (a quarry with less stone than this has its worker cut more)
        typedef enum HarvestWork {
            HVW_APPLES_PER_TRIP = 4,
            HVW_HOPS_PER_TRIP = 6,
            HVW_CHOPS_BEFORE_TREE_FALLS = 3,
            HVW_OX_LOAD = 8
        } HarvestWork;

        // Update<Worker>: most goods of one kind a storage building takes from a worker (the maxCapacity of
        // addResourceToStockpile and the storage limit of getResourceCountThatCanBeDeposited). An armory or granary
        // holds STRC_ARMORY_WEAPON or STRC_GRANARY_FOOD goods in total, which BuildingsState's addResourceToArmory,
        // addResourceToGranary, computeArmoryRemainingCapacity, getArmoryIDIfSpaceLeft,
        // getBuildingThatCanStoreThisResource, getResourceSpace and UpdateGranary test against
        typedef enum StorageCapacity {
            STRC_GRANARY_FOOD = 250,
            STRC_ARMORY_WEAPON = 50,
            STRC_STOCKPILE_WOOD = 48,
            STRC_STOCKPILE_STONE = 48,
            STRC_STOCKPILE_IRON = 48,
            STRC_STOCKPILE_PITCH = 16,
            STRC_STOCKPILE_HOPS = 16,
            STRC_STOCKPILE_ALE = 16,
            STRC_STOCKPILE_WHEAT = 32,
            STRC_STOCKPILE_FLOUR = 32
        } StorageCapacity;

        // UpdateCow: ticks a cow waits at the tannery before it is slaughtered
        typedef enum TanneryCow { TNCW_WAIT_BEFORE_SLAUGHTER = 1000 } TanneryCow;

        // UpdateInnkeeper: flagons an inn gets per barrel of ale, the flagons at which it counts as full, and the
        // drunkard spawn countdown set while ale is served
        typedef enum InnkeeperAle {
            INKP_FLAGONS_PER_ALE = 160,
            INKP_INN_FULL = 400,
            INKP_DRUNKARD_SPAWN_TICKS = 300
        } InnkeeperAle;

        // UpdateChild, UpdateMother: more mothers and children than this make one disappear; their health; children
        // walk home when popularity is below MACH_CHILDREN_GO_HOME_BELOW_POPULARITY
        typedef enum MothersAndChildren {
            MACH_MOTHERS_AND_CHILDREN_LIMIT = 75,
            MACH_HEALTH = 60000,
            MACH_CHILDREN_GO_HOME_BELOW_POPULARITY = 50
        } MothersAndChildren;

        // UpdatePriest: ticks a priest stays in the church, the blessing a unit receives, blessings per outing and the
        // distance (in tiles) from which a priest blesses
        typedef enum PriestWork {
            PRST_CHURCH_TICKS = 300,
            PRST_BLESSING_DURATION = 8000,
            PRST_BLESSINGS_PER_OUTING = 4,
            PRST_BLESSING_REACH = 5
        } PriestWork;

        // UpdateHealer: ticks a healer stays in the apothecary, plague activity added per treated cloud, and the
        // interval in ticks at which a walking healer checks for a nearby cloud
        typedef enum HealerWork {
            HLR_APOTHECARY_TICKS = 300,
            HLR_PLAGUE_ACTIVITY_PER_CLOUD = 2,
            HLR_CLOUD_CHECK_INTERVAL = 8
        } HealerWork;

        // UpdateLion: a lion tribe hungry for this many ticks hunts within the _SEARCH_RADIUS (any animal when
        // starving or enraged); after a hunt the lion rests LNHT_COOLDOWN_TICKS
        typedef enum LionHunting {
            LNHT_HUNGRY_TICKS = 10,
            LNHT_STARVING_TICKS = 3000,
            LNHT_HUNGRY_SEARCH_RADIUS = 25,
            LNHT_STARVING_SEARCH_RADIUS = 50,
            LNHT_ENRAGED_SEARCH_RADIUS = 200,
            LNHT_COOLDOWN_TICKS = 1000
        } LionHunting;

        // UpdateCageDog: war dogs are released when the enemy troops within CGDG_ENEMY_SCAN_RADIUS of the kennel are
        // worth CGDG_RELEASE_TROOP_VALUE or number more than CGDG_RELEASE_TROOP_COUNT; a released dog attacks the
        // closest enemy within CGDG_ATTACK_RANGE of the kennel
        typedef enum CageDogRelease {
            CGDG_ENEMY_SCAN_RADIUS = 16,
            CGDG_RELEASE_TROOP_VALUE = 25,
            CGDG_RELEASE_TROOP_COUNT = 5,
            CGDG_ATTACK_RANGE = 15
        } CageDogRelease;

        // UpdateFireEater, UpdateJuggler: ticks before an entertainer leaves
        typedef enum EntertainerLifetime { ENTL_LIFETIME_TICKS = 2000 } EntertainerLifetime;

    } // namespace Units
} // namespace Map
} // namespace OpenSHC
