/**
  Game balance constants used by TileMapState (Map/TileMapState/*.cpp).
  Written by hand: the values are the literals of the original, collected here so they are easy to find and change.
*/

#pragma once

namespace OpenSHC {
namespace Map {

    // checkBuildingCanBePlacedHere, isValidCastleSiteLocation, renderPreviewMapperWithBrush, setTerrain,
    // validateWallBuildPath, validateWallPlacementAtTile: how close (in tiles) enemy units and enemy buildings may be
    // to something being built. "Multiplayer" is every game that is not GM_SOLITARY
    typedef enum PlacementEnemyDistance {
        PLED_UNIT_MULTIPLAYER = 15,
        PLED_UNIT_SOLITARY = 30,
        PLED_BUILDING_MULTIPLAYER = 7,
        PLED_BUILDING_SOLITARY = 30,
        // opponent buildings, while placing in the map editor
        PLED_BUILDING_EDITOR = 7,
        // stockpiles, granaries and armouries in multiplayer
        PLED_UNIT_STORAGE = 3,
        // siege engines and portable shields
        PLED_UNIT_SIEGE_ENGINE = 3,
        // walls, crenels and stairs
        PLED_UNIT_WALL = 5,
        // enemy walls and buildings, for any building or wall
        PLED_ENEMY_STRUCTURE = 2
    } PlacementEnemyDistance;

    // evaluateBuildingPlacementAtCursor: an enemy unit this close (in tiles) prevents deleting a building or wall
    typedef enum DeleteEnemyDistance { DLED_MULTIPLAYER = 15, DLED_SOLITARY = 30 } DeleteEnemyDistance;

    // getCastleBuildRangeForMapSize: how far from the keep (in tiles) castle structures may be built, by map size
    typedef enum CastleBuildRange {
        CBRG_MAP_SIZE_160 = 45,
        CBRG_MAP_SIZE_200 = 50,
        CBRG_MAP_SIZE_300 = 60,
        CBRG_MAP_SIZE_400 = 70,
        CBRG_OTHER_MAP_SIZE = 70,
        // checkBuildingCanBePlacedHere: dog cages, killing pits, pitch ditches and drawbridges may be built this much
        // further out
        CBRG_TRAP_BONUS = 5,
        // isValidCastleSiteLocation, renderPreviewMapperWithBrush, setTerrain: added to the range when checking whether
        // the tile lies inside an opponent's castle range
        CBRG_OPPONENT_MARGIN = 5
    } CastleBuildRange;

    // setSignpostDistanceForCampaignMission: radius (in tiles) around signposts in which nothing may be built
    typedef enum SignpostNoBuildDistance {
        SNBD_DEFAULT = 30,
        SNBD_CAMPAIGN_MISSIONS_3_AND_4 = 15,
        SNBD_CAMPAIGN_MISSION_6 = 37,
        SNBD_ECONOMIC = 7,
        // checkBuildingCanBePlacedHere, renderPreviewMapperWithBrush, validateWallBuildPath: added to the radius when
        // placing a building, moat or wall
        SNBD_PLACEMENT_MARGIN = 5
    } SignpostNoBuildDistance;

    // updateSignpostNoBuildDistanceGrowth: number of countdown steps over which the no-build zone around signposts
    // grows to its full radius
    typedef enum SignpostZoneGrowth { SZGR_COUNTDOWN_STEPS = 40 } SignpostZoneGrowth;

    // checkBuildingCanBePlacedHere: how many of a building a player may have before no more can be placed
    typedef enum BuildingCountLimit {
        BCLM_DOG_CAGES = 10,
        // empty stockpiles, granaries and armouries: a new one may only be placed while there are fewer empty ones
        BCLM_EMPTY_STOCKPILES = 32,
        BCLM_EMPTY_GRANARIES = 8,
        BCLM_EMPTY_ARMOURIES = 8
    } BuildingCountLimit;

    // checkBuildingCanBePlacedHere: how much of the footprint has to lie on the right ground. Farms count every
    // grass and thick scrub flag of their tiles
    typedef enum ResourceSiteRequirement {
        RSRQ_FARM_GRASS = 50,
        RSRQ_QUARRY_BOULDER_TILES = 8,
        RSRQ_IRON_MINE_IRON_TILES = 4
    } ResourceSiteRequirement;

    // checkBuildingCanBePlacedHere: how far (in tiles) a tunnel entrance may be from the enemy building it digs to
    typedef enum TunnelPlacement { TNPL_MAX_TARGET_DISTANCE = 76 } TunnelPlacement;

    // processDamageToBuilding, processEntityDamageToBuildingCollateral: percentage of their maximum health that units
    // standing on a tower or gatehouse lose when it collapses
    typedef enum TowerCollapseUnitDamage {
        TCUD_LOOKOUT_TOWER = 25,
        TCUD_PERIMETER_TOWER = 50,
        TCUD_DEFENSE_TURRET = 50,
        TCUD_SQUARE_TOWER = 50,
        TCUD_ROUND_TOWER = 50,
        TCUD_GATEHOUSE = 50
    } TowerCollapseUnitDamage;

