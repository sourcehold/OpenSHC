#include "../InGameMenu.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Input/MouseState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/DisplayElements.func.hpp"
#include "OpenSHC/UI/Drawing/AlphaAndButtonSurface.func.hpp"
#include "OpenSHC/UI/Tutorial.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/MapType2.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/UI/Enums/BuildMenuTabType.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/UI/Enums/DisplayElementID.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/AlphaAndButtonSurfaceObj.hpp"
#include "OpenSHC/Globals/DAT_00b960f8.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_ModifierKeyState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UIDragDropDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/INT_00b960f0.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00434590
        // FUNCTION: STRONGHOLDCRUSADER 0x00434350
        void InGameMenu::MenuItemActionHandler_InGameMenu_PeasantBuildAndRightClickMenuSelection(int unused)
        {
            if (DAT_GameSynchronyState.syncStatus != 0) {
                return;
            }
            if (DAT_GameSynchronyState.isSaveInProgress != 0) {
                return;
            }
            // in a multiplayer game, command 117 goes out every 1.5 seconds with a counter, until that reaches 66
            if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY
                && DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER
                && DAT_00b960f8 != 66) {
                if (INT_00b960f0 == 0) {
                    INT_00b960f0 = timeGetTime() + 20000;
                } else {
                    DWORD const now = timeGetTime();
                    if ((int)(now - INT_00b960f0) > 1500) {
                        INT_00b960f0 = now;
                        DAT_GameSynchronyState.DAT_GameCommandParam0 = DAT_00b960f8;
                        DAT_GameSynchronyState.DAT_GameCommandParam1 = DAT_GameSynchronyState.currentPlayerSlotID;
                        DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_UPDATE_LOBBY_FACE_BITMAP);
                        DAT_00b960f8++;
                    }
                }
            }
            if (DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_EDITOR
                && DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_SIEGE_THAT
                && (DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_CUSTOM_MAP
                    || DAT_MapPropertiesState.SEC_U3_MapType2_1 != OpenSHC::Map::MT_SIEGE)
                && DAT_GameCore.currentMenuViewType == OpenSHC::UI::Enums::MVT_BUILD_MENU) {
                if (DAT_UnitsState.getArmySize(DAT_GameSynchronyState.currentPlayerSlotID) == 0) {
                    if (DAT_GameCore.activeMenuTab.buildMenuTab == OpenSHC::UI::Enums::BMTT_CASTLE_KEEPS) {
                        if (DAT_GameCore.menuSwitchDelay == -1) {
                            if (DAT_GameState.singlePlayerHasKeepAndGranaryCheck() != 1) {
                                OpenSHC::UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                                    OpenSHC::UI::Enums::DEID_KEEP_AND_GRANERY_PLACEMENT_INFO, 1);
                                DAT_UIDragDropDefinedData.MenuView_TriggerInitial = TRUE;
                            } else {
                                OpenSHC::UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                                    OpenSHC::UI::Enums::DEID_KEEP_AND_GRANERY_PLACEMENT_INFO, 0);
                                DAT_GameCore.buildmenuMenuTabToSwitchTo.buildMenuTab = OpenSHC::UI::Enums::BMTT_CASTLE;
                                DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_BUILD_MENU, 0);
                            }
                        } else {
                            DAT_UIDragDropDefinedData.MenuView_TriggerInitial = TRUE;
                            OpenSHC::UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                                OpenSHC::UI::Enums::DEID_KEEP_AND_GRANERY_PLACEMENT_INFO, 0);
                        }
                    } else if (DAT_GameCore.activeMenuTab.buildMenuTab == OpenSHC::UI::Enums::BMTT_GRANARY_PLACEMENT) {
                        OpenSHC::UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                            OpenSHC::UI::Enums::DEID_KEEP_AND_GRANERY_PLACEMENT_INFO, 2);
                        DAT_UIDragDropDefinedData.MenuView_TriggerInitial = TRUE;
                    } else {
                        DAT_UIDragDropDefinedData.MenuView_TriggerInitial = TRUE;
                        OpenSHC::UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                            OpenSHC::UI::Enums::DEID_KEEP_AND_GRANERY_PLACEMENT_INFO, 0);
                    }
                } else if (DAT_GameCore.activeMenuTab.buildMenuTab == OpenSHC::UI::Enums::BMTT_GRANARY_PLACEMENT) {
                    OpenSHC::UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                        OpenSHC::UI::Enums::DEID_KEEP_AND_GRANERY_PLACEMENT_INFO, 2);
                    DAT_UIDragDropDefinedData.MenuView_TriggerInitial = TRUE;
                }
            }
            if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_EDITOR) {
                // a call in each arm with its own constant: the original pushes the constant inside the arm
                if (DAT_UnitsState.unitCount >= OPENSHC_MAX_UNITS - 200) {
                    OpenSHC::UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                        OpenSHC::UI::Enums::DEID_PEOPLE_LEFT_TO_PLACE, 1);
                } else {
                    OpenSHC::UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                        OpenSHC::UI::Enums::DEID_PEOPLE_LEFT_TO_PLACE, 0);
                }
            }
            // the mouse's view events; each is recorded for the tutorial
            if (DAT_MouseState.rightDragAction == 1) {
                DAT_TileMapState.triggerLoweredView(3);
                DAT_GameCore.isRightClickViewChanged = 1;
                if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CRUSADER_TUTORIAL) {
                    OpenSHC::UI::Tutorial::RecordTutorialPlayerAction(4);
                }
            } else if ((!DAT_MouseState.rightClickState || DAT_MouseState.rightDragAction == 2)
                && (DAT_ModifierKeyState.ctrl == 0 || DAT_ModifierKeyState.downArrow == 0)
                && DAT_ModifierKeyState.isVKeyDown == 0) {
                DAT_TileMapState.triggerLoweredView(4);
                if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CRUSADER_TUTORIAL) {
                    OpenSHC::UI::Tutorial::RecordTutorialPlayerAction(5);
                }
            } else if (DAT_MouseState.rightDragAction == 3) {
                DAT_TileMapState.setMapRotation(DAT_MouseState.rightDragMapOrientation);
                DAT_GameCore.isRightClickViewChanged = 1;
                if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CRUSADER_TUTORIAL) {
                    OpenSHC::UI::Tutorial::RecordTutorialPlayerAction(2);
                }
            } else if (DAT_MouseState.rightDragAction == 4) {
                DAT_MouseState.zoomGestureState = 2;
                // a call in each arm here too, each pushing its own argument as the original does
                if (DAT_ViewportRenderState.viewportState.isZoomedOut) {
                    DAT_ViewportRenderState.resetupViewport(0);
                } else {
                    DAT_ViewportRenderState.resetupViewport(1);
                }
                DAT_WindowAndDirectDraw.menuOverlayBltMode = 2;
                DAT_UIDragDropDefinedData.MenuView_TriggerInitial = TRUE;
                DAT_GameCore.isRightClickViewChanged = 1;
                if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CRUSADER_TUTORIAL) {
                    OpenSHC::UI::Tutorial::RecordTutorialPlayerAction(3);
                }
            } else if (DAT_MouseState.rightDragAction == 5) {
                DAT_MouseState.flatViewGestureState = 2;
                DAT_TileMapState.toggleFlatView(DAT_TileMapState.flatViewToggleValue1 ^ 1);
                DAT_GameCore.isRightClickViewChanged = 1;
                if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CRUSADER_TUTORIAL) {
                    OpenSHC::UI::Tutorial::RecordTutorialPlayerAction(17);
                }
            }
            // the mouse is not over the map
            if (DAT_ViewportRenderState.viewportState.isMouseInViewport == 0) {
                if (DAT_MouseState.rightClickStart) {
                    DAT_TileMapState.currentMapperCommand = OpenSHC::Map::M_MAPPER_NULL;
                    DAT_GameCore.isRightClickViewChanged = 0;
                }
                DAT_MouseState.storeXYAndResetMouseState();
                return;
            }
            if (DAT_MouseState.rightClickStart) {
                if (DAT_TileMapState.currentMapperCommand != OpenSHC::Map::M_MAPPER_MOAT) {
                    DAT_TileMapState.currentMapperCommand = OpenSHC::Map::M_MAPPER_NULL;
                }
                DAT_GameCore.isRightClickViewChanged = 0;
                return;
            }
            if (DAT_MouseState.rightClickStop && DAT_TileMapState.currentMapperCommand == OpenSHC::Map::M_MAPPER_MOAT
                && DAT_GameCore.isRightClickViewChanged == 0) {
                DAT_TileMapState.currentMapperCommand = OpenSHC::Map::M_MAPPER_NULL;
            }
            DAT_TileMapState.noop1(DAT_ViewportRenderState.viewportState.mouseFlatTile);
            if (!DAT_MouseState.leftClickState) {
                if (DAT_UnitsState.unitCountOfSelection[DAT_GameSynchronyState.currentPlayerSlotID] <= 0) {
                    AlphaAndButtonSurfaceObj.processBuildingClickBonus(
                        DAT_ViewportRenderState.viewportState.mouseRayBuildingID);
                }
                if (!DAT_MouseState.draggingStopped) {
                    return;
                }
                if (DAT_TileMapState.currentMapperCommand != OpenSHC::Map::M_MAPPER_NULL) {
                    return;
                }
            } else if (DAT_TileMapState.currentMapperCommand == OpenSHC::Map::M_MAPPER_NULL) {
                // no mapper command: the click is handled below. This arm stays empty on purpose: written as
                // `else if (command != M_MAPPER_NULL) { ... }` without it, the match is lost
            } else {
                if (!DAT_MouseState.leftClickStart
                    && DAT_ViewportRenderState.viewportState.previousMouseTile
                        == DAT_ViewportRenderState.viewportState.mouseFlatTile) {
                    return;
                }
                DAT_ViewportRenderState.viewportState.previousMouseTile
                    = DAT_ViewportRenderState.viewportState.mouseFlatTile;
                DAT_ViewportRenderState.setupMouseTileXY();
                return;
            }
            if (DAT_UnitsState.unitCountOfSelection[DAT_GameSynchronyState.currentPlayerSlotID] > 0) {
                return;
            }
            if (DAT_UnitsState.totalUnitsInSelection > 0) {
                return;
            }
            // nothing selected: a click selects the unit or opens the building under the mouse, or the stockpile
            // menu when the tile has the stockpile flag and belongs to the player
            DWORD const clickTime = timeGetTime();
            if (!DAT_MouseState.draggingStopped) {
                return;
            }
            if (DAT_MouseState.selectionBoxState != 0) {
                return;
            }
            if (DAT_MouseState.savedSelectionBoxState != 0) {
                return;
            }
            if (AlphaAndButtonSurfaceObj.selectUnitAndOpenStatusMenu(
                    DAT_ViewportRenderState.viewportState.mouseRayUnitID)) {
                return;
            }
            // within 200 ms, the unit that was under the mouse before counts too (the result in a local: tested
            // on the call, the match is lost)
            BOOLEnum selectedLast = FALSE;
            if ((int)(clickTime - DAT_ViewportRenderState.viewportState.mouseRayLastUnitTime) < 200) {
                selectedLast = AlphaAndButtonSurfaceObj.selectUnitAndOpenStatusMenu(
                    DAT_ViewportRenderState.viewportState.mouseRayLastUnitID);
            }
            if (selectedLast) {
                return;
            }
            if (AlphaAndButtonSurfaceObj.openBuildingStatusMenuForBuildingID(
                    DAT_ViewportRenderState.viewportState.mouseRayBuildingID)) {
                return;
            }
            if ((DAT_TileMapState.LogicLayer[DAT_ViewportRenderState.viewportState.mouseAtomRefFloorTile] & 2) == 0) {
                return;
            }
            if ((DAT_TileMapState.WallOwnerLayer[DAT_ViewportRenderState.viewportState.mouseAtomRefFloorTile] & 7) + 1
                != DAT_GameSynchronyState.currentPlayerSlotID) {
                return;
            }
            if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_STOCKPILE]
                    .id
                == 0) {
                return;
            }
            DAT_GameCore.buildingandstatusmenuMenuTabToSwitchTo = OpenSHC::UI::Enums::BASMTT_STOCKPILE;
            DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_BUILDING_AND_STATUS_MENU, 0);
            DAT_BuildingsState.newSelectedUnitID = 0;
            DAT_BuildingsState.newSelectedBuildingID
                = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                      .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_STOCKPILE]
                      .id;
        }

    }
}
}
