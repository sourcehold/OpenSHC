// disable deprecation warnings for strcpy and strcat
#pragma warning(disable : 4996)

#include "../Actions.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/Map/MapPropertiesState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/TroopValueState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/MapType2.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/UI/Enums/BuildMenuTabType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_00b960dc.hpp"
#include "OpenSHC/Globals/DAT_BlendingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapMissionType.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/DAT_SH1_SiegeAdvancedMode.hpp"
#include "OpenSHC/Globals/DAT_SiegeInformationArray.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UIDragDropDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/DWORD_00b95b1c.hpp"

namespace OpenSHC {
namespace UI {

    // Starts a single-player game on the map picked in the map choice, or on the one standaloneFilename already names.
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0042C650
    // FUNCTION: STRONGHOLDCRUSADER 0x0042C620
    void Actions::LaunchSinglePlayerMapGame(int useStandaloneFilename)
    {
        // the map's file name: a map name (1001 bytes, as standaloneFilename) and ".map"; and a copy of the name
        TCHAR mapFileName[1005];
        TCHAR mapName[1001];

        int const playerSlot = DAT_GameSynchronyState.currentPlayerSlotID;
        DAT_GameCore.section1066 = 1;
        DAT_GameSynchronyState.queueCommand(Synchrony::GCT_ASK_FOR_SLOT_ASSIGNMENT);
        DAT_GameSynchronyState.currentPlayerSlotID = playerSlot;
        // set before the map is loaded (in this order: in ascending order two of the stores move)
        DAT_MapPropertiesState.SEC_XbowProducible_save = TRUE;
        DAT_MapPropertiesState.SEC_PikeProducible_save = TRUE;
        DAT_MapPropertiesState.SEC_SwordProducible_save = TRUE;
        DAT_MapPropertiesState.SEC_BowProducible_save = TRUE;
        DAT_MapPropertiesState.SEC_SpearProducible_save = TRUE;
        DAT_MapPropertiesState.SEC_MaceProducible_save = TRUE;
        for (int i = 0; i < countof(DAT_MapPropertiesState.SEC_MercRecruitable); ++i) {
            DAT_MapPropertiesState.barracksRecruitability.array.barracksRecruitability[i] = 1;
            DAT_MapPropertiesState.SEC_MercRecruitable[i] = 1;
        }
        if (!useStandaloneFilename) {
            // the selection is read first (scroll offset + selection swaps the two loads)
            _tcscpy(mapFileName,
                DAT_ResourceManager.mapNames_getLoadedMapNameForIndex(
                    DAT_MenuTextInputState.DAT_ArrayOfMapIndices[DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected
                        + DAT_GameSynchronyState.DAT_MapSelectionScrollOffset]));
            // ".map"
#ifdef UNICODE
            _tcscat(mapFileName, TEXT(S__MAP_005A2294));
#else
            strcat(mapFileName, s__map_005a2294);
#endif
        } else {
            _tcscpy(mapFileName, DAT_GameCore.standaloneFilename);
            // ".map"
#ifdef UNICODE
            _tcscat(mapFileName, TEXT(S__MAP_005A2294));
#else
            strcat(mapFileName, s__map_005a2294);
#endif
            // kept for behind the load, where it is written back to standaloneFilename
            _tcscpy(mapName, DAT_GameCore.standaloneFilename);
        }
        DAT_MapPropertiesState.loadMap(mapFileName);
        DAT_GameCore.missionLordType = DAT_GameCore.selectedLordType;
        // set again behind the loaded map's settings, with the game's own copies: every weapon can be made
        DAT_MapPropertiesState.SEC_XbowProducible_save = TRUE;
        DAT_GameCore.xbowProducible_logic = TRUE;
        DAT_MapPropertiesState.SEC_BowProducible_save = TRUE;
        DAT_GameCore.bowProducible_logic = TRUE;
        DAT_MapPropertiesState.SEC_PikeProducible_save = TRUE;
        DAT_GameCore.pikeProducible_logic = TRUE;
        DAT_MapPropertiesState.SEC_SpearProducible_save = TRUE;
        DAT_GameCore.spearProducible_logic = TRUE;
        DAT_MapPropertiesState.SEC_SwordProducible_save = TRUE;
        DAT_GameCore.swordProducible_logic = TRUE;
        DAT_MapPropertiesState.SEC_MaceProducible_save = TRUE;
        DAT_GameCore.maceProducible_logic = TRUE;
        // The mission type picked in the map choice: 0 just build, 1 economic, 2 siege, 3 invasion.
        // The difficulty is remembered for each.
        switch (DAT_MapMissionType) {
        case 0:
            DAT_GameCore.missionDifficulty_0 = DAT_GameState.mapAndTime.difficulty;
            break;
        case 1:
            DAT_GameCore.missionDifficulty_1 = DAT_GameState.mapAndTime.difficulty;
            break;
        case 2:
            DAT_GameCore.missionDifficulty_2 = DAT_GameState.mapAndTime.difficulty;
            break;
        case 3:
            DAT_GameCore.missionDifficulty_3 = DAT_GameState.mapAndTime.difficulty;
            break;
        }
        if (DAT_MapMissionType == 2) {
            DAT_MapPropertiesState.createChainedMissionOutcomeEvents(DAT_GameSynchronyState.currentPlayerSlotID);
        }
        // the nine flags: which weapons, armour and horses the recruitable units need
        // cleared in front of the loop (behind it the loop's copies take the register that holds the zero)
        DAT_GameState.mapAndTime.euroRecruitableCopy_index_0 = FALSE;
        DAT_GameState.mapAndTime.euroRecruitableCopy_index_1_b = FALSE;
        DAT_GameState.mapAndTime.euroRecruitableCopy_index_2 = FALSE;
        DAT_GameState.mapAndTime.euroRecruitableCopy_index_3_b = FALSE;
        DAT_GameState.mapAndTime.euroRecruitableCopy_index_4 = FALSE;
        DAT_GameState.mapAndTime.euroRecruitableCopy_index_6_a = FALSE;
        DAT_GameState.mapAndTime.euroRecruitableCopy_index_1_a = FALSE;
        DAT_GameState.mapAndTime.euroRecruitableCopy_index_3_a_and_6_b = FALSE;
        DAT_GameState.mapAndTime.euroRecruitableCopy_index_6_c = FALSE;
        for (int i = 0; i < countof(DAT_GameState.mapAndTime.euroRecruitable); ++i) {
            DAT_GameState.mapAndTime.euroRecruitable[i]
                = DAT_MapPropertiesState.barracksRecruitability.array.barracksRecruitability[i];
            DAT_GameState.mapAndTime.mercRecruitable[i] = DAT_MapPropertiesState.SEC_MercRecruitable[i];
        }
        if (DAT_GameState.mapAndTime.euroRecruitable[Map::Units::UT_E_ARCHER - Map::Units::UT_E_ARCHER]) {
            DAT_GameState.mapAndTime.euroRecruitableCopy_index_0 = TRUE;
        }
        if (DAT_GameState.mapAndTime.euroRecruitable[Map::Units::UT_E_XBOW - Map::Units::UT_E_ARCHER]) {
            DAT_GameState.mapAndTime.euroRecruitableCopy_index_1_b = TRUE;
            DAT_GameState.mapAndTime.euroRecruitableCopy_index_1_a = TRUE;
        }
        if (DAT_GameState.mapAndTime.euroRecruitable[Map::Units::UT_E_SPEAR - Map::Units::UT_E_ARCHER]) {
            DAT_GameState.mapAndTime.euroRecruitableCopy_index_2 = TRUE;
        }
        if (DAT_GameState.mapAndTime.euroRecruitable[Map::Units::UT_E_PIKE - Map::Units::UT_E_ARCHER]) {
            DAT_GameState.mapAndTime.euroRecruitableCopy_index_3_b = TRUE;
            DAT_GameState.mapAndTime.euroRecruitableCopy_index_3_a_and_6_b = TRUE;
        }
        if (DAT_GameState.mapAndTime.euroRecruitable[Map::Units::UT_E_MACE - Map::Units::UT_E_ARCHER]) {
            DAT_GameState.mapAndTime.euroRecruitableCopy_index_4 = TRUE;
            DAT_GameState.mapAndTime.euroRecruitableCopy_index_1_a = TRUE;
        }
        if (DAT_GameState.mapAndTime.euroRecruitable[Map::Units::UT_E_SWORD - Map::Units::UT_E_ARCHER]) {
            DAT_GameState.mapAndTime.euroRecruitableCopy_index_6_a = TRUE;
            DAT_GameState.mapAndTime.euroRecruitableCopy_index_3_a_and_6_b = TRUE;
        }
        if (DAT_GameState.mapAndTime.euroRecruitable[Map::Units::UT_E_KNIGHT - Map::Units::UT_E_ARCHER]) {
            DAT_GameState.mapAndTime.euroRecruitableCopy_index_6_a = TRUE;
            DAT_GameState.mapAndTime.euroRecruitableCopy_index_3_a_and_6_b = TRUE;
            DAT_GameState.mapAndTime.euroRecruitableCopy_index_6_c = TRUE;
        }
        if (!useStandaloneFilename) {
            _tcscpy(DAT_GameCore.standaloneFilename,
                DAT_ResourceManager.mapNames_getLoadedMapNameForIndex(
                    DAT_MenuTextInputState.DAT_ArrayOfMapIndices[DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected
                        + DAT_GameSynchronyState.DAT_MapSelectionScrollOffset]));
        } else {
            _tcscpy(DAT_GameCore.standaloneFilename, mapName);
        }
        DAT_GameState.mapAndTime.isJesterEnabled = 0;
        DAT_GameState.mapAndTime.isLadyEnabled = 0;
        if (DAT_MapMissionType == 2) {
            DAT_UnitsState.triggerDeathAnimationForAllWildlife();
            // slots 1 and 2 swap colours when the player takes slot 2
            if (DAT_GameSynchronyState.currentPlayerSlotID == 1) {
                DAT_BlendingDefinedData.PlayerSlotUnitColor[1] = 1;
                DAT_BlendingDefinedData.PlayerSlotUnitColor[2] = 2;
            } else {
                DAT_BlendingDefinedData.PlayerSlotUnitColor[1] = 2;
                DAT_BlendingDefinedData.PlayerSlotUnitColor[2] = 1;
            }
            // the mission type is tested again, as in the original (without it the colours' two arms change)
            if (DAT_MapMissionType == 2 && DAT_GameSynchronyState.currentPlayerSlotID == 1) {
                // the map's siege engines come as an attack wave, more of them the higher the difficulty
                int percentage = 100;
                switch (DAT_GameState.mapAndTime.difficulty) {
                case 0:
                    percentage = 66;
                    break;
                case 2:
                    percentage = 133;
                    break;
                case 3:
                    percentage = 166;
                    break;
                }
                ++DAT_TroopValueState.attackInfo.inv_count;
                if (DAT_TroopValueState.attackInfo.inv_count
                    >= countof(DAT_TroopValueState.attackInfo.attackWavePlayerIDArray)) {
                    DAT_TroopValueState.attackInfo.inv_count = 1;
                }
                DAT_TroopValueState.initializeAttackWaveSlot(DAT_TroopValueState.attackInfo.inv_count, 1);
                DAT_TroopValueState.attackInfo.attackWavePlayerIDArray[DAT_TroopValueState.attackInfo.inv_count] = 4;
                DAT_TroopValueState.attackInfo.attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count][0]
                    += DAT_MapPropertiesState.SEC_Section1067.siegeEngineCounts[0] * percentage / 100;
                DAT_TroopValueState.attackInfo.attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count][1]
                    += DAT_MapPropertiesState.SEC_Section1067.siegeEngineCounts[1] * percentage / 100;
                DAT_TroopValueState.attackInfo.attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count][2]
                    += DAT_MapPropertiesState.SEC_Section1067.siegeEngineCounts[3] * percentage / 100;
                DAT_TroopValueState.attackInfo.attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count][3]
                    += DAT_MapPropertiesState.SEC_Section1067.siegeEngineCounts[2] * percentage / 100;
                DAT_TroopValueState.attackInfo.attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count][4]
                    += DAT_MapPropertiesState.SEC_Section1067.siegeEngineCounts[4] * percentage / 100;
                DAT_TroopValueState.attackInfo.attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count][8]
                    += DAT_MapPropertiesState.SEC_Section1067.siegeEngineCounts[5] * percentage / 100;
            }
        }
        // the siege's twenty troop counts as an array (written out, the zero stores take another register)
        int* const siegeUnits = &DAT_GameState.mapAndTime.siegeInformation.archers;
        if (DAT_SH1_SiegeAdvancedMode) {
            if (DAT_MapMissionType == 2) {
                // the troops as picked in the map choice
                int const* const pickedUnits = &DAT_SiegeInformationArray[0][0];
                for (int i = 0; i < countof(DAT_MapPropertiesState.SEC_SiegeInformation); ++i) {
                    siegeUnits[i] = pickedUnits[i];
                }
                // the tunnelers take the eleventh number too
                DAT_MapPropertiesState.SEC_Section1067.tunnelersCount = pickedUnits[10];
            }
        } else if (DAT_MapMissionType == 2 && DAT_GameSynchronyState.currentPlayerSlotID == 2) {
            // the player attacks with 70% of the map's troops
            for (int i = 0; i < countof(DAT_MapPropertiesState.SEC_SiegeInformation); ++i) {
                siegeUnits[i] = DAT_MapPropertiesState.SEC_SiegeInformation[i] * 7 / 10;
            }
            DAT_MapPropertiesState.SEC_Section1067.tunnelersCount
                = DAT_MapPropertiesState.SEC_Section1067.tunnelersCount * 7 / 10;
        }
        if (DAT_MapMissionType == 3 && DAT_GameState.mapAndTime.difficulty != 0
            && !DAT_MapPropertiesState.mapHasCertainEvent()) {
            // The player's own troops are thinned: every nth one goes, until a part of their value is gone.
            // counter is declared first (behind total the two are set to zero in the other order)
            int counter = 0;
            int total = 0;
            int nth = 0;
            for (int unitID = 1; unitID < countof(DAT_UnitsState.units); ++unitID) {
                if (DAT_UnitsState.units[unitID].logicalState == Map::Units::ULS_NORMAL
                    && DAT_UnitsState.units[unitID].dying == 0
                    && DAT_UnitsState.units[unitID].owner == DAT_GameSynchronyState.currentPlayerSlotID
                    && DAT_UnitsState.units[unitID].isSelectable_OR_matchTime != 0) {
                    total += DAT_TroopValueState.getValueOfTroopType(
                        (Map::Units::UnitType)DAT_UnitsState.units[unitID].unitType);
                }
            }
            // total becomes the value that is left to take away
            switch (DAT_GameState.mapAndTime.difficulty) {
            case 1:
                // every fourth unit, until a quarter of the value is gone
                nth = 4;
                total -= total * 3 / 4;
                break;
            case 2:
                // every third, a third
                nth = 3;
                total -= total * 2 / 3;
                break;
            case 3:
                // every second, half
                nth = 2;
                total -= total / 2;
                break;
            }
            for (int pass = 0; pass < 3; ++pass) {
                for (int unitID = 1; unitID < countof(DAT_UnitsState.units); ++unitID) {
                    if (DAT_UnitsState.units[unitID].logicalState == Map::Units::ULS_NORMAL
                        && DAT_UnitsState.units[unitID].dying == 0
                        && DAT_UnitsState.units[unitID].owner == DAT_GameSynchronyState.currentPlayerSlotID
                        && DAT_UnitsState.units[unitID].isSelectable_OR_matchTime != 0) {
                        ++counter;
                        if (counter == nth) {
                            total -= DAT_TroopValueState.getValueOfTroopType(
                                (Map::Units::UnitType)DAT_UnitsState.units[unitID].unitType);
                            DAT_UnitsState.deleteUnit(unitID);
                            // a tower's engine leaves its tower empty
                            if (DAT_UnitsState.units[unitID].unitType == Map::Units::UT_S_MANGONEL
                                || DAT_UnitsState.units[unitID].unitType == Map::Units::UT_S_BALLISTA) {
                                int const building = DAT_TileMapState.BuildingLayer[DAT_UnitsState.units[unitID].tile];
                                if (building != 0) {
                                    DAT_BuildingsState.buildings[building].defensiveTowerEngineType = 0;
                                }
                            }
                            if (total <= 0) {
                                // ends the passes too
                                pass = 10;
                                break;
                            }
                            counter = 0;
                        }
                    }
                }
            }
        }
        // Not a siege: no attacking troops. Its own test in front of the siege's (as that test's else arm the blocks
        // above stay in the written order, where the original has them behind the keep's part).
        if (DAT_MapMissionType != 2) {
            for (int i = 0; i < countof(DAT_MapPropertiesState.SEC_SiegeInformation); ++i) {
                siegeUnits[i] = 0;
            }
            DAT_MapPropertiesState.SEC_Section1067.tunnelersCount = 0;
        }
        if (DAT_MapMissionType == 2) {
            // a siege starts without peasants
            for (int unitID = 1; unitID < countof(DAT_UnitsState.units); ++unitID) {
                if (DAT_UnitsState.units[unitID].logicalState != Map::Units::ULS_INVISIBLE
                    && DAT_UnitsState.units[unitID].unitType == Map::Units::UT_PEASANT) {
                    DAT_UnitsState.deleteUnit(unitID);
                }
            }
        }
        if (DAT_MapMissionType == 0) {
            // no jester and no lady: each is removed if its unit still has the uid the player's record holds
            DAT_GameState.mapAndTime.isJesterEnabled = 0;
            int const jester = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].jesterID;
            if (jester != 0
                && DAT_UnitsState.units[jester].uid
                    == DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].jesterUID) {
                DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].jesterID = 0;
                DAT_UnitsState.units[jester].logicalState = Map::Units::ULS_REMOVE;
                DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].jesterUID = 0;
            }
            DAT_GameState.mapAndTime.isLadyEnabled = 0;
            int const lady = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].ladyID;
            if (lady != 0
                && DAT_UnitsState.units[lady].uid
                    == DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].ladyUID) {
                DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].ladyID = 0;
                DAT_UnitsState.units[lady].logicalState = Map::Units::ULS_REMOVE;
                DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].ladyUID = 0;
            }
        }
        if (DAT_GameSynchronyState.currentPlayerSlotID == 2) {
            // slot 2's starting gold is paid out at once
            DAT_GameState.playerDataArray[2].currentResources[Game::Resources::RT_GOLD]
                += DAT_GameState.playerDataArray[2].startResources[Game::Resources::RT_GOLD];
            DAT_GameState.playerDataArray[2].startResources[Game::Resources::RT_GOLD] = 0;
            DAT_GameState.playerDataArray[2].beforeLastMonthsGold
                = (short)DAT_GameState.playerDataArray[2].currentResources[Game::Resources::RT_GOLD];
            DAT_GameState.playerDataArray[2].lastMonthsGold
                = (short)DAT_GameState.playerDataArray[2].currentResources[Game::Resources::RT_GOLD];
        }
        if (DAT_GameCore.mapU4Int1) {
            DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                .currentResources[Game::Resources::RT_GOLD] = 600;
            DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                .startResources[Game::Resources::RT_GOLD] = 0;
        }
        DAT_GameCore.missionNumber1to20 = 28;
        // the view starts on slot 1's keep, or for another slot on the map's first signpost
        if (DAT_GameSynchronyState.currentPlayerSlotID == 1) {
            int const keep = DAT_GameState.playerDataArray[1].buildingEntryInfos[0].id;
            if (keep != 0) {
                DAT_ViewportRenderState.focusOnCoordinate(
                    DAT_BuildingsState.buildings[keep].x + 2, DAT_BuildingsState.buildings[keep].y + 2);
            }
        } else if (DAT_GameState.mapAndTime.signpostEntryData[0].x != 0
            && DAT_GameState.mapAndTime.signpostEntryData[0].y != 0) {
            DAT_ViewportRenderState.focusOnCoordinate(
                DAT_GameState.mapAndTime.signpostEntryData[0].x, DAT_GameState.mapAndTime.signpostEntryData[0].y);
        }
        DAT_ViewportRenderState.setViewportBasedOnMapSize();
        if (DAT_GameCore.mapU4Int1) {
            DAT_PathFindingState.clearStructuresAroundSignposts(30);
        }
        // compared with 1 as in the original (a truth test compares with zero)
        if (DAT_MapPropertiesState.SEC_U3_MapType2_1 == Map::MT_INVASION && useStandaloneFilename != 1) {
            // an invasion shows its description first
            DAT_GameCore.gameSuspended = 0;
            DAT_GameCore.switchToMenuView(UI::Enums::MVT_SCENARIO_DESCRIPTION, 10000);
        } else {
            DAT_GameCore.buildmenuMenuTabToSwitchTo.buildMenuTab = UI::Enums::BMTT_CASTLE;
            // a call in each arm (one call with a ? : argument computes the number without a jump)
            if (DAT_GameCore.currentMenuViewType == UI::Enums::MVT_RESTARTING_MAP) {
                DAT_GameCore.switchToMenuView(UI::Enums::MVT_BUILD_MENU, 0);
            } else {
                DAT_GameCore.switchToMenuView(UI::Enums::MVT_BUILD_MENU, 10000);
            }
        }
        DAT_UIDragDropDefinedData.MenuView_TriggerInitial = TRUE;
        DAT_WindowAndDirectDraw.menuOverlayBltMode = 1;
        DWORD_00b95b1c = timeGetTime();
        DAT_00b960dc = 1;
    }

}
}