    // processDamageToBuilding, processEntityDamageToBuildingCollateral: a destroyed oil smelter holding up to
    // OSDF_MAX_PITCH_FOR_SMALL_FIRE pitch starts a small fire, one holding more starts a large fire and explodes
    typedef enum OilSmelterDestroyedFire {
        OSDF_MAX_PITCH_FOR_SMALL_FIRE = 4,
        OSDF_SMALL_FIRE_STRENGTH = 3,
        OSDF_LARGE_FIRE_STRENGTH = 5
    } OilSmelterDestroyedFire;

    // processDamageToBuilding, processEntityDamageToBuildingCollateral: added to
    // DAT_GameCore.battleIntensityAccumulator per point of damage dealt to a building or wall
    typedef enum BuildingDamageBattleIntensity { BDBI_PER_DAMAGE_POINT = 10 } BuildingDamageBattleIntensity;

    // processDamageToBuilding: a wall tile with at most WDBN_MAX_NEIGHBOURS_FOR_BONUS walls next to it takes
    // 1 + 1 / WDBN_BONUS_DIVISOR of the damage, one with more than WDBN_MIN_NEIGHBOURS_FOR_REDUCTION takes
    // 1 / WDBN_REDUCTION_DIVISOR of it
    typedef enum WallDamageByNeighbours {
        WDBN_MAX_NEIGHBOURS_FOR_BONUS = 1,
        WDBN_BONUS_DIVISOR = 2,
        WDBN_MIN_NEIGHBOURS_FOR_REDUCTION = 2,
        WDBN_REDUCTION_DIVISOR = 2
    } WallDamageByNeighbours;

    // processDamageToBuilding: the first hit on an undamaged wall more than WFHT_MIN_HEIGHT_ABOVE_GROUND high lowers it
    // by WFHT_HEIGHT_LOST on top of the damage
    typedef enum WallFirstHit { WFHT_MIN_HEIGHT_ABOVE_GROUND = 60, WFHT_HEIGHT_LOST = 20 } WallFirstHit;

    // validateWallPlacementAtTile: a wall may be built over an existing wall tile once that has taken this much damage
    typedef enum WallRebuild { WRBD_MIN_DAMAGE = 12 } WallRebuild;

    // updatePitchDitches: how a lit pitch ditch burns and spreads its fire to its neighbours
    typedef enum PitchDitchFire {
        PDFI_TICKS_BEFORE_SPREADING = 20,
        PDFI_MAX_SPREAD_HEIGHT_DIFFERENCE = 25,
        PDFI_FIRE_STRENGTH = 3,
        PDFI_BURNT_OUT_TICKS_BEFORE_REMOVAL = 200
    } PitchDitchFire;

    // advanceMoatDigProgress, createMoatData, findNearestFriendlyMoatTileForDigging: digging moat tiles
    typedef enum MoatDigging {
        // digging steps until a moat tile is dug out
        MDIG_STEPS_PER_TILE = 4,
        // a moat tile this crowded gets no more diggers; each digger sent to it adds MDIG_CROWDING_PER_DIGGER, and
        // updateUnits and the Update<Unit> of every digging unit take it off again when the digger leaves
        MDIG_MAX_CROWDING = 100,
        MDIG_CROWDING_PER_DIGGER = 20,
        // weights of a moat tile's score for a human player's digger (lower is better)
        MDIG_PATH_COST_WEIGHT = 10,
        MDIG_TARGET_DISTANCE_DIVISOR = 2
    } MoatDigging;

    // prepareAreaForBuildingPlacement: percentage of the cost refunded for a resource building or farm removed to make
    // room for a new building
    typedef enum BuildingReplacementRefund { BRRF_PERCENTAGE = 50 } BuildingReplacementRefund;

    // placeApplefarm, placeBarracks, placeDairyfarm, placeHopfarm, placeKillingPit, placePositiveFearfactor,
    // placeQuarry, placeSiegeTent, placeStockpile, placeWheatfarm, placeWorkshopOrHovel: below this popularity (in
    // hundredths) a new building without enough peasants to work it shows the "not enough peasants" feedback
    typedef enum PeasantShortageWarning { PSWN_MIN_POPULARITY = 5000 } PeasantShortageWarning;

    // hasOwnFlagOrBrazierNearby, removeOwnFlagsAndBraziersNearby: radius (in tiles) in which the delete tool finds a
    // player's own flags and braziers
    typedef enum FlagAndBrazierRemoval { FABR_SEARCH_DISTANCE = 4 } FlagAndBrazierRemoval;

} // namespace Map
} // namespace OpenSHC
