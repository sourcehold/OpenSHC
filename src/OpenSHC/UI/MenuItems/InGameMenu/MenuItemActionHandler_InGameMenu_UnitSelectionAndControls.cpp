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
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Game/Player/PlayerData.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingTypeShort.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Map/Units/UnitTypeShort.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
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

// MSVC intrinsic without code: the optimiser assumes memory changed here
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        using Map::Buildings::BuildingTypeShort;
        using Map::LogicHelpers::L_BUILDING;
        using Map::LogicHelpers::L_CRENEL;
        using Map::LogicHelpers::L_CRENEL_MERLON;
        using Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE;
        using Map::LogicHelpers::L_MOAT;
        using Map::LogicHelpers::L_RIVER;
        using Map::LogicHelpers::L_ROCKY;
        using Map::LogicHelpers::L_SEA;
        using Map::LogicHelpers::L_STOCKPILE;
        using Map::LogicHelpers::L_TREE;
        using Map::LogicHelpers::L_WALL_OR_GATEHOUSE;
        using Map::Units::UnitTypeShort;
        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADER 0x004348D0
        void InGameMenu::MenuItemActionHandler_InGameMenu_UnitSelectionAndControls(int unused)
        {
            // declared ahead of their first assignment: folding them in changes the code (each one measured)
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
            // the state the mouse buttons below act on
            int clickCursor;
            BOOLEnum lordMayAct = FALSE;
            BOOLEnum buildingTarget = FALSE;
            BOOLEnum attackGround = FALSE;
            BOOLEnum moatCommand = FALSE;
            BOOLEnum siegeUnitSelectedUnk = FALSE;
            if (DAT_GameCore.gamePausedLogical) {
                return;
            }
            check
                = UI::DisplayElements::GetIfDisplayElementStateNotZero(UI::Enums::DEID_KEEP_AND_GRANERY_PLACEMENT_INFO);
            if (check) {
                return;
            }
            if (DAT_GameSynchronyState.syncStatus) {
                if (!DAT_MouseState.selectionBoxMode) {
                    return;
                }
                DAT_MouseState.resetMouseCursorState();
                DAT_UnitsState.deselectAllUnitsOneByOne();
                return;
            }
            if (DAT_GameSynchronyState.isSaveInProgress) {
                return;
            }
            DAT_MouseState.commandCursorOverlay = -1;
            DAT_MouseState.savedSelectionBoxState = DAT_MouseState.selectionBoxState;
            DAT_TileMapState.DAT_SelectionIconType = 0;
            if ((int)(now - DAT_TileMapState.cursorAnimationTime) > 70) {
                DAT_TileMapState.cursorAnimationTime = now;
                int const nextFrame = DAT_TileMapState.cursorOverlayAnimationFrame + 1;
                DAT_TileMapState.cursorOverlayAnimationFrame = nextFrame;
                if (nextFrame > 16) {
                    DAT_TileMapState.cursorOverlayAnimationFrame = 1;
                }
                ++DAT_TileMapState.flagAnimationFrame;
            }
            if (DAT_UnitsState.unitCountOfSelection[DAT_GameSynchronyState.currentPlayerSlotID] > 0) {
                DAT_TribesState.drawFlagsAndUnitDestinations(DAT_TribesState.DAT_CurrentTribeID);
            }
            if ((((!DAT_TileMapState.unitSelectionMode) || (DAT_TileMapState.unitSelectionMode == 3))
                    || (DAT_TileMapState.unitSelectionMode == 2))
                && DAT_MouseState.draggingStopped && DAT_MouseState.selectionBoxMode) {
                DAT_TribesState.rallyCount = 1;
                if (DAT_TileMapState.unitSelectionMode == 3) {
                    DAT_UnitsState.createTribeFromSelectedUnits();
                    DAT_UnitsState.pendingUnitControlMode = 1;
                    DAT_UnitsState.unitControlMode = 1;
                    DAT_TileMapState.pendingUnitCommand = 0;
                    DAT_TileMapState.cursorOverlayImageBase = 0;
                    DAT_TileMapState.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                    DAT_TileMapState.unitSelectionMode = 1;
                    DAT_MouseState.resetMouseCursorState();
                    DAT_MouseState.resetMouseButtonStates();
                } else {
                    if (DAT_UnitsState.totalUnitsInSelection <= 0 || DAT_MouseState.leftClickStartMoment == -1) {
                        DAT_UnitsState.applyDragBoxSelectionByPriority();
                        if (DAT_UnitsState.totalUnitsInSelection == 0) {
                            if ((DAT_GameCore.buildmenuMenuTabToSwitchTo.tabType
                                    == UI::Enums::BASMTT_SIEGETENT_BATTERINGRAM)
                                || (DAT_GameCore.buildmenuMenuTabToSwitchTo.tabType
                                    == UI::Enums::BASMTT_SIEGETENT_SHIELD)) {
                                DAT_GameCore.buildmenuMenuTabToSwitchTo.buildMenuTab = DAT_GameCore.tabTypeSiegeSubset;
                                DAT_GameCore.switchToMenuView(UI::Enums::MVT_BUILD_MENU, 0);
                            }
                            DAT_UnitsState.lastSelectedUnitID = 0;
                            DAT_UnitsState.deselectAllUnitsOneByOne();
                            DAT_UnitsState.queueEscapeCommand();
                            DAT_MouseState.resetMouseCursorState();
                            DAT_TileMapState.unitSelectionMode = 0;
                        }
                    }
                    DAT_MouseState.resetMouseCursorState();
                    if (DAT_UnitsState.totalUnitsInSelection > 0) {
                        id = DAT_UnitsState.createUnitSelection();
                        if (!id) {
                            return;
                        }
                        if ((!DAT_UnitsState.doubleClickCandidateUnitID)
                            && (DAT_UnitsState.totalUnitsInSelection == 1)) {
                            DAT_UnitsState.doubleClickCandidateUnitID = DAT_UnitsState.selectionContainsCombatUnit(1);
                            DAT_UnitsState.timePreviousDoubleClick = timeGetTime();
                        }
                        targetUnitID = DAT_UnitsState.getSelectedLordIDIfOwnedByCurrentPlayer();
                        if (!targetUnitID) {
                            if ((DAT_GameCore.buildmenuMenuTabToSwitchTo.tabType
                                    != UI::Enums::BASMTT_SIEGETENT_BATTERINGRAM)
                                && (DAT_GameCore.buildmenuMenuTabToSwitchTo.tabType
                                    != UI::Enums::BASMTT_SIEGETENT_SHIELD)) {
                                DAT_GameCore.tabTypeSiegeSubset = DAT_GameCore.buildmenuMenuTabToSwitchTo.buildMenuTab;
                            }
                            if (DAT_GameCore.buildmenuMenuTabToSwitchTo.tabType
                                    == UI::Enums::BASMTT_SIEGETENT_SIEGETOWER
                                || DAT_GameCore.buildmenuMenuTabToSwitchTo.tabType
                                    == UI::Enums::BASMTT_SIEGETENT_SHIELD) {
                                DAT_GameCore.buildmenuMenuTabToSwitchTo.tabType = UI::Enums::BASMTT_SIEGETENT_SHIELD;
                            } else {
                                DAT_GameCore.buildmenuMenuTabToSwitchTo.tabType
                                    = UI::Enums::BASMTT_SIEGETENT_BATTERINGRAM;
                            }
                            DAT_GameCore.switchToMenuView(UI::Enums::MVT_BUILD_MENU, 0);
                            DAT_UnitsState.hasEngineerSelected = FALSE;
                        } else if ((DAT_GameCore.buildmenuMenuTabToSwitchTo.tabType
                                       == UI::Enums::BASMTT_SIEGETENT_BATTERINGRAM)
                            || (DAT_GameCore.buildmenuMenuTabToSwitchTo.tabType
                                == UI::Enums::BASMTT_SIEGETENT_SHIELD)) {
                            DAT_GameCore.buildmenuMenuTabToSwitchTo.buildMenuTab = DAT_GameCore.tabTypeSiegeSubset;
                            DAT_GameCore.switchToMenuView(UI::Enums::MVT_BUILD_MENU, 0);
                        }
                        DAT_UnitsState.pendingUnitControlMode = 1;
                        DAT_UnitsState.unitControlMode = 1;
                        DAT_TileMapState.unitSelectionMode = 1;
                        DAT_TileMapState.pendingUnitCommand = 0;
                        DAT_TileMapState.cursorOverlayImageBase = 0;
                        DAT_TileMapState.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                        return;
                    }
                }
            }
            if (DAT_TileMapState.unitSelectionMode == 1) {
                DAT_UnitsState.recountUnitsInSelection();
            }
            if ((DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].lordKilledByPlayerID != 0)
                && (DAT_GameSynchronyState.currentGameMode == Game::GM_SOLITARY)) {
                return;
            }
            if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].gameEndState != 0) {
                if (DAT_GameSynchronyState.currentGameMode == Game::GM_SOLITARY) {
                    return;
                }
                if (DAT_GameState.mapAndTime.gameOver != DAT_GameSynchronyState.currentPlayerSlotID) {
                    return;
                }
            }
            if (DAT_TileMapState.unitSelectionMode == 1
                && DAT_UnitsState.unitCountOfSelection[DAT_GameSynchronyState.currentPlayerSlotID] <= 0
                && DAT_UnitsState.totalUnitsInSelection <= 0) {
                if ((DAT_GameCore.buildmenuMenuTabToSwitchTo.tabType == UI::Enums::BASMTT_SIEGETENT_BATTERINGRAM)
                    || (DAT_GameCore.buildmenuMenuTabToSwitchTo.tabType == UI::Enums::BASMTT_SIEGETENT_SHIELD)) {
                    DAT_GameCore.buildmenuMenuTabToSwitchTo.buildMenuTab = DAT_GameCore.tabTypeSiegeSubset;
                    DAT_GameCore.switchToMenuView(UI::Enums::MVT_BUILD_MENU, 0);
                }
                DAT_UnitsState.lastSelectedUnitID = 0;
                DAT_UnitsState.deselectAllUnitsOneByOne();
                DAT_UnitsState.queueEscapeCommand();
                DAT_MouseState.resetMouseCursorState();
                DAT_TileMapState.unitSelectionMode = 0;
                return;
            }
            if (DAT_BuildingsState.selectBuiltSiegeEngineCountdown != 0
                && --DAT_BuildingsState.selectBuiltSiegeEngineCountdown == 0) {
                int const siegeUnitID = DAT_BuildingsState.builtSiegeEngineUnitID;
                DAT_GameCore.tabTypeSiegeSubset = UI::Enums::BMTT_CASTLE;
                DAT_GameCore.buildmenuMenuTabToSwitchTo.tabType = UI::Enums::BASMTT_SIEGETENT_BATTERINGRAM;
                DAT_GameCore.switchToMenuView(UI::Enums::MVT_BUILD_MENU, 0);
                DAT_UnitsState.units[siegeUnitID].isSelected = 1;
                DAT_TileMapState.unitSelectionMode = 1;
                DAT_UnitsState.totalUnitsInSelection = 1;
                DAT_UnitsState.hasEngineerSelected = FALSE;
                DAT_UnitsState.createUnitSelection();
                return;
            }
            if ((!DAT_ViewportRenderState.viewportState.isMouseInViewport)
                && (!DAT_MinimapViewState.minimapClickEnabled)) {
                return;
            }
            if (DAT_TileMapState.currentMapperCommand != Map::M_MAPPER_NULL) {
                return;
            }
            if (DAT_MouseState.rightClickStart) {
                if ((DAT_GameCore.buildmenuMenuTabToSwitchTo.tabType == UI::Enums::BASMTT_SIEGETENT_BATTERINGRAM)
                    || (DAT_GameCore.buildmenuMenuTabToSwitchTo.tabType == UI::Enums::BASMTT_SIEGETENT_SHIELD)) {
                    if (DAT_MinimapViewState.minimapClickEnabled) {
                        return;
                    }
                    DAT_GameCore.buildmenuMenuTabToSwitchTo.buildMenuTab = DAT_GameCore.tabTypeSiegeSubset;
                    DAT_GameCore.switchToMenuView(UI::Enums::MVT_BUILD_MENU, 0);
                } else if ((DAT_MinimapViewState.minimapClickEnabled) && (DAT_TileMapState.unitSelectionMode == 1)) {
                    return;
                }
                DAT_UnitsState.lastSelectedUnitID = 0;
                if (DAT_UnitsState.totalUnitsInSelection > 0) {
                    DAT_UnitsState.queueEscapeCommand();
                    DAT_MouseState.resetMouseCursorState();
                }
                DAT_UnitsState.deselectAllUnitsOneByOne();
                DAT_TileMapState.unitSelectionMode = 0;
                return;
            }
            if (!DAT_MinimapViewState.minimapClickEnabled) {
                DAT_ViewportRenderState.setupMouseTileXY();
            }
            if (DAT_TileMapState.unitSelectionMode == 5) {
                if ((!DAT_MouseState.leftClickStart) && (!DAT_MouseState.leftClickState)) {
                    DAT_TileMapState.unitSelectionMode = 4;
                }
            } else if (DAT_TileMapState.unitSelectionMode == 4) {
                int const tileY = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[DAT_ViewportRenderState
                        .viewportState.mouseAtomRefFloorTile];
                DAT_TileMapState.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                int const tileX = DAT_ViewportRenderState.viewportState.mouseAtomRefFloorTile
                    - DAT_ViewportRenderState.translationMatrix[tileY].addXgetTile;
                cursorState = 2;
                DAT_TileMapState.cursorOverlayImageBase = 32;
                // bool, not BOOLEnum: the original keeps both in bytes
                bool outOfRange = false;
                bool rangeChecked = false;
                if (DAT_TileMapState.activeTacticalPower == 6
                    && (DAT_TileMapState.LogicLayer[DAT_ViewportRenderState.viewportState.mouseAtomRefFloorTile]
                        & L_WALL_OR_GATEHOUSE)) {
                    outOfRange = true;
                } else {
                    switch (DAT_TileMapState.activeTacticalPower) {
                    case 2:
                    case 3:
                    case 4:
                    case 6:
                    case 13:
                    case 16: {
                        rangeChecked = true;
                        // The keep's position in two locals that the distance uses twice each: MSVC then loads both
                        // into registers before the subtractions, as the original does (y first, then x). Used once
                        // each, the loads are folded into the subtractions as memory operands.
                        int const keepX = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                              .buildingEntryInfos[Game::Player::Enums::BEIE_KEEP]
                                              .xEntry;
                        int const keepY = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                              .buildingEntryInfos[Game::Player::Enums::BEIE_KEEP]
                                              .yEntry;
                        int const keepDistance = (tileX - keepX) * (tileX - keepX) + (tileY - keepY) * (tileY - keepY);
                        // out of the power's range: nested ifs, so the compiler shares the compare and the flag store,
                        // as the original
                        if (DAT_TileMapState.activeTacticalPower == 3) {
                            if (keepDistance > 12544) {
                                outOfRange = true;
                            }
                        } else if (keepDistance > 2500) {
                            outOfRange = true;
                        }
                        if (DAT_GameState.mapAndTime.skirmishExtremeMode2 && outOfRange) {
                            int const lordID
                                = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].lordID;
                            if (lordID
                                && DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].lordUID
                                    == DAT_UnitsState.units[lordID].uid) {
                                int const lordDistance = (tileY - DAT_UnitsState.units[lordID].y)
                                        * (tileY - DAT_UnitsState.units[lordID].y)
                                    + (tileX - DAT_UnitsState.units[lordID].x)
                                        * (tileX - DAT_UnitsState.units[lordID].x);
                                outOfRange = false;
                                if (DAT_TileMapState.activeTacticalPower == 3) {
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
                            for (int playerID = 1; playerID < countof(DAT_GameState.playerDataArray); ++playerID) {
                                if (DAT_GameState.playerDataArray[playerID]
                                            .buildingEntryInfos[Game::Player::Enums::BEIE_KEEP]
                                            .id
                                        > 0
                                    && DAT_GameState.playerDataArray[playerID]
                                            .buildingEntryInfos[Game::Player::Enums::BEIE_CAMPGROUND]
                                            .id
                                        > 0
                                    && DAT_GameState.mapAndTime.playerTeams[DAT_GameSynchronyState.currentPlayerSlotID]
                                        != DAT_GameState.mapAndTime.playerTeams[playerID]) {
                                    // two locals used twice each, as for the player's own keep above
                                    int const keepX = DAT_GameState.playerDataArray[playerID]
                                                          .buildingEntryInfos[Game::Player::Enums::BEIE_KEEP]
                                                          .xEntry;
                                    int const keepY = DAT_GameState.playerDataArray[playerID]
                                                          .buildingEntryInfos[Game::Player::Enums::BEIE_KEEP]
                                                          .yEntry;
                                    if ((tileX - keepX) * (tileX - keepX) + (tileY - keepY) * (tileY - keepY) < 625) {
                                        if (!DAT_GameState.mapAndTime.skirmishExtremeMode2) {
                                            outOfRange = true;
                                        } else {
                                            int const lordID = DAT_GameState.playerDataArray[playerID].lordID;
                                            if (lordID
                                                && DAT_GameState.playerDataArray[playerID].lordUID
                                                    == DAT_UnitsState.units[lordID].uid) {
                                                int const lordDistance = (tileY - DAT_UnitsState.units[lordID].y)
                                                        * (tileY - DAT_UnitsState.units[lordID].y)
                                                    + (tileX - DAT_UnitsState.units[lordID].x)
                                                        * (tileX - DAT_UnitsState.units[lordID].x);
                                                if (DAT_TileMapState.activeTacticalPower == 3) {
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
                if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].lordKilledByPlayerID == 0
                    && !outOfRange
                    && ((!(DAT_TileMapState.LogicLayer[DAT_ViewportRenderState.viewportState.mouseAtomRefFloorTile]
                             & (L_MOAT | L_CRENEL_MERLON | L_RIVER | L_TREE | L_BUILDING | L_ROCKY | L_SEA))
                            && DAT_TileMapState
                                    .PathConnectionLayer[DAT_ViewportRenderState.viewportState.mouseAtomRefFloorTile]
                                != 0)
                        || !rangeChecked)) {
                    if (DAT_MouseState.leftClickStart) {
                        DAT_GameSynchronyState.DAT_GameCommandParam0 = DAT_TileMapState.activeTacticalPower;
                        DAT_GameSynchronyState.DAT_GameCommandParam1
                            = DAT_ViewportRenderState.viewportState.mouseAtomRefFloorTile;
                        DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_GameSynchronyState.currentPlayerSlotID;
                        DAT_GameSynchronyState.queueCommand(Synchrony::GCT_ACTIVATE_TACTICAL_POWERS);
                        DAT_TileMapState.unitSelectionMode = 0;
                    } else {
                        switch (DAT_TileMapState.activeTacticalPower) {
                        case 2:
                        case 4:
                        case 6:
                        case 13:
                        case 16:
                            DAT_TileMapState.spawnFloatingNumberAroundTile(tileX, tileY, 10);
                            break;
                        case 3:
                        case 5:
                        case 7:
                            DAT_TileMapState.spawnFloatingNumberAroundTile(tileX, tileY, 14);
                            break;
                        default:
                            DAT_TileMapState.spawnFloatingNumberAroundTile(tileX, tileY, 12);
                        }
                    }
                } else {
                    DAT_TileMapState.cursorOverlayImageBase = 65;
                    DAT_TileMapState.flagAnimationDivisor = 16;
                    DAT_TileMapState.cursorOverlayGmID = DE::SHCDE::GM_FLOATS_NEW;
                    cursorState = 4;
                }
            } else if (!DAT_TileMapState.unitSelectionMode || DAT_TileMapState.unitSelectionMode == 3
                || DAT_TileMapState.unitSelectionMode == 2) {
                if (DAT_MouseState.leftClickStart) {
                    BOOLEnum_00b98414 = FALSE;
                    DAT_UnitsState.doubleClickCandidateUnitID = -1;
                    OpenSHC::UI::MenuItems::InGameMenu::SetTribesPatrolButtonPressed(FALSE);
                    if (DAT_TileMapState.unitSelectionMode == 2) {
                        DAT_UnitsState.lastSelectedUnitID = 0;
                        DAT_UnitsState.deselectAllUnitsOneByOne();
                        DAT_UnitsState.queueEscapeCommand();
                    }
                    if (DAT_UnitsState.totalUnitsInSelection <= 0) {
                        DAT_MouseState.beginPointSelectionBox();
                        DAT_UnitsState.selectFirstUnitInDragBoxAnyPlayer();
                        DAT_UnitsState.lastSelectedUnitID
                            = DAT_UnitsState.getUnitInHitBox(Map::Units::Selection::UHBF_ANY);
                        if (DAT_UnitsState.totalUnitsInSelection > 0) {
                            DAT_UnitsState.doubleClickCandidateUnitID = 0;
                            DAT_MouseState.selectionBoxState = 1;
                            DAT_MouseState.extendSelectionBoxToMouse();
                            BOOLEnum_00b98414 = TRUE;
                        }
                    }
                } else if (DAT_MouseState.leftClickState) {
                    if (DAT_MouseState.selectionBoxMode) {
                        DAT_MouseState.extendSelectionBoxToMouse();
                        if (DAT_MouseState.selectionBoxState != 0) {
                            DAT_GameCore.menuSwitchDelay = -1;
                            if (DAT_UnitsState.totalUnitsInSelection <= 0 || DAT_MouseState.leftClickStartMoment == -1
                                || (int)(now - DAT_MouseState.leftClickStartMoment) > 200) {
                                if (DAT_TileMapState.unitSelectionMode != 3) {
                                    DAT_UnitsState.applyDragBoxSelectionByPriority();
                                } else {
                                    DAT_UnitsState.selectUnitsInDragBoxForCurrentPlayer();
                                }
                            }
                        }
                    }
                } else if (!DAT_MouseState.draggingStopped) {
                    DAT_UnitsState.totalUnitsInSelection = 0;
                    DAT_MouseState.setupHitBox(4, 4);
                    targetUnitID = DAT_UnitsState.getUnitInHitBox(Map::Units::Selection::UHBF_ANY_PLAYER_SELECTABLE);
                    if ((targetUnitID) && (DAT_UnitsState.units[targetUnitID].isSelected == 0)) {
                        cursorState = 0;
                    }
                }
            } else if (DAT_TileMapState.unitSelectionMode == 1) {
                uint clickedUnitID = 0;
                if (DAT_ModifierKeyState.shift && !DAT_TribesState.patrolButtonPressed
                    && DAT_MouseState.leftClickStart) {
                    cursorState = 0;
                    DAT_MouseState.setupHitBox(4, 4);
                    clickedUnitID = DAT_UnitsState.getUnitInHitBox(Map::Units::Selection::UHBF_OWN_SELECTABLE);
                    if (clickedUnitID) {
                        if (DAT_UnitsState.units[clickedUnitID].isSelected != 0) {
                            DAT_UnitsState.deselectUnit(clickedUnitID);
                            DAT_GameSynchronyState.DAT_GameCommandParam0 = clickedUnitID;
                            DAT_GameSynchronyState.queueCommand(Synchrony::GCT_UNIT_DESELECT);
                            DAT_MouseState.resetMouseButtonStates();
                        } else {
                            DAT_UnitsState.getFirstSelectedUnitID(clickedUnitID);
                            DAT_MouseState.resetMouseButtonStates();
                        }
                    }
                }
                // a shift-click on a unit only (de)selects it: the original goes straight to the cursor switch
                if (!clickedUnitID) {
                    DAT_TileMapState.showMoatOverlay = 1;
                    // unit control 4 skips the cursor checks for the move-to-tile block after them: a block around the
                    // checks, not a goto, so that the original's layout puts that block after them
                    if (DAT_UnitsState.unitControlMode != 4) {
                        if (DAT_UnitsState.unitControlMode == 1) {
                            if (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY) {
                                lordMayAct = TRUE;
                            }
                            DAT_TileMapState.pendingUnitCommand = 0;
                            DAT_TileMapState.cursorOverlayImageBase = 0;
                            DAT_TileMapState.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                            DAT_TileMapState.DAT_SelectionIconType = 1;
                            DAT_UnitsState.getFirstSelectedSiegeEngineID();
                            if (DAT_ViewportRenderState.viewportState.enemyMoatAtCursor
                                && DAT_UnitsState.selectionHasFootSoldiers()) {
                                moatCommand = TRUE;
                            } else if (DAT_ViewportRenderState.viewportState.diggableMoatAtCursor
                                && DAT_UnitsState.selectionHasFootSoldiers()) {
                                moatCommand = TRUE;
                            }
                            if (moatCommand) {
                                cursorState = 1;
                                DAT_TileMapState.DAT_SelectionIconType = 25;
                                DAT_TileMapState.cursorOverlayGmID = DE::SHCDE::GM_FLOATS;
                                DAT_TileMapState.cursorOverlayImageBase = 91;
                                DAT_TileMapState.pendingUnitCommand = -1;
                            }
                            id = DAT_ViewportRenderState.viewportState.cursorPitchDitchID;
                            if (DAT_ViewportRenderState.viewportState.cursorPitchDitchID
                                && DAT_GameState.mapAndTime.playerTeams[DAT_TileMapState
                                           .pitchDitches[DAT_ViewportRenderState.viewportState.cursorPitchDitchID]
                                           .owner]
                                    == DAT_GameState.mapAndTime.playerTeams[DAT_GameSynchronyState.currentPlayerSlotID]
                                && (DAT_UnitsState.selectionHasArchers())) {
                                int const archerID = DAT_UnitsState.selectionContainsCombatUnit(1);
                                // the height sum as terrain + building: the original loads the building height first
                                if (DAT_EntityState.isBrazierNearby(DAT_UnitsState.units[archerID].x,
                                        DAT_UnitsState.units[archerID].y,
                                        DAT_UnitsState.units[archerID].terrainOrClimbHeight
                                            + DAT_UnitsState.units[archerID].buildingHeight)) {
                                    int const ditchDy
                                        = DAT_TileMapState.pitchDitches[id].y - DAT_UnitsState.units[archerID].y;
                                    int const ditchDx
                                        = DAT_TileMapState.pitchDitches[id].x - DAT_UnitsState.units[archerID].x;
                                    if (ditchDx * ditchDx + ditchDy * ditchDy <= 2401) {
                                        DAT_TileMapState.pendingUnitCommand = 12;
                                        DAT_TileMapState.DAT_SelectionIconType = 9;
                                        DAT_TileMapState.cursorOverlayImageBase = 32;
                                        cursorState = 2;
                                        DAT_TileMapState.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                                        // in range of a pitch ditch: the original leaves the attack checks here
                                        goto moveToTile;
                                    }
                                }
                            }
                            DAT_MouseState.setupHitBox(4, 4);
                            targetUnitID = DAT_UnitsState.getUnitInHitBox(Map::Units::Selection::UHBF_ENEMY_TEAM);
                            // negated, with the arms swapped: the original lays the not-a-target arm out first
                            if (!(targetUnitID
                                    && OpenSHC::UI::MenuItems::InGameMenu::IsUnitNotBehindHoveredWallTile(targetUnitID)
                                    && (!DAT_UnitsState.selectionContainsEngineersOnly()
                                        || DAT_UnitsState.selectionHasUnmannedSiegeEngine(targetUnitID)))) {
                                targetUnitID
                                    = DAT_UnitsState.getUnitInHitBox(Map::Units::Selection::UHBF_OWN_SIEGE_ENGINE);
                                if (targetUnitID && !DAT_MinimapViewState.minimapClickEnabled
                                    && OpenSHC::UI::MenuItems::InGameMenu::IsUnitNotBehindHoveredWallTile(
                                        targetUnitID)) {
                                    DAT_TileMapState.instructionTargetUnitID = targetUnitID;
                                    if (DAT_UnitsState.getRemainingRequiredEngineers(targetUnitID)
                                        && DAT_UnitsState.returnFirstSelectedEngineer()) {
                                        targetArea = DAT_TileMapState
                                                         .PathConnectionLayer[DAT_UnitsState.units[targetUnitID].tile];
                                        id = DAT_UnitsState.selectionContainsCombatUnit(1);
                                        selectionArea
                                            = DAT_TileMapState.PathConnectionLayer[DAT_UnitsState.units[id].tile];
                                        if (DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                                                DAT_GameSynchronyState.currentPlayerSlotID, targetArea, selectionArea,
                                                1)) {
                                            DAT_TileMapState.pendingUnitCommand = 3;
                                            DAT_TileMapState.cursorOverlayImageBase = -3;
                                            DAT_UnitsState.units[targetUnitID].cursorOverlayType = 2;
                                            cursorState = -1;
                                        }
                                    } else {
                                        // the count read from the unit twice, as in the original: a 16 bit test
                                        // (0x435942), then the loop's bound, sign-extended (0x435967)
                                        if ((DAT_UnitsState.units[targetUnitID]
                                                    .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300)
                                            && (DAT_UnitsState.units[targetUnitID].isSelected != 0)) {
                                            BOOLEnum noneArriving = TRUE;
                                            for (int i = 0;
                                                i < DAT_UnitsState.units[targetUnitID]
                                                    .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300;
                                                ++i) {
                                                // 109 for an engineer; UnitState names it only for the jester
                                                if (DAT_UnitsState
                                                        .units[DAT_UnitsState.units[targetUnitID].manningEngineerRef[i]]
                                                        .state.generic
                                                    == Map::Units::States::US_FADE_IN_OR_OUT) {
                                                    noneArriving = FALSE;
                                                }
                                            }
                                            if (noneArriving) {
                                                DAT_TileMapState.pendingUnitCommand = 4;
                                                DAT_TileMapState.cursorOverlayImageBase = -4;
                                                DAT_UnitsState.units[targetUnitID].cursorOverlayType = 3;
                                                cursorState = -1;
                                            }
                                        }
                                    }
                                } else {
                                    if ((DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY)
                                        && (DAT_ViewportRenderState.viewportState.mouseRayBuildingID)) {
                                        switch (DAT_BuildingsState
                                                .buildings[DAT_ViewportRenderState.viewportState.mouseRayBuildingID]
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
                                            // any other building: the original enters the hit-box loop at its building
                                            // test
                                            goto buildingUnderMouse;
                                        }
                                    }
                                    // a do loop, at most two rounds: the goto above enters it at its building test, and
                                    // the original tests the cursor state at its end
                                    do {
                                        if (DAT_UnitsState.getSelectedEngineerCarryingResource()) {
                                            DAT_MouseState.setupHitBox(50, 50);
                                        } else {
                                            DAT_MouseState.setupHitBox(30, 30);
                                        }
                                        targetUnitID
                                            = DAT_UnitsState.getUnitInHitBox(Map::Units::Selection::UHBF_ENEMY_TEAM);
                                        if (!targetUnitID
                                            || !OpenSHC::UI::MenuItems::InGameMenu::IsUnitNotBehindHoveredWallTile(
                                                targetUnitID)
                                            || (DAT_UnitsState.selectionContainsEngineersOnly()
                                                && !DAT_UnitsState.selectionHasUnmannedSiegeEngine(targetUnitID))) {
                                            if ((!DAT_ViewportRenderState.viewportState.mouseRayBuildingID)
                                                || (buildingTarget)) {
                                                // Match-driven: no code; this exit gets a block of its own, so the wall test after the loop joins the
                                                // register region of the loop end and combatUnitID is reloaded at wallAttackRange as in the original
                                                _ReadWriteBarrier();
                                                break;
                                            }
                                        buildingUnderMouse:
                                            id = DAT_ViewportRenderState.viewportState.mouseRayBuildingID;
                                            combatUnitID = DAT_UnitsState.selectionContainsCombatUnit(1);
                                            targetUnitID = DAT_UnitsState.getFirstSelectedSiegeEngineID();
                                            if (targetUnitID
                                                || (DAT_BuildingsState.isBuildingPathBlockerOrDamageable(
                                                    id, DAT_UnitsState.units[combatUnitID].tile))
                                                || (DAT_BuildingsState.getBuildingHasHealthProperty(
                                                        id, DAT_UnitsState.units[combatUnitID].tile)
                                                    && (DAT_UnitsState.selectionHasMixedAssaultAndInfantry()))) {
                                                if ((DAT_BuildingsState.buildings[id].buildingType
                                                        != Map::Buildings::BT_KILLINGPIT)
                                                    && (!DAT_UnitsState.selectionHasShieldOrSiegeTower())) {
                                                    check = DAT_UnitsState.selectionContainsOnlyArabAssassins();
                                                    if (check) {
                                                        switch (DAT_BuildingsState.buildings[id].buildingType) {
                                                        case Map::Buildings::BT_GATEHOUSELARGE:
                                                        case Map::Buildings::BT_GATEHOUSESMALL:
                                                        case Map::Buildings::BT_WOODGATE1:
                                                        case Map::Buildings::BT_WOODGATE2:
                                                        case Map::Buildings::BT_TOWER1:
                                                        case Map::Buildings::BT_TOWER2:
                                                        case Map::Buildings::BT_TOWER3:
                                                        case Map::Buildings::BT_TOWER4:
                                                        case Map::Buildings::BT_TOWER5:
                                                            check = DAT_PathFindingState
                                                                        .calculateCanReachUsingCachedAreaLogic(
                                                                            DAT_ViewportRenderState.viewportState
                                                                                .cursorTile,
                                                                            DAT_UnitsState.units[combatUnitID].tile);
                                                            // a gate or tower the units can reach: the original moves
                                                            // there
                                                            if (check)
                                                                goto moveToTile;
                                                        }
                                                    }
                                                    if ((DAT_GameState.mapAndTime
                                                                .playerTeams[DAT_BuildingsState.buildings[id].owner]
                                                            == DAT_GameState.mapAndTime.playerTeams
                                                                [DAT_GameSynchronyState.currentPlayerSlotID])
                                                        || (DAT_UnitsState.selectionContainsEngineersOnly())) {
                                                        check = DAT_UnitsState.selectionHasEngineers();
                                                        if (check
                                                            && DAT_BuildingsState.buildings[id].owner
                                                                == DAT_GameSynchronyState.currentPlayerSlotID
                                                            && !DAT_MinimapViewState.minimapClickEnabled
                                                            && (buildingType
                                                                = DAT_BuildingsState.buildings[id].buildingType,
                                                                buildingType == Map::Buildings::BT_CATAPULT
                                                                    || (((((buildingType
                                                                                   == Map::Buildings::BT_FIREBALLISTA
                                                                               || (buildingType
                                                                                   == Map::Buildings::BT_TREBUCHET))
                                                                              || (buildingType
                                                                                  == Map::Buildings::BT_SIEGE_TOWER))
                                                                             || ((buildingType
                                                                                     == Map::Buildings::BT_BATTERING_RAM
                                                                                 || (buildingType
                                                                                     == Map::Buildings::BT_SHIELD))))
                                                                        || (buildingType
                                                                            == Map::Buildings::BT_OILSMELTER))))) {
                                                            DAT_BuildingsState.buildings[id].targetMarker
                                                                = OpenSHC::Map::Buildings::Enums::BTM_ENGINEER_TARGET;
                                                            DAT_TileMapState.pendingUnitCommand = 2;
                                                            DAT_TileMapState.cursorOverlayImageBase = -2;
                                                            cursorState = -1;
                                                        }
                                                    } else {
                                                    buildingAttackRange:
                                                        unitType = DAT_UnitsState.units[combatUnitID].unitType;
                                                        int buildingRange = 0;
                                                        switch (unitType) {
                                                        case Map::Units::UT_E_ARCHER:
                                                        case Map::Units::UT_E_XBOW:
                                                        case Map::Units::UT_A_ARCHER:
                                                        case Map::Units::UT_A_HARCHER:
                                                            buildingRange = 2916;
                                                            switch (DAT_BuildingsState.buildings[id].buildingType) {
                                                            case Map::Buildings::BT_GATEHOUSELARGE:
                                                            case Map::Buildings::BT_GATEHOUSESMALL:
                                                            case Map::Buildings::BT_WOODGATE1:
                                                            case Map::Buildings::BT_WOODGATE2:
                                                            case Map::Buildings::BT_TOWER1:
                                                            case Map::Buildings::BT_TOWER2:
                                                            case Map::Buildings::BT_TOWER3:
                                                            case Map::Buildings::BT_TOWER4:
                                                            case Map::Buildings::BT_TOWER5:
                                                                buildingRange = -1;
                                                                if (DAT_UnitsState.unitControlMode == 5)
                                                                    goto buildingRangeDefault;
                                                            }
                                                            break;
                                                        default:
                                                            // the original's jump table sends the gate and tower cases
                                                            // above here after their test
                                                        buildingRangeDefault:
                                                            if (DAT_GameSynchronyState.currentGameMode
                                                                    == Game::GM_SOLITARY
                                                                || !DAT_GameState.mapAndTime.skirmishStrongWalls
                                                                || unitType == Map::Units::UT_S_BATTERINGRAM) {
                                                                goto perimeterRange;
                                                            }
                                                            // the towers as a switch: the original tests the range
                                                            // with `add eax, -74`, as a switch does
                                                            switch (DAT_BuildingsState.buildings[id].buildingType) {
                                                            case Map::Buildings::BT_TOWER1:
                                                            case Map::Buildings::BT_TOWER2:
                                                            case Map::Buildings::BT_TOWER3:
                                                            case Map::Buildings::BT_TOWER4:
                                                            case Map::Buildings::BT_TOWER5:
                                                                buildingRange = -1;
                                                                siegeUnitSelectedUnk = TRUE;
                                                                break;
                                                            default:
                                                            perimeterRange:
                                                                if (buildingRange != -1) {
                                                                    buildingRange = 100000000;
                                                                    dy = DAT_BuildingsState
                                                                             .canUnitReachBuildingPerimeter(
                                                                                 id, combatUnitID);
                                                                    if (!dy) {
                                                                        buildingRange
                                                                            = DAT_UnitsState
                                                                                  .selectionHasNoRangedUnits();
                                                                        // -1 when no selected unit has a ranged attack,
                                                                        // else 2916
                                                                        buildingRange = buildingRange ? -1 : 2916;
                                                                    }
                                                                }
                                                            }
                                                            break;
                                                        // slinger and firethrower before the siege engines: the
                                                        // original has the case bodies in this order
                                                        case Map::Units::UT_A_SLINGER:
                                                            buildingRange = 484;
                                                            switch (DAT_BuildingsState.buildings[id].buildingType) {
                                                            case Map::Buildings::BT_GATEHOUSELARGE:
                                                            case Map::Buildings::BT_GATEHOUSESMALL:
                                                            case Map::Buildings::BT_WOODGATE1:
                                                            case Map::Buildings::BT_WOODGATE2:
                                                            case Map::Buildings::BT_TOWER1:
                                                            case Map::Buildings::BT_TOWER2:
                                                            case Map::Buildings::BT_TOWER3:
                                                            case Map::Buildings::BT_TOWER4:
                                                            case Map::Buildings::BT_TOWER5:
                                                                buildingRange = -1;
                                                                if (DAT_UnitsState.unitControlMode == 5)
                                                                    goto buildingRangeDefault;
                                                            }
                                                            break;
                                                        case Map::Units::UT_A_FIRETHROWER:
                                                            buildingRange = 121;
                                                            switch (DAT_BuildingsState.buildings[id].buildingType) {
                                                            case Map::Buildings::BT_GATEHOUSELARGE:
                                                            case Map::Buildings::BT_GATEHOUSESMALL:
                                                            case Map::Buildings::BT_WOODGATE1:
                                                            case Map::Buildings::BT_WOODGATE2:
                                                            case Map::Buildings::BT_TOWER1:
                                                            case Map::Buildings::BT_TOWER2:
                                                            case Map::Buildings::BT_TOWER3:
                                                            case Map::Buildings::BT_TOWER4:
                                                            case Map::Buildings::BT_TOWER5:
                                                                buildingRange = -1;
                                                                if (DAT_UnitsState.unitControlMode == 5)
                                                                    goto buildingRangeDefault;
                                                            }
                                                            break;
                                                        case Map::Units::UT_S_CATAPULT:
                                                            buildingRange = 5625;
                                                            break;
                                                        case Map::Units::UT_S_TREBUCHET:
                                                            buildingRange = 7225;
                                                            break;
                                                        case Map::Units::UT_S_MANGONEL:
                                                            buildingRange = 4900;
                                                            break;
                                                        case Map::Units::UT_S_BALLISTA:
                                                            buildingRange = 7225;
                                                            switch (DAT_BuildingsState.buildings[id].buildingType) {
                                                            case Map::Buildings::BT_GATEHOUSELARGE:
                                                            case Map::Buildings::BT_GATEHOUSESMALL:
                                                            case Map::Buildings::BT_WOODGATE1:
                                                            case Map::Buildings::BT_WOODGATE2:
                                                            case Map::Buildings::BT_TOWER1:
                                                            case Map::Buildings::BT_TOWER2:
                                                            case Map::Buildings::BT_TOWER3:
                                                            case Map::Buildings::BT_TOWER4:
                                                            case Map::Buildings::BT_TOWER5:
                                                                buildingRange = -1;
                                                            }
                                                            break;
                                                        case Map::Units::UT_S_FBALLISTA:
                                                            buildingRange = 2916;
                                                            switch (DAT_BuildingsState.buildings[id].buildingType) {
                                                            case Map::Buildings::BT_GATEHOUSELARGE:
                                                            case Map::Buildings::BT_GATEHOUSESMALL:
                                                            case Map::Buildings::BT_WOODGATE1:
                                                            case Map::Buildings::BT_WOODGATE2:
                                                            case Map::Buildings::BT_TOWER1:
                                                            case Map::Buildings::BT_TOWER2:
                                                            case Map::Buildings::BT_TOWER3:
                                                            case Map::Buildings::BT_TOWER4:
                                                            case Map::Buildings::BT_TOWER5:
                                                                buildingRange = -1;
                                                            }
                                                            break;
                                                        }
                                                        if ((DAT_BuildingsState.buildings[id].buildingType
                                                                == Map::Buildings::BT_PITCHDITCH)
                                                            && (!DAT_UnitsState.selectionHasArchers())) {
                                                            buildingRange = -1;
                                                        }
                                                        if (DAT_GameState.mapAndTime.skirmishNoRushTicks
                                                            && DAT_GameSynchronyState.currentGameMode
                                                                != Game::GM_SKIRMISH_SINGLE_PLAYER
                                                            && DAT_GameSynchronyState.currentGameMode
                                                                != Game::GM_SOLITARY) {
                                                            buildingRange = -1;
                                                        }
                                                        int const buildingDy = DAT_BuildingsState.buildings[id].y
                                                            - DAT_UnitsState.units[combatUnitID].y;
                                                        int const buildingDx = DAT_BuildingsState.buildings[id].x
                                                            - DAT_UnitsState.units[combatUnitID].x;
                                                        // in-range arm first and the sum on the left, as in the
                                                        // original
                                                        if (buildingDx * buildingDx + buildingDy * buildingDy
                                                            <= buildingRange) {
                                                            lordMayAct = TRUE;
                                                            DAT_TileMapState.pendingUnitCommand = 1;
                                                            DAT_TileMapState.DAT_SelectionIconType = 9;
                                                            DAT_TileMapState.cursorOverlayImageBase = 32;
                                                            cursorState = 2;
                                                            DAT_TileMapState.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                                                        } else {
                                                            // attack-ground out of range of the building: the original
                                                            // has the ground range check once, below
                                                            if (attackGround)
                                                                goto groundAttackRange;
                                                        }
                                                    }
                                                }
                                            }
                                        } else {
                                            targetArea
                                                = DAT_TileMapState
                                                      .PathConnectionLayer[DAT_UnitsState.units[targetUnitID].tile];
                                            id = DAT_UnitsState.selectionContainsCombatUnit(1);
                                            selectionArea
                                                = DAT_TileMapState.PathConnectionLayer[DAT_UnitsState.units[id].tile];
                                            check = DAT_UnitsState.selectionHasUnmannedSiegeEngine(targetUnitID);
                                            if (check) {
                                                id = DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                                                    DAT_GameSynchronyState.currentPlayerSlotID, targetArea,
                                                    selectionArea, 1);
                                                // no attack on this unit: past the wall test behind the loop, which a
                                                // break would run with the cursor still unset
                                                if (!id)
                                                    goto moveToTile;
                                                DAT_TileMapState.pendingUnitCommand = 3;
                                                DAT_TileMapState.cursorOverlayImageBase = -3;
                                                DAT_UnitsState.units[targetUnitID].cursorOverlayType = 2;
                                                DAT_TileMapState.instructionTargetUnitID = targetUnitID;
                                                cursorState = -1;
                                                // a break would run the moat test after the loop, which the original
                                                // skips here
                                                goto moveToTile;
                                            }
                                            attackRange = DAT_UnitsState.selectionHasShieldOrSiegeMobileUnits();
                                            if (attackRange)
                                                goto moveToTile;
                                            switch (DAT_UnitsState.units[id].unitType) {
                                            case Map::Units::UT_E_ARCHER:
                                            case Map::Units::UT_E_XBOW:
                                            case Map::Units::UT_A_ARCHER:
                                            case Map::Units::UT_A_HARCHER:
                                            case Map::Units::UT_S_FBALLISTA:
                                                attackRange = 2916;
                                                break;
                                            case Map::Units::UT_A_SLINGER:
                                                attackRange = 484;
                                                break;
                                            case Map::Units::UT_A_FIRETHROWER:
                                                attackRange = 121;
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
                                            default:
                                                attackRange = 100000000;
                                                dy = DAT_UnitsState.canAUnitClimb();
                                                dy = DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                                                    DAT_UnitsState.units[id].owner, targetArea, selectionArea, dy);
                                                if (!dy
                                                    && (!DAT_UnitsState.selectionContainsOnlyArabAssassins()
                                                        || (!DAT_PathFindingState.calculateCanReachUsingCachedAreaLogic(
                                                            DAT_UnitsState.units[targetUnitID].tile,
                                                            DAT_UnitsState.units[id].tile)))) {
                                                    attackRange = DAT_UnitsState.selectionHasNoRangedUnits();
                                                    // -1 when no selected unit has a ranged attack, else 2916
                                                    // (neg, sbb, and, add in the original)
                                                    attackRange = attackRange ? -1 : 2916;
                                                }
                                            }
                                            dy = DAT_UnitsState.units[id].y - DAT_UnitsState.units[targetUnitID].y;
                                            int const dx
                                                = DAT_UnitsState.units[id].x - DAT_UnitsState.units[targetUnitID].x;
                                            // the sum on the left, as the original compares it
                                            if (dx * dx + dy * dy > attackRange)
                                                goto moveToTile;
                                            if (DAT_UnitsState.getSelectedEngineerCarryingResource()) {
                                                DAT_TileMapState.pendingUnitCommand = 11;
                                            } else {
                                                lordMayAct = TRUE;
                                                DAT_TileMapState.pendingUnitCommand = 10;
                                            }
                                            DAT_TileMapState.cursorOverlayImageBase = 32;
                                            DAT_TileMapState.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                                            DAT_TileMapState.DAT_SelectionIconType = 9;
                                            DAT_TileMapState.attackTargetUnitID = targetUnitID;
                                            DAT_TileMapState.attackTargetUnitUID
                                                = DAT_UnitsState.units[targetUnitID].uid;
                                            cursorState = 2;
                                            break;
                                        }
                                        if (!buildingTarget)
                                            break;
                                    } while (cursorState == -2);
                                    // no cursor yet, or an engineer's building target with the moat command set too:
                                    // is there a wall under the mouse
                                    if (cursorState == -2 || (cursorState == -1 && moatCommand == TRUE)) {
                                        if (DAT_ViewportRenderState.viewportState.mouseAtomRefFloorTile
                                            && (DAT_TileMapState.LogicLayer[DAT_ViewportRenderState.viewportState
                                                        .mouseAtomRefFloorTile]
                                                & (L_KEEP_NON_MANOR_HOUSE | L_CRENEL | L_WALL_OR_GATEHOUSE))
                                            && (!DAT_UnitsState.selectionContainsEngineersOnly()
                                                && (!(DAT_TileMapState.LogicLayer[DAT_ViewportRenderState.viewportState
                                                              .mouseAtomRefFloorTile]
                                                    & L_STOCKPILE)))) {
                                            targetArea = DAT_TileMapState.PathConnectionLayer[DAT_ViewportRenderState
                                                    .viewportState.mouseAtomRefFloorTile];
                                            combatUnitID = DAT_UnitsState.selectionContainsCombatUnit(1);
                                            selectionArea
                                                = DAT_TileMapState
                                                      .PathConnectionLayer[DAT_UnitsState.units[combatUnitID].tile];
                                            targetUnitID = DAT_UnitsState.getFirstSelectedLadderUnitID();
                                            // ladder, then siege tower, then the climb check, as in the original
                                            if (targetUnitID) {
                                                if ((DAT_TileMapState.WallOwnerLayer[DAT_ViewportRenderState
                                                             .viewportState.mouseAtomRefFloorTile]
                                                        & 7)
                                                        + 1
                                                    != DAT_GameSynchronyState.currentPlayerSlotID) {
                                                    DAT_TileMapState.pendingUnitCommand = 5;
                                                    DAT_TileMapState.cursorOverlayImageBase = 32;
                                                    cursorState = 2;
                                                    DAT_TileMapState.DAT_SelectionIconType = 9;
                                                }
                                            } else if (DAT_UnitsState.units[combatUnitID].unitType
                                                == Map::Units::UT_S_TOWER) {
                                                targetUnitID = DAT_UnitsState.findFreeTileNearby(combatUnitID,
                                                    DAT_ViewportRenderState.viewportState.mouseAtomRefFloorTile);
                                                if (targetUnitID) {
                                                    DAT_TileMapState.pendingUnitCommand = 6;
                                                    DAT_TileMapState.cursorOverlayImageBase = 32;
                                                    DAT_TileMapState.DAT_SelectionIconType = 9;
                                                    cursorState = 2;
                                                    DAT_TileMapState.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                                                } else {
                                                    DAT_TileMapState.pendingUnitCommand = -1;
                                                    DAT_TileMapState.cursorOverlayImageBase = 65;
                                                    DAT_TileMapState.flagAnimationDivisor = 16;
                                                    DAT_TileMapState.cursorOverlayGmID = DE::SHCDE::GM_FLOATS_NEW;
                                                    DAT_TileMapState.DAT_SelectionIconType = 17;
                                                    cursorState = 4;
                                                }
                                            } else {
                                                id = DAT_UnitsState.checkAnySelectedUnitCannotClimb();
                                                // the cannot-climb arm first, as the original lays it out
                                                if (id) {
                                                    id = DAT_PathFindingState
                                                             .calculateCanPlayerUnitsNavigateToAreaFromArea(
                                                                 DAT_GameSynchronyState.currentPlayerSlotID, targetArea,
                                                                 selectionArea, 1);
                                                    if (!id
                                                        && (DAT_TileMapState.WallOwnerLayer[DAT_ViewportRenderState
                                                                    .viewportState.mouseAtomRefFloorTile]
                                                               & 7)
                                                                + 1
                                                            != DAT_GameSynchronyState.currentPlayerSlotID) {
                                                        // the original has the wall range check once, in the
                                                        // attack-ground branch below
                                                        goto wallAttackRange;
                                                    }
                                                } else {
                                                    unitType = DAT_UnitsState.units[combatUnitID].unitType;
                                                    if ((((unitType == Map::Units::UT_S_BATTERINGRAM)
                                                             || (unitType == Map::Units::UT_S_CATAPULT))
                                                            || ((unitType == Map::Units::UT_S_TREBUCHET
                                                                || (((unitType == Map::Units::UT_E_KNIGHT
                                                                         || (unitType == Map::Units::UT_S_TOWER))
                                                                    || (DAT_PathFindingState
                                                                            .calculateCanPlayerUnitsNavigateToAreaFromArea(
                                                                                DAT_GameSynchronyState
                                                                                    .currentPlayerSlotID,
                                                                                targetArea, selectionArea, 0)
                                                                        == 0))))))
                                                        && (id = DAT_UnitsState.selectionContainsShieldmenOnly(),
                                                            id == 0
                                                                && ((DAT_TileMapState.WallOwnerLayer
                                                                            [DAT_ViewportRenderState.viewportState
                                                                                    .mouseAtomRefFloorTile]
                                                                        & 7)
                                                                        + 1
                                                                    != DAT_GameSynchronyState.currentPlayerSlotID))) {
                                                        unitType = DAT_UnitsState.units[combatUnitID].unitType;
                                                        switch (unitType) {
                                                        case Map::Units::UT_E_ARCHER:
                                                        case Map::Units::UT_E_XBOW:
                                                        case Map::Units::UT_A_ARCHER:
                                                        case Map::Units::UT_A_SLINGER:
                                                        case Map::Units::UT_A_HARCHER:
                                                        case Map::Units::UT_A_FIRETHROWER:
                                                            id = -1;
                                                            // unit control 5 goes on to the default's test
                                                            if (DAT_UnitsState.unitControlMode != 5)
                                                                break;
                                                        default:
                                                            if (DAT_GameSynchronyState.currentGameMode
                                                                    != Game::GM_SOLITARY
                                                                && DAT_GameState.mapAndTime.skirmishStrongWalls
                                                                && unitType != Map::Units::UT_S_BATTERINGRAM) {
                                                                // Match-driven: two tests that fall away (three identical arms); they move a register choice later on
                                                                if (cursorState > 12345678) {
                                                                    id = -1;
                                                                } else if (cursorState > 87654321) {
                                                                    id = -1;
                                                                } else {
                                                                    id = -1;
                                                                }
                                                                siegeUnitSelectedUnk = TRUE;
                                                                break;
                                                            }
                                                        // falls through: the rest needs a tile next to the wall
                                                        case Map::Units::UT_S_TOWER:
                                                            id = 100000000;
                                                            if (!DAT_BuildingsState.canUnitReachAdjacentTile(
                                                                    DAT_ViewportRenderState.viewportState
                                                                        .mouseAtomRefFloorTile,
                                                                    combatUnitID))
                                                                id = DAT_UnitsState.selectionHasNoRangedUnits() ? -1
                                                                                                                : 2916;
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
                                                        case Map::Units::UT_S_BALLISTA:
                                                        case Map::Units::UT_S_FBALLISTA:
                                                            id = -1;
                                                        }
                                                        if (DAT_GameState.mapAndTime.skirmishNoRushTicks
                                                            && DAT_GameSynchronyState.currentGameMode
                                                                != Game::GM_SKIRMISH_SINGLE_PLAYER
                                                            && DAT_GameSynchronyState.currentGameMode
                                                                != Game::GM_SOLITARY) {
                                                            id = -1;
                                                        }
                                                        dy = (DAT_ViewportRenderState.viewportState
                                                                     .mouseAtomRefFloorTile
                                                                 - DAT_ViewportRenderState
                                                                     .translationMatrix[DAT_ViewportRenderState
                                                                             .tileTranslationMatrix_YComponent
                                                                                 [DAT_ViewportRenderState.viewportState
                                                                                         .mouseAtomRefFloorTile]]
                                                                     .addXgetTile)
                                                            - DAT_UnitsState.units[combatUnitID].x;
                                                        attackRange
                                                            = DAT_ViewportRenderState.tileTranslationMatrix_YComponent
                                                                  [DAT_ViewportRenderState.viewportState
                                                                          .mouseAtomRefFloorTile]
                                                            - DAT_UnitsState.units[combatUnitID].y;
                                                        if (attackRange * attackRange + dy * dy <= id) {
                                                            lordMayAct = TRUE;
                                                            DAT_TileMapState.pendingUnitCommand = 6;
                                                            DAT_TileMapState.cursorOverlayImageBase = 32;
                                                            DAT_TileMapState.DAT_SelectionIconType = 9;
                                                            cursorState = 2;
                                                            DAT_TileMapState.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            } else {
                                targetArea
                                    = DAT_TileMapState.PathConnectionLayer[DAT_UnitsState.units[targetUnitID].tile];
                                // Match-driven: a test that falls away (two identical arms); keeps the cursor-tile loop
                                // below in the register region before it (0 stays in ebx across the loop head)
                                if (targetUnitID > 12345678) {
                                    id = DAT_UnitsState.selectionContainsCombatUnit(1);
                                } else {
                                    id = DAT_UnitsState.selectionContainsCombatUnit(1);
                                }
                                selectionArea = DAT_TileMapState.PathConnectionLayer[DAT_UnitsState.units[id].tile];
                                // Match-driven: no code; selectionArea is stored to its stack slot here, in front of
                                // the push for the siege engine check, as in the original
                                _ReadWriteBarrier();
                                if (DAT_UnitsState.selectionHasUnmannedSiegeEngine(targetUnitID)) {
                                    if (DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                                            DAT_GameSynchronyState.currentPlayerSlotID, targetArea, selectionArea, 1)) {
                                        DAT_TileMapState.pendingUnitCommand = 3;
                                        DAT_TileMapState.cursorOverlayImageBase = -3;
                                        DAT_UnitsState.units[targetUnitID].cursorOverlayType = 2;
                                        DAT_TileMapState.instructionTargetUnitID = targetUnitID;
                                        cursorState = -1;
                                    }
                                } else if (!DAT_UnitsState.selectionHasShieldOrSiegeMobileUnits()) {
                                    switch (DAT_UnitsState.units[id].unitType) {
                                    case Map::Units::UT_E_ARCHER:
                                    case Map::Units::UT_E_XBOW:
                                    case Map::Units::UT_A_ARCHER:
                                    case Map::Units::UT_A_HARCHER:
                                    case Map::Units::UT_S_FBALLISTA:
                                        attackRange = 2916;
                                        break;
                                    case Map::Units::UT_A_SLINGER:
                                        attackRange = 484;
                                        break;
                                    case Map::Units::UT_A_FIRETHROWER:
                                        attackRange = 121;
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
                                    default:
                                        attackRange = 100000000;
                                        dy = DAT_UnitsState.canAUnitClimb();
                                        dy = DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                                            DAT_UnitsState.units[id].owner, targetArea, selectionArea, dy);
                                        if (!dy
                                            && (!DAT_UnitsState.selectionContainsOnlyArabAssassins()
                                                || (!DAT_PathFindingState.calculateCanReachUsingCachedAreaLogic(
                                                    DAT_UnitsState.units[targetUnitID].tile,
                                                    DAT_UnitsState.units[id].tile)))) {
                                            attackRange = DAT_UnitsState.selectionHasNoRangedUnits();
                                            // -1 when no selected unit has a ranged attack, else 2916
                                            attackRange = attackRange ? -1 : 2916;
                                        }
                                    }
                                    dy = DAT_UnitsState.units[id].y - DAT_UnitsState.units[targetUnitID].y;
                                    int const dx = DAT_UnitsState.units[id].x - DAT_UnitsState.units[targetUnitID].x;
                                    // in range of the unit under the mouse
                                    if (dx * dx + dy * dy <= attackRange) {
                                        if (DAT_UnitsState.getSelectedEngineerCarryingResource()) {
                                            DAT_TileMapState.pendingUnitCommand = 11;
                                        } else {
                                            lordMayAct = TRUE;
                                            DAT_TileMapState.pendingUnitCommand = 10;
                                        }
                                        DAT_TileMapState.cursorOverlayImageBase = 32;
                                        DAT_TileMapState.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                                        DAT_TileMapState.attackTargetUnitID = targetUnitID;
                                        DAT_TileMapState.attackTargetUnitUID = DAT_UnitsState.units[targetUnitID].uid;
                                        DAT_TileMapState.DAT_SelectionIconType = 9;
                                        cursorState = 2;
                                    }
                                }
                            }
                        } else if (DAT_UnitsState.unitControlMode == 20) {
                            targetUnitID = DAT_UnitsState.getSelectedEngineerCarryingResource();
                            DAT_TileMapState.pendingUnitCommand = 0;
                            DAT_TileMapState.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                            DAT_TileMapState.cursorOverlayImageBase = 32;
                            DAT_TileMapState.attackTargetUnitID = 0;
                            // Match-driven: two tests that fall away (three identical arms); they move a register choice later on
                            if (targetUnitID > 12345678) {
                                DAT_TileMapState.attackTargetUnitUID = 0;
                            } else if (targetUnitID > 87654321) {
                                DAT_TileMapState.attackTargetUnitUID = 0;
                            } else {
                                DAT_TileMapState.attackTargetUnitUID = 0;
                            }
                            cursorState = -1;
                            DAT_DirectionAlgorithmState.calculatePreferredRelativeOrientation(
                                DAT_UnitsState.units[targetUnitID].x, DAT_UnitsState.units[targetUnitID].y,
                                DAT_ViewportRenderState.viewportState.mouseX,
                                DAT_ViewportRenderState.viewportState.mouseY);
                            if (DAT_DirectionAlgorithmState.orientation == 15
                                || (!DAT_ViewportRenderState.viewportState.mouseX
                                    && (!DAT_ViewportRenderState.viewportState.mouseY))) {
                                DAT_TileMapState.pendingUnitCommand = -1;
                                DAT_TileMapState.cursorOverlayImageBase = 65;
                                DAT_TileMapState.flagAnimationDivisor = 16;
                                DAT_TileMapState.cursorOverlayGmID = DE::SHCDE::GM_FLOATS_NEW;
                                cursorState = 4;
                            } else {
                                int const direction
                                    = (int)((DAT_DirectionAlgorithmState.orientation - DAT_TileMapState.mapOrientation)
                                          + 12)
                                    % 8;
                                DAT_UnitsState.units[targetUnitID].cursorDirectionOverlay = (short)direction + 1;
                            }
                        } else if (DAT_UnitsState.unitControlMode == 5) {
                            // the attack-ground arm before the other modes, as the original lays it out
                            attackGround = TRUE;
                            combatUnitID = DAT_UnitsState.selectionContainsCombatUnit(1);
                            // the building arm first, as the original lays it out
                            if (DAT_ViewportRenderState.viewportState.mouseRayBuildingID) {
                                id = DAT_ViewportRenderState.viewportState.mouseRayBuildingID;
                                targetUnitID = DAT_UnitsState.getFirstSelectedSiegeEngineID();
                                BOOLEnum attackable = TRUE;
                                if (!targetUnitID) {
                                    check = DAT_BuildingsState.getBuildingHasHealthProperty(
                                        id, DAT_UnitsState.units[combatUnitID].tile);
                                    // fixme: the original asks getBuildingHasHealthProperty a second time
                                    if (!check
                                        && (!DAT_BuildingsState.getBuildingHasHealthProperty(
                                                id, DAT_UnitsState.units[combatUnitID].tile)
                                            || (!DAT_UnitsState.selectionHasMixedAssaultAndInfantry()))) {
                                        // not attackable: on to the ground range check below
                                        attackable = FALSE;
                                    }
                                }
                                if (attackable
                                    && DAT_BuildingsState.buildings[id].buildingType != Map::Buildings::BT_KILLINGPIT
                                    && (!DAT_UnitsState.selectionHasShieldOrSiegeTower()
                                        && (!DAT_UnitsState.selectionContainsEngineersOnly()))) {
                                    // the original has the building range check once, in the unit attack checks above
                                    goto buildingAttackRange;
                                }
                            } else {
                                if (DAT_ViewportRenderState.viewportState.mouseAtomRefFloorTile
                                    && (DAT_TileMapState
                                            .LogicLayer[DAT_ViewportRenderState.viewportState.mouseAtomRefFloorTile]
                                        & (L_KEEP_NON_MANOR_HOUSE | L_CRENEL | L_WALL_OR_GATEHOUSE))
                                    && (check = DAT_UnitsState.selectionContainsEngineersOnly(),
                                        !check
                                            && (!(DAT_TileMapState.LogicLayer[DAT_ViewportRenderState.viewportState
                                                          .mouseAtomRefFloorTile]
                                                & L_STOCKPILE)))) {
                                    // the original has this block once; the unit attack checks above jump here for a
                                    // wall
                                wallAttackRange:
                                    unitType = DAT_UnitsState.units[combatUnitID].unitType;
                                    switch (unitType) {
                                    case Map::Units::UT_E_ARCHER:
                                    case Map::Units::UT_E_XBOW:
                                    case Map::Units::UT_A_ARCHER:
                                    case Map::Units::UT_A_SLINGER:
                                    case Map::Units::UT_A_HARCHER:
                                        id = -1;
                                        // unit control 5 goes on to the default's test
                                        if (DAT_UnitsState.unitControlMode != 5)
                                            break;
                                    default:
                                        if (DAT_GameSynchronyState.currentGameMode == Game::GM_SOLITARY
                                            || !DAT_GameState.mapAndTime.skirmishStrongWalls
                                            || unitType == Map::Units::UT_S_BATTERINGRAM) {
                                            id = 100000000;
                                            attackRange = DAT_BuildingsState.canUnitReachAdjacentTile(
                                                DAT_ViewportRenderState.viewportState.mouseAtomRefFloorTile,
                                                combatUnitID);
                                            if (!attackRange) {
                                                id = DAT_UnitsState.selectionHasNoRangedUnits();
                                                // -1 or 2916, as above
                                                id = id ? -1 : 2916;
                                            }
                                        } else {
                                            id = -1;
                                            // Match-driven: tests that fall away (three identical arms); two more
                                            // stack references put siegeUnitSelectedUnk in the slot below targetArea /
                                            // buildingTarget, as in the original
                                            if (cursorState > 12345678) {
                                                siegeUnitSelectedUnk = TRUE;
                                            } else if (cursorState > 87654321) {
                                                siegeUnitSelectedUnk = TRUE;
                                            } else {
                                                siegeUnitSelectedUnk = TRUE;
                                            }
                                        }
                                        break;
                                    case Map::Units::UT_S_BALLISTA:
                                    case Map::Units::UT_A_FIRETHROWER:
                                    case Map::Units::UT_S_FBALLISTA:
                                        id = -1;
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
                                        attackRange = DAT_BuildingsState.canUnitReachAdjacentTile(
                                            DAT_ViewportRenderState.viewportState.mouseAtomRefFloorTile, combatUnitID);
                                        if (!attackRange) {
                                            id = DAT_UnitsState.selectionHasNoRangedUnits();
                                            // -1 or 2916, as above
                                            id = id ? -1 : 2916;
                                        }
                                        break;
                                    }
                                    if (DAT_GameState.mapAndTime.skirmishNoRushTicks
                                        && DAT_GameSynchronyState.currentGameMode != Game::GM_SKIRMISH_SINGLE_PLAYER
                                        && DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY) {
                                        id = -1;
                                    }
                                    dy = (DAT_ViewportRenderState.viewportState.mouseAtomRefFloorTile
                                             - DAT_ViewportRenderState
                                                 .translationMatrix[DAT_ViewportRenderState
                                                         .tileTranslationMatrix_YComponent[DAT_ViewportRenderState
                                                                 .viewportState.mouseAtomRefFloorTile]]
                                                 .addXgetTile)
                                        - DAT_UnitsState.units[combatUnitID].x;
                                    attackRange = DAT_ViewportRenderState.tileTranslationMatrix_YComponent
                                                      [DAT_ViewportRenderState.viewportState.mouseAtomRefFloorTile]
                                        - DAT_UnitsState.units[combatUnitID].y;
                                    if (attackRange * attackRange + dy * dy <= id) {
                                        lordMayAct = TRUE;
                                        DAT_TileMapState.pendingUnitCommand = 6;
                                        DAT_TileMapState.cursorOverlayImageBase = 32;
                                        DAT_TileMapState.DAT_SelectionIconType = 9;
                                        cursorState = 2;
                                        DAT_TileMapState.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                                        // in range: the original leaves the checks here, whichever branch jumped in
                                        goto moveToTile;
                                    }
                                    // out of range, entered from the unit attack checks: back to the move-to-tile block
                                    if (!attackGround)
                                        goto moveToTile;
                                }
                            }
                        groundAttackRange:
                            switch (DAT_UnitsState.units[combatUnitID].unitType) {
                            case Map::Units::UT_E_ARCHER:
                            case Map::Units::UT_E_XBOW:
                            case Map::Units::UT_A_ARCHER:
                            case Map::Units::UT_A_HARCHER:
                            case Map::Units::UT_S_FBALLISTA:
                                // Match-driven: two tests that fall away (three identical arms); attackRange2 is served
                                // first at register colouring and takes eax, as in the original
                                if ((int)unused > 12345678) {
                                    attackRange2 = 2916;
                                } else if ((int)unused > 87654321) {
                                    attackRange2 = 2916;
                                } else {
                                    attackRange2 = 2916;
                                }
                                break;
                            // slinger and firethrower before the default, in the original's case order
                            case Map::Units::UT_A_SLINGER:
                                attackRange2 = 484;
                                break;
                            case Map::Units::UT_A_FIRETHROWER:
                                attackRange2 = 121;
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
                                // Match-driven: two tests that fall away (three identical arms); extra uses at register
                                // colouring
                                if ((int)unused > 12345678) {
                                    attackRange2 = 4900;
                                } else if ((int)unused > 87654321) {
                                    attackRange2 = 4900;
                                } else {
                                    attackRange2 = 4900;
                                }
                            }
                            attackRange
                                = DAT_ViewportRenderState.viewportState.mouseX - DAT_UnitsState.units[combatUnitID].x;
                            id = DAT_ViewportRenderState.viewportState.mouseY - DAT_UnitsState.units[combatUnitID].y;
                            // the attack cursor written out here as well as in the arm below: a goto into that copy
                            // loses the original's layout, which has this one right after the range test
                            if (id * id + attackRange * attackRange <= attackRange2) {
                                DAT_TileMapState.pendingUnitCommand = 0;
                                DAT_TileMapState.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                                DAT_TileMapState.cursorOverlayImageBase = 32;
                                DAT_TileMapState.DAT_SelectionIconType = 9;
                                DAT_TileMapState.attackTargetUnitID = 0;
                                DAT_TileMapState.attackTargetUnitUID = 0;
                                cursorState = 2;
                            } else {
                                DAT_TileMapState.pendingUnitCommand = -1;
                                DAT_TileMapState.cursorOverlayImageBase = 65;
                                DAT_TileMapState.flagAnimationDivisor = 16;
                                DAT_TileMapState.cursorOverlayGmID = DE::SHCDE::GM_FLOATS_NEW;
                                DAT_TileMapState.DAT_SelectionIconType = 17;
                                cursorState = 4;
                            }
                        } else {
                            if (DAT_UnitsState.unitControlMode == 22) {
                                DAT_TileMapState.pendingUnitCommand = -1;
                                DAT_TileMapState.cursorOverlayImageBase = 65;
                                DAT_TileMapState.flagAnimationDivisor = 16;
                                DAT_TileMapState.cursorOverlayGmID = DE::SHCDE::GM_FLOATS_NEW;
                                DAT_TileMapState.DAT_SelectionIconType = 17;
                                cursorState = 4;
                                id = DAT_UnitsState.selectionContainsCombatUnit(1);
                                switch (DAT_UnitsState.units[id].unitType) {
                                case Map::Units::UT_E_ARCHER:
                                case Map::Units::UT_E_XBOW:
                                case Map::Units::UT_A_ARCHER:
                                case Map::Units::UT_A_HARCHER:
                                case Map::Units::UT_S_FBALLISTA:
                                    attackRange = 2916;
                                    break;
                                // slinger and firethrower before the default, in the original's case order
                                case Map::Units::UT_A_SLINGER:
                                    attackRange = 484;
                                    break;
                                case Map::Units::UT_A_FIRETHROWER:
                                    attackRange = 121;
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
                                }
                                int const mouseDx
                                    = DAT_ViewportRenderState.viewportState.mouseX - DAT_UnitsState.units[id].x;
                                int const mouseDy
                                    = DAT_ViewportRenderState.viewportState.mouseY - DAT_UnitsState.units[id].y;
                                // out of range (the sum on the left, as in the original): the no-entry cursor stays
                                if (mouseDy * mouseDy + mouseDx * mouseDx > attackRange)
                                    goto moveToTile;
                                // Match-driven: no code; this exit gets a block of its own, so the attack cursor block
                                // below joins the register region of the unit control test and the constant 1 stays
                                // in ebp for the selectionContainsCombatUnit(1) call above, as in the original
                                _ReadWriteBarrier();
                            }
                            DAT_TileMapState.pendingUnitCommand = 0;
                            DAT_TileMapState.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                            DAT_TileMapState.cursorOverlayImageBase = 32;
                            DAT_TileMapState.DAT_SelectionIconType = 9;
                            DAT_TileMapState.attackTargetUnitID = 0;
                            DAT_TileMapState.attackTargetUnitUID = 0;
                            cursorState = 2;
                        }
                    }
                    // every cursor check ends here, also the jumps from inside the loops and switches above. Only the
                    // attack checks (and unit control 4) can leave the cursor unset, so the block runs for those alone
                moveToTile:
                    if (cursorState == -2 && !DAT_MouseState.selectionBoxMode) {
                        DAT_MouseState.setupHitBox(4, 4);
                        targetUnitID = DAT_UnitsState.getUnitInHitBox(Map::Units::Selection::UHBF_OWN_SELECTABLE);
                        if (targetUnitID && DAT_UnitsState.units[targetUnitID].isSelected == 0) {
                            cursorState = 0;
                        } else if (targetUnitID && targetUnitID == DAT_UnitsState.doubleClickCandidateUnitID
                            && (timeGetTime() - DAT_UnitsState.timePreviousDoubleClick < 500)
                            && DAT_MouseState.leftClickStart) {
                            DAT_00b98424 = 0;
                            DAT_UnitsState.deselectAllUnitsOneByOne();
                            DAT_UnitsState.queueEscapeCommand();
                            DAT_UnitsState.selectAllUnitsOfTypeForPlayer(
                                DAT_UnitsState.units[targetUnitID].owner, DAT_UnitsState.units[targetUnitID].unitType);
                            DAT_UnitsState.createTribeFromSelectedUnits();
                            DAT_UnitsState.doubleClickCandidateUnitID = 0;
                            return;
                        } else if (!DAT_ViewportRenderState.viewportState.cursorTile) {
                            DAT_TileMapState.pendingUnitCommand = -1;
                            DAT_TileMapState.cursorOverlayImageBase = 65;
                            DAT_TileMapState.flagAnimationDivisor = 16;
                            DAT_TileMapState.cursorOverlayGmID = DE::SHCDE::GM_FLOATS_NEW;
                            DAT_TileMapState.DAT_SelectionIconType = 17;
                            cursorState = 4;
                        } else {
                            // at most two passes: the second moves the cursor to the campground, when a lord is
                            // selected, nothing can reach the cursor tile and that tile is a manor house
                            BOOLEnum secondPass = FALSE;
                            // a while loop: secondPass is set before the pass's last exit test (and read after the
                            // loop), which a for loop's increment would not do
                            for (;;) {
                                int const blocked
                                    = DAT_TileMapState.LogicLayer[DAT_ViewportRenderState.viewportState.cursorTile]
                                    & (L_KEEP_NON_MANOR_HOUSE | L_WALL_OR_GATEHOUSE);
                                targetArea = DAT_TileMapState
                                                 .PathConnectionLayer[DAT_ViewportRenderState.viewportState.cursorTile];
                                canReach = FALSE;
                                canMove = TRUE;
                                id = DAT_UnitsState.selectionContainsCombatUnit(1);
                                if (id > 0) {
                                    int const unitTile = DAT_UnitsState.units[id].tile;
                                    dword toArea = DAT_TileMapState.PathConnectionLayer[unitTile];
                                    if ((DAT_TileMapState.LogicLayer[unitTile] & L_MOAT)) {
                                        toArea = DAT_PathFindingState.canNavigateFunctionReturnsArea(
                                            DAT_UnitsState.units[id].owner, targetArea, DAT_UnitsState.units[id].x,
                                            DAT_UnitsState.units[id].y);
                                    }
                                    if (DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                                            DAT_GameSynchronyState.currentPlayerSlotID, targetArea, toArea,
                                            DAT_UnitsState.canAUnitClimb())) {
                                        canReach = TRUE;
                                    }
                                }
                                if (DAT_UnitsState.isTowerTileOvercrowdedByCurrentPlayer(
                                        DAT_ViewportRenderState.viewportState.cursorTile)) {
                                    canReach = FALSE;
                                    canMove = FALSE;
                                }
                                if (!DAT_UnitsState.selectionHasMovableNonSiegeUnit()) {
                                    canReach = FALSE;
                                    canMove = FALSE;
                                }
                                if (DAT_UnitsState.selectionHasMixedAssaultAndInfantry()) {
                                    int const mouseTileY = DAT_ViewportRenderState
                                                               .tileTranslationMatrix_YComponent[DAT_ViewportRenderState
                                                                       .viewportState.mouseAtomRefFloorTile];
                                    int const mouseTileX = DAT_ViewportRenderState.viewportState.mouseAtomRefFloorTile
                                        - DAT_ViewportRenderState.translationMatrix[mouseTileY].addXgetTile;
                                    if (blocked
                                        || !DAT_PathFindingState.calculatePathKeepAndWallsGatesNotAllowed(
                                            DAT_UnitsState.units[id].x, DAT_UnitsState.units[id].y, mouseTileX,
                                            mouseTileY, 100000)) {
                                        canReach = FALSE;
                                    }
                                }
                                if (!DAT_UnitsState.getSelectedLordIDIfOwnedByCurrentPlayer())
                                    break;
                                if (canReach)
                                    break;
                                if (lordMayAct)
                                    break;
                                if (secondPass)
                                    break;
                                secondPass = TRUE;
                                int const manorID
                                    = DAT_TileMapState.BuildingLayer[DAT_ViewportRenderState.viewportState.cursorTile];
                                if ((manorID == 0)
                                    || (DAT_BuildingsState.buildings[manorID].buildingType
                                        != Map::Buildings::BT_MANORHOUSE))
                                    break;
                                DAT_ViewportRenderState.viewportState.cursorTile
                                    = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                          .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                          .tileEntry;
                                DAT_ViewportRenderState.viewportState.mouseX
                                    = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                          .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                          .xEntry;
                                DAT_ViewportRenderState.viewportState.mouseY
                                    = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                          .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                          .yEntry;
                            }
                            if (DAT_UnitsState.selectionContainsOnlyArabAssassins()
                                && DAT_PathFindingState.calculateCanReachUsingCachedAreaLogic(
                                    DAT_ViewportRenderState.viewportState.cursorTile, DAT_UnitsState.units[id].tile)) {
                                canReach = TRUE;
                            }
                            if (!canReach) {
                                if (canMove
                                    && (DAT_TileMapState.LogicLayer[DAT_UnitsState.units[id].tile]
                                        & (L_KEEP_NON_MANOR_HOUSE | L_WALL_OR_GATEHOUSE))
                                    && DAT_PathFindingState.isUnitConfinedToWallsOrKeep(id)
                                    && DAT_PathFindingState.findCrossAreaBridgeTileToTarget(id,
                                        DAT_ViewportRenderState.viewportState.mouseX,
                                        DAT_ViewportRenderState.viewportState.mouseY)) {
                                    clickCursor = 2;
                                    cursorState = clickCursor;
                                    // a bridge path: the original skips the lord check
                                    goto handleMouseButtons;
                                }
                                DAT_TileMapState.pendingUnitCommand = -10;
                                DAT_TileMapState.cursorOverlayImageBase = 65;
                                DAT_TileMapState.flagAnimationDivisor = 16;
                                DAT_TileMapState.cursorOverlayGmID = DE::SHCDE::GM_FLOATS_NEW;
                                // NoEntry-Icon under mouse
                                DAT_TileMapState.DAT_SelectionIconType = 17;
                                clickCursor = 4;
                            } else if (DAT_ViewportRenderState.viewportState.isCursorOnWallOrKeep == 1) {
                                DAT_TileMapState.pendingUnitCommand = -1;
                                DAT_TileMapState.cursorOverlayImageBase = 181;
                                DAT_TileMapState.cursorOverlayGmID = DE::SHCDE::GM_FLOATS_NEW;
                                DAT_TileMapState.flagAnimationDivisor = 16;
                                // MoveTo-Icon under mouse
                                DAT_TileMapState.DAT_SelectionIconType = 1;
                                clickCursor = 4;
                            } else {
                                clickCursor = 2;
                            }
                            cursorState = clickCursor;
                            targetUnitID = DAT_UnitsState.getSelectedLordIDIfOwnedByCurrentPlayer();
                            if (targetUnitID && canReach && !lordMayAct) {
                                id = DAT_TileMapState.BuildingLayer[DAT_ViewportRenderState.viewportState.cursorTile];
                                if (id != 0) {
                                    // an int, and the keep arm second: the original compares the widened type and lays
                                    // the campground arm out first
                                    int const lordBuildingType = DAT_BuildingsState.buildings[id].buildingType;
                                    if (lordBuildingType >= Map::Buildings::BT_MANORHOUSE) {
                                        if (lordBuildingType > Map::Buildings::BT_KEEPFIVE) {
                                            if (lordBuildingType == Map::Buildings::BT_CAMPGROUND && secondPass
                                                && DAT_BuildingsState.buildings[id].owner
                                                    == DAT_GameSynchronyState.currentPlayerSlotID) {
                                                lordMayAct = TRUE;
                                                // the lord sent to his own campground: no lord check, the command at
                                                // once
                                                if (DAT_MouseState.leftClickStart) {
                                                    goto issueCommand;
                                                }
                                            }
                                        } else if (DAT_BuildingsState.buildings[id].owner
                                            == DAT_GameSynchronyState.currentPlayerSlotID) {
                                            lordMayAct = TRUE;
                                        }
                                    }
                                }
                            }
                        }
                    }
                    targetUnitID = DAT_UnitsState.getSelectedLordIDIfOwnedByCurrentPlayer();
                    if ((targetUnitID) && (!lordMayAct)) {
                        DAT_TileMapState.pendingUnitCommand = -1;
                        DAT_TileMapState.cursorOverlayImageBase = 65;
                        DAT_TileMapState.flagAnimationDivisor = 16;
                        DAT_TileMapState.cursorOverlayGmID = DE::SHCDE::GM_FLOATS_NEW;
                        DAT_TileMapState.DAT_SelectionIconType = 17;
                        clickCursor = 4;
                        cursorState = clickCursor;
                        // leaves like the bridge path above
                        goto handleMouseButtons;
                    }
                    clickCursor = cursorState;
                handleMouseButtons:
                    if (DAT_MouseState.leftClickStart) {
                        DAT_00b98424 = 1;
                        if (((!clickCursor)
                                || (((clickCursor == 2 && (!DAT_TileMapState.cursorOverlayImageBase))
                                    && (DAT_UnitsState.unitControlMode != 5))))
                            && DAT_TileMapState.pendingUnitCommand != 3 && DAT_TileMapState.pendingUnitCommand != 4) {
                            DAT_MouseState.beginPointSelectionBox();
                            targetUnitID = DAT_UnitsState.getUnitInHitBox(Map::Units::Selection::UHBF_OWN_SELECTABLE);
                            if (targetUnitID) {
                                DAT_UnitsState.selectFirstUnitInDragBoxAnyPlayer();
                                DAT_UnitsState.deselectAllUnitsOneByOne();
                                DAT_UnitsState.queueEscapeCommand();
                                DAT_MouseState.beginPointSelectionBox();
                                DAT_UnitsState.selectFirstUnitInDragBoxAnyPlayer();
                                DAT_UnitsState.doubleClickCandidateUnitID = -1;
                                if (DAT_UnitsState.totalUnitsInSelection > 0) {
                                    DAT_UnitsState.doubleClickCandidateUnitID = 0;
                                }
                                DAT_MouseState.selectionBoxState = 1;
                                DAT_MouseState.extendSelectionBoxToMouse();
                                DAT_UnitsState.pendingUnitControlMode = 1;
                                DAT_UnitsState.unitControlMode = 1;
                                DAT_TileMapState.pendingUnitCommand = 0;
                                DAT_TileMapState.cursorOverlayImageBase = 0;
                                DAT_TileMapState.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                                DAT_TileMapState.unitSelectionMode = 0;
                            }
                        }
                        DAT_TileMapState.clickTileX = DAT_ViewportRenderState.viewportState.mouseX;
                        DAT_TileMapState.instructionTargetX = DAT_ViewportRenderState.viewportState.mouseX;
                        DAT_TileMapState.clickTileY = DAT_ViewportRenderState.viewportState.mouseY;
                        DAT_TileMapState.instructionTargetY = DAT_ViewportRenderState.viewportState.mouseY;
                    } else if ((DAT_MouseState.leftClickState) && (DAT_00b98424)) {
                        DAT_UnitsState.getUnitTypeOfFirstSelectedUnit();
                        if (DAT_MouseState.selectionBoxMode) {
                            DAT_MouseState.extendSelectionBoxToMouse();
                            if (DAT_MouseState.selectionBoxState != 0) {
                                if (!DAT_ModifierKeyState.shift) {
                                    DAT_UnitsState.deselectAllUnitsOneByOne();
                                    DAT_UnitsState.queueEscapeCommand();
                                }
                                DAT_UnitsState.pendingUnitControlMode = 1;
                                DAT_UnitsState.unitControlMode = 1;
                                DAT_TileMapState.pendingUnitCommand = 0;
                                DAT_TileMapState.cursorOverlayImageBase = 0;
                                DAT_TileMapState.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                                DAT_TileMapState.unitSelectionMode = DAT_ModifierKeyState.shift ? 3 : 0;
                                DAT_GameCore.menuSwitchDelay = -1;
                                if (DAT_UnitsState.totalUnitsInSelection <= 0
                                    || DAT_MouseState.leftClickStartMoment == -1
                                    || (int)(now - DAT_MouseState.leftClickStartMoment) > 200) {
                                    if (DAT_TileMapState.unitSelectionMode != 3) {
                                        DAT_UnitsState.applyDragBoxSelectionByPriority();
                                    } else {
                                        DAT_UnitsState.selectUnitsInDragBoxForCurrentPlayer();
                                    }
                                }
                            }
                        }
                    } else if (DAT_MouseState.draggingStopped) {
                        clickStarted = DAT_00b98424;
                        DAT_00b98424 = 0;
                        if (clickStarted) {
                            targetUnitID = DAT_UnitsState.getSelectedLordIDIfOwnedByCurrentPlayer();
                            if ((targetUnitID) && (!lordMayAct)) {
                                DAT_MouseState.resetMouseCursorState();
                                // the original jumps to the cursor switch here and lays the command out behind the
                                // lord check; without the goto the command comes first
                                goto cursorOverlay;
                            } else {
                            issueCommand:
                                BOOLEnum setRallying = FALSE;
                                DAT_MouseState.resetMouseCursorState();
                                switch (DAT_UnitsState.unitControlMode) {
                                case 1:
                                    if (DAT_TileMapState.pendingUnitCommand == -10) {
                                        if (siegeUnitSelectedUnk) {
                                            DAT_BottomLeftTextDisplayState.setBottomLeftTextDisplayText(
                                                1, DE::SHCDE::TEXT_MISC2, 0, 0, 105, 2000);
                                            break;
                                        }
                                    } else {
                                        if (DAT_TileMapState.pendingUnitCommand == 11) {
                                            DAT_UnitsState.unitControlMode = DAT_UnitsState.pendingUnitControlMode;
                                            // the original has this command once, for both unit controls
                                            goto engineerTileCommand;
                                        }
                                        if (DAT_TileMapState.pendingUnitCommand == 10) {
                                            if ((DAT_TileMapState.attackTargetUnitID)
                                                && (DAT_TileMapState.attackTargetUnitUID
                                                    == DAT_UnitsState.units[DAT_TileMapState.attackTargetUnitID].uid)) {
                                                DAT_UnitsState.queueDisbandAndAttackCommand5Params(
                                                    DAT_TribesState.DAT_CurrentTribeID,
                                                    Map::Units::UIT_UNIT_ATTACK_UNIT,
                                                    DAT_TileMapState.attackTargetUnitID,
                                                    DAT_TileMapState.attackTargetUnitUID, 0);
                                                DAT_TribesState.playUnitCombatSpeechForTarget(
                                                    DAT_TribesState.DAT_CurrentTribeID,
                                                    DAT_TileMapState.attackTargetUnitID);
                                            }
                                            DAT_TileMapState.cursorOverlayImageBase = 0;
                                            DAT_TileMapState.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                                            break;
                                        }
                                        if (DAT_TileMapState.pendingUnitCommand == 12) {
                                            DAT_UnitsState.queueDisbandAndAttackCommand4Params(
                                                DAT_TribesState.DAT_CurrentTribeID, Map::Units::UIT_LIGHT_PITCH,
                                                DAT_ViewportRenderState.viewportState.cursorPitchDitchID,
                                                DAT_TileMapState
                                                    .pitchDitches[DAT_ViewportRenderState.viewportState
                                                            .cursorPitchDitchID]
                                                    .uid);
                                            DAT_TribesState.playArcherCommandSpeech(DAT_TribesState.DAT_CurrentTribeID);
                                            break;
                                        }
                                        if (DAT_TileMapState.pendingUnitCommand == 1) {
                                            commandType = Map::Units::UIT_ATTACK_BUILDING;
                                            // the original has this command once, for both unit controls
                                            goto buildingCommand;
                                        }
                                        if (DAT_TileMapState.pendingUnitCommand == 2) {
                                            int const buildingID
                                                = DAT_ViewportRenderState.viewportState.mouseRayBuildingID;
                                            DAT_UnitsState.queueDisbandAndAttackCommand4Params(
                                                DAT_TribesState.DAT_CurrentTribeID,
                                                Map::Units::UIT_ASSIGN_ENGINEERS_TO_BUILDING, buildingID,
                                                DAT_BuildingsState.buildings[buildingID].uid);
                                            if ((DAT_BuildingsState.buildings[buildingID].buildingType
                                                    != Map::Buildings::BT_OILSMELTER)
                                                || (DAT_UnitsState.returnFirstSelectedEngineer() == 0))
                                                break;
                                            if (DAT_BuildingsState.buildings[buildingID].currentEmployeeCount == 0) {
                                                DAT_SFXState.playUnitSpeechEffect(28);
                                            } else {
                                                DAT_SFXState.playUnitSpeechEffect(29);
                                            }
                                        } else if (DAT_TileMapState.pendingUnitCommand == 3) {
                                            DAT_UnitsState.queueDisbandAndAttackCommand4Params(
                                                DAT_TribesState.DAT_CurrentTribeID, Map::Units::UIT_MAN_SIEGE_EQUIPMENT,
                                                DAT_TileMapState.instructionTargetUnitID,
                                                DAT_UnitsState.units[DAT_TileMapState.instructionTargetUnitID].uid);
                                            DAT_SFXState.playUnitSpeechEffect(20);
                                        } else if (DAT_TileMapState.pendingUnitCommand == 4) {
                                            DAT_UnitsState.queueDisbandAndAttackCommand5Params(
                                                DAT_TribesState.DAT_CurrentTribeID,
                                                Map::Units::UIT_EXIT_SIEGE_EQUIPMENT,
                                                DAT_TileMapState.instructionTargetUnitID,
                                                DAT_UnitsState.units[DAT_TileMapState.instructionTargetUnitID].uid, 0);
                                            DAT_SFXState.playUnitSpeechEffect(22);
                                        } else {
                                            if (DAT_TileMapState.pendingUnitCommand == 5) {
                                                DAT_UnitsState.queueDisbandAndAttackCommand3Params(
                                                    DAT_TribesState.DAT_CurrentTribeID, Map::Units::UIT_SET_LADDER,
                                                    DAT_ViewportRenderState.viewportState.mouseAtomRefFloorTile);
                                                DAT_TribesState.playWorkCommandSpeech(
                                                    DAT_TribesState.DAT_CurrentTribeID);
                                                break;
                                            }
                                            if (DAT_TileMapState.pendingUnitCommand == 6) {
                                                commandType = Map::Units::UIT_ATTACK_WALL;
                                                // the original has this command once, for both pending commands
                                                goto tileCommand;
                                            }
                                            if ((DAT_ViewportRenderState.viewportState.enemyMoatAtCursor)
                                                && (DAT_UnitsState.selectionHasFootSoldiers())) {
                                                DAT_UnitsState.queueDisbandAndAttackCommand5Params(
                                                    DAT_TribesState.DAT_CurrentTribeID, Map::Units::UIT_FILL_MOAT,
                                                    DAT_ViewportRenderState.viewportState.mouseX,
                                                    DAT_ViewportRenderState.viewportState.mouseY, 1000);
                                                DAT_TribesState.playUnitSelectSpeech(
                                                    DAT_TribesState.DAT_CurrentTribeID);
                                                break;
                                            }
                                            if ((DAT_ViewportRenderState.viewportState.diggableMoatAtCursor)
                                                && (DAT_UnitsState.selectionHasFootSoldiers())) {
                                                DAT_UnitsState.queueDisbandAndAttackCommand5Params(
                                                    DAT_TribesState.DAT_CurrentTribeID, Map::Units::UIT_DIG_MOAT,
                                                    DAT_ViewportRenderState.viewportState.mouseX,
                                                    DAT_ViewportRenderState.viewportState.mouseY, 1000);
                                                DAT_TribesState.playUnitSelectSpeech(
                                                    DAT_TribesState.DAT_CurrentTribeID);
                                                break;
                                            }
                                            if (DAT_ModifierKeyState.shift) {
                                                // rallying with the shift key
                                                if (DAT_TribesState.patrolButtonPressed) {
                                                    setRallying = TRUE;
                                                    // signed, as the original compares it (jge)
                                                    if ((int)DAT_TribesState.rallyCount >= 10) {
                                                        DAT_TribesState.rallyCount = 9;
                                                    } else {
                                                        if (DAT_TribesState.rallyCount == 1) {
                                                            DAT_UnitsState.giveMoveCommand(
                                                                DAT_TribesState.DAT_CurrentTribeID,
                                                                DAT_ViewportRenderState.viewportState.mouseX,
                                                                DAT_ViewportRenderState.viewportState.mouseY,
                                                                DAT_TribesState.patrolButtonPressed, 1);
                                                            ++DAT_TribesState.rallyCount;
                                                            break;
                                                        }
                                                    }
                                                } else {
                                                    if ((int)DAT_TribesState.rallyCount >= 10) {
                                                        DAT_TribesState.rallyCount = 9;
                                                    } else if (DAT_TribesState.rallyCount == 1) {
                                                        DAT_UnitsState.giveMoveCommand(
                                                            DAT_TribesState.DAT_CurrentTribeID,
                                                            DAT_ViewportRenderState.viewportState.mouseX,
                                                            DAT_ViewportRenderState.viewportState.mouseY, -1, 1);
                                                        ++DAT_TribesState.rallyCount;
                                                        break;
                                                    }
                                                }
                                                DAT_UnitsState.extendRallyPoint(DAT_TribesState.DAT_CurrentTribeID,
                                                    DAT_ViewportRenderState.viewportState.mouseX,
                                                    DAT_ViewportRenderState.viewportState.mouseY,
                                                    DAT_TribesState.rallyCount);
                                                ++DAT_TribesState.rallyCount;
                                                break;
                                            }
                                            now = timeGetTime();
                                            int moveFlags = 1;
                                            if (DAT_00b98420 == DAT_ViewportRenderState.viewportState.mouseX
                                                && DAT_00b9841c == DAT_ViewportRenderState.viewportState.mouseY
                                                && (int)(now - TIME_PreviousClick) < 500) {
                                                moveFlags = 129;
                                            }
                                            DAT_00b98420 = DAT_ViewportRenderState.viewportState.mouseX;
                                            DAT_00b9841c = DAT_ViewportRenderState.viewportState.mouseY;
                                            TIME_PreviousClick = now;
                                            DAT_UnitsState.giveMoveCommand(DAT_TribesState.DAT_CurrentTribeID,
                                                DAT_ViewportRenderState.viewportState.mouseX,
                                                DAT_ViewportRenderState.viewportState.mouseY,
                                                DAT_TribesState.patrolButtonPressed, moveFlags);
                                            DAT_TribesState.rallyCount = 2;
                                            break;
                                        }
                                    }
                                    break;
                                case 4:
                                    if (DAT_TileMapState.attackTargetUnitID) {
                                        DAT_UnitsState.queueDisbandAndAttackCommand5Params(
                                            DAT_TribesState.DAT_CurrentTribeID, Map::Units::UIT_UNIT_ATTACK_UNIT,
                                            DAT_TileMapState.attackTargetUnitID, DAT_TileMapState.attackTargetUnitUID,
                                            0);
                                        DAT_TribesState.playUnitCombatSpeechForTarget(
                                            DAT_TribesState.DAT_CurrentTribeID, DAT_TileMapState.attackTargetUnitID);
                                    }
                                    DAT_UnitsState.pendingUnitControlMode = 1;
                                    DAT_UnitsState.unitControlMode = 1;
                                    DAT_TileMapState.cursorOverlayImageBase = 0;
                                    DAT_TileMapState.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                                    break;
                                case 5:
                                    if (clickCursor == 2) {
                                        if (DAT_TileMapState.pendingUnitCommand == 6) {
                                            commandType = (Map::Units::UnitInstructionType)35;
                                        tileCommand:
                                            DAT_TribesState.playUnitMoveSpeech(DAT_TribesState.DAT_CurrentTribeID);
                                            DAT_UnitsState.queueDisbandAndAttackCommand3Params(
                                                DAT_TribesState.DAT_CurrentTribeID, commandType,
                                                DAT_ViewportRenderState.viewportState.mouseAtomRefFloorTile);
                                            break;
                                        }
                                        if (DAT_TileMapState.pendingUnitCommand == 1) {
                                            commandType = (Map::Units::UnitInstructionType)36;
                                        buildingCommand: {
                                            int const buildingID
                                                = DAT_ViewportRenderState.viewportState.mouseRayBuildingID;
                                            DAT_UnitsState.queueDisbandAndAttackCommand4Params(
                                                DAT_TribesState.DAT_CurrentTribeID, commandType, buildingID,
                                                DAT_BuildingsState.buildings[buildingID].uid);
                                            if (buildingID
                                                && DAT_BuildingsState.buildings[buildingID].buildingType
                                                    == Map::Buildings::BT_PITCHDITCH) {
                                                DAT_TribesState.playArcherCommandSpeech(
                                                    DAT_TribesState.DAT_CurrentTribeID);
                                            } else {
                                                DAT_TribesState.playAttackCommandFeedback(
                                                    DAT_TribesState.DAT_CurrentTribeID);
                                            }
                                            break;
                                        }
                                        }
                                        DAT_UnitsState.unitControlMode = DAT_UnitsState.pendingUnitControlMode;
                                        DAT_UnitsState.giveMoveCommand(DAT_TribesState.DAT_CurrentTribeID,
                                            DAT_ViewportRenderState.viewportState.mouseX,
                                            DAT_ViewportRenderState.viewportState.mouseY, 0, 0);
                                        DAT_UnitsState.queueDisbandAndAttackCommand5Params(
                                            DAT_TribesState.DAT_CurrentTribeID, Map::Units::UIT_ATTACK_LAND,
                                            DAT_TileMapState.instructionTargetX, DAT_TileMapState.instructionTargetY,
                                            DAT_TileMapState.field_0x554a08);
                                        DAT_UnitsState.pendingUnitControlMode = 1;
                                        DAT_UnitsState.unitControlMode = 1;
                                        DAT_TileMapState.cursorOverlayImageBase = 0;
                                        DAT_TileMapState.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                                        DAT_TribesState.playUnitMoveSpeech(DAT_TribesState.DAT_CurrentTribeID);
                                        break;
                                    }
                                    break;
                                case 22:
                                    if (DAT_TileMapState.pendingUnitCommand != -1) {
                                        DAT_UnitsState.unitControlMode = DAT_UnitsState.pendingUnitControlMode;
                                        DAT_UnitsState.queueDisbandAndAttackCommand5Params(
                                            DAT_TribesState.DAT_CurrentTribeID, Map::Units::UIT_THROW_COW,
                                            DAT_TileMapState.instructionTargetX, DAT_TileMapState.instructionTargetY,
                                            DAT_TileMapState.field_0x554a08);
                                        DAT_UnitsState.pendingUnitControlMode = 1;
                                        DAT_UnitsState.unitControlMode = 1;
                                        DAT_TileMapState.cursorOverlayImageBase = 0;
                                        DAT_TileMapState.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                                        id = DAT_UnitsState.selectionContainsCombatUnit(1);
                                        if ((id)
                                            && (DAT_UnitsState.units[id]
                                                    .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                                                != 0)) {
                                            DAT_SFXState.playUnitSpeechEffect(30);
                                            break;
                                        }
                                    }
                                    break;
                                case 20:
                                    if (clickCursor != 3) {
                                        DAT_UnitsState.pendingUnitControlMode = 20;
                                        DAT_UnitsState.unitControlMode = DAT_UnitsState.pendingUnitControlMode;
                                    engineerTileCommand:
                                        DAT_UnitsState.queueDisbandAndAttackCommand4Params(
                                            DAT_TribesState.DAT_CurrentTribeID, Map::Units::UIT_THROW_OIL,
                                            DAT_ViewportRenderState.viewportState.mouseX,
                                            DAT_ViewportRenderState.viewportState.mouseY);
                                        DAT_TileMapState.cursorOverlayImageBase = 0;
                                        DAT_TileMapState.cursorOverlayGmID = DE::SHCDE::GM_CURSORS;
                                        DAT_SFXState.playUnitSpeechEffect(23);
                                        break;
                                    }
                                    break;
                                }
                                OpenSHC::UI::MenuItems::InGameMenu::SetTribesPatrolButtonPressed(setRallying);
                            }
                        }
                    }
                }
            }
        cursorOverlay:
            switch (cursorState) {
            case -1:
                DAT_MouseState.commandCursorOverlay = 0;
                break;
            case 0:
                DAT_MouseState.commandCursorOverlay = 1;
                break;
            case 1:
                DAT_MouseState.commandCursorOverlay = 2;
                break;
            case 2:
                DAT_MouseState.commandCursorOverlay = 3;
                break;
            case 3:
                DAT_MouseState.commandCursorOverlay = 4;
                break;
            case 4:
                DAT_MouseState.commandCursorOverlay = 5;
                break;
            }
        }

    }
}
}
