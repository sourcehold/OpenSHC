#include "OpenSHC/Globals/DAT_MapDefinedData.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_AIVState.hpp"
#include "OpenSHC/Globals/DAT_BlendingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_SoundEffectsHelperData1.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/DAT_WildlifeState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"
#include "OpenSHC/Globals/SEC_SkirmishLobbySetupStructure.hpp"

namespace OpenSHC {

// The original's initial values, taken from its .data.
__declspec(selectany) __declspec(align(4)) OpenSHC::Map::MapDefinedData DAT_MapDefinedData = {
    { 0 }, // padding_0x0
    { "tile_null", "tile_land8", "tile_chevrons", "tile_null", "tile_sea8", "tile_buildings1", "tile_buildings2",
        "tile_workshops", "tile_cliffs", "tile_walls", "tile_null", "tile_land3", "tile_null", "tile_farmland",
        "tile_goods", "floats", "body_peasant", "body_archer", "body_woodcutter", "body_fletcher", "body_ox",
        "anim_buildings2", "smoke-30x30", "tile_null", "anim_quarry", "anim_windmill", "anim_fletcher", "anim_goods",
        "tree_birch", "tree_pine", "tree_chestnut", "body_stonemason", "body_farmer", "body_missile",
        "body_ladder_bearer", "body_baker", "body_miller", "tile_data", "body_spearman", "body_pikeman",
        "body_crossbowman", "body_swordsman", "body_maceman", "body_knight", "interface_buttons", "interface_icons2",
        "anim_iron_miner", "tile_burnt", "tile_churches", "face800-blank", "anim_brewer", "tile_castle", "body_brewer",
        "anim_castle", "tile_land_macros", "tile_rocks8", "tile_rocks_chevrons", "anim_blacksmith", "body_blacksmith",
        "tile_land_and_stones", "body_iron_miner", "body_catapult", "body_cow", "anim_poleturner", "anim_pitch_dugout",
        "anim_baker", "anim_woodcutter", "anim_drawbridge", "anim_tanner", "tree_oak", "tree_shrub1", "tree_shrub2",
        "body_pitch_worker", "body_poleturner", "body_tanner", "anim_flags", "body_horse_trader", "body_trader",
        "icons_placeholders", "tile_null", "body_drunkard", "body_tent", "body_mangonel", "body_trebutchet",
        "float_pop_circ", "body_siege_engineer", "font_stronghold_aa", "anim_farmer", "body_hunter", "anim_hunter",
        "body_deer", "body_lion", "body_rabbit", "body_camel", "body_dog", "body_priest", "tree_apple", "anim_stables",
        "body_lady", "body_lord", "body_jester", "body_armourer", "anim_armourer", "anim_shields", "NULL",
        "body_tunnelor", "cursors", "mapedit_buttons", "body_fighting_monk", "body_knight_top", "tile_null",
        "tile_null", "anim_boiled_oil", "anim_gallows", "anim_maypole", "oil_dropped", "tile_null", "body_fire",
        "body_man_burning", "body_ballista", "body_shield", "body_missile_2", "body_battering_ram", "body_siege_tower",
        "body_steam", "body_chicken", "body_mother", "body_boy", "body_girl", "anim_tunnels", "body_juggler",
        "body_fire_eater", "body_healer", "body_disease", "body_missile_cow", "cracks", "body_gate", "body_brazier",
        "killing_pits", "pitch_ditches", "blast3", "scribe", "tile_null", "body_fire2", "body_missile_fire",
        "font_slanted", "body_innkeeper", "icons_front_end", "tile_ruins", "icons_front_end_combat",
        "icons_front_end_economics", "icons_front_end_builder", "mini_cursors", "body_chicken_brown", "anim_market",
        "interface_icons3", "tile_flatties", "rock_chips", "anim_ducking_stool", "anim_dungeon", "anim_gibbet",
        "anim_healer", "anim_stocks", "interface_slider_bar", "anim_campaign_map_flags", "tile_sea_new_01",
        "body_seagull", "body_crow", "puff of smoke", "body_splash", "anim_inn", "floats_new", "anim_whitecaps",
        "army_units", "anim_stake", "anim_killing_pits", "enemy_faces", "anim_rack", "anim_dog_cage",
        "anim_dancing_bear", "anim_chopping_block", "body_fireman", "interface_army", "interface_ruins",
        "body_animal_burning_big", "body_animal_burning_small", "anim_heads", "body_ghost", "anim_flag_small",
        "body_arab_shortbow", "body_arab_slave", "body_arab_slinger", "body_arab_assasin", "body_horse_archer_top",
        "body_arab_swordsman", "body_arab_grenadier", "body_arab_ballista", "assasin_rope", "body_horse_archer",
        "tree_cactii", "anim_crusader_flag", "body_info", "body_wolf", "skirmish_trail_icons", "body_saladin",
        "super chicken", "null" }, // GMNameArray
    { { &OpenSHC::DAT_TileMapState.GfxLayer, 0, 160800, 1, 1001 },
        { &OpenSHC::DAT_TileMapState.AlphaGFXLayer, 0, 160800, 1, 1033 },
        { &OpenSHC::DAT_TileMapState.PillarGFXLayer, 0, 160800, 1, 1002 },
        { &OpenSHC::DAT_TileMapState.LogicLayer, 0, 321600, 1, 1003 },
        { &OpenSHC::DAT_TileMapState.Logic2Layer, 0, 80400, 1, 1037 },
        { &OpenSHC::DAT_TileMapState.WallOwnerLayer, 0, 80400, 1, 1043 },
        { &OpenSHC::DAT_TileMapState.OrganismLayer, 0, 160800, 1, 1004 },
        { &OpenSHC::DAT_TileMapState.DamageLayer, 0, 80400, 1, 1020 },
        { &OpenSHC::DAT_TileMapState.MacroLayer, 0, 160800, 1, 1036 },
        { &OpenSHC::DAT_TileMapState.HeightLayer, 0, 80400, 1, 1005 },
        { &OpenSHC::DAT_TileMapState.DefaultHeightLayer, 0, 80400, 1, 1045 },
        { &OpenSHC::DAT_TileMapState.ShowHiLayer, 0, 80400, 1, 1006 },
        { &OpenSHC::DAT_TileMapState.MiscDisplayLayer, 0, 160800, 1, 1007 },
        { &OpenSHC::DAT_TileMapState.RandomLayer, 0, 160800, 0, 1008 },
        { &OpenSHC::DAT_TileMapState.WallGFXLayer, 0, 160800, 1, 1009 },
        { &OpenSHC::DAT_TileMapState.UnitLayer, 0, 160800, 1, 1010 },
        { &OpenSHC::DAT_TileMapState.PathLinkageLayer, 0, 80400, 1, 1030 },
        { &OpenSHC::DAT_TileMapState.EntityLayer, 0, 160800, 1, 1026 },
        { &OpenSHC::DAT_TileMapState.EntityLayerLT25, 0, 80400, 1, 1118 },
        { &OpenSHC::DAT_TileMapState.BuildingLayer, 0, 160800, 1, 1012 },
        { &OpenSHC::DAT_TileMapState.PathConnectionLayer, 0, 160800, 1, 1021 },
        { &OpenSHC::DAT_TileMapState.BuildingWasLayer, 0, 80400, 1, 1049 },
        { &OpenSHC::DAT_TileMapState.AIZoneLayer, 0, 80400, 1, 1028 },
        { &OpenSHC::DAT_TileMapState.AIInfoLayer, 0, 80400, 1, 1029 },
        { &OpenSHC::DAT_WildlifeState, 0, 256000, 1, 1034 }, { &OpenSHC::DAT_TileMapState.moats, 0, 256000, 1, 1041 },
        { &OpenSHC::DAT_BuildingsState.buildings, 0, 1624000, 1, 1013 },
        { &OpenSHC::DAT_LandscapeState.trees, 0, 312000, 1, 1014 },
        { &OpenSHC::DAT_LandscapeState.rocks, 0, 128000, 1, 1038 },
        { &OpenSHC::DAT_UnitsState.units, 0, sizeof(OpenSHC::DAT_UnitsState.units), 1, 1015 },
        { &OpenSHC::DAT_EntityState.entityArray, 0, sizeof(OpenSHC::DAT_EntityState.entityArray), 1, 1025 },
        { &OpenSHC::DAT_EntityState.seagullArray, 0, 10000, 1, 1077 },
        { &OpenSHC::DAT_TribesState.tribes, 0, sizeof(OpenSHC::DAT_TribesState.tribes), 1, 1016 },
        { &OpenSHC::DAT_LandscapeState.wind, 0, 28, 0, 1017 },
        { &OpenSHC::DAT_TroopValueState.attackInfo, 0, 1062748, 1, 1091 },
        { &OpenSHC::DAT_GameState.playerDataArray, 0, sizeof(OpenSHC::DAT_GameState.playerDataArray), 1, 1022 },
        { &OpenSHC::DAT_GameState.mapAndTime, 0, sizeof(OpenSHC::DAT_GameState.mapAndTime), 0, 1023 },
        { &OpenSHC::DAT_GameState.gameTicksLoadBalancer, 0, 4, 0, 1024 },
        { &OpenSHC::DAT_GameState, 0, sizeof(OpenSHC::DAT_GameState.hotkeyTribes), 1, 1099 },
        { &OpenSHC::DAT_ViewportRenderState.viewportState.viewportX, 0, 4, 0, 1018 },
        { &OpenSHC::DAT_ViewportRenderState.viewportState.viewportY, 0, 4, 0, 1019 },
        { &OpenSHC::DAT_TileMapState.mapOrientation, 0, 4, 0, 1044 },
        { &OpenSHC::DAT_PathFindingState.climbData, 0, 103200, 1, 1031 },
        { &OpenSHC::DAT_GameCore.uniqueGameObjectTracker, 0, 4, 0, 1035 },
        { &OpenSHC::DAT_GameCore.mapTimeInTicks, 0, 4, 0, 1046 },
        { &OpenSHC::DAT_GameCore.isTimeHalted, 0, 4, 0, 1074 },
        { &OpenSHC::DAT_MapPropertiesState.SEC_StartingYear, 0, 4, 0, 1056 },
        { &OpenSHC::DAT_MapPropertiesState.SEC_StartingMonth, 0, 4, 0, 1057 },
        { &OpenSHC::DAT_MapPropertiesState.SEC_StartingResources, 0, 100, 0, 1058 },
        { &OpenSHC::DAT_MapPropertiesState.SEC_SiegeInformation, 0, 80, 0, 1059 },
        { &OpenSHC::DAT_MapPropertiesState.SEC_Section1067, 0, 28, 0, 1067 },
        { &OpenSHC::DAT_MapPropertiesState.SEC_StartingPopularity, 0, 4, 0, 1061 },
        { &OpenSHC::DAT_MapPropertiesState.buildingAvailability, 0, 200, 0, 1073 },
        { &OpenSHC::DAT_MapPropertiesState.eventsCount, 0, 4, 0, 1062 },
        { &OpenSHC::DAT_MapPropertiesState.scenarioEvents, 0, 45600, 1, 1063 },
        { &OpenSHC::DAT_MapPropertiesState.SEC_EventsExtra, 0, 32000, 0, 1064 },
        { &OpenSHC::DAT_MapPropertiesState.SEC_Section1065, 0, 100, 0, 1065 }, { &OpenSHC::SEC_RNG, 0, 40016, 0, 1040 },
        { &OpenSHC::DAT_TileMapState.moatTileCount, 0, 4, 0, 1042 },
        { &OpenSHC::DAT_TileMapState.mapSize, 0, 4, 0, 1050 },
        { &OpenSHC::DAT_TileMapState.SEC_Section1052, 0, 4, 0, 1052 },
        { &OpenSHC::DAT_TileMapState.SEC_Section1053, 0, 4, 0, 1053 },
        { &OpenSHC::DAT_TileMapState.SEC_Section1054, 0, 4, 0, 1054 },
        { &OpenSHC::DAT_GameCore.missionNumber1to20, 0, 4, 0, 1047 },
        { &OpenSHC::DAT_GameCore.gameMode_2, 0, 4, 0, 1048 }, { &OpenSHC::DAT_GameCore.section1066, 0, 4, 0, 1066 },
        { &OpenSHC::DAT_GameCore.xbowProducible_logic, 0, 4, 0, 1068 },
        { &OpenSHC::DAT_GameCore.pikeProducible_logic, 0, 4, 0, 1071 },
        { &OpenSHC::DAT_GameCore.swordProducible_logic, 0, 4, 0, 1072 },
        { &OpenSHC::DAT_GameCore.bowProducible_logic, 0, 4, 0, 1108 },
        { &OpenSHC::DAT_GameCore.spearProducible_logic, 0, 4, 0, 1109 },
        { &OpenSHC::DAT_GameCore.maceProducible_logic, 0, 4, 0, 1110 },
        { &OpenSHC::DAT_GameCore.section1076, 0, 4, 0, 1076 },
        { &OpenSHC::DAT_GameSynchronyState.currentPlayerSlotID, 0, 4, 0, 1051 },
        { &OpenSHC::DAT_GameSynchronyState.skirmishPoints, 0, 4, 0, 1093 },
        { &OpenSHC::DAT_SoundSystemState.playingMusicID, 0, 4, 0, 1055 },
        { &OpenSHC::DAT_BlendingDefinedData.PlayerSlotUnitColor, 0, 32, 0, 1078 },
        { &OpenSHC::DAT_MapPropertiesState.SEC_Section1080, 0, 4, 0, 1080 },
        { &OpenSHC::DAT_MapPropertiesState.SEC_Section1081, 0, 4, 0, 1081 },
        { &OpenSHC::DAT_MapPropertiesState.SEC_Section1090, 0, 4, 0, 1090 },
        { &OpenSHC::DAT_TileMapState.padding_0x552908, 0, 4, 0, 1082 },
        { &OpenSHC::DAT_TileMapState.pitchDitches, 0, 80000, 1, 1083 },
        { &OpenSHC::DAT_GameSynchronyState.skirmishTroopsCostGold, 0, 4, 0, 1084 },
        { &OpenSHC::DAT_GameCore.section1095, 0, 4, 0, 1095 },
        { &OpenSHC::DAT_MapPropertiesState.barracksRecruitability, 0, 14, 0, 1085 },
        { &OpenSHC::DAT_MapPropertiesState.SEC_XbowProducible_save, 0, 2, 0, 1086 },
        { &OpenSHC::DAT_MapPropertiesState.SEC_SwordProducible_save, 0, 2, 0, 1087 },
        { &OpenSHC::DAT_MapPropertiesState.SEC_PikeProducible_save, 0, 2, 0, 1088 },
        { &OpenSHC::DAT_MapPropertiesState.SEC_BowProducible_save, 0, 2, 0, 1111 },
        { &OpenSHC::DAT_MapPropertiesState.SEC_MaceProducible_save, 0, 2, 0, 1112 },
        { &OpenSHC::DAT_MapPropertiesState.SEC_SpearProducible_save, 0, 2, 0, 1113 },
        { &OpenSHC::DAT_MapPropertiesState, 0, 128, 1, 1089 },
#ifdef UNICODE
        // the language versions save the statistics twice: with narrow names as before, and with the wide names
        { &OpenSHC::DAT_GameSynchronyState.finalResultsMultiByte, 0, 1912, 1, 1125 },
        { &OpenSHC::DAT_GameSynchronyState.finalResults, 0, 2724, 1, 1128 },
#else
        { &OpenSHC::DAT_GameSynchronyState.finalResults, 0, 1912, 1, 1125 },
#endif
        { &OpenSHC::DAT_GameSynchronyState.currentAIArray, 0, 36, 1, 1100 },
        { &OpenSHC::DAT_GameSynchronyState.aiVariationArray, 0, 36, 1, 1101 },
        { &OpenSHC::DAT_GameSynchronyState.currentGameModeCopy_SEC_Section1106, 0, 4, 0, 1106 },
        { &OpenSHC::DAT_SoundEffectsHelperData1.SEC_Section1079, 0, 32, 0, 1079 },
        { &OpenSHC::DAT_MapPropertiesState.SEC_MercRecruitable, 0, 14, 0, 1102 },
        { &OpenSHC::DAT_TileMapState.unitDeathHeatMap, 0, 80400, 1, 1103 },
        { &OpenSHC::DAT_TileMapState.SEC_TileMap1104, 0, 80400, 1, 1104 },
        { &OpenSHC::DAT_TileMapState.SEC_PathfindingCostTileMap1105, 0, 723600, 1, 1105 },
        { &OpenSHC::DAT_AIVState.aivs, 0, 252504, 1, 1107 }, { &OpenSHC::DAT_AIVState.heatMaps, 0, 307200, 1, 1114 },
        { &OpenSHC::DAT_AIVState.mapExtraInfo, 0, 816, 0, 1115 },
        { &OpenSHC::DAT_GameSynchronyState.skirmishGameIntensityType, 0, 4, 0, 1116 },
        { &OpenSHC::DAT_GameSynchronyState.skirmishCurrentAdvantageBalance, 0, 4, 0, 1117 },
        { &OpenSHC::DAT_GameCore.isSkirmishTrail, 0, 4, 0, 1119 },
        { &OpenSHC::DAT_GameCore.skirmishTrailProgress, 0, 4, 0, 1120 },
        { &OpenSHC::DAT_GameCore.selectedLordTypes, 0, 36, 0, 1121 },
        { &OpenSHC::DAT_GameCore.missionLordType, 0, 4, 0, 1122 },
        { &OpenSHC::DAT_GameCore.skirmishTrailStartDateMonths, 0, 4, 0, 1123 },
        { &OpenSHC::SEC_SkirmishLobbySetupStructure, 0, sizeof(OpenSHC::SEC_SkirmishLobbySetupStructure), 0, 1124 },
        { &OpenSHC::DAT_GameCore.gameDuration, 0, 4, 0, 1126 }, { &OpenSHC::DAT_GameCore.section1127, 0, 4, 0, 1127 },
        { &OpenSHC::DAT_GameCore.currentTrailType, 0, 4, 0, 1129 },
        { &OpenSHC::DAT_GameCore.warchestTrailProgress, 0, 4, 0, 1130 },
        { &OpenSHC::DAT_GameCore.warchestTrailStartDateMonths, 0, 4, 0, 1131 },
        { &OpenSHC::DAT_GameCore.extremeTrailProgress, 0, 4, 0, 1132 },
        { &OpenSHC::DAT_GameCore.extremeTrailStartDateMonths, 0, 4, 0, 1133 },
        { &OpenSHC::DAT_AICState.tribeIDArray, 0, 2000, 1, 1134 },
        { &OpenSHC::DAT_AICState.tribeUIDArray, 0, 4000, 1, 1135 },
        { &OpenSHC::DAT_GameCore.isVictoryPending, 0, 1, 0, 1136 } }, // MapSectionAddressArray
};

} // namespace OpenSHC
