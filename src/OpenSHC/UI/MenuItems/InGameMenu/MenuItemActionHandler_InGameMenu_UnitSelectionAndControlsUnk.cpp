#include "../InGameMenu.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Input/MouseState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/BottomLeftTextDisplayState.func.hpp"
#include "OpenSHC/UI/DisplayElements.func.hpp"
#include "OpenSHC/UI/Helpers.func.hpp"
#include "OpenSHC/Commands/GameCommandType.hpp"
#include "OpenSHC/Commands/MappersEnum.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Game/Player/PlayerData.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingTypeShort.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Map/Units/UnitTypeShort.hpp"
#include "OpenSHC/UI/Enums/BuildMenuTabType.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/UI/Enums/DisplayElementID.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/BOOLEnum_00b98414.hpp"
#include "OpenSHC/Globals/DAT_00b9841c.hpp"
#include "OpenSHC/Globals/DAT_00b98420.hpp"
#include "OpenSHC/Globals/DAT_00b98424.hpp"
#include "OpenSHC/Globals/DAT_BottomLeftTextDisplayState.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_ModifierKeyState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/TIME_PreviousClick.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        using Map::Buildings::BuildingTypeShort;
        using Map::LogicHelpers::L_BUILDING;
        using Map::LogicHelpers::L_CRENEL;
        using Map::LogicHelpers::L_CRENEL_VARIATIONUnk;
        using Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE;
        using Map::LogicHelpers::L_MOAT;
        using Map::LogicHelpers::L_RIVER;
        using Map::LogicHelpers::L_ROCKY;
        using Map::LogicHelpers::L_SEA;
        using Map::LogicHelpers::L_STOCKPILEUnk;
        using Map::LogicHelpers::L_TREE;
        using Map::LogicHelpers::L_WALL_OR_GATEHOUSE;
        using Map::Units::UnitTypeShort;
        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADER 0x004348D0
        void InGameMenu::MenuItemActionHandler_InGameMenu_UnitSelectionAndControlsUnk(int unused, ...)
        {
            dword targetArea;
            dword selectionArea;
            UnitTypeShort unitType;
            BuildingTypeShort buildingType;
            BOOLEnum check;
            uint targetUnitID;
            int id;
            int dy;
            int attackRange2;
            Map::Units::UnitInstructionType commandType;
            int attackRange;
            BOOLEnum canReach;
            BOOLEnum canMove;
            int combatUnitID;
            uint clickStarted;
            DWORD now = timeGetTime();
            int cursorState = -2;
            BOOLEnum lordMayAct = FALSE;
            BOOLEnum buildingTarget = FALSE;
            BOOLEnum attackGround = FALSE;
            BOOLEnum moatCommand = FALSE;
            BOOLEnum siegeUnitSelectedUnk = FALSE;
            if (DAT_GameCore::instance.gamePausedLogical) {
                return;
            }
            check = MACRO_CALL(UI::DisplayElements_Func::GetIfDisplayElementStateNotZero)(
                UI::Enums::DEID_KEEP_AND_GRANERY_PLACEMENT_INFO);
            if (check) {
                return;
            }
            if (DAT_GameSynchronyState::instance.syncStatus) {
                if (!DAT_MouseState::instance.selectionBoxMode) {
                    return;
                }
                MACRO_CALL_MEMBER(Input::MouseState_Func::resetMouseCursorState, DAT_MouseState::ptr)();
                MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::deselectAllUnitsOneByOne, DAT_UnitsState::ptr)();
                return;
            }
            if (DAT_GameSynchronyState::instance.saveRelated) {
                return;
            }
            DAT_MouseState::instance.field_0x1dc = -1;
            DAT_MouseState::instance.savedSelectionBoxState = DAT_MouseState::instance.selectionBoxState;
            DAT_TileMapState::instance.DAT_SelectionIconType = 0;
            if ((int)(now - DAT_TileMapState::instance.cursorAnimationTime) > 70) {
                DAT_TileMapState::instance.cursorAnimationTime = now;
                ++DAT_TileMapState::instance.cursorOverlayAnimationFrame;
                if (DAT_TileMapState::instance.cursorOverlayAnimationFrame > 16) {
                    DAT_TileMapState::instance.cursorOverlayAnimationFrame = 1;
                }
                ++DAT_TileMapState::instance.flagAnimationFrame;
            }
            if (DAT_UnitsState::instance.unitCountOfSelection[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                > 0) {
                MACRO_CALL_MEMBER(Map::Units::TribesState_Func::drawFlagsAndUnitDestinations, DAT_TribesState::ptr)(
                    DAT_TribesState::instance.DAT_CurrentTribeID);
            }
            if ((((!DAT_TileMapState::instance.shiftRelated0or3) || (DAT_TileMapState::instance.shiftRelated0or3 == 3))
                    || (DAT_TileMapState::instance.shiftRelated0or3 == 2))
                && DAT_MouseState::instance.draggingStopped && DAT_MouseState::instance.selectionBoxMode) {
                DAT_TribesState::instance.rallyCount = 1;
                if (DAT_TileMapState::instance.shiftRelated0or3 == 3) {
                    MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::createTribeFromSelectedUnits, DAT_UnitsState::ptr)();
                    DAT_UnitsState::instance.pendingUnitControlMode = 1;
                    DAT_UnitsState::instance.unitControlsRelated = 1;
                    DAT_TileMapState::instance.pendingUnitCommand = 0;
                    DAT_TileMapState::instance.cursorOverlayImageBase = 0;
                    DAT_TileMapState::instance.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                    DAT_TileMapState::instance.shiftRelated0or3 = 1;
                    MACRO_CALL_MEMBER(Input::MouseState_Func::resetMouseCursorState, DAT_MouseState::ptr)();
                    MACRO_CALL_MEMBER(Input::MouseState_Func::resetMouseState2, DAT_MouseState::ptr)();
                } else {
                    if (DAT_UnitsState::instance.totalUnitsInSelection <= 0
                        || DAT_MouseState::instance.leftClickStartMoment == -1) {
                        MACRO_CALL_MEMBER(
                            Map::Units::UnitsState_Func::applyDragBoxSelectionByPriority, DAT_UnitsState::ptr)();
                        if (DAT_UnitsState::instance.totalUnitsInSelection == 0) {
                            if ((DAT_GameCore::instance.buildmenuMenuTabToSwitchTo.tabType
                                    == UI::Enums::BASMTT_SIEGETENT_BATTERINGRAM)
                                || (DAT_GameCore::instance.buildmenuMenuTabToSwitchTo.tabType
                                    == UI::Enums::BASMTT_SIEGETENT_SHIELD)) {
                                DAT_GameCore::instance.buildmenuMenuTabToSwitchTo.buildMenuTab
                                    = DAT_GameCore::instance.tabTypeSiegeSubset;
                                MACRO_CALL_MEMBER(Game::GameCore_Func::switchToMenuView, DAT_GameCore::ptr)(
                                    UI::Enums::MVT_BUILD_MENU, 0);
                            }
                            DAT_UnitsState::instance.lastSelectedUnitID = 0;
                            MACRO_CALL_MEMBER(
                                Map::Units::UnitsState_Func::deselectAllUnitsOneByOne, DAT_UnitsState::ptr)();
                            MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::queueEscapeCommand, DAT_UnitsState::ptr)();
                            MACRO_CALL_MEMBER(Input::MouseState_Func::resetMouseCursorState, DAT_MouseState::ptr)();
                            DAT_TileMapState::instance.shiftRelated0or3 = 0;
                        }
                    }
                    MACRO_CALL_MEMBER(Input::MouseState_Func::resetMouseCursorState, DAT_MouseState::ptr)();
                    if (DAT_UnitsState::instance.totalUnitsInSelection > 0) {
                        id = MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::createUnitSelection, DAT_UnitsState::ptr)();
                        if (!id) {
                            return;
                        }
                        if ((!DAT_UnitsState::instance.someSelectedUnitID)
                            && (DAT_UnitsState::instance.totalUnitsInSelection == 1)) {
                            DAT_UnitsState::instance.someSelectedUnitID = MACRO_CALL_MEMBER(
                                Map::Units::UnitsState_Func::selectionContainsCombatUnit, DAT_UnitsState::ptr)(1);
                            DAT_UnitsState::instance.timePreviousDoubleClick = timeGetTime();
                        }
                        targetUnitID
                            = MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::getSelectedLordIDIfOwnedByCurrentPlayer,
                                DAT_UnitsState::ptr)();
                        if (!targetUnitID) {
                            if ((DAT_GameCore::instance.buildmenuMenuTabToSwitchTo.tabType
                                    != UI::Enums::BASMTT_SIEGETENT_BATTERINGRAM)
                                && (DAT_GameCore::instance.buildmenuMenuTabToSwitchTo.tabType
                                    != UI::Enums::BASMTT_SIEGETENT_SHIELD)) {
                                DAT_GameCore::instance.tabTypeSiegeSubset
                                    = DAT_GameCore::instance.buildmenuMenuTabToSwitchTo.buildMenuTab;
                            }
                            if (DAT_GameCore::instance.buildmenuMenuTabToSwitchTo.tabType
                                    == UI::Enums::BASMTT_SIEGETENT_SIEGETOWER
                                || DAT_GameCore::instance.buildmenuMenuTabToSwitchTo.tabType
                                    == UI::Enums::BASMTT_SIEGETENT_SHIELD) {
                                DAT_GameCore::instance.buildmenuMenuTabToSwitchTo.tabType
                                    = UI::Enums::BASMTT_SIEGETENT_SHIELD;
                            } else {
                                DAT_GameCore::instance.buildmenuMenuTabToSwitchTo.tabType
                                    = UI::Enums::BASMTT_SIEGETENT_BATTERINGRAM;
                            }
                            MACRO_CALL_MEMBER(Game::GameCore_Func::switchToMenuView, DAT_GameCore::ptr)(
                                UI::Enums::MVT_BUILD_MENU, 0);
                            DAT_UnitsState::instance.hasEngineerSelected = FALSE;
                        } else if ((DAT_GameCore::instance.buildmenuMenuTabToSwitchTo.tabType
                                       == UI::Enums::BASMTT_SIEGETENT_BATTERINGRAM)
                            || (DAT_GameCore::instance.buildmenuMenuTabToSwitchTo.tabType
                                == UI::Enums::BASMTT_SIEGETENT_SHIELD)) {
                            DAT_GameCore::instance.buildmenuMenuTabToSwitchTo.buildMenuTab
                                = DAT_GameCore::instance.tabTypeSiegeSubset;
                            MACRO_CALL_MEMBER(Game::GameCore_Func::switchToMenuView, DAT_GameCore::ptr)(
                                UI::Enums::MVT_BUILD_MENU, 0);
                        }
                        DAT_UnitsState::instance.pendingUnitControlMode = 1;
                        DAT_UnitsState::instance.unitControlsRelated = 1;
                        DAT_TileMapState::instance.shiftRelated0or3 = 1;
                        DAT_TileMapState::instance.pendingUnitCommand = 0;
                        DAT_TileMapState::instance.cursorOverlayImageBase = 0;
                        DAT_TileMapState::instance.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                        return;
                    }
                }
            }
            if (DAT_TileMapState::instance.shiftRelated0or3 == 1) {
                MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::recountUnitsInSelection, DAT_UnitsState::ptr)();
            }
            if ((DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                        .lordKilledByPlayerID
                    != 0)
                && (DAT_GameSynchronyState::instance.currentGameMode == Game::GM_SOLITARY)) {
                return;
            }
            if (DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                    .playerDeathRelated
                != 0) {
                if (DAT_GameSynchronyState::instance.currentGameMode == Game::GM_SOLITARY) {
                    return;
                }
                if (DAT_GameState::instance.mapAndTime.gameOver
                    != DAT_GameSynchronyState::instance.currentPlayerSlotID) {
                    return;
                }
            }
            if (DAT_TileMapState::instance.shiftRelated0or3 == 1
                && DAT_UnitsState::instance.unitCountOfSelection[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                    < 1
                && DAT_UnitsState::instance.totalUnitsInSelection <= 0) {
                if ((DAT_GameCore::instance.buildmenuMenuTabToSwitchTo.tabType
                        == UI::Enums::BASMTT_SIEGETENT_BATTERINGRAM)
                    || (DAT_GameCore::instance.buildmenuMenuTabToSwitchTo.tabType
                        == UI::Enums::BASMTT_SIEGETENT_SHIELD)) {
                    DAT_GameCore::instance.buildmenuMenuTabToSwitchTo.buildMenuTab
                        = DAT_GameCore::instance.tabTypeSiegeSubset;
                    MACRO_CALL_MEMBER(Game::GameCore_Func::switchToMenuView, DAT_GameCore::ptr)(
                        UI::Enums::MVT_BUILD_MENU, 0);
                }
                DAT_UnitsState::instance.lastSelectedUnitID = 0;
                MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::deselectAllUnitsOneByOne, DAT_UnitsState::ptr)();
                MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::queueEscapeCommand, DAT_UnitsState::ptr)();
                MACRO_CALL_MEMBER(Input::MouseState_Func::resetMouseCursorState, DAT_MouseState::ptr)();
                DAT_TileMapState::instance.shiftRelated0or3 = 0;
                return;
            }
            if (DAT_BuildingsState::instance.siegeEngineCreationRelated01 != 0
                && --DAT_BuildingsState::instance.siegeEngineCreationRelated01 == 0) {
                int const siegeUnitID = DAT_BuildingsState::instance.unitID;
                DAT_GameCore::instance.tabTypeSiegeSubset = UI::Enums::BMTT_CASTLE;
                DAT_GameCore::instance.buildmenuMenuTabToSwitchTo.tabType = UI::Enums::BASMTT_SIEGETENT_BATTERINGRAM;
                MACRO_CALL_MEMBER(Game::GameCore_Func::switchToMenuView, DAT_GameCore::ptr)(
                    UI::Enums::MVT_BUILD_MENU, 0);
                DAT_UnitsState::instance.units[siegeUnitID].isSelected = 1;
                DAT_TileMapState::instance.shiftRelated0or3 = 1;
                DAT_UnitsState::instance.totalUnitsInSelection = 1;
                DAT_UnitsState::instance.hasEngineerSelected = FALSE;
                MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::createUnitSelection, DAT_UnitsState::ptr)();
                return;
            }
            if ((!DAT_ViewportRenderState::instance.viewportState.field_0x0)
                && (!DAT_MinimapViewState::instance.minimapClickEnabled)) {
                return;
            }
            if (DAT_TileMapState::instance.currentMapperCommand != Commands::M_MAPPER_NULL) {
                return;
            }
            if (DAT_MouseState::instance.rightClickStart) {
                if ((DAT_GameCore::instance.buildmenuMenuTabToSwitchTo.tabType
                        == UI::Enums::BASMTT_SIEGETENT_BATTERINGRAM)
                    || (DAT_GameCore::instance.buildmenuMenuTabToSwitchTo.tabType
                        == UI::Enums::BASMTT_SIEGETENT_SHIELD)) {
                    if (DAT_MinimapViewState::instance.minimapClickEnabled) {
                        return;
                    }
                    DAT_GameCore::instance.buildmenuMenuTabToSwitchTo.buildMenuTab
                        = DAT_GameCore::instance.tabTypeSiegeSubset;
                    MACRO_CALL_MEMBER(Game::GameCore_Func::switchToMenuView, DAT_GameCore::ptr)(
                        UI::Enums::MVT_BUILD_MENU, 0);
                } else if ((DAT_MinimapViewState::instance.minimapClickEnabled)
                    && (DAT_TileMapState::instance.shiftRelated0or3 == 1)) {
                    return;
                }
                DAT_UnitsState::instance.lastSelectedUnitID = 0;
                if (DAT_UnitsState::instance.totalUnitsInSelection > 0) {
                    MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::queueEscapeCommand, DAT_UnitsState::ptr)();
                    MACRO_CALL_MEMBER(Input::MouseState_Func::resetMouseCursorState, DAT_MouseState::ptr)();
                }
                MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::deselectAllUnitsOneByOne, DAT_UnitsState::ptr)();
                DAT_TileMapState::instance.shiftRelated0or3 = 0;
                return;
            }
            if (!DAT_MinimapViewState::instance.minimapClickEnabled) {
                MACRO_CALL_MEMBER(
                    Rendering::ViewportRenderState_Func::setupMouseTileXY, DAT_ViewportRenderState::ptr)();
            }
            if (DAT_TileMapState::instance.shiftRelated0or3 == 5) {
                if ((!DAT_MouseState::instance.leftClickStart) && (!DAT_MouseState::instance.leftClickState)) {
                    DAT_TileMapState::instance.shiftRelated0or3 = 4;
                }
            } else if (DAT_TileMapState::instance.shiftRelated0or3 == 4) {
                int const tileY = DAT_ViewportRenderState::instance.tileTranslationMatrix_YComponent
                                      [DAT_ViewportRenderState::instance.viewportState.mouseAtomRefFloorTile];
                DAT_TileMapState::instance.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                int const tileX = DAT_ViewportRenderState::instance.viewportState.mouseAtomRefFloorTile
                    - DAT_ViewportRenderState::instance.translationMatrix[tileY].addXgetTile;
                cursorState = 2;
                DAT_TileMapState::instance.cursorOverlayImageBase = 32;
                // bool, not BOOLEnum: the original keeps both in bytes
                bool outOfRange = false;
                bool rangeChecked = false;
                if (DAT_TileMapState::instance.activeTacticalPower == 6
                    && (DAT_TileMapState::instance
                            .LogicLayer[DAT_ViewportRenderState::instance.viewportState.mouseAtomRefFloorTile]
                        & L_WALL_OR_GATEHOUSE)) {
                    outOfRange = true;
                } else {
                    switch (DAT_TileMapState::instance.activeTacticalPower) {
                    case 2:
                    case 3:
                    case 4:
                    case 6:
                    case 13:
                    case 16: {
                        int const keepDy = tileY
                            - DAT_GameState::instance
                                  .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                  .buildingEntryInfos[Game::Player::Enums::BEIE_KEEP]
                                  .yEntry;
                        int const keepDx = tileX
                            - DAT_GameState::instance
                                  .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                  .buildingEntryInfos[Game::Player::Enums::BEIE_KEEP]
                                  .xEntry;
                        int const keepDistance = keepDx * keepDx + keepDy * keepDy;
                        rangeChecked = true;
                        // out of the power's range: nested ifs, so the compiler shares the compare and the flag store,
                        // as the original
                        if (DAT_TileMapState::instance.activeTacticalPower == 3) {
                            if (keepDistance > 12544) {
                                outOfRange = true;
                            }
                        } else if (keepDistance > 2500) {
                            outOfRange = true;
                        }
                        if (DAT_GameState::instance.mapAndTime.skirmishExtremeMode2 && outOfRange) {
                            int const lordID
                                = DAT_GameState::instance
                                      .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                      .lordID;
                            if (lordID
                                && DAT_GameState::instance
                                        .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                        .lordUID
                                    == DAT_UnitsState::instance.units[lordID].uid) {
                                int const lordDx = tileX - DAT_UnitsState::instance.units[lordID].x;
                                int const lordDy = tileY - DAT_UnitsState::instance.units[lordID].y;
                                int const lordDistance = lordDy * lordDy + lordDx * lordDx;
                                outOfRange = false;
                                if (DAT_TileMapState::instance.activeTacticalPower == 3) {
                                    if (lordDistance > 12544) {
                                        outOfRange = true;
                                    }
                                } else if (lordDistance > 2500) {
                                    outOfRange = true;
                                }
                            }
                        }
                        if (!outOfRange) {
                            // no power within 25 tiles of an enemy keep; in extreme mode only while its lord is out of
                            // the power's range
                            for (int playerID = 1; playerID < countof(DAT_GameState::instance.playerDataArray);
                                ++playerID) {
                                if (DAT_GameState::instance.playerDataArray[playerID]
                                            .buildingEntryInfos[Game::Player::Enums::BEIE_KEEP]
                                            .id
                                        > 0
                                    && DAT_GameState::instance.playerDataArray[playerID]
                                            .buildingEntryInfos[Game::Player::Enums::BEIE_CAMPGROUND]
                                            .id
                                        > 0
                                    && DAT_GameState::instance.mapAndTime
                                            .playerTeams[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                        != DAT_GameState::instance.mapAndTime.playerTeams[playerID]) {
                                    int const enemyDy = tileY
                                        - DAT_GameState::instance.playerDataArray[playerID]
                                              .buildingEntryInfos[Game::Player::Enums::BEIE_KEEP]
                                              .yEntry;
                                    int const enemyDx = tileX
                                        - DAT_GameState::instance.playerDataArray[playerID]
                                              .buildingEntryInfos[Game::Player::Enums::BEIE_KEEP]
                                              .xEntry;
                                    if (enemyDx * enemyDx + enemyDy * enemyDy < 625) {
                                        if (!DAT_GameState::instance.mapAndTime.skirmishExtremeMode2) {
                                            outOfRange = true;
                                        } else {
                                            int const lordID = DAT_GameState::instance.playerDataArray[playerID].lordID;
                                            if (lordID
                                                && DAT_GameState::instance.playerDataArray[playerID].lordUID
                                                    == DAT_UnitsState::instance.units[lordID].uid) {
                                                int const lordDx = tileX - DAT_UnitsState::instance.units[lordID].x;
                                                int const lordDy = tileY - DAT_UnitsState::instance.units[lordID].y;
                                                int const lordDistance = lordDy * lordDy + lordDx * lordDx;
                                                if (DAT_TileMapState::instance.activeTacticalPower == 3) {
                                                    if (lordDistance > 12544) {
                                                        outOfRange = true;
                                                    }
                                                } else if (lordDistance > 2500) {
                                                    outOfRange = true;
                                                }
                                            }
                                        }
                                        if (outOfRange) {
                                            break;
                                        }
                                    }
                                }
                            }
                        }
                        break;
                    }
                    }
                }
                if (DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                            .lordKilledByPlayerID
                        == 0
                    && !outOfRange
                    && ((!(DAT_TileMapState::instance
                                 .LogicLayer[DAT_ViewportRenderState::instance.viewportState.mouseAtomRefFloorTile]
                             & (L_MOAT | L_CRENEL_VARIATIONUnk | L_RIVER | L_TREE | L_BUILDING | L_ROCKY | L_SEA))
                            && DAT_TileMapState::instance.PathConnectionLayer[DAT_ViewportRenderState::instance
                                       .viewportState.mouseAtomRefFloorTile]
                                != 0)
                        || !rangeChecked)) {
                    if (DAT_MouseState::instance.leftClickStart) {
                        DAT_GameSynchronyState::instance.DAT_GameCommandParam0
                            = DAT_TileMapState::instance.activeTacticalPower;
                        DAT_GameSynchronyState::instance.DAT_GameCommandParam1
                            = DAT_ViewportRenderState::instance.viewportState.mouseAtomRefFloorTile;
                        DAT_GameSynchronyState::instance.DAT_GameCommandParam2
                            = DAT_GameSynchronyState::instance.currentPlayerSlotID;
                        MACRO_CALL_MEMBER(Synchrony::GameSynchronyState_Func::queueCommand,
                            DAT_GameSynchronyState::ptr)(Commands::GCT_ACTIVATE_TACTICAL_POWERS);
                        DAT_TileMapState::instance.shiftRelated0or3 = 0;
                    } else {
                        switch (DAT_TileMapState::instance.activeTacticalPower) {
                        case 2:
                        case 4:
                        case 6:
                        case 13:
                        case 16:
                            MACRO_CALL_MEMBER(Map::TileMapState_Func::spawnFloatingNumberAroundTile,
                                DAT_TileMapState::ptr)(tileX, tileY, 10);
                            break;
                        case 3:
                        case 5:
                        case 7:
                            MACRO_CALL_MEMBER(Map::TileMapState_Func::spawnFloatingNumberAroundTile,
                                DAT_TileMapState::ptr)(tileX, tileY, 14);
                            break;
                        default:
                            MACRO_CALL_MEMBER(Map::TileMapState_Func::spawnFloatingNumberAroundTile,
                                DAT_TileMapState::ptr)(tileX, tileY, 12);
                        }
                    }
                } else {
                    DAT_TileMapState::instance.cursorOverlayImageBase = 65;
                    DAT_TileMapState::instance.flagAnimationDivisor = 16;
                    DAT_TileMapState::instance.cursorOverlayGmID = DE::SHCDE::GM_FLOATS_NEW;
                    cursorState = 4;
                }
            } else if (!DAT_TileMapState::instance.shiftRelated0or3 || DAT_TileMapState::instance.shiftRelated0or3 == 3
                || DAT_TileMapState::instance.shiftRelated0or3 == 2) {
                if (DAT_MouseState::instance.leftClickStart) {
                    BOOLEnum_00b98414::instance = FALSE;
                    DAT_UnitsState::instance.someSelectedUnitID = -1;
                    MACRO_CALL(UI::Helpers_Func::SetTribesPatrolButtonPressed)(FALSE);
                    if (DAT_TileMapState::instance.shiftRelated0or3 == 2) {
                        DAT_UnitsState::instance.lastSelectedUnitID = 0;
                        MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::deselectAllUnitsOneByOne, DAT_UnitsState::ptr)();
                        MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::queueEscapeCommand, DAT_UnitsState::ptr)();
                    }
                    if (DAT_UnitsState::instance.totalUnitsInSelection <= 0) {
                        MACRO_CALL_MEMBER(Input::MouseState_Func::beginPointSelectionBox, DAT_MouseState::ptr)();
                        MACRO_CALL_MEMBER(
                            Map::Units::UnitsState_Func::selectFirstUnitInDragBoxAnyPlayer, DAT_UnitsState::ptr)();
                        DAT_UnitsState::instance.lastSelectedUnitID
                            = MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::getUnitInHitBox, DAT_UnitsState::ptr)(
                                Map::Units::Selection::UHBF_ANY);
                        if (DAT_UnitsState::instance.totalUnitsInSelection > 0) {
                            DAT_UnitsState::instance.someSelectedUnitID = 0;
                            DAT_MouseState::instance.selectionBoxState = 1;
                            MACRO_CALL_MEMBER(Input::MouseState_Func::extendSelectionBoxToMouse, DAT_MouseState::ptr)();
                            BOOLEnum_00b98414::instance = TRUE;
                        }
                    }
                } else if (DAT_MouseState::instance.leftClickState) {
                    if (DAT_MouseState::instance.selectionBoxMode) {
                        MACRO_CALL_MEMBER(Input::MouseState_Func::extendSelectionBoxToMouse, DAT_MouseState::ptr)();
                        if (DAT_MouseState::instance.selectionBoxState != 0) {
                            DAT_GameCore::instance.menuSwitchDelay = -1;
                            if (DAT_UnitsState::instance.totalUnitsInSelection <= 0
                                || DAT_MouseState::instance.leftClickStartMoment == -1
                                || (int)(now - DAT_MouseState::instance.leftClickStartMoment) > 200) {
                                if (DAT_TileMapState::instance.shiftRelated0or3 != 3) {
                                    MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::applyDragBoxSelectionByPriority,
                                        DAT_UnitsState::ptr)();
                                } else {
                                    MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::selectUnitsInDragBoxForCurrentPlayer,
                                        DAT_UnitsState::ptr)();
                                }
                            }
                        }
                    }
                } else if (!DAT_MouseState::instance.draggingStopped) {
                    DAT_UnitsState::instance.totalUnitsInSelection = 0;
                    MACRO_CALL_MEMBER(Input::MouseState_Func::setupHitBox, DAT_MouseState::ptr)(4, 4);
                    targetUnitID = MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::getUnitInHitBox, DAT_UnitsState::ptr)(
                        Map::Units::Selection::UHBF_ANY_PLAYER_SELECTABLE);
                    if ((targetUnitID) && (DAT_UnitsState::instance.units[targetUnitID].isSelected == 0)) {
                        cursorState = 0;
                    }
                }
            } else if (DAT_TileMapState::instance.shiftRelated0or3 == 1) {
                uint clickedUnitID = 0;
                if (DAT_ModifierKeyState::instance.shift && !DAT_TribesState::instance.patrolButtonPressed
                    && DAT_MouseState::instance.leftClickStart) {
                    cursorState = 0;
                    MACRO_CALL_MEMBER(Input::MouseState_Func::setupHitBox, DAT_MouseState::ptr)(4, 4);
                    clickedUnitID = MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::getUnitInHitBox,
                        DAT_UnitsState::ptr)(Map::Units::Selection::UHBF_OWN_SELECTABLE);
                    if (clickedUnitID) {
                        if (DAT_UnitsState::instance.units[clickedUnitID].isSelected != 0) {
                            MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::deselectUnit, DAT_UnitsState::ptr)(
                                clickedUnitID);
                            DAT_GameSynchronyState::instance.DAT_GameCommandParam0 = clickedUnitID;
                            MACRO_CALL_MEMBER(Synchrony::GameSynchronyState_Func::queueCommand,
                                DAT_GameSynchronyState::ptr)(Commands::GCT_UNIT_DESELECT);
                            MACRO_CALL_MEMBER(Input::MouseState_Func::resetMouseState2, DAT_MouseState::ptr)();
                        } else {
                            MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::getFirstSelectedUnitID, DAT_UnitsState::ptr)(
                                clickedUnitID);
                            MACRO_CALL_MEMBER(Input::MouseState_Func::resetMouseState2, DAT_MouseState::ptr)();
                        }
                    }
                }
                // a shift-click on a unit only (de)selects it: the original goes straight to the cursor switch
                if (!clickedUnitID) {
                    DAT_TileMapState::instance.field_0x5549b8 = 1;
                    // unit control 4 skips the attack checks: the original has the move-to-tile block once, after them
                    if (DAT_UnitsState::instance.unitControlsRelated == 4)
                        goto moveToTile;
                    if (DAT_UnitsState::instance.unitControlsRelated == 1) {
                        lordMayAct = DAT_GameSynchronyState::instance.currentGameMode != Game::GM_SOLITARY;
                        DAT_TileMapState::instance.pendingUnitCommand = 0;
                        DAT_TileMapState::instance.cursorOverlayImageBase = 0;
                        DAT_TileMapState::instance.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                        DAT_TileMapState::instance.DAT_SelectionIconType = 1;
                        MACRO_CALL_MEMBER(
                            Map::Units::UnitsState_Func::getFirstSelectedSiegeEngineID, DAT_UnitsState::ptr)();
                        if (((DAT_ViewportRenderState::instance.viewportState.field_0x38)
                                && (MACRO_CALL_MEMBER(
                                    Map::Units::UnitsState_Func::selectionHasFootSoldiers, DAT_UnitsState::ptr)()))
                            || (DAT_ViewportRenderState::instance.viewportState.field_0x40
                                && (MACRO_CALL_MEMBER(
                                    Map::Units::UnitsState_Func::selectionHasFootSoldiers, DAT_UnitsState::ptr)()))) {
                            moatCommand = TRUE;
                            cursorState = 1;
                            DAT_TileMapState::instance.DAT_SelectionIconType = 25;
                            DAT_TileMapState::instance.cursorOverlayGmID = DE::SHCDE::GM_FLOATS;
                            DAT_TileMapState::instance.cursorOverlayImageBase = 91;
                            DAT_TileMapState::instance.pendingUnitCommand = -1;
                        }
                        id = DAT_ViewportRenderState::instance.viewportState.somePitchDitchID;
                        if (DAT_ViewportRenderState::instance.viewportState.somePitchDitchID
                            && DAT_GameState::instance.mapAndTime.playerTeams[DAT_TileMapState::instance
                                       .pitchDitches[DAT_ViewportRenderState::instance.viewportState.somePitchDitchID]
                                       .owner]
                                == DAT_GameState::instance.mapAndTime
                                    .playerTeams[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                            && (MACRO_CALL_MEMBER(
                                Map::Units::UnitsState_Func::selectionHasArchers, DAT_UnitsState::ptr)())) {
                            int const archerID = MACRO_CALL_MEMBER(
                                Map::Units::UnitsState_Func::selectionContainsCombatUnit, DAT_UnitsState::ptr)(1);
                            if (MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::isBrazierNearby,
                                    DAT_EntityState::ptr)(DAT_UnitsState::instance.units[archerID].x,
                                    DAT_UnitsState::instance.units[archerID].y,
                                    DAT_UnitsState::instance.units[archerID].buildingHeight
                                        + DAT_UnitsState::instance.units[archerID].terrainOrClimbHeight)) {
                                int const ditchDy = DAT_TileMapState::instance.pitchDitches[id].y
                                    - DAT_UnitsState::instance.units[archerID].y;
                                int const ditchDx = DAT_TileMapState::instance.pitchDitches[id].x
                                    - DAT_UnitsState::instance.units[archerID].x;
                                if (ditchDx * ditchDx + ditchDy * ditchDy <= 2401) {
                                    DAT_TileMapState::instance.pendingUnitCommand = 12;
                                    DAT_TileMapState::instance.DAT_SelectionIconType = 9;
                                    DAT_TileMapState::instance.cursorOverlayImageBase = 32;
                                    cursorState = 2;
                                    DAT_TileMapState::instance.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                                    // in range of a pitch ditch: the original leaves the attack checks here
                                    goto checkLordCursor;
                                }
                            }
                        }
                        MACRO_CALL_MEMBER(Input::MouseState_Func::setupHitBox, DAT_MouseState::ptr)(4, 4);
                        targetUnitID = MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::getUnitInHitBox,
                            DAT_UnitsState::ptr)(Map::Units::Selection::UHBF_ENEMY_TEAM);
                        if (targetUnitID && MACRO_CALL(UI::Helpers_Func::SomeUnitAndViewportCheck)(targetUnitID)
                            && (!MACRO_CALL_MEMBER(
                                    Map::Units::UnitsState_Func::selectionContainsEngineersOnly, DAT_UnitsState::ptr)()
                                || MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::selectionHasUnmannedSiegeEngine,
                                    DAT_UnitsState::ptr)(targetUnitID))) {
                            targetArea = DAT_TileMapState::instance
                                             .PathConnectionLayer[DAT_UnitsState::instance.units[targetUnitID].tile];
                            id = MACRO_CALL_MEMBER(
                                Map::Units::UnitsState_Func::selectionContainsCombatUnit, DAT_UnitsState::ptr)(1);
                            selectionArea = DAT_TileMapState::instance
                                                .PathConnectionLayer[DAT_UnitsState::instance.units[id].tile];
                            if (MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::selectionHasUnmannedSiegeEngine,
                                    DAT_UnitsState::ptr)(targetUnitID)) {
                                if (MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::
                                                          calculateCanPlayerUnitsNavigateToAreaFromArea,
                                        DAT_PathFindingState::ptr)(DAT_GameSynchronyState::instance.currentPlayerSlotID,
                                        targetArea, selectionArea, 1)) {
                                    DAT_TileMapState::instance.pendingUnitCommand = 3;
                                    DAT_TileMapState::instance.cursorOverlayImageBase = -3;
                                    DAT_UnitsState::instance.units[targetUnitID].field_0x6c = 2;
                                    DAT_TileMapState::instance.instructionTargetUnitID = targetUnitID;
                                    cursorState = -1;
                                }
                            } else if (!MACRO_CALL_MEMBER(
                                           Map::Units::UnitsState_Func::selectionHasShieldOrSiegeMobileUnits,
                                           DAT_UnitsState::ptr)()) {
                                switch (DAT_UnitsState::instance.units[id].unitType) {
                                case Map::Units::UT_E_ARCHER:
                                case Map::Units::UT_E_XBOW:
                                case Map::Units::UT_A_ARCHER:
                                case Map::Units::UT_A_HARCHER:
                                case Map::Units::UT_S_FBALLISTA:
                                    attackRange = 2916;
                                    break;
                                default:
                                    attackRange = 100000000;
                                    dy = MACRO_CALL_MEMBER(
                                        Map::Units::UnitsState_Func::canAUnitClimb, DAT_UnitsState::ptr)();
                                    dy = MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::
                                                               calculateCanPlayerUnitsNavigateToAreaFromArea,
                                        DAT_PathFindingState::ptr)(
                                        DAT_UnitsState::instance.units[id].owner, targetArea, selectionArea, dy);
                                    if (!dy
                                        && (!MACRO_CALL_MEMBER(
                                                Map::Units::UnitsState_Func::selectionContainsOnlyArabAssassins,
                                                DAT_UnitsState::ptr)()
                                            || (!MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::
                                                                       calculateCanReachUsingCachedAreaLogic,
                                                DAT_PathFindingState::ptr)(
                                                DAT_UnitsState::instance.units[targetUnitID].tile,
                                                DAT_UnitsState::instance.units[id].tile)))) {
                                        attackRange
                                            = MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::selectionHasNoRangedUnits,
                                                DAT_UnitsState::ptr)();
                                        // -1 when no selected unit has a ranged attack, else 2916, as a mask (here and
                                        // six times below): as a conditional it loses the match
                                        attackRange = (-(uint)(attackRange) & 0xfffff49b) + 2916;
                                    }
                                    break;
                                case Map::Units::UT_S_CATAPULT:
                                    attackRange = 5625;
                                    break;
                                case Map::Units::UT_S_TREBUCHET:
                                case Map::Units::UT_S_BALLISTA:
                                    attackRange = 7225;
                                    break;
                                case Map::Units::UT_S_MANGONEL:
                                    attackRange = 4900;
                                    break;
                                case Map::Units::UT_A_SLINGER:
                                    attackRange = 484;
                                    break;
                                case Map::Units::UT_A_FIRETHROWER:
                                    attackRange = 121;
                                }
                                dy = DAT_UnitsState::instance.units[id].y
                                    - DAT_UnitsState::instance.units[targetUnitID].y;
                                int const dx = DAT_UnitsState::instance.units[id].x
                                    - DAT_UnitsState::instance.units[targetUnitID].x;
                                // in range of the unit under the mouse
                                if (dx * dx + dy * dy <= attackRange) {
                                    if (MACRO_CALL_MEMBER(
                                            Map::Units::UnitsState_Func::getSelectedEngineerCarryingResource,
                                            DAT_UnitsState::ptr)()) {
                                        DAT_TileMapState::instance.pendingUnitCommand = 11;
                                    } else {
                                        lordMayAct = TRUE;
                                        DAT_TileMapState::instance.pendingUnitCommand = 10;
                                    }
                                    DAT_TileMapState::instance.cursorOverlayImageBase = 32;
                                    DAT_TileMapState::instance.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                                    DAT_TileMapState::instance.uiSelectedUnitIDUnk = targetUnitID;
                                    DAT_TileMapState::instance.DAT_SomeUNitUIDUIRelated
                                        = DAT_UnitsState::instance.units[targetUnitID].uid;
                                    DAT_TileMapState::instance.DAT_SelectionIconType = 9;
                                    cursorState = 2;
                                }
                            }
                        } else {
                            targetUnitID = MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::getUnitInHitBox,
                                DAT_UnitsState::ptr)(Map::Units::Selection::UHBF_OWN_SIEGE_ENGINE);
                            if (targetUnitID && !DAT_MinimapViewState::instance.minimapClickEnabled
                                && MACRO_CALL(UI::Helpers_Func::SomeUnitAndViewportCheck)(targetUnitID)) {
                                DAT_TileMapState::instance.instructionTargetUnitID = targetUnitID;
                                if (MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::getRemainingRequiredEngineers,
                                        DAT_UnitsState::ptr)(targetUnitID)
                                    && MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::returnFirstSelectedEngineer,
                                        DAT_UnitsState::ptr)()) {
                                    targetArea
                                        = DAT_TileMapState::instance
                                              .PathConnectionLayer[DAT_UnitsState::instance.units[targetUnitID].tile];
                                    id = MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::selectionContainsCombatUnit,
                                        DAT_UnitsState::ptr)(1);
                                    id = MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::
                                                               calculateCanPlayerUnitsNavigateToAreaFromArea,
                                        DAT_PathFindingState::ptr)(DAT_GameSynchronyState::instance.currentPlayerSlotID,
                                        targetArea,
                                        DAT_TileMapState::instance
                                            .PathConnectionLayer[DAT_UnitsState::instance.units[id].tile],
                                        1);
                                    if (id) {
                                        DAT_TileMapState::instance.pendingUnitCommand = 3;
                                        DAT_TileMapState::instance.cursorOverlayImageBase = -3;
                                        DAT_UnitsState::instance.units[targetUnitID].field_0x6c = 2;
                                        cursorState = -1;
                                    }
                                } else {
                                    int const manningCount
                                        = DAT_UnitsState::instance.units[targetUnitID]
                                              .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300;
                                    if ((manningCount)
                                        && (DAT_UnitsState::instance.units[targetUnitID].isSelected != 0)) {
                                        BOOLEnum noneArriving = TRUE;
                                        for (int i = 0; i < manningCount; ++i) {
                                            // 109 for an engineer; UnitState names it only for the jester
                                            if (DAT_UnitsState::instance
                                                    .units[DAT_UnitsState::instance.units[targetUnitID]
                                                            .manningEngineerRef[i]]
                                                    .state.generic
                                                == Map::Units::States::US_JESTER_ROAM_TO) {
                                                noneArriving = FALSE;
                                            }
                                        }
                                        if (noneArriving) {
                                            DAT_TileMapState::instance.pendingUnitCommand = 4;
                                            DAT_TileMapState::instance.cursorOverlayImageBase = -4;
                                            DAT_UnitsState::instance.units[targetUnitID].field_0x6c = 3;
                                            cursorState = -1;
                                        }
                                    }
                                }
                            } else {
                                if ((DAT_GameSynchronyState::instance.currentGameMode != Game::GM_SOLITARY)
                                    && (DAT_ViewportRenderState::instance.viewportState.mouseRayBuildingID)) {
                                    switch (DAT_BuildingsState::instance
                                            .buildings[DAT_ViewportRenderState::instance.viewportState
                                                    .mouseRayBuildingID]
                                            .buildingType) {
                                    case Map::Buildings::BT_MANORHOUSE:
                                    case Map::Buildings::BT_STONEKEEP:
                                    case Map::Buildings::BT_STRONGHOLD:
                                    case Map::Buildings::BT_KEEPFOUR:
                                    case Map::Buildings::BT_KEEPFIVE:
                                    case Map::Buildings::BT_GATEHOUSELARGE:
                                    case Map::Buildings::BT_GATEHOUSESMALL:
                                    case Map::Buildings::BT_WOODGATE1:
                                    case Map::Buildings::BT_TOWER1:
                                    case Map::Buildings::BT_TOWER2:
                                    case Map::Buildings::BT_TOWER3:
                                    case Map::Buildings::BT_TOWER4:
                                    case Map::Buildings::BT_TOWER5:
                                        break;
                                    default:
                                        buildingTarget = TRUE;
                                        // any other building: the original enters the hit-box loop at its building test
                                        goto buildingUnderMouse;
                                    }
                                }
                                // a do loop, at most two rounds: the goto above enters it at its building test, and the
                                // original tests the cursor state at its end
                                do {
                                    if (MACRO_CALL_MEMBER(
                                            Map::Units::UnitsState_Func::getSelectedEngineerCarryingResource,
                                            DAT_UnitsState::ptr)()) {
                                        MACRO_CALL_MEMBER(Input::MouseState_Func::setupHitBox, DAT_MouseState::ptr)(
                                            50, 50);
                                    } else {
                                        MACRO_CALL_MEMBER(Input::MouseState_Func::setupHitBox, DAT_MouseState::ptr)(
                                            30, 30);
                                    }
                                    targetUnitID = MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::getUnitInHitBox,
                                        DAT_UnitsState::ptr)(Map::Units::Selection::UHBF_ENEMY_TEAM);
                                    if (!targetUnitID
                                        || !MACRO_CALL(UI::Helpers_Func::SomeUnitAndViewportCheck)(targetUnitID)
                                        || (MACRO_CALL_MEMBER(
                                                Map::Units::UnitsState_Func::selectionContainsEngineersOnly,
                                                DAT_UnitsState::ptr)()
                                            && !MACRO_CALL_MEMBER(
                                                Map::Units::UnitsState_Func::selectionHasUnmannedSiegeEngine,
                                                DAT_UnitsState::ptr)(targetUnitID))) {
                                        if ((!DAT_ViewportRenderState::instance.viewportState.mouseRayBuildingID)
                                            || (buildingTarget)) {
                                            // the original has these two tests once, shared with the end of the loop
                                        hitBoxLoopDone:
                                            if (cursorState == -2)
                                                goto wallTarget;
                                            break;
                                        }
                                    buildingUnderMouse:
                                        id = DAT_ViewportRenderState::instance.viewportState.mouseRayBuildingID;
                                        combatUnitID = MACRO_CALL_MEMBER(
                                            Map::Units::UnitsState_Func::selectionContainsCombatUnit,
                                            DAT_UnitsState::ptr)(1);
                                        targetUnitID = MACRO_CALL_MEMBER(
                                            Map::Units::UnitsState_Func::getFirstSelectedSiegeEngineID,
                                            DAT_UnitsState::ptr)();
                                        if (targetUnitID
                                            || (MACRO_CALL_MEMBER(
                                                Map::Buildings::BuildingsState_Func::isBuildingPathBlockerOrDamageable,
                                                DAT_BuildingsState::ptr)(
                                                id, DAT_UnitsState::instance.units[combatUnitID].tile))
                                            || (MACRO_CALL_MEMBER(
                                                    Map::Buildings::BuildingsState_Func::getBuildingHasHealthProperty,
                                                    DAT_BuildingsState::ptr)(
                                                    id, DAT_UnitsState::instance.units[combatUnitID].tile)
                                                && (MACRO_CALL_MEMBER(
                                                    Map::Units::UnitsState_Func::selectionHasMixedAssaultAndInfantry,
                                                    DAT_UnitsState::ptr)()))) {
                                            if ((DAT_BuildingsState::instance.buildings[id].buildingType
                                                    != Map::Buildings::BT_KILLINGPIT)
                                                && (!MACRO_CALL_MEMBER(
                                                    Map::Units::UnitsState_Func::selectionHasShieldOrSiegeTower,
                                                    DAT_UnitsState::ptr)())) {
                                                check = MACRO_CALL_MEMBER(
                                                    Map::Units::UnitsState_Func::selectionContainsOnlyArabAssassins,
                                                    DAT_UnitsState::ptr)();
                                                if (check) {
                                                    switch (DAT_BuildingsState::instance.buildings[id].buildingType) {
                                                    case Map::Buildings::BT_GATEHOUSELARGE:
                                                    case Map::Buildings::BT_GATEHOUSESMALL:
                                                    case Map::Buildings::BT_WOODGATE1:
                                                    case Map::Buildings::BT_WOODGATE2:
                                                    case Map::Buildings::BT_TOWER1:
                                                    case Map::Buildings::BT_TOWER2:
                                                    case Map::Buildings::BT_TOWER3:
                                                    case Map::Buildings::BT_TOWER4:
                                                    case Map::Buildings::BT_TOWER5:
                                                        check = MACRO_CALL_MEMBER(
                                                            Map::Navigation::PathFindingState_Func::
                                                                calculateCanReachUsingCachedAreaLogic,
                                                            DAT_PathFindingState::ptr)(
                                                            DAT_ViewportRenderState::instance.viewportState.cursorTile,
                                                            DAT_UnitsState::instance.units[combatUnitID].tile);
                                                        // a gate or tower the units can reach: the original moves there
                                                        if (check)
                                                            goto moveToTile;
                                                    }
                                                }
                                                if ((DAT_GameState::instance.mapAndTime.playerTeams
                                                            [DAT_BuildingsState::instance.buildings[id].owner]
                                                        == DAT_GameState::instance.mapAndTime.playerTeams
                                                            [DAT_GameSynchronyState::instance.currentPlayerSlotID])
                                                    || (MACRO_CALL_MEMBER(
                                                        Map::Units::UnitsState_Func::selectionContainsEngineersOnly,
                                                        DAT_UnitsState::ptr)())) {
                                                    check = MACRO_CALL_MEMBER(
                                                        Map::Units::UnitsState_Func::selectionHasEngineers,
                                                        DAT_UnitsState::ptr)();
                                                    if (check
                                                        && DAT_BuildingsState::instance.buildings[id].owner
                                                            == DAT_GameSynchronyState::instance.currentPlayerSlotID
                                                        && !DAT_MinimapViewState::instance.minimapClickEnabled
                                                        && (buildingType
                                                            = DAT_BuildingsState::instance.buildings[id].buildingType,
                                                            buildingType == Map::Buildings::BT_CATAPULT
                                                                || (((((buildingType == Map::Buildings::BT_FIREBALLISTA
                                                                           || (buildingType
                                                                               == Map::Buildings::BT_TREBUCHET))
                                                                          || (buildingType
                                                                              == Map::Buildings::BT_BATTERINGRAM))
                                                                         || ((buildingType
                                                                                 == Map::Buildings::BT_SIEGETOWER
                                                                             || (buildingType
                                                                                 == Map::Buildings::BT_SHIELD))))
                                                                    || (buildingType
                                                                        == Map::Buildings::BT_OILSMELTER))))) {
                                                        DAT_BuildingsState::instance.buildings[id].targetMarker
                                                            = OpenSHC::Map::Buildings::Enums::BTM_ENGINEER_TARGET;
                                                        DAT_TileMapState::instance.pendingUnitCommand = 2;
                                                        DAT_TileMapState::instance.cursorOverlayImageBase = -2;
                                                        cursorState = -1;
                                                    }
                                                } else {
                                                buildingAttackRange:
                                                    unitType = DAT_UnitsState::instance.units[combatUnitID].unitType;
                                                    attackRange = 0;
                                                    switch (unitType) {
                                                    case Map::Units::UT_E_ARCHER:
                                                    case Map::Units::UT_E_XBOW:
                                                    case Map::Units::UT_A_ARCHER:
                                                    case Map::Units::UT_A_HARCHER:
                                                        attackRange = 2916;
                                                        switch (
                                                            DAT_BuildingsState::instance.buildings[id].buildingType) {
                                                        case Map::Buildings::BT_GATEHOUSELARGE:
                                                        case Map::Buildings::BT_GATEHOUSESMALL:
                                                        case Map::Buildings::BT_WOODGATE1:
                                                        case Map::Buildings::BT_WOODGATE2:
                                                        case Map::Buildings::BT_TOWER1:
                                                        case Map::Buildings::BT_TOWER2:
                                                        case Map::Buildings::BT_TOWER3:
                                                        case Map::Buildings::BT_TOWER4:
                                                        case Map::Buildings::BT_TOWER5:
                                                            attackRange = -1;
                                                            if (DAT_UnitsState::instance.unitControlsRelated == 5)
                                                                goto buildingRangeDefault;
                                                        }
                                                        break;
                                                    default:
                                                        // the original's jump table sends the gate and tower cases
                                                        // above here after their test
                                                    buildingRangeDefault:
                                                        if (DAT_GameSynchronyState::instance.currentGameMode
                                                                == Game::GM_SOLITARY
                                                            || !DAT_GameState::instance.mapAndTime.skirmishStrongWalls
                                                            || unitType == Map::Units::UT_S_BATTERINGRAM
                                                            // BT_TOWER1 to BT_TOWER5 as one unsigned compare: as two
                                                            // compares the code differs
                                                            || (uint)(DAT_BuildingsState::instance.buildings[id]
                                                                          .buildingType
                                                                   - Map::Buildings::BT_TOWER1)
                                                                > Map::Buildings::BT_TOWER5
                                                                    - Map::Buildings::BT_TOWER1) {
                                                            if (attackRange != -1) {
                                                                attackRange = 100000000;
                                                                dy = MACRO_CALL_MEMBER(
                                                                    Map::Buildings::BuildingsState_Func::
                                                                        canUnitReachBuildingPerimeter,
                                                                    DAT_BuildingsState::ptr)(id, combatUnitID);
                                                                if (!dy) {
                                                                    attackRange = MACRO_CALL_MEMBER(
                                                                        Map::Units::UnitsState_Func::
                                                                            selectionHasNoRangedUnits,
                                                                        DAT_UnitsState::ptr)();
                                                                    attackRange
                                                                        = (-(uint)(attackRange) & 0xfffff49b) + 2916;
                                                                }
                                                            }
                                                        } else {
                                                            attackRange = -1;
                                                            siegeUnitSelectedUnk = TRUE;
                                                        }
                                                        break;
                                                    case Map::Units::UT_S_CATAPULT:
                                                        attackRange = 5625;
                                                        break;
                                                    case Map::Units::UT_S_TREBUCHET:
                                                        attackRange = 7225;
                                                        break;
                                                    case Map::Units::UT_S_MANGONEL:
                                                        attackRange = 4900;
                                                        break;
                                                    case Map::Units::UT_S_BALLISTA:
                                                        attackRange = 7225;
                                                        switch (
                                                            DAT_BuildingsState::instance.buildings[id].buildingType) {
                                                        case Map::Buildings::BT_GATEHOUSELARGE:
                                                        case Map::Buildings::BT_GATEHOUSESMALL:
                                                        case Map::Buildings::BT_WOODGATE1:
                                                        case Map::Buildings::BT_WOODGATE2:
                                                        case Map::Buildings::BT_TOWER1:
                                                        case Map::Buildings::BT_TOWER2:
                                                        case Map::Buildings::BT_TOWER3:
                                                        case Map::Buildings::BT_TOWER4:
                                                        case Map::Buildings::BT_TOWER5:
                                                            attackRange = -1;
                                                        }
                                                        break;
                                                    case Map::Units::UT_A_SLINGER:
                                                        attackRange = 484;
                                                        switch (
                                                            DAT_BuildingsState::instance.buildings[id].buildingType) {
                                                        case Map::Buildings::BT_GATEHOUSELARGE:
                                                        case Map::Buildings::BT_GATEHOUSESMALL:
                                                        case Map::Buildings::BT_WOODGATE1:
                                                        case Map::Buildings::BT_WOODGATE2:
                                                        case Map::Buildings::BT_TOWER1:
                                                        case Map::Buildings::BT_TOWER2:
                                                        case Map::Buildings::BT_TOWER3:
                                                        case Map::Buildings::BT_TOWER4:
                                                        case Map::Buildings::BT_TOWER5:
                                                            attackRange = -1;
                                                            if (DAT_UnitsState::instance.unitControlsRelated == 5)
                                                                goto buildingRangeDefault;
                                                        }
                                                        break;
                                                    case Map::Units::UT_A_FIRETHROWER:
                                                        attackRange = 121;
                                                        switch (
                                                            DAT_BuildingsState::instance.buildings[id].buildingType) {
                                                        case Map::Buildings::BT_GATEHOUSELARGE:
                                                        case Map::Buildings::BT_GATEHOUSESMALL:
                                                        case Map::Buildings::BT_WOODGATE1:
                                                        case Map::Buildings::BT_WOODGATE2:
                                                        case Map::Buildings::BT_TOWER1:
                                                        case Map::Buildings::BT_TOWER2:
                                                        case Map::Buildings::BT_TOWER3:
                                                        case Map::Buildings::BT_TOWER4:
                                                        case Map::Buildings::BT_TOWER5:
                                                            attackRange = -1;
                                                            if (DAT_UnitsState::instance.unitControlsRelated == 5)
                                                                goto buildingRangeDefault;
                                                        }
                                                        break;
                                                    case Map::Units::UT_S_FBALLISTA:
                                                        attackRange = 2916;
                                                        switch (
                                                            DAT_BuildingsState::instance.buildings[id].buildingType) {
                                                        case Map::Buildings::BT_GATEHOUSELARGE:
                                                        case Map::Buildings::BT_GATEHOUSESMALL:
                                                        case Map::Buildings::BT_WOODGATE1:
                                                        case Map::Buildings::BT_WOODGATE2:
                                                        case Map::Buildings::BT_TOWER1:
                                                        case Map::Buildings::BT_TOWER2:
                                                        case Map::Buildings::BT_TOWER3:
                                                        case Map::Buildings::BT_TOWER4:
                                                        case Map::Buildings::BT_TOWER5:
                                                            attackRange = -1;
                                                        }
                                                    }
                                                    if ((DAT_BuildingsState::instance.buildings[id].buildingType
                                                            == Map::Buildings::BT_PITCHDITCH)
                                                        && (!MACRO_CALL_MEMBER(
                                                            Map::Units::UnitsState_Func::selectionHasArchers,
                                                            DAT_UnitsState::ptr)())) {
                                                        attackRange = -1;
                                                    }
                                                    if (DAT_GameState::instance.mapAndTime.skirmishNoRushTicks
                                                        && DAT_GameSynchronyState::instance.currentGameMode
                                                            != Game::GM_SKIRMISH_SINGLE_PLAYER
                                                        && DAT_GameSynchronyState::instance.currentGameMode
                                                            != Game::GM_SOLITARY) {
                                                        attackRange = -1;
                                                    }
                                                    dy = DAT_BuildingsState::instance.buildings[id].y
                                                        - DAT_UnitsState::instance.units[combatUnitID].y;
                                                    id = DAT_BuildingsState::instance.buildings[id].x
                                                        - DAT_UnitsState::instance.units[combatUnitID].x;
                                                    if (attackRange < id * id + dy * dy) {
                                                        // attack-ground out of range of the building: the original has
                                                        // the ground range check once, below
                                                        if (attackGround)
                                                            goto groundAttackRange;
                                                    } else {
                                                        lordMayAct = TRUE;
                                                        DAT_TileMapState::instance.pendingUnitCommand = 1;
                                                        DAT_TileMapState::instance.DAT_SelectionIconType = 9;
                                                        DAT_TileMapState::instance.cursorOverlayImageBase = 32;
                                                        cursorState = 2;
                                                        DAT_TileMapState::instance.cursorOverlayGmID
                                                            = DE::SHCDE::GM_CURSORS;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        targetArea = DAT_TileMapState::instance.PathConnectionLayer
                                                         [DAT_UnitsState::instance.units[targetUnitID].tile];
                                        id = MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::selectionContainsCombatUnit,
                                            DAT_UnitsState::ptr)(1);
                                        selectionArea
                                            = DAT_TileMapState::instance
                                                  .PathConnectionLayer[DAT_UnitsState::instance.units[id].tile];
                                        check = MACRO_CALL_MEMBER(
                                            Map::Units::UnitsState_Func::selectionHasUnmannedSiegeEngine,
                                            DAT_UnitsState::ptr)(targetUnitID);
                                        if (check) {
                                            id = MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::
                                                                       calculateCanPlayerUnitsNavigateToAreaFromArea,
                                                DAT_PathFindingState::ptr)(
                                                DAT_GameSynchronyState::instance.currentPlayerSlotID, targetArea,
                                                selectionArea, 1);
                                            if (!id)
                                                break;
                                            DAT_TileMapState::instance.pendingUnitCommand = 3;
                                            DAT_TileMapState::instance.cursorOverlayImageBase = -3;
                                            DAT_UnitsState::instance.units[targetUnitID].field_0x6c = 2;
                                            DAT_TileMapState::instance.instructionTargetUnitID = targetUnitID;
                                            cursorState = -1;
                                            // a break would run the moat test after the loop, which the original skips
                                            // here
                                            goto checkLordCursor;
                                        }
                                        attackRange = MACRO_CALL_MEMBER(
                                            Map::Units::UnitsState_Func::selectionHasShieldOrSiegeMobileUnits,
                                            DAT_UnitsState::ptr)();
                                        if (attackRange)
                                            break;
                                        switch (DAT_UnitsState::instance.units[id].unitType) {
                                        case Map::Units::UT_E_ARCHER:
                                        case Map::Units::UT_E_XBOW:
                                        case Map::Units::UT_A_ARCHER:
                                        case Map::Units::UT_A_HARCHER:
                                        case Map::Units::UT_S_FBALLISTA:
                                            attackRange = 2916;
                                            break;
                                        default:
                                            attackRange = 100000000;
                                            dy = MACRO_CALL_MEMBER(
                                                Map::Units::UnitsState_Func::canAUnitClimb, DAT_UnitsState::ptr)();
                                            dy = MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::
                                                                       calculateCanPlayerUnitsNavigateToAreaFromArea,
                                                DAT_PathFindingState::ptr)(DAT_UnitsState::instance.units[id].owner,
                                                targetArea, selectionArea, dy);
                                            if (!dy
                                                && (!MACRO_CALL_MEMBER(
                                                        Map::Units::UnitsState_Func::selectionContainsOnlyArabAssassins,
                                                        DAT_UnitsState::ptr)()
                                                    || (!MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::
                                                                               calculateCanReachUsingCachedAreaLogic,
                                                        DAT_PathFindingState::ptr)(
                                                        DAT_UnitsState::instance.units[targetUnitID].tile,
                                                        DAT_UnitsState::instance.units[id].tile)))) {
                                                attackRange = MACRO_CALL_MEMBER(
                                                    Map::Units::UnitsState_Func::selectionHasNoRangedUnits,
                                                    DAT_UnitsState::ptr)();
                                                attackRange = (-(uint)(attackRange) & 0xfffff49b) + 2916;
                                            }
                                            break;
                                        case Map::Units::UT_S_CATAPULT:
                                            attackRange = 5625;
                                            break;
                                        case Map::Units::UT_S_TREBUCHET:
                                        case Map::Units::UT_S_BALLISTA:
                                            attackRange = 7225;
                                            break;
                                        case Map::Units::UT_S_MANGONEL:
                                            attackRange = 4900;
                                            break;
                                        case Map::Units::UT_A_SLINGER:
                                            attackRange = 484;
                                            break;
                                        case Map::Units::UT_A_FIRETHROWER:
                                            attackRange = 121;
                                        }
                                        dy = DAT_UnitsState::instance.units[id].y
                                            - DAT_UnitsState::instance.units[targetUnitID].y;
                                        int const dx = DAT_UnitsState::instance.units[id].x
                                            - DAT_UnitsState::instance.units[targetUnitID].x;
                                        if (attackRange < dx * dx + dy * dy)
                                            break;
                                        if (MACRO_CALL_MEMBER(
                                                Map::Units::UnitsState_Func::getSelectedEngineerCarryingResource,
                                                DAT_UnitsState::ptr)()) {
                                            DAT_TileMapState::instance.pendingUnitCommand = 11;
                                        } else {
                                            lordMayAct = TRUE;
                                            DAT_TileMapState::instance.pendingUnitCommand = 10;
                                        }
                                        DAT_TileMapState::instance.cursorOverlayImageBase = 32;
                                        DAT_TileMapState::instance.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                                        DAT_TileMapState::instance.DAT_SelectionIconType = 9;
                                        DAT_TileMapState::instance.uiSelectedUnitIDUnk = targetUnitID;
                                        DAT_TileMapState::instance.DAT_SomeUNitUIDUIRelated
                                            = DAT_UnitsState::instance.units[targetUnitID].uid;
                                        cursorState = 2;
                                        break;
                                    }
                                    if (!buildingTarget)
                                        goto hitBoxLoopDone;
                                } while (cursorState == -2);
                                if (cursorState == -1 && moatCommand) {
                                    // also entered from the loop when it ends with the cursor unset, as in the original
                                wallTarget:
                                    if (DAT_ViewportRenderState::instance.viewportState.mouseAtomRefFloorTile
                                        && (DAT_TileMapState::instance.LogicLayer[DAT_ViewportRenderState::instance
                                                    .viewportState.mouseAtomRefFloorTile]
                                            & (L_KEEP_NON_MANOR_HOUSE | L_CRENEL | L_WALL_OR_GATEHOUSE))
                                        && (!MACRO_CALL_MEMBER(
                                                Map::Units::UnitsState_Func::selectionContainsEngineersOnly,
                                                DAT_UnitsState::ptr)()
                                            && (!(
                                                DAT_TileMapState::instance.LogicLayer[DAT_ViewportRenderState::instance
                                                        .viewportState.mouseAtomRefFloorTile]
                                                & L_STOCKPILEUnk)))) {
                                        targetArea = DAT_TileMapState::instance
                                                         .PathConnectionLayer[DAT_ViewportRenderState::instance
                                                                 .viewportState.mouseAtomRefFloorTile];
                                        combatUnitID = MACRO_CALL_MEMBER(
                                            Map::Units::UnitsState_Func::selectionContainsCombatUnit,
                                            DAT_UnitsState::ptr)(1);
                                        selectionArea = DAT_TileMapState::instance.PathConnectionLayer
                                                            [DAT_UnitsState::instance.units[combatUnitID].tile];
                                        targetUnitID = MACRO_CALL_MEMBER(
                                            Map::Units::UnitsState_Func::getFirstSelectedLadderUnitID,
                                            DAT_UnitsState::ptr)();
                                        if (!targetUnitID) {
                                            if (DAT_UnitsState::instance.units[combatUnitID].unitType
                                                != Map::Units::UT_S_TOWER) {
                                                id = MACRO_CALL_MEMBER(
                                                    Map::Units::UnitsState_Func::checkAnySelectedUnitCannotClimb,
                                                    DAT_UnitsState::ptr)();
                                                if (!id) {
                                                    unitType = DAT_UnitsState::instance.units[combatUnitID].unitType;
                                                    if ((((unitType == Map::Units::UT_S_BATTERINGRAM)
                                                             || (unitType == Map::Units::UT_S_CATAPULT))
                                                            || ((unitType == Map::Units::UT_S_TREBUCHET
                                                                || (((unitType == Map::Units::UT_E_KNIGHT
                                                                         || (unitType == Map::Units::UT_S_TOWER))
                                                                    || (MACRO_CALL_MEMBER(
                                                                            Map::Navigation::PathFindingState_Func::
                                                                                calculateCanPlayerUnitsNavigateToAreaFromArea,
                                                                            DAT_PathFindingState::ptr)(
                                                                            DAT_GameSynchronyState::instance
                                                                                .currentPlayerSlotID,
                                                                            targetArea, selectionArea, 0)
                                                                        == 0))))))
                                                        && (id = MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::
                                                                                       selectionContainsShieldmenOnly,
                                                                DAT_UnitsState::ptr)(),
                                                            id == 0
                                                                && ((DAT_TileMapState::instance.WallOwnerLayer
                                                                            [DAT_ViewportRenderState::instance
                                                                                    .viewportState
                                                                                    .mouseAtomRefFloorTile]
                                                                        & 7)
                                                                        + 1
                                                                    != DAT_GameSynchronyState::instance
                                                                        .currentPlayerSlotID))) {
                                                        unitType
                                                            = DAT_UnitsState::instance.units[combatUnitID].unitType;
                                                        switch (unitType) {
                                                        case Map::Units::UT_E_ARCHER:
                                                        case Map::Units::UT_E_XBOW:
                                                        case Map::Units::UT_A_ARCHER:
                                                        case Map::Units::UT_A_SLINGER:
                                                        case Map::Units::UT_A_HARCHER:
                                                        case Map::Units::UT_A_FIRETHROWER:
                                                            id = -1;
                                                            // unit control 5 goes on to the default's test
                                                            if (DAT_UnitsState::instance.unitControlsRelated != 5)
                                                                break;
                                                        default:
                                                            if (DAT_GameSynchronyState::instance.currentGameMode
                                                                    == Game::GM_SOLITARY
                                                                || DAT_GameState::instance.mapAndTime
                                                                        .skirmishStrongWalls
                                                                    == 0
                                                                || unitType == Map::Units::UT_S_BATTERINGRAM) {
                                                                id = 100000000;
                                                                attackRange = MACRO_CALL_MEMBER(
                                                                    Map::Buildings::BuildingsState_Func::
                                                                        canUnitReachAdjacentTile,
                                                                    DAT_BuildingsState::ptr)(
                                                                    DAT_ViewportRenderState::instance.viewportState
                                                                        .mouseAtomRefFloorTile,
                                                                    combatUnitID);
                                                                if (!attackRange) {
                                                                    id = MACRO_CALL_MEMBER(
                                                                        Map::Units::UnitsState_Func::
                                                                            selectionHasNoRangedUnits,
                                                                        DAT_UnitsState::ptr)();
                                                                    id = (-(uint)(id) & 0xfffff49b) + 2916;
                                                                }
                                                            } else {
                                                                id = -1;
                                                                siegeUnitSelectedUnk = TRUE;
                                                            }
                                                            break;
                                                        case Map::Units::UT_S_CATAPULT:
                                                            id = 5625;
                                                            break;
                                                        case Map::Units::UT_S_TREBUCHET:
                                                            id = 7225;
                                                            break;
                                                        case Map::Units::UT_S_MANGONEL:
                                                            id = 4900;
                                                            break;
                                                        case Map::Units::UT_S_TOWER:
                                                            id = 100000000;
                                                            attackRange = MACRO_CALL_MEMBER(
                                                                Map::Buildings::BuildingsState_Func::
                                                                    canUnitReachAdjacentTile,
                                                                DAT_BuildingsState::ptr)(
                                                                DAT_ViewportRenderState::instance.viewportState
                                                                    .mouseAtomRefFloorTile,
                                                                combatUnitID);
                                                            if (!attackRange) {
                                                                id = MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::
                                                                                           selectionHasNoRangedUnits,
                                                                    DAT_UnitsState::ptr)();
                                                                id = (-(uint)(id) & 0xfffff49b) + 2916;
                                                            }
                                                            break;
                                                        case Map::Units::UT_S_BALLISTA:
                                                        case Map::Units::UT_S_FBALLISTA:
                                                            id = -1;
                                                        }
                                                        if (DAT_GameState::instance.mapAndTime.skirmishNoRushTicks
                                                            && DAT_GameSynchronyState::instance.currentGameMode
                                                                != Game::GM_SKIRMISH_SINGLE_PLAYER
                                                            && DAT_GameSynchronyState::instance.currentGameMode
                                                                != Game::GM_SOLITARY) {
                                                            id = -1;
                                                        }
                                                        dy = (DAT_ViewportRenderState::instance.viewportState
                                                                     .mouseAtomRefFloorTile
                                                                 - DAT_ViewportRenderState::instance
                                                                     .translationMatrix[DAT_ViewportRenderState::
                                                                             instance.tileTranslationMatrix_YComponent
                                                                                 [DAT_ViewportRenderState::instance
                                                                                         .viewportState
                                                                                         .mouseAtomRefFloorTile]]
                                                                     .addXgetTile)
                                                            - DAT_UnitsState::instance.units[combatUnitID].x;
                                                        attackRange
                                                            = DAT_ViewportRenderState::instance
                                                                  .tileTranslationMatrix_YComponent
                                                                      [DAT_ViewportRenderState::instance.viewportState
                                                                              .mouseAtomRefFloorTile]
                                                            - DAT_UnitsState::instance.units[combatUnitID].y;
                                                        if (attackRange * attackRange + dy * dy <= id) {
                                                            lordMayAct = TRUE;
                                                            DAT_TileMapState::instance.pendingUnitCommand = 6;
                                                            DAT_TileMapState::instance.cursorOverlayImageBase = 32;
                                                            DAT_TileMapState::instance.DAT_SelectionIconType = 9;
                                                            cursorState = 2;
                                                            DAT_TileMapState::instance.cursorOverlayGmID
                                                                = DE::SHCDE::GM_CURSORS;
                                                        }
                                                    }
                                                } else {
                                                    id = MACRO_CALL_MEMBER(
                                                        Map::Navigation::PathFindingState_Func::
                                                            calculateCanPlayerUnitsNavigateToAreaFromArea,
                                                        DAT_PathFindingState::ptr)(
                                                        DAT_GameSynchronyState::instance.currentPlayerSlotID,
                                                        targetArea, selectionArea, 1);
                                                    if (!id
                                                        && (DAT_TileMapState::instance
                                                                   .WallOwnerLayer[DAT_ViewportRenderState::instance
                                                                           .viewportState.mouseAtomRefFloorTile]
                                                               & 7)
                                                                + 1
                                                            != DAT_GameSynchronyState::instance.currentPlayerSlotID) {
                                                        // the original has the wall range check once, in the
                                                        // attack-ground branch below
                                                        goto wallAttackRange;
                                                    }
                                                }
                                            } else {
                                                targetUnitID
                                                    = MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::findFreeTileNearby,
                                                        DAT_UnitsState::ptr)(combatUnitID,
                                                        DAT_ViewportRenderState::instance.viewportState
                                                            .mouseAtomRefFloorTile);
                                                if (targetUnitID) {
                                                    DAT_TileMapState::instance.pendingUnitCommand = 6;
                                                    DAT_TileMapState::instance.cursorOverlayImageBase = 32;
                                                    DAT_TileMapState::instance.DAT_SelectionIconType = 9;
                                                    cursorState = 2;
                                                    DAT_TileMapState::instance.cursorOverlayGmID
                                                        = DE::SHCDE::GM_CURSORS;
                                                } else {
                                                    DAT_TileMapState::instance.pendingUnitCommand = -1;
                                                    DAT_TileMapState::instance.cursorOverlayImageBase = 65;
                                                    DAT_TileMapState::instance.flagAnimationDivisor = 16;
                                                    DAT_TileMapState::instance.cursorOverlayGmID
                                                        = DE::SHCDE::GM_FLOATS_NEW;
                                                    DAT_TileMapState::instance.DAT_SelectionIconType = 17;
                                                    cursorState = 4;
                                                }
                                            }
                                        } else if ((DAT_TileMapState::instance
                                                           .WallOwnerLayer[DAT_ViewportRenderState::instance
                                                                   .viewportState.mouseAtomRefFloorTile]
                                                       & 7)
                                                + 1
                                            != DAT_GameSynchronyState::instance.currentPlayerSlotID) {
                                            DAT_TileMapState::instance.pendingUnitCommand = 5;
                                            DAT_TileMapState::instance.cursorOverlayImageBase = 32;
                                            cursorState = 2;
                                            DAT_TileMapState::instance.DAT_SelectionIconType = 9;
                                        }
                                    }
                                }
                            }
                        }
                        // the attack checks above end here when they set no cursor
                    moveToTile:
                        if (cursorState == -2 && !DAT_MouseState::instance.selectionBoxMode) {
                            MACRO_CALL_MEMBER(Input::MouseState_Func::setupHitBox, DAT_MouseState::ptr)(4, 4);
                            targetUnitID = MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::getUnitInHitBox,
                                DAT_UnitsState::ptr)(Map::Units::Selection::UHBF_OWN_SELECTABLE);
                            if (targetUnitID && DAT_UnitsState::instance.units[targetUnitID].isSelected == 0) {
                                cursorState = 0;
                            } else if (targetUnitID && targetUnitID == DAT_UnitsState::instance.someSelectedUnitID
                                && (timeGetTime() - DAT_UnitsState::instance.timePreviousDoubleClick < 500)
                                && DAT_MouseState::instance.leftClickStart) {
                                DAT_00b98424::instance = 0;
                                MACRO_CALL_MEMBER(
                                    Map::Units::UnitsState_Func::deselectAllUnitsOneByOne, DAT_UnitsState::ptr)();
                                MACRO_CALL_MEMBER(
                                    Map::Units::UnitsState_Func::queueEscapeCommand, DAT_UnitsState::ptr)();
                                MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::selectAllUnitsOfTypeForPlayer,
                                    DAT_UnitsState::ptr)(DAT_UnitsState::instance.units[targetUnitID].owner,
                                    DAT_UnitsState::instance.units[targetUnitID].unitType);
                                MACRO_CALL_MEMBER(
                                    Map::Units::UnitsState_Func::createTribeFromSelectedUnits, DAT_UnitsState::ptr)();
                                DAT_UnitsState::instance.someSelectedUnitID = 0;
                                return;
                            } else if (!DAT_ViewportRenderState::instance.viewportState.cursorTile) {
                                DAT_TileMapState::instance.pendingUnitCommand = -1;
                                DAT_TileMapState::instance.cursorOverlayImageBase = 65;
                                DAT_TileMapState::instance.flagAnimationDivisor = 16;
                                DAT_TileMapState::instance.cursorOverlayGmID = DE::SHCDE::GM_FLOATS_NEW;
                                DAT_TileMapState::instance.DAT_SelectionIconType = 17;
                                cursorState = 4;
                            } else {
                                // at most two passes: the second moves the cursor to the campground, when a lord is
                                // selected, nothing can reach the cursor tile and that tile is a manor house
                                BOOLEnum secondPass = FALSE;
                                // a while loop: secondPass is set before the pass's last exit test (and read after the
                                // loop), which a for loop's increment would not do
                                while (true) {
                                    int const blocked
                                        = DAT_TileMapState::instance
                                              .LogicLayer[DAT_ViewportRenderState::instance.viewportState.cursorTile]
                                        & (L_KEEP_NON_MANOR_HOUSE | L_WALL_OR_GATEHOUSE);
                                    targetArea = DAT_TileMapState::instance.PathConnectionLayer
                                                     [DAT_ViewportRenderState::instance.viewportState.cursorTile];
                                    canReach = FALSE;
                                    canMove = TRUE;
                                    id = MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::selectionContainsCombatUnit,
                                        DAT_UnitsState::ptr)(1);
                                    if (id > 0) {
                                        attackRange = DAT_UnitsState::instance.units[id].tile;
                                        dword toArea = DAT_TileMapState::instance.PathConnectionLayer[attackRange];
                                        if ((DAT_TileMapState::instance.LogicLayer[attackRange] & L_MOAT)) {
                                            toArea = MACRO_CALL_MEMBER(
                                                Map::Navigation::PathFindingState_Func::canNavigateFunctionReturnsArea,
                                                DAT_PathFindingState::ptr)(DAT_UnitsState::instance.units[id].owner,
                                                targetArea, DAT_UnitsState::instance.units[id].x,
                                                DAT_UnitsState::instance.units[id].y);
                                        }
                                        attackRange = MACRO_CALL_MEMBER(
                                            Map::Units::UnitsState_Func::canAUnitClimb, DAT_UnitsState::ptr)();
                                        if (MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::
                                                                  calculateCanPlayerUnitsNavigateToAreaFromArea,
                                                DAT_PathFindingState::ptr)(
                                                DAT_GameSynchronyState::instance.currentPlayerSlotID, targetArea,
                                                toArea, attackRange)) {
                                            canReach = TRUE;
                                        }
                                    }
                                    if (MACRO_CALL_MEMBER(
                                            Map::Units::UnitsState_Func::isTowerTileOvercrowdedByCurrentPlayer,
                                            DAT_UnitsState::ptr)(
                                            DAT_ViewportRenderState::instance.viewportState.cursorTile)) {
                                        canReach = FALSE;
                                        canMove = FALSE;
                                    }
                                    if (!MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::selectionHasMovableNonSiegeUnit,
                                            DAT_UnitsState::ptr)()) {
                                        canReach = FALSE;
                                        canMove = FALSE;
                                    }
                                    if (MACRO_CALL_MEMBER(
                                            Map::Units::UnitsState_Func::selectionHasMixedAssaultAndInfantry,
                                            DAT_UnitsState::ptr)()) {
                                        int const mouseTileY
                                            = DAT_ViewportRenderState::instance
                                                  .tileTranslationMatrix_YComponent[DAT_ViewportRenderState::instance
                                                          .viewportState.mouseAtomRefFloorTile];
                                        int const mouseTileX
                                            = DAT_ViewportRenderState::instance.viewportState.mouseAtomRefFloorTile
                                            - DAT_ViewportRenderState::instance.translationMatrix[mouseTileY]
                                                  .addXgetTile;
                                        if (blocked
                                            || !MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::
                                                                      calculatePathKeepAndWallsGatesNotAllowed,
                                                DAT_PathFindingState::ptr)(DAT_UnitsState::instance.units[id].x,
                                                DAT_UnitsState::instance.units[id].y, mouseTileX, mouseTileY, 100000)) {
                                            canReach = FALSE;
                                        }
                                    }
                                    if (!MACRO_CALL_MEMBER(
                                            Map::Units::UnitsState_Func::getSelectedLordIDIfOwnedByCurrentPlayer,
                                            DAT_UnitsState::ptr)()
                                        || canReach || lordMayAct || secondPass)
                                        break;
                                    secondPass = TRUE;
                                    if ((DAT_TileMapState::instance.BuildingLayer[DAT_ViewportRenderState::instance
                                                 .viewportState.cursorTile]
                                            == 0)
                                        || (DAT_BuildingsState::instance
                                                .buildings[DAT_TileMapState::instance.BuildingLayer
                                                        [DAT_ViewportRenderState::instance.viewportState.cursorTile]]
                                                .buildingType
                                            != Map::Buildings::BT_MANORHOUSE))
                                        break;
                                    DAT_ViewportRenderState::instance.viewportState.cursorTile
                                        = DAT_GameState::instance
                                              .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                              .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                              .tileEntry;
                                    DAT_ViewportRenderState::instance.viewportState.mouseX
                                        = DAT_GameState::instance
                                              .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                              .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                              .xEntry;
                                    DAT_ViewportRenderState::instance.viewportState.mouseY
                                        = DAT_GameState::instance
                                              .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                              .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                              .yEntry;
                                }
                                if (MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::selectionContainsOnlyArabAssassins,
                                        DAT_UnitsState::ptr)()
                                    && MACRO_CALL_MEMBER(
                                        Map::Navigation::PathFindingState_Func::calculateCanReachUsingCachedAreaLogic,
                                        DAT_PathFindingState::ptr)(
                                        DAT_ViewportRenderState::instance.viewportState.cursorTile,
                                        DAT_UnitsState::instance.units[id].tile)) {
                                    canReach = TRUE;
                                }
                                if (canReach) {
                                    if (DAT_ViewportRenderState::instance.viewportState.field_0x6c == 1) {
                                        DAT_TileMapState::instance.pendingUnitCommand = -1;
                                        DAT_TileMapState::instance.cursorOverlayImageBase = 181;
                                        DAT_TileMapState::instance.cursorOverlayGmID = DE::SHCDE::GM_FLOATS_NEW;
                                        DAT_TileMapState::instance.flagAnimationDivisor = 16;
                                        // MoveTo-Icon under mouse
                                        DAT_TileMapState::instance.DAT_SelectionIconType = 1;
                                        cursorState = 4;
                                    } else {
                                        cursorState = 2;
                                    }
                                } else if (canMove
                                    && (DAT_TileMapState::instance.LogicLayer[DAT_UnitsState::instance.units[id].tile]
                                        & (L_KEEP_NON_MANOR_HOUSE | L_WALL_OR_GATEHOUSE))
                                    && MACRO_CALL_MEMBER(
                                        Map::Navigation::PathFindingState_Func::someBinaryAlgFunctionPathFinding,
                                        DAT_PathFindingState::ptr)(id)
                                    && MACRO_CALL_MEMBER(
                                        Map::Navigation::PathFindingState_Func::findCrossAreaBridgeTileToTarget,
                                        DAT_PathFindingState::ptr)(id,
                                        DAT_ViewportRenderState::instance.viewportState.mouseX,
                                        DAT_ViewportRenderState::instance.viewportState.mouseY)) {
                                    cursorState = 2;
                                    // a bridge path: the original skips the lord check
                                    goto handleMouseButtons;
                                } else {
                                    DAT_TileMapState::instance.pendingUnitCommand = -10;
                                    DAT_TileMapState::instance.cursorOverlayImageBase = 65;
                                    DAT_TileMapState::instance.flagAnimationDivisor = 16;
                                    DAT_TileMapState::instance.cursorOverlayGmID = DE::SHCDE::GM_FLOATS_NEW;
                                    // NoEntry-Icon under mouse
                                    DAT_TileMapState::instance.DAT_SelectionIconType = 17;
                                    cursorState = 4;
                                }
                                targetUnitID = MACRO_CALL_MEMBER(
                                    Map::Units::UnitsState_Func::getSelectedLordIDIfOwnedByCurrentPlayer,
                                    DAT_UnitsState::ptr)();
                                if (targetUnitID && canReach && !lordMayAct) {
                                    id = DAT_TileMapState::instance
                                             .BuildingLayer[DAT_ViewportRenderState::instance.viewportState.cursorTile];
                                    if (id != 0) {
                                        buildingType = DAT_BuildingsState::instance.buildings[id].buildingType;
                                        if (buildingType >= Map::Buildings::BT_MANORHOUSE) {
                                            if (buildingType < Map::Buildings::BT_KEEPFIVE + 1) {
                                                if (DAT_BuildingsState::instance.buildings[id].owner
                                                    == DAT_GameSynchronyState::instance.currentPlayerSlotID) {
                                                    lordMayAct = TRUE;
                                                }
                                            } else if (buildingType == Map::Buildings::BT_CAMPGROUND && secondPass
                                                && DAT_BuildingsState::instance.buildings[id].owner
                                                    == DAT_GameSynchronyState::instance.currentPlayerSlotID) {
                                                lordMayAct = TRUE;
                                                // the lord sent to his own campground: no lord check, the command at
                                                // once
                                                if (DAT_MouseState::instance.leftClickStart)
                                                    goto issueCommand;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    } else if (DAT_UnitsState::instance.unitControlsRelated == 20) {
                        targetUnitID = MACRO_CALL_MEMBER(
                            Map::Units::UnitsState_Func::getSelectedEngineerCarryingResource, DAT_UnitsState::ptr)();
                        DAT_TileMapState::instance.pendingUnitCommand = 0;
                        DAT_TileMapState::instance.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                        DAT_TileMapState::instance.cursorOverlayImageBase = 32;
                        DAT_TileMapState::instance.uiSelectedUnitIDUnk = 0;
                        DAT_TileMapState::instance.DAT_SomeUNitUIDUIRelated = 0;
                        cursorState = -1;
                        MACRO_CALL_MEMBER(
                            Map::Navigation::DirectionAlgorithmState_Func::calculatePreferredRelativeOrientation,
                            DAT_DirectionAlgorithmState::ptr)(DAT_UnitsState::instance.units[targetUnitID].x,
                            DAT_UnitsState::instance.units[targetUnitID].y,
                            DAT_ViewportRenderState::instance.viewportState.mouseX,
                            DAT_ViewportRenderState::instance.viewportState.mouseY);
                        if (DAT_DirectionAlgorithmState::instance.orientation == 15
                            || (!DAT_ViewportRenderState::instance.viewportState.mouseX
                                && (!DAT_ViewportRenderState::instance.viewportState.mouseY))) {
                            DAT_TileMapState::instance.pendingUnitCommand = -1;
                            DAT_TileMapState::instance.cursorOverlayImageBase = 65;
                            DAT_TileMapState::instance.flagAnimationDivisor = 16;
                            DAT_TileMapState::instance.cursorOverlayGmID = DE::SHCDE::GM_FLOATS_NEW;
                            cursorState = 4;
                        } else {
                            int const direction = (int)((DAT_DirectionAlgorithmState::instance.orientation
                                                            - DAT_TileMapState::instance.mapOrientation)
                                                      + 12)
                                % 8;
                            DAT_UnitsState::instance.units[targetUnitID].field_0x6e = (short)direction + 1;
                        }
                    } else if (DAT_UnitsState::instance.unitControlsRelated != 5) {
                        if (DAT_UnitsState::instance.unitControlsRelated == 22) {
                            DAT_TileMapState::instance.pendingUnitCommand = -1;
                            DAT_TileMapState::instance.cursorOverlayImageBase = 65;
                            DAT_TileMapState::instance.flagAnimationDivisor = 16;
                            DAT_TileMapState::instance.cursorOverlayGmID = DE::SHCDE::GM_FLOATS_NEW;
                            DAT_TileMapState::instance.DAT_SelectionIconType = 17;
                            cursorState = 4;
                            id = MACRO_CALL_MEMBER(
                                Map::Units::UnitsState_Func::selectionContainsCombatUnit, DAT_UnitsState::ptr)(1);
                            switch (DAT_UnitsState::instance.units[id].unitType) {
                            case Map::Units::UT_E_ARCHER:
                            case Map::Units::UT_E_XBOW:
                            case Map::Units::UT_A_ARCHER:
                            case Map::Units::UT_A_HARCHER:
                            case Map::Units::UT_S_FBALLISTA:
                                attackRange = 2916;
                                break;
                            default:
                                attackRange = 0;
                                break;
                            case Map::Units::UT_S_CATAPULT:
                                attackRange = 5625;
                                break;
                            case Map::Units::UT_S_TREBUCHET:
                            case Map::Units::UT_S_BALLISTA:
                                attackRange = 7225;
                                break;
                            case Map::Units::UT_S_MANGONEL:
                                attackRange = 4900;
                                break;
                            case Map::Units::UT_A_SLINGER:
                                attackRange = 484;
                                break;
                            case Map::Units::UT_A_FIRETHROWER:
                                attackRange = 121;
                            }
                            dy = DAT_ViewportRenderState::instance.viewportState.mouseX
                                - DAT_UnitsState::instance.units[id].x;
                            id = DAT_ViewportRenderState::instance.viewportState.mouseY
                                - DAT_UnitsState::instance.units[id].y;
                        }
                        // unit control 22 out of range keeps the no-entry cursor
                        if (DAT_UnitsState::instance.unitControlsRelated != 22 || attackRange >= id * id + dy * dy) {
                            // the original has this block once; attack-ground in range jumps here
                        groundAttackCursor:
                            DAT_TileMapState::instance.pendingUnitCommand = 0;
                            DAT_TileMapState::instance.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                            DAT_TileMapState::instance.cursorOverlayImageBase = 32;
                            DAT_TileMapState::instance.DAT_SelectionIconType = 9;
                            DAT_TileMapState::instance.uiSelectedUnitIDUnk = 0;
                            DAT_TileMapState::instance.DAT_SomeUNitUIDUIRelated = 0;
                            cursorState = 2;
                        }
                    } else {
                        attackGround = TRUE;
                        combatUnitID = MACRO_CALL_MEMBER(
                            Map::Units::UnitsState_Func::selectionContainsCombatUnit, DAT_UnitsState::ptr)(1);
                        id = DAT_ViewportRenderState::instance.viewportState.mouseRayBuildingID;
                        if (!DAT_ViewportRenderState::instance.viewportState.mouseRayBuildingID) {
                            if (DAT_ViewportRenderState::instance.viewportState.mouseAtomRefFloorTile
                                && (DAT_TileMapState::instance.LogicLayer[DAT_ViewportRenderState::instance
                                            .viewportState.mouseAtomRefFloorTile]
                                    & (L_KEEP_NON_MANOR_HOUSE | L_CRENEL | L_WALL_OR_GATEHOUSE))
                                && (check
                                    = MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::selectionContainsEngineersOnly,
                                        DAT_UnitsState::ptr)(),
                                    !check
                                        && (!(DAT_TileMapState::instance.LogicLayer[DAT_ViewportRenderState::instance
                                                      .viewportState.mouseAtomRefFloorTile]
                                            & L_STOCKPILEUnk)))) {
                                // the original has this block once; the unit attack checks above jump here for a wall
                            wallAttackRange:
                                unitType = DAT_UnitsState::instance.units[combatUnitID].unitType;
                                switch (unitType) {
                                case Map::Units::UT_E_ARCHER:
                                case Map::Units::UT_E_XBOW:
                                case Map::Units::UT_A_ARCHER:
                                case Map::Units::UT_A_SLINGER:
                                case Map::Units::UT_A_HARCHER:
                                    id = -1;
                                    // unit control 5 goes on to the default's test
                                    if (DAT_UnitsState::instance.unitControlsRelated != 5)
                                        break;
                                default:
                                    if (DAT_GameSynchronyState::instance.currentGameMode == Game::GM_SOLITARY
                                        || !DAT_GameState::instance.mapAndTime.skirmishStrongWalls
                                        || unitType == Map::Units::UT_S_BATTERINGRAM) {
                                        id = 100000000;
                                        attackRange = MACRO_CALL_MEMBER(
                                            Map::Buildings::BuildingsState_Func::canUnitReachAdjacentTile,
                                            DAT_BuildingsState::ptr)(
                                            DAT_ViewportRenderState::instance.viewportState.mouseAtomRefFloorTile,
                                            combatUnitID);
                                        if (!attackRange) {
                                            id = MACRO_CALL_MEMBER(
                                                Map::Units::UnitsState_Func::selectionHasNoRangedUnits,
                                                DAT_UnitsState::ptr)();
                                            id = (-(uint)(id) & 0xfffff49b) + 2916;
                                        }
                                    } else {
                                        id = -1;
                                        siegeUnitSelectedUnk = TRUE;
                                    }
                                    break;
                                case Map::Units::UT_S_CATAPULT:
                                    id = 5625;
                                    break;
                                case Map::Units::UT_S_TREBUCHET:
                                    id = 7225;
                                    break;
                                case Map::Units::UT_S_MANGONEL:
                                    id = 4900;
                                    break;
                                case Map::Units::UT_S_TOWER:
                                    id = 100000000;
                                    attackRange = MACRO_CALL_MEMBER(
                                        Map::Buildings::BuildingsState_Func::canUnitReachAdjacentTile,
                                        DAT_BuildingsState::ptr)(
                                        DAT_ViewportRenderState::instance.viewportState.mouseAtomRefFloorTile,
                                        combatUnitID);
                                    if (!attackRange) {
                                        id = MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::selectionHasNoRangedUnits,
                                            DAT_UnitsState::ptr)();
                                        id = (-(uint)(id) & 0xfffff49b) + 2916;
                                    }
                                    break;
                                case Map::Units::UT_S_BALLISTA:
                                case Map::Units::UT_A_FIRETHROWER:
                                case Map::Units::UT_S_FBALLISTA:
                                    id = -1;
                                }
                                if (DAT_GameState::instance.mapAndTime.skirmishNoRushTicks
                                    && DAT_GameSynchronyState::instance.currentGameMode
                                        != Game::GM_SKIRMISH_SINGLE_PLAYER
                                    && DAT_GameSynchronyState::instance.currentGameMode != Game::GM_SOLITARY) {
                                    id = -1;
                                }
                                dy = (DAT_ViewportRenderState::instance.viewportState.mouseAtomRefFloorTile
                                         - DAT_ViewportRenderState::instance
                                             .translationMatrix[DAT_ViewportRenderState::instance
                                                     .tileTranslationMatrix_YComponent[DAT_ViewportRenderState::instance
                                                             .viewportState.mouseAtomRefFloorTile]]
                                             .addXgetTile)
                                    - DAT_UnitsState::instance.units[combatUnitID].x;
                                attackRange = DAT_ViewportRenderState::instance
                                                  .tileTranslationMatrix_YComponent[DAT_ViewportRenderState::instance
                                                          .viewportState.mouseAtomRefFloorTile]
                                    - DAT_UnitsState::instance.units[combatUnitID].y;
                                if (attackRange * attackRange + dy * dy <= id) {
                                    lordMayAct = TRUE;
                                    DAT_TileMapState::instance.pendingUnitCommand = 6;
                                    DAT_TileMapState::instance.cursorOverlayImageBase = 32;
                                    DAT_TileMapState::instance.DAT_SelectionIconType = 9;
                                    cursorState = 2;
                                    DAT_TileMapState::instance.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                                    // in range: the original leaves the checks here, whichever branch jumped in
                                    goto checkLordCursor;
                                }
                                // out of range, entered from the unit attack checks: back to the move-to-tile block
                                if (!attackGround)
                                    goto moveToTile;
                            }
                        } else {
                            targetUnitID = MACRO_CALL_MEMBER(
                                Map::Units::UnitsState_Func::getFirstSelectedSiegeEngineID, DAT_UnitsState::ptr)();
                            BOOLEnum attackable = TRUE;
                            if (!targetUnitID) {
                                check = MACRO_CALL_MEMBER(
                                    Map::Buildings::BuildingsState_Func::getBuildingHasHealthProperty,
                                    DAT_BuildingsState::ptr)(id, DAT_UnitsState::instance.units[combatUnitID].tile);
                                // fixme: the original asks getBuildingHasHealthProperty a second time
                                if (!check
                                    && (!MACRO_CALL_MEMBER(
                                            Map::Buildings::BuildingsState_Func::getBuildingHasHealthProperty,
                                            DAT_BuildingsState::ptr)(
                                            id, DAT_UnitsState::instance.units[combatUnitID].tile)
                                        || (!MACRO_CALL_MEMBER(
                                            Map::Units::UnitsState_Func::selectionHasMixedAssaultAndInfantry,
                                            DAT_UnitsState::ptr)()))) {
                                    // not attackable: on to the ground range check below
                                    attackable = FALSE;
                                }
                            }
                            if (attackable
                                && DAT_BuildingsState::instance.buildings[id].buildingType
                                    != Map::Buildings::BT_KILLINGPIT
                                && (!MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::selectionHasShieldOrSiegeTower,
                                        DAT_UnitsState::ptr)()
                                    && (!MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::selectionContainsEngineersOnly,
                                        DAT_UnitsState::ptr)()))) {
                                // the original has the building range check once, in the unit attack checks above
                                goto buildingAttackRange;
                            }
                        }
                    groundAttackRange:
                        switch (DAT_UnitsState::instance.units[combatUnitID].unitType) {
                        case Map::Units::UT_E_ARCHER:
                        case Map::Units::UT_E_XBOW:
                        case Map::Units::UT_A_ARCHER:
                        case Map::Units::UT_A_HARCHER:
                        case Map::Units::UT_S_FBALLISTA:
                            attackRange2 = 2916;
                            break;
                        default:
                            attackRange2 = 0;
                            break;
                        case Map::Units::UT_S_CATAPULT:
                            attackRange2 = 5625;
                            break;
                        case Map::Units::UT_S_TREBUCHET:
                        case Map::Units::UT_S_BALLISTA:
                            attackRange2 = 7225;
                            break;
                        case Map::Units::UT_S_MANGONEL:
                            attackRange2 = 4900;
                            break;
                        case Map::Units::UT_A_SLINGER:
                            attackRange2 = 484;
                            break;
                        case Map::Units::UT_A_FIRETHROWER:
                            attackRange2 = 121;
                        }
                        attackRange = DAT_ViewportRenderState::instance.viewportState.mouseX
                            - DAT_UnitsState::instance.units[combatUnitID].x;
                        id = DAT_ViewportRenderState::instance.viewportState.mouseY
                            - DAT_UnitsState::instance.units[combatUnitID].y;
                        if (id * id + attackRange * attackRange <= attackRange2)
                            goto groundAttackCursor;
                        DAT_TileMapState::instance.pendingUnitCommand = -1;
                        DAT_TileMapState::instance.cursorOverlayImageBase = 65;
                        DAT_TileMapState::instance.flagAnimationDivisor = 16;
                        DAT_TileMapState::instance.cursorOverlayGmID = DE::SHCDE::GM_FLOATS_NEW;
                        DAT_TileMapState::instance.DAT_SelectionIconType = 17;
                        cursorState = 4;
                    }
                    // every cursor check ends here; the exits from inside loops and switches above jump
                checkLordCursor:
                    targetUnitID = MACRO_CALL_MEMBER(
                        Map::Units::UnitsState_Func::getSelectedLordIDIfOwnedByCurrentPlayer, DAT_UnitsState::ptr)();
                    if ((targetUnitID) && (!lordMayAct)) {
                        DAT_TileMapState::instance.pendingUnitCommand = -1;
                        DAT_TileMapState::instance.cursorOverlayImageBase = 65;
                        DAT_TileMapState::instance.flagAnimationDivisor = 16;
                        DAT_TileMapState::instance.cursorOverlayGmID = DE::SHCDE::GM_FLOATS_NEW;
                        DAT_TileMapState::instance.DAT_SelectionIconType = 17;
                        cursorState = 4;
                    }
                handleMouseButtons:
                    if (DAT_MouseState::instance.leftClickStart) {
                        DAT_00b98424::instance = 1;
                        if (((!cursorState)
                                || (((cursorState == 2 && (!DAT_TileMapState::instance.cursorOverlayImageBase))
                                    && (DAT_UnitsState::instance.unitControlsRelated != 5))))
                            && DAT_TileMapState::instance.pendingUnitCommand != 3
                            && DAT_TileMapState::instance.pendingUnitCommand != 4) {
                            MACRO_CALL_MEMBER(Input::MouseState_Func::beginPointSelectionBox, DAT_MouseState::ptr)();
                            targetUnitID = MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::getUnitInHitBox,
                                DAT_UnitsState::ptr)(Map::Units::Selection::UHBF_OWN_SELECTABLE);
                            if (targetUnitID) {
                                MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::selectFirstUnitInDragBoxAnyPlayer,
                                    DAT_UnitsState::ptr)();
                                MACRO_CALL_MEMBER(
                                    Map::Units::UnitsState_Func::deselectAllUnitsOneByOne, DAT_UnitsState::ptr)();
                                MACRO_CALL_MEMBER(
                                    Map::Units::UnitsState_Func::queueEscapeCommand, DAT_UnitsState::ptr)();
                                MACRO_CALL_MEMBER(
                                    Input::MouseState_Func::beginPointSelectionBox, DAT_MouseState::ptr)();
                                MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::selectFirstUnitInDragBoxAnyPlayer,
                                    DAT_UnitsState::ptr)();
                                DAT_UnitsState::instance.someSelectedUnitID = -1;
                                if (DAT_UnitsState::instance.totalUnitsInSelection > 0) {
                                    DAT_UnitsState::instance.someSelectedUnitID = 0;
                                }
                                DAT_MouseState::instance.selectionBoxState = 1;
                                MACRO_CALL_MEMBER(
                                    Input::MouseState_Func::extendSelectionBoxToMouse, DAT_MouseState::ptr)();
                                DAT_UnitsState::instance.pendingUnitControlMode = 1;
                                DAT_UnitsState::instance.unitControlsRelated = 1;
                                DAT_TileMapState::instance.pendingUnitCommand = 0;
                                DAT_TileMapState::instance.cursorOverlayImageBase = 0;
                                DAT_TileMapState::instance.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                                DAT_TileMapState::instance.shiftRelated0or3 = 0;
                            }
                        }
                        DAT_TileMapState::instance.field_0x554a00
                            = DAT_ViewportRenderState::instance.viewportState.mouseX;
                        DAT_TileMapState::instance.instructionTargetX
                            = DAT_ViewportRenderState::instance.viewportState.mouseX;
                        DAT_TileMapState::instance.field_0x554a04
                            = DAT_ViewportRenderState::instance.viewportState.mouseY;
                        DAT_TileMapState::instance.instructionTargetY
                            = DAT_ViewportRenderState::instance.viewportState.mouseY;
                    } else if ((DAT_MouseState::instance.leftClickState) && (DAT_00b98424::instance)) {
                        MACRO_CALL_MEMBER(
                            Map::Units::UnitsState_Func::getUnitTypeOfFirstSelectedUnit, DAT_UnitsState::ptr)();
                        if (DAT_MouseState::instance.selectionBoxMode) {
                            MACRO_CALL_MEMBER(Input::MouseState_Func::extendSelectionBoxToMouse, DAT_MouseState::ptr)();
                            if (DAT_MouseState::instance.selectionBoxState != 0) {
                                if (!DAT_ModifierKeyState::instance.shift) {
                                    MACRO_CALL_MEMBER(
                                        Map::Units::UnitsState_Func::deselectAllUnitsOneByOne, DAT_UnitsState::ptr)();
                                    MACRO_CALL_MEMBER(
                                        Map::Units::UnitsState_Func::queueEscapeCommand, DAT_UnitsState::ptr)();
                                }
                                // a conditional, as the match needs (an if / else reads lower)
                                DAT_TileMapState::instance.shiftRelated0or3
                                    = DAT_ModifierKeyState::instance.shift ? 3 : 0;
                                DAT_UnitsState::instance.pendingUnitControlMode = 1;
                                DAT_UnitsState::instance.unitControlsRelated = 1;
                                DAT_TileMapState::instance.pendingUnitCommand = 0;
                                DAT_TileMapState::instance.cursorOverlayImageBase = 0;
                                DAT_TileMapState::instance.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                                DAT_GameCore::instance.menuSwitchDelay = -1;
                                if (DAT_UnitsState::instance.totalUnitsInSelection <= 0
                                    || DAT_MouseState::instance.leftClickStartMoment == -1
                                    || (int)(now - DAT_MouseState::instance.leftClickStartMoment) > 200) {
                                    if (DAT_TileMapState::instance.shiftRelated0or3 != 3) {
                                        MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::applyDragBoxSelectionByPriority,
                                            DAT_UnitsState::ptr)();
                                    } else {
                                        MACRO_CALL_MEMBER(
                                            Map::Units::UnitsState_Func::selectUnitsInDragBoxForCurrentPlayer,
                                            DAT_UnitsState::ptr)();
                                    }
                                }
                            }
                        }
                    } else if (DAT_MouseState::instance.draggingStopped) {
                        clickStarted = DAT_00b98424::instance;
                        DAT_00b98424::instance = 0;
                        if (clickStarted) {
                            targetUnitID = MACRO_CALL_MEMBER(
                                Map::Units::UnitsState_Func::getSelectedLordIDIfOwnedByCurrentPlayer,
                                DAT_UnitsState::ptr)();
                            if ((targetUnitID) && (!lordMayAct)) {
                                MACRO_CALL_MEMBER(Input::MouseState_Func::resetMouseCursorState, DAT_MouseState::ptr)();
                            } else {
                            issueCommand:
                                BOOLEnum setRallying = FALSE;
                                MACRO_CALL_MEMBER(Input::MouseState_Func::resetMouseCursorState, DAT_MouseState::ptr)();
                                switch (DAT_UnitsState::instance.unitControlsRelated) {
                                case 1:
                                    if (DAT_TileMapState::instance.pendingUnitCommand == -10) {
                                        if (siegeUnitSelectedUnk) {
                                            MACRO_CALL_MEMBER(
                                                UI::BottomLeftTextDisplayState_Func::setBottomLeftTextDisplayText,
                                                DAT_BottomLeftTextDisplayState::ptr)(
                                                1, DE::SHCDE::TEXT_MISC2, 0, 0, 105, 2000);
                                            break;
                                        }
                                    } else {
                                        if (DAT_TileMapState::instance.pendingUnitCommand == 11) {
                                            DAT_UnitsState::instance.unitControlsRelated
                                                = DAT_UnitsState::instance.pendingUnitControlMode;
                                            // the original has this command once, for both unit controls
                                            goto engineerTileCommand;
                                        }
                                        if (DAT_TileMapState::instance.pendingUnitCommand == 10) {
                                            if ((DAT_TileMapState::instance.uiSelectedUnitIDUnk)
                                                && (DAT_TileMapState::instance.DAT_SomeUNitUIDUIRelated
                                                    == DAT_UnitsState::instance
                                                        .units[DAT_TileMapState::instance.uiSelectedUnitIDUnk]
                                                        .uid)) {
                                                MACRO_CALL_MEMBER(
                                                    Map::Units::UnitsState_Func::queueDisbandAndAttackCommand5Params,
                                                    DAT_UnitsState::ptr)(DAT_TribesState::instance.DAT_CurrentTribeID,
                                                    Map::Units::UIT_UNIT_ATTACK_UNIT,
                                                    DAT_TileMapState::instance.uiSelectedUnitIDUnk,
                                                    DAT_TileMapState::instance.DAT_SomeUNitUIDUIRelated, 0);
                                                MACRO_CALL_MEMBER(
                                                    Map::Units::TribesState_Func::playUnitCombatSpeechForTarget,
                                                    DAT_TribesState::ptr)(DAT_TribesState::instance.DAT_CurrentTribeID,
                                                    DAT_TileMapState::instance.uiSelectedUnitIDUnk);
                                            }
                                            DAT_TileMapState::instance.cursorOverlayImageBase = 0;
                                            DAT_TileMapState::instance.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                                            break;
                                        }
                                        if (DAT_TileMapState::instance.pendingUnitCommand == 12) {
                                            MACRO_CALL_MEMBER(
                                                Map::Units::UnitsState_Func::queueDisbandAndAttackCommand4Params,
                                                DAT_UnitsState::ptr)(DAT_TribesState::instance.DAT_CurrentTribeID,
                                                Map::Units::UIT_LIGHT_PITCH,
                                                DAT_ViewportRenderState::instance.viewportState.somePitchDitchID,
                                                DAT_TileMapState::instance
                                                    .pitchDitches[DAT_ViewportRenderState::instance.viewportState
                                                            .somePitchDitchID]
                                                    .uid);
                                            MACRO_CALL_MEMBER(Map::Units::TribesState_Func::playArcherCommandSpeech,
                                                DAT_TribesState::ptr)(DAT_TribesState::instance.DAT_CurrentTribeID);
                                            break;
                                        }
                                        if (DAT_TileMapState::instance.pendingUnitCommand == 1) {
                                            commandType = Map::Units::UIT_ATTACK_BUILDING;
                                            // the original has this command once, for both unit controls
                                            goto buildingCommand;
                                        }
                                        if (DAT_TileMapState::instance.pendingUnitCommand == 2) {
                                            int const buildingID
                                                = DAT_ViewportRenderState::instance.viewportState.mouseRayBuildingID;
                                            MACRO_CALL_MEMBER(
                                                Map::Units::UnitsState_Func::queueDisbandAndAttackCommand4Params,
                                                DAT_UnitsState::ptr)(DAT_TribesState::instance.DAT_CurrentTribeID,
                                                Map::Units::UIT_CONSTRUCT_SIEGE_EQUIPMENTOIL_DUTYENGINEERRELATED,
                                                buildingID, DAT_BuildingsState::instance.buildings[buildingID].uid);
                                            if ((DAT_BuildingsState::instance.buildings[buildingID].buildingType
                                                    != Map::Buildings::BT_OILSMELTER)
                                                || (MACRO_CALL_MEMBER(
                                                        Map::Units::UnitsState_Func::returnFirstSelectedEngineer,
                                                        DAT_UnitsState::ptr)()
                                                    == 0))
                                                break;
                                            if (DAT_BuildingsState::instance.buildings[buildingID].currentEmployeeCount
                                                == 0) {
                                                MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playUnitSpeechEffect,
                                                    DAT_SFXState::ptr)(28);
                                            } else {
                                                MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playUnitSpeechEffect,
                                                    DAT_SFXState::ptr)(29);
                                            }
                                        } else if (DAT_TileMapState::instance.pendingUnitCommand == 3) {
                                            MACRO_CALL_MEMBER(
                                                Map::Units::UnitsState_Func::queueDisbandAndAttackCommand4Params,
                                                DAT_UnitsState::ptr)(DAT_TribesState::instance.DAT_CurrentTribeID,
                                                Map::Units::UIT_MAN_SIEGE_EQUIPMENT,
                                                DAT_TileMapState::instance.instructionTargetUnitID,
                                                DAT_UnitsState::instance
                                                    .units[DAT_TileMapState::instance.instructionTargetUnitID]
                                                    .uid);
                                            MACRO_CALL_MEMBER(
                                                Audio::SFX::SFXState_Func::playUnitSpeechEffect, DAT_SFXState::ptr)(20);
                                        } else if (DAT_TileMapState::instance.pendingUnitCommand == 4) {
                                            MACRO_CALL_MEMBER(
                                                Map::Units::UnitsState_Func::queueDisbandAndAttackCommand5Params,
                                                DAT_UnitsState::ptr)(DAT_TribesState::instance.DAT_CurrentTribeID,
                                                Map::Units::UIT_EXIT_SIEGE_EQUIPMENT,
                                                DAT_TileMapState::instance.instructionTargetUnitID,
                                                DAT_UnitsState::instance
                                                    .units[DAT_TileMapState::instance.instructionTargetUnitID]
                                                    .uid,
                                                0);
                                            MACRO_CALL_MEMBER(
                                                Audio::SFX::SFXState_Func::playUnitSpeechEffect, DAT_SFXState::ptr)(22);
                                        } else {
                                            if (DAT_TileMapState::instance.pendingUnitCommand == 5) {
                                                MACRO_CALL_MEMBER(
                                                    Map::Units::UnitsState_Func::queueDisbandAndAttackCommand3Params,
                                                    DAT_UnitsState::ptr)(DAT_TribesState::instance.DAT_CurrentTribeID,
                                                    Map::Units::UIT_SET_LADDER,
                                                    DAT_ViewportRenderState::instance.viewportState
                                                        .mouseAtomRefFloorTile);
                                                MACRO_CALL_MEMBER(Map::Units::TribesState_Func::playWorkCommandSpeech,
                                                    DAT_TribesState::ptr)(DAT_TribesState::instance.DAT_CurrentTribeID);
                                                break;
                                            }
                                            if (DAT_TileMapState::instance.pendingUnitCommand == 6) {
                                                commandType = Map::Units::UIT_ATTACK_WALL;
                                                // the original has this command once, for both pending commands
                                                goto tileCommand;
                                            }
                                            if ((DAT_ViewportRenderState::instance.viewportState.field_0x38)
                                                && (MACRO_CALL_MEMBER(
                                                    Map::Units::UnitsState_Func::selectionHasFootSoldiers,
                                                    DAT_UnitsState::ptr)())) {
                                                MACRO_CALL_MEMBER(
                                                    Map::Units::UnitsState_Func::queueDisbandAndAttackCommand5Params,
                                                    DAT_UnitsState::ptr)(DAT_TribesState::instance.DAT_CurrentTribeID,
                                                    Map::Units::UIT_FILL_MOAT,
                                                    DAT_ViewportRenderState::instance.viewportState.mouseX,
                                                    DAT_ViewportRenderState::instance.viewportState.mouseY, 1000);
                                                MACRO_CALL_MEMBER(Map::Units::TribesState_Func::playUnitSelectSpeech,
                                                    DAT_TribesState::ptr)(DAT_TribesState::instance.DAT_CurrentTribeID);
                                                break;
                                            }
                                            if ((DAT_ViewportRenderState::instance.viewportState.field_0x40)
                                                && (MACRO_CALL_MEMBER(
                                                    Map::Units::UnitsState_Func::selectionHasFootSoldiers,
                                                    DAT_UnitsState::ptr)())) {
                                                MACRO_CALL_MEMBER(
                                                    Map::Units::UnitsState_Func::queueDisbandAndAttackCommand5Params,
                                                    DAT_UnitsState::ptr)(DAT_TribesState::instance.DAT_CurrentTribeID,
                                                    Map::Units::UIT_DIG_MOAT,
                                                    DAT_ViewportRenderState::instance.viewportState.mouseX,
                                                    DAT_ViewportRenderState::instance.viewportState.mouseY, 1000);
                                                MACRO_CALL_MEMBER(Map::Units::TribesState_Func::playUnitSelectSpeech,
                                                    DAT_TribesState::ptr)(DAT_TribesState::instance.DAT_CurrentTribeID);
                                                break;
                                            }
                                            if (DAT_ModifierKeyState::instance.shift) {
                                                // rallying with the shift key
                                                if (DAT_TribesState::instance.patrolButtonPressed) {
                                                    setRallying = TRUE;
                                                    if (DAT_TribesState::instance.rallyCount < 10) {
                                                        if (DAT_TribesState::instance.rallyCount == 1) {
                                                            MACRO_CALL_MEMBER(
                                                                Map::Units::UnitsState_Func::giveMoveCommand,
                                                                DAT_UnitsState::ptr)(
                                                                DAT_TribesState::instance.DAT_CurrentTribeID,
                                                                DAT_ViewportRenderState::instance.viewportState.mouseX,
                                                                DAT_ViewportRenderState::instance.viewportState.mouseY,
                                                                DAT_TribesState::instance.patrolButtonPressed, 1);
                                                            ++DAT_TribesState::instance.rallyCount;
                                                            break;
                                                        }
                                                    } else {
                                                        DAT_TribesState::instance.rallyCount = 9;
                                                    }
                                                } else {
                                                    if (DAT_TribesState::instance.rallyCount > 9) {
                                                        DAT_TribesState::instance.rallyCount = 9;
                                                    } else if (DAT_TribesState::instance.rallyCount == 1) {
                                                        MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::giveMoveCommand,
                                                            DAT_UnitsState::ptr)(
                                                            DAT_TribesState::instance.DAT_CurrentTribeID,
                                                            DAT_ViewportRenderState::instance.viewportState.mouseX,
                                                            DAT_ViewportRenderState::instance.viewportState.mouseY, -1,
                                                            1);
                                                        ++DAT_TribesState::instance.rallyCount;
                                                        break;
                                                    }
                                                }
                                                MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::extendRallyPoint,
                                                    DAT_UnitsState::ptr)(DAT_TribesState::instance.DAT_CurrentTribeID,
                                                    DAT_ViewportRenderState::instance.viewportState.mouseX,
                                                    DAT_ViewportRenderState::instance.viewportState.mouseY,
                                                    DAT_TribesState::instance.rallyCount);
                                                ++DAT_TribesState::instance.rallyCount;
                                                break;
                                            }
                                            now = timeGetTime();
                                            int moveFlags = 1;
                                            if (DAT_00b98420::instance
                                                    == DAT_ViewportRenderState::instance.viewportState.mouseX
                                                && DAT_00b9841c::instance
                                                    == DAT_ViewportRenderState::instance.viewportState.mouseY
                                                && (int)(now - TIME_PreviousClick::instance) < 500) {
                                                moveFlags = 129;
                                            }
                                            DAT_00b98420::instance
                                                = DAT_ViewportRenderState::instance.viewportState.mouseX;
                                            DAT_00b9841c::instance
                                                = DAT_ViewportRenderState::instance.viewportState.mouseY;
                                            TIME_PreviousClick::instance = now;
                                            MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::giveMoveCommand,
                                                DAT_UnitsState::ptr)(DAT_TribesState::instance.DAT_CurrentTribeID,
                                                DAT_ViewportRenderState::instance.viewportState.mouseX,
                                                DAT_ViewportRenderState::instance.viewportState.mouseY,
                                                DAT_TribesState::instance.patrolButtonPressed, moveFlags);
                                            DAT_TribesState::instance.rallyCount = 2;
                                            break;
                                        }
                                    }
                                    break;
                                case 4:
                                    if (DAT_TileMapState::instance.uiSelectedUnitIDUnk) {
                                        MACRO_CALL_MEMBER(
                                            Map::Units::UnitsState_Func::queueDisbandAndAttackCommand5Params,
                                            DAT_UnitsState::ptr)(DAT_TribesState::instance.DAT_CurrentTribeID,
                                            Map::Units::UIT_UNIT_ATTACK_UNIT,
                                            DAT_TileMapState::instance.uiSelectedUnitIDUnk,
                                            DAT_TileMapState::instance.DAT_SomeUNitUIDUIRelated, 0);
                                        MACRO_CALL_MEMBER(Map::Units::TribesState_Func::playUnitCombatSpeechForTarget,
                                            DAT_TribesState::ptr)(DAT_TribesState::instance.DAT_CurrentTribeID,
                                            DAT_TileMapState::instance.uiSelectedUnitIDUnk);
                                    }
                                    DAT_UnitsState::instance.pendingUnitControlMode = 1;
                                    DAT_UnitsState::instance.unitControlsRelated = 1;
                                    DAT_TileMapState::instance.cursorOverlayImageBase = 0;
                                    DAT_TileMapState::instance.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                                    break;
                                case 5:
                                    if (cursorState == 2) {
                                        if (DAT_TileMapState::instance.pendingUnitCommand == 6) {
                                            commandType = (Map::Units::UnitInstructionType)35;
                                        tileCommand:
                                            MACRO_CALL_MEMBER(Map::Units::TribesState_Func::playUnitMoveSpeech,
                                                DAT_TribesState::ptr)(DAT_TribesState::instance.DAT_CurrentTribeID);
                                            MACRO_CALL_MEMBER(
                                                Map::Units::UnitsState_Func::queueDisbandAndAttackCommand3Params,
                                                DAT_UnitsState::ptr)(DAT_TribesState::instance.DAT_CurrentTribeID,
                                                commandType,
                                                DAT_ViewportRenderState::instance.viewportState.mouseAtomRefFloorTile);
                                            break;
                                        }
                                        if (DAT_TileMapState::instance.pendingUnitCommand == 1) {
                                            commandType = (Map::Units::UnitInstructionType)36;
                                        buildingCommand:
                                            {
                                                int const buildingID = DAT_ViewportRenderState::instance.viewportState
                                                                           .mouseRayBuildingID;
                                                MACRO_CALL_MEMBER(
                                                    Map::Units::UnitsState_Func::queueDisbandAndAttackCommand4Params,
                                                    DAT_UnitsState::ptr)(DAT_TribesState::instance.DAT_CurrentTribeID,
                                                    commandType, buildingID,
                                                    DAT_BuildingsState::instance.buildings[buildingID].uid);
                                                if (buildingID
                                                    && DAT_BuildingsState::instance.buildings[buildingID].buildingType
                                                        == Map::Buildings::BT_PITCHDITCH) {
                                                    MACRO_CALL_MEMBER(
                                                        Map::Units::TribesState_Func::playArcherCommandSpeech,
                                                        DAT_TribesState::ptr)(
                                                        DAT_TribesState::instance.DAT_CurrentTribeID);
                                                } else {
                                                    MACRO_CALL_MEMBER(
                                                        Map::Units::TribesState_Func::playAttackCommandFeedback,
                                                        DAT_TribesState::ptr)(
                                                        DAT_TribesState::instance.DAT_CurrentTribeID);
                                                }
                                                break;
                                            }
                                        }
                                        DAT_UnitsState::instance.unitControlsRelated
                                            = DAT_UnitsState::instance.pendingUnitControlMode;
                                        MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::giveMoveCommand,
                                            DAT_UnitsState::ptr)(DAT_TribesState::instance.DAT_CurrentTribeID,
                                            DAT_ViewportRenderState::instance.viewportState.mouseX,
                                            DAT_ViewportRenderState::instance.viewportState.mouseY, 0, 0);
                                        MACRO_CALL_MEMBER(
                                            Map::Units::UnitsState_Func::queueDisbandAndAttackCommand5Params,
                                            DAT_UnitsState::ptr)(DAT_TribesState::instance.DAT_CurrentTribeID,
                                            Map::Units::UIT_ATTACK_LAND, DAT_TileMapState::instance.instructionTargetX,
                                            DAT_TileMapState::instance.instructionTargetY,
                                            DAT_TileMapState::instance.field_0x554a08);
                                        DAT_UnitsState::instance.pendingUnitControlMode = 1;
                                        DAT_UnitsState::instance.unitControlsRelated = 1;
                                        DAT_TileMapState::instance.cursorOverlayImageBase = 0;
                                        DAT_TileMapState::instance.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                                        MACRO_CALL_MEMBER(Map::Units::TribesState_Func::playUnitMoveSpeech,
                                            DAT_TribesState::ptr)(DAT_TribesState::instance.DAT_CurrentTribeID);
                                        break;
                                    }
                                    break;
                                case 22:
                                    if (DAT_TileMapState::instance.pendingUnitCommand != -1) {
                                        DAT_UnitsState::instance.unitControlsRelated
                                            = DAT_UnitsState::instance.pendingUnitControlMode;
                                        MACRO_CALL_MEMBER(
                                            Map::Units::UnitsState_Func::queueDisbandAndAttackCommand5Params,
                                            DAT_UnitsState::ptr)(DAT_TribesState::instance.DAT_CurrentTribeID,
                                            Map::Units::UIT_THROW_COW, DAT_TileMapState::instance.instructionTargetX,
                                            DAT_TileMapState::instance.instructionTargetY,
                                            DAT_TileMapState::instance.field_0x554a08);
                                        DAT_UnitsState::instance.pendingUnitControlMode = 1;
                                        DAT_UnitsState::instance.unitControlsRelated = 1;
                                        DAT_TileMapState::instance.cursorOverlayImageBase = 0;
                                        DAT_TileMapState::instance.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                                        id = MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::selectionContainsCombatUnit,
                                            DAT_UnitsState::ptr)(1);
                                        if ((id)
                                            && (DAT_UnitsState::instance.units[id]
                                                    .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                                                != 0)) {
                                            MACRO_CALL_MEMBER(
                                                Audio::SFX::SFXState_Func::playUnitSpeechEffect, DAT_SFXState::ptr)(30);
                                            break;
                                        }
                                    }
                                    break;
                                case 20:
                                    if (cursorState != 3) {
                                        DAT_UnitsState::instance.pendingUnitControlMode = 20;
                                        DAT_UnitsState::instance.unitControlsRelated
                                            = DAT_UnitsState::instance.pendingUnitControlMode;
                                    engineerTileCommand:
                                        MACRO_CALL_MEMBER(
                                            Map::Units::UnitsState_Func::queueDisbandAndAttackCommand4Params,
                                            DAT_UnitsState::ptr)(DAT_TribesState::instance.DAT_CurrentTribeID,
                                            Map::Units::UIT_THROW_OIL,
                                            DAT_ViewportRenderState::instance.viewportState.mouseX,
                                            DAT_ViewportRenderState::instance.viewportState.mouseY);
                                        DAT_TileMapState::instance.cursorOverlayImageBase = 0;
                                        DAT_TileMapState::instance.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                                        MACRO_CALL_MEMBER(
                                            Audio::SFX::SFXState_Func::playUnitSpeechEffect, DAT_SFXState::ptr)(23);
                                        break;
                                    }
                                    break;
                                }
                                MACRO_CALL(UI::Helpers_Func::SetTribesPatrolButtonPressed)(setRallying);
                            }
                        }
                    }
                }
            }
            switch (cursorState) {
            case -1:
                DAT_MouseState::instance.field_0x1dc = 0;
                break;
            case 0:
                DAT_MouseState::instance.field_0x1dc = 1;
                break;
            case 1:
                DAT_MouseState::instance.field_0x1dc = 2;
                break;
            case 2:
                DAT_MouseState::instance.field_0x1dc = 3;
                break;
            case 3:
                DAT_MouseState::instance.field_0x1dc = 4;
                break;
            case 4:
                DAT_MouseState::instance.field_0x1dc = 5;
                break;
            }
        }

    }
}
}
