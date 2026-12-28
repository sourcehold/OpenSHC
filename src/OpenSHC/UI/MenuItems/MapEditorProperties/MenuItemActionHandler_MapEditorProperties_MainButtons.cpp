#include "../MapEditorProperties.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/IO/FilePackager.func.hpp"
#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/Map/MapPropertiesState.func.hpp"
#include "OpenSHC/Map/Units/TroopValueState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/Drawing/WindowAndDirectDraw.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/UI/MenuModals/ProgressBarBox.func.hpp"
#include "OpenSHC/UI/MenuTextInputState.func.hpp"
#ifdef OPENSHC_EXTREME
#include "OpenSHC/UI/MenuItems/NewMapMaptype.func.hpp"
#endif
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/IO/FileResourceType.hpp"
#include "OpenSHC/Map/MapType2.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/Text/TextArrayIndexType.hpp"
#include "OpenSHC/UI/Enums/BuildMenuTabType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_00b960f4.hpp"
#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_BlendingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapDefinedData.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/FilePackagerObj.hpp"
#include "OpenSHC/Globals/INT_00b95b74.hpp"
#include "OpenSHC/Globals/INT_00b95f68.hpp"
#include "OpenSHC/Globals/INT_00b960e4.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00443230
        // FUNCTION: STRONGHOLDCRUSADER 0x00443070
        void MapEditorProperties::MenuItemActionHandler_MapEditorProperties_MainButtons(int button)
        {
            // nothing while a dialog is open
            if (DAT_MenuTextInputState.currentModalDialog != UI::Enums::MMT_NO_MENU) {
                return;
            }
            if (DAT_MenuModalComposition1.activeModalDialogID != UI::Enums::MMT_NONE) {
                return;
            }
            DAT_TileMapState.unitPlacementCount = 1;
            switch (button) {
            case 2:
                // load a map
                DAT_MenuTextInputState.redrawMenuOnDialogClose = 1;
                DAT_MenuTextInputState.activateLoadOrSaveMapUI(UI::Enums::MMT_LOAD_MAP);
                return;
            case 3:
                // save the map; a multiplayer map only once one is loaded in the editor
                if (DAT_GameCore.U2_mapType_singleOrMulti != 0 && !DAT_GameCore.mapLoadedForEditor) {
                    return;
                }
                DAT_MapPropertiesState.determineScenarioMissionTypeAndResetEvents();
                DAT_MenuTextInputState.redrawMenuOnDialogClose = 1;
                DAT_MenuTextInputState.field_0xa4 = 0;
                DAT_MenuTextInputState.activateLoadOrSaveMapUI(UI::Enums::MMT_SAVE_MAP);
                INT_00b960e4 = TRUE;
                return;
            case 4:
                // new map
                INT_00b960e4 = FALSE;
#ifdef OPENSHC_EXTREME
                // Crusader Extreme makes the new map the way of the multiplayer map, as in the custom scenarios
                OpenSHC::UI::MenuItems::NewMapMaptype::InitializeBasicMap();
                DAT_GameCore.U2_mapType_singleOrMulti = 1;
                DAT_GameCore.switchToMenuView(UI::Enums::MVT_NEW_MAP_MAPSIZE, 0);
                for (int i = 0; i < countof(DAT_BlendingDefinedData.PlayerSlotUnitColor); ++i) {
                    DAT_BlendingDefinedData.PlayerSlotUnitColor[i]
                        = DAT_BlendingDefinedData.DefaultPlayerSlotUnitColor[i];
                }
#else
                DAT_GameCore.switchToMenuView(UI::Enums::MVT_NEW_MAP_MAPTYPE, 0);
#endif
                return;
            case 5:
                // "Main Menu": through the quit dialog once editing has started
                if (INT_00b95f68) {
                    DAT_MenuTextInputState.DAT_MenuOptionsActionParameter = 43;
                    DAT_MenuTextInputState.activateModalDialogAndClearText(UI::Enums::MMT_QUIT_DIALOG);
                    return;
                }
                DAT_GameCore.isTimeHalted2 = 0;
                DAT_GameCore.switchToMenuView(UI::Enums::MVT_CUSTOM_SCENARIOS, 0);
                return;
            case 6:
                // edit the landscape
                if (!DAT_GameCore.mapLoadedForEditor) {
                    return;
                }
                INT_00b95f68 = TRUE;
                DAT_TileMapState.currentMapperCommand = Map::M_MAPPER_NULL;
                DAT_GameCore.gameMode_2 = Game::GM_EDITOR;
                DAT_GameCore.missionNumber1to20 = 27;
                DAT_UnitsState.deselectAllUnitsOneByOne();
                DAT_UnitsState.clearSelectionCountsAndPlayerIDs();
                for (int i = 0; i < countof(DAT_GameSynchronyState.currentPlayerFullIDArray); ++i) {
                    DAT_GameSynchronyState.currentPlayerFullIDArray[i] = -1;
                }
                DAT_GameSynchronyState.currentPlayerFullIDArray[1] = 1;
                DAT_GameSynchronyState.currentPlayerSlotID = 1;
                DAT_PathFindingState.toggleUpdateSeparateAreaTileMap = 1;
                // the feature tab has a multiplayer version; the one that fits the map is opened
                if (DAT_GameCore.landscapingmenuMenuTabToSwitchTo.buildMenuTab == Map::M_MAPPER_SUB_MODE_FEATURE
                    && DAT_GameCore.U2_mapType_singleOrMulti >= 1) {
                    DAT_GameCore.landscapingmenuMenuTabToSwitchTo.buildMenuTab = Map::M_MAPPER_SUB_MODE_FEATURE_MP;
                }
                if (DAT_GameCore.landscapingmenuMenuTabToSwitchTo.buildMenuTab == Map::M_MAPPER_SUB_MODE_FEATURE_MP
                    && DAT_GameCore.U2_mapType_singleOrMulti == 0) {
                    DAT_GameCore.landscapingmenuMenuTabToSwitchTo.buildMenuTab = Map::M_MAPPER_SUB_MODE_FEATURE;
                }
                DAT_GameCore.switchToMenuView(UI::Enums::MVT_MAP_EDITOR_LANDSCAPING, 0);
                return;
            case 31:
                // play the map: back it up, then start a game from the scenario's settings
                if (!DAT_GameCore.mapLoadedForEditor) {
                    return;
                }
                DAT_GameCore.missionNumber1to20 = 27;
                DAT_MenuTextInputState.DAT_MenuOptionsActionParameter = 32;
                DAT_MenuModalComposition1.activateModalDialog(UI::Enums::MMT_PROGRESS_BAR_BOX, FALSE);
                DAT_MenuModalComposition1.renderMenuModal();
                DAT_WindowAndDirectDraw.renderBltAndFlip(0);
                // "auto_backup_map.map"
                DAT_ResourceManager.resolveResourceFileName(IO::FRT_MAPS, STR_AutoBackupMap);
                FilePackagerObj.loadAndSaveBarFunc = OpenSHC::UI::MenuModals::ProgressBarBox::RenderLoadAndSaveBar;
                FilePackagerObj.writeMapOrSaveFile(DAT_MapDefinedData.MapSectionAddressArray);
                if (DAT_MapPropertiesState.SEC_U3_MapType2_1 == Map::MT_SIEGE) {
                    DAT_BlendingDefinedData.PlayerSlotUnitColor[1] = 1;
                    DAT_BlendingDefinedData.PlayerSlotUnitColor[2] = 2;
                }
                DAT_MenuTextInputState.savedTextArrayIndex = OpenSHC::Text::TAIT_NINE__FILTER_B;
                DAT_MenuTextInputState.clearAnyOtherModalDialogs();
                DAT_GameSynchronyState.currentPlayerSlotID = 1;
                DAT_GameSynchronyState.currentPlayerFullIDArray[1] = 1;
                DAT_TileMapState.currentMapperCommand = Map::M_MAPPER_NULL;
                DAT_GameCore.gameMode_2 = Game::GM_CUSTOM_MAP;
                DAT_GameCore.isTestingEditorMap = 1;
                DAT_GameState.mapAndTime.difficulty = 1;
                DAT_GameCore.section1095 = 0;
                DAT_TroopValueState.clearAttackInfo();
                DAT_AICState.recomputeAIZonerLayer();
                ++DAT_TroopValueState.attackInfo.inv_count;
                if (DAT_TroopValueState.attackInfo.inv_count >= 50) {
                    DAT_TroopValueState.attackInfo.inv_count = 1;
                }
                DAT_TroopValueState.initializeAttackWaveSlot(DAT_TroopValueState.attackInfo.inv_count, 1);
                DAT_TroopValueState.attackInfo.attackWavePlayerIDArray[DAT_TroopValueState.attackInfo.inv_count] = 2;
                DAT_TroopValueState.attackInfo.attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count][0]
                    += DAT_MapPropertiesState.SEC_Section1067.siegeEngineCounts[0];
                DAT_TroopValueState.attackInfo.attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count][1]
                    += DAT_MapPropertiesState.SEC_Section1067.siegeEngineCounts[1];
                DAT_TroopValueState.attackInfo.attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count][2]
                    += DAT_MapPropertiesState.SEC_Section1067.siegeEngineCounts[3];
                DAT_TroopValueState.attackInfo.attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count][3]
                    += DAT_MapPropertiesState.SEC_Section1067.siegeEngineCounts[2];
                DAT_TroopValueState.attackInfo.attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count][4]
                    += DAT_MapPropertiesState.SEC_Section1067.siegeEngineCounts[4];
                DAT_TroopValueState.attackInfo.attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count][8]
                    += DAT_MapPropertiesState.SEC_Section1067.siegeEngineCounts[5];
                // a loop (with memcpy the compiler reads the next statement's value from the scenario's array)
                for (int i = 0; i < countof(DAT_GameState.mapAndTime.startGoods); ++i) {
                    DAT_GameState.mapAndTime.startGoods[i] = DAT_MapPropertiesState.SEC_StartingResources[i];
                }
                DAT_GameState.mapAndTime.startGoods[Game::Resources::RT_PITCH]
                    = DAT_GameState.mapAndTime.startGoods[Game::Resources::RT_PARTIALPITCH];
                DAT_GameState.mapAndTime.startGoods[Game::Resources::RT_PARTIALPITCH] = 0;
                DAT_GameState.mapAndTime.siegeInformation.archers = DAT_MapPropertiesState.SEC_SiegeInformation[0];
                DAT_GameState.mapAndTime.siegeInformation.crossbowmen = DAT_MapPropertiesState.SEC_SiegeInformation[1];
                DAT_GameState.mapAndTime.siegeInformation.spearmen = DAT_MapPropertiesState.SEC_SiegeInformation[2];
                DAT_GameState.mapAndTime.siegeInformation.pikemen = DAT_MapPropertiesState.SEC_SiegeInformation[3];
                DAT_GameState.mapAndTime.siegeInformation.macemen = DAT_MapPropertiesState.SEC_SiegeInformation[4];
                DAT_GameState.mapAndTime.siegeInformation.swordsmen = DAT_MapPropertiesState.SEC_SiegeInformation[5];
                DAT_GameState.mapAndTime.siegeInformation.knights = DAT_MapPropertiesState.SEC_SiegeInformation[6];
                DAT_GameState.mapAndTime.siegeInformation.laddermen = DAT_MapPropertiesState.SEC_SiegeInformation[7];
                DAT_GameState.mapAndTime.siegeInformation.engineers = DAT_MapPropertiesState.SEC_SiegeInformation[8];
                DAT_GameState.mapAndTime.siegeInformation.monks = DAT_MapPropertiesState.SEC_SiegeInformation[9];
                DAT_GameState.mapAndTime.siegeInformation.arabianArchers
                    = DAT_MapPropertiesState.SEC_SiegeInformation[10];
                DAT_GameState.mapAndTime.siegeInformation.slaves = DAT_MapPropertiesState.SEC_SiegeInformation[11];
                DAT_GameState.mapAndTime.siegeInformation.slingers = DAT_MapPropertiesState.SEC_SiegeInformation[12];
                DAT_GameState.mapAndTime.siegeInformation.assassins = DAT_MapPropertiesState.SEC_SiegeInformation[13];
                DAT_GameState.mapAndTime.siegeInformation.horseArchers
                    = DAT_MapPropertiesState.SEC_SiegeInformation[14];
                DAT_GameState.mapAndTime.siegeInformation.arabianSwordsmen
                    = DAT_MapPropertiesState.SEC_SiegeInformation[15];
                DAT_GameState.mapAndTime.siegeInformation.fireThrowers
                    = DAT_MapPropertiesState.SEC_SiegeInformation[16];
                DAT_GameState.mapAndTime.siegeInformation.fireBallistas
                    = DAT_MapPropertiesState.SEC_SiegeInformation[17];
                DAT_GameState.mapAndTime.siegeInformation.field_0x48 = DAT_MapPropertiesState.SEC_SiegeInformation[18];
                DAT_GameState.mapAndTime.siegeInformation.field_0x4c = DAT_MapPropertiesState.SEC_SiegeInformation[19];
                DAT_GameState.mapAndTime.startingPopularity = DAT_MapPropertiesState.SEC_StartingPopularity * 10;
                DAT_GameState.setMonthAndYear(
                    DAT_MapPropertiesState.SEC_StartingMonth, DAT_MapPropertiesState.SEC_StartingYear);
                DAT_GameState.resetGameStateForNewMap();
                // in front of the recruitable loop (behind it the loop's copies take other registers)
                DAT_GameCore.xbowProducible_logic = DAT_MapPropertiesState.SEC_XbowProducible_save;
                DAT_GameCore.bowProducible_logic = DAT_MapPropertiesState.SEC_BowProducible_save;
                DAT_GameCore.pikeProducible_logic = DAT_MapPropertiesState.SEC_PikeProducible_save;
                DAT_GameCore.spearProducible_logic = DAT_MapPropertiesState.SEC_SpearProducible_save;
                DAT_GameCore.swordProducible_logic = DAT_MapPropertiesState.SEC_SwordProducible_save;
                DAT_GameCore.maceProducible_logic = DAT_MapPropertiesState.SEC_MaceProducible_save;
                // cleared in front of the loop (behind it the first four copies' stores move in front of these)
                DAT_GameState.mapAndTime.euroRecruitableCopy_index_0 = 0;
                DAT_GameState.mapAndTime.euroRecruitableCopy_index_1_b = 0;
                DAT_GameState.mapAndTime.euroRecruitableCopy_index_2 = 0;
                DAT_GameState.mapAndTime.euroRecruitableCopy_index_3_b = 0;
                DAT_GameState.mapAndTime.euroRecruitableCopy_index_4 = 0;
                DAT_GameState.mapAndTime.euroRecruitableCopy_index_6_a = 0;
                DAT_GameState.mapAndTime.euroRecruitableCopy_index_1_a = 0;
                DAT_GameState.mapAndTime.euroRecruitableCopy_index_3_a_and_6_b = 0;
                DAT_GameState.mapAndTime.euroRecruitableCopy_index_6_c = 0;
                // one loop for both (a loop each changes the registers)
                for (int i = 0; i < countof(DAT_GameState.mapAndTime.euroRecruitable); ++i) {
                    DAT_GameState.mapAndTime.euroRecruitable[i]
                        = DAT_MapPropertiesState.barracksRecruitability.array.barracksRecruitability[i];
                    DAT_GameState.mapAndTime.mercRecruitable[i] = DAT_MapPropertiesState.SEC_MercRecruitable[i];
                }
                if (DAT_GameState.mapAndTime.euroRecruitable[0]) {
                    DAT_GameState.mapAndTime.euroRecruitableCopy_index_0 = 1;
                }
                if (DAT_GameState.mapAndTime.euroRecruitable[1]) {
                    DAT_GameState.mapAndTime.euroRecruitableCopy_index_1_b = 1;
                    DAT_GameState.mapAndTime.euroRecruitableCopy_index_1_a = 1;
                }
                if (DAT_GameState.mapAndTime.euroRecruitable[2]) {
                    DAT_GameState.mapAndTime.euroRecruitableCopy_index_2 = 1;
                }
                if (DAT_GameState.mapAndTime.euroRecruitable[3]) {
                    DAT_GameState.mapAndTime.euroRecruitableCopy_index_3_b = 1;
                    DAT_GameState.mapAndTime.euroRecruitableCopy_index_3_a_and_6_b = 1;
                }
                if (DAT_GameState.mapAndTime.euroRecruitable[4]) {
                    DAT_GameState.mapAndTime.euroRecruitableCopy_index_4 = 1;
                    DAT_GameState.mapAndTime.euroRecruitableCopy_index_1_a = 1;
                }
                if (DAT_GameState.mapAndTime.euroRecruitable[5]) {
                    DAT_GameState.mapAndTime.euroRecruitableCopy_index_6_a = 1;
                    DAT_GameState.mapAndTime.euroRecruitableCopy_index_3_a_and_6_b = 1;
                }
                if (DAT_GameState.mapAndTime.euroRecruitable[6]) {
                    DAT_GameState.mapAndTime.euroRecruitableCopy_index_6_a = 1;
                    DAT_GameState.mapAndTime.euroRecruitableCopy_index_3_a_and_6_b = 1;
                    DAT_GameState.mapAndTime.euroRecruitableCopy_index_6_c = 1;
                }
                DAT_GameState.mapAndTime.countUpTo201 = 0;
                DAT_MapPropertiesState.importTradingCosts();
                DAT_UnitsState.deselectAllUnitsOneByOne();
                DAT_UnitsState.clearSelectionCountsAndPlayerIDs();
                DAT_GameCore.buildmenuMenuTabToSwitchTo.buildMenuTab = UI::Enums::BMTT_CASTLE;
                DAT_GameCore.switchToMenuView(UI::Enums::MVT_BUILD_MENU, 0);
                return;
            case 9:
                // the description's "Edit"
                MapEditorProperties::MenuItemActionHandler_MapEditorProperties_MapDescriptionBox(0);
                return;
            case 25:
                // "Edit Scenario": only for a single-player map loaded in the editor
                if (DAT_GameCore.U2_mapType_singleOrMulti == 1 || !DAT_GameCore.mapLoadedForEditor) {
                    return;
                }
                INT_00b95f68 = TRUE;
                DAT_GameCore.switchToMenuView(UI::Enums::MVT_EDIT_SCENARIO, 0);
                return;
            case -1:
                // the description's up arrow
                DAT_00b960f4 -= 14;
                if (DAT_00b960f4 < 0) {
                    DAT_00b960f4 = 0;
                }
                return;
            case -2: {
                // the description's down arrow
                int const limit = INT_00b95b74 - 231;
                if (DAT_00b960f4 >= limit) {
                    return;
                }
                DAT_00b960f4 += 14;
                if (DAT_00b960f4 > limit) {
                    DAT_00b960f4 = limit;
                }
                return;
            }
            case -3:
                // a multiplayer map's pair for mapU4Int3_balanced: -3 clears it, -4 sets it
                DAT_GameCore.mapU4Int3_balanced = 0;
                return;
            case -4:
                DAT_GameCore.mapU4Int3_balanced = 1;
                return;
            case -5:
                // a single-player invasion map's pair for mapU3EndInt: -5 clears it, -6 sets it
                DAT_GameCore.mapU3EndInt = 0;
                return;
            case -6:
                DAT_GameCore.mapU3EndInt = 1;
                return;
            }
        }

    }
}
}
