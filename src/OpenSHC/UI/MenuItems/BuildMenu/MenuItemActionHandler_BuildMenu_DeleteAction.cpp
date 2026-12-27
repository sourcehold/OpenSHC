#include "../BuildMenu.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Entities.func.hpp"
#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/BottomLeftTextDisplayState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/Buildings/BuildingFailReasonEnum.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"

#include "OpenSHC/Globals/DAT_BottomLeftTextDisplayState.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/DAT_WallAndPitchState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace BuildMenu {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00438A10
            // FUNCTION: STRONGHOLDCRUSADER 0x004387D0
            void MenuItemActionHandler_BuildMenu_DeleteAction(int param_1)
            {
                if (DAT_GameSynchronyState.syncStatus != 0 || DAT_GameSynchronyState.isSaveInProgress != 0
                    || DAT_TileMapState.currentMapperCommand != OpenSHC::Map::M_MAPPER_DELETE) {
                    return;
                }
                DAT_TileMapState.demolishBlocked = 0;
                if (!DAT_ViewportRenderState.viewportState.isMouseInViewport) {
                    return;
                }
                DAT_ViewportRenderState.setupMouseTileXY();
                int const tileX = DAT_ViewportRenderState.viewportState.mouseTileX;
                int const tileY = DAT_ViewportRenderState.viewportState.mouseTileY;
                DAT_TileMapState.DAT_ClickedTileX = tileX;
                DAT_TileMapState.DAT_ClickedTileY = tileY;
                if (DAT_GameCore.gameMode_2 != Game::GM_EDITOR && DAT_GameCore.gameMode_2 != Game::GM_SIEGE_THAT) {
                    // The cursor shows the delete as blocked with an enemy within 30 (15 outside a solitary game).
                    // The distance is set before the call (in the call: quick_diff 0.9679 -> 0.9116)
                    int requiredDistance;
                    if (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY) {
                        requiredDistance = 15;
                    } else {
                        requiredDistance = 30;
                    }
                    if (DAT_PathFindingState.isEnemyUnitWithinDistance(
                            DAT_GameSynchronyState.currentPlayerSlotID, tileX, tileY, requiredDistance)) {
                        DAT_TileMapState.demolishBlocked = 1;
                    }
                }
                // Without a new click, deleting goes on only while the button is held over a wall or moat; otherwise
                // both flags are cleared and nothing is deleted.
                if (!DAT_MouseState.leftClickStart
                    && ((!DAT_TileMapState.placementOnWall && !DAT_TileMapState.placementOnMoat)
                        || !DAT_MouseState.leftClickState)) {
                    DAT_TileMapState.placementOnWall = 0;
                    DAT_TileMapState.placementOnMoat = 0;
                    return;
                }
                if (DAT_GameCore.solitaryAltUDungeon && DAT_ViewportRenderState.viewportState.mouseRayUnitID != 0) {
                    int const unitID = DAT_ViewportRenderState.viewportState.mouseRayUnitID;
                    if (DAT_UnitsState.units[unitID].health != 0
                        && DAT_UnitsState.units[unitID].unitType != OpenSHC::Map::Units::UT_LORD
                        && !DAT_UnitsState.units[unitID].dying
                        && DAT_UnitsState.units[unitID].owner == DAT_GameSynchronyState.currentPlayerSlotID
                        && DAT_GameSynchronyState.currentGameMode == Game::GM_SOLITARY) {
                        // Two sums terrain first, the binary's load order (the draft's order: reccmp 100.0% -> 97.6%)
                        if (DAT_UnitsState.units[unitID].unitType == OpenSHC::Map::Units::UT_E_ENGINEER
                            && DAT_UnitsState.units[unitID].resourceToDeposit != 0) {
                            OpenSHC::Map::Entities::IgniteFireAtMiniTile_Convenience(DAT_UnitsState.units[unitID].owner,
                                DAT_UnitsState.units[unitID].microXPosition,
                                DAT_UnitsState.units[unitID].microYPosition,
                                DAT_UnitsState.units[unitID].terrainOrClimbHeight
                                    + DAT_UnitsState.units[unitID].buildingHeight - 8,
                                5);
                            DAT_EntityState.spawnProjectileEntity(0, DAT_UnitsState.units[unitID].owner, 0,
                                DAT_UnitsState.units[unitID].microXPosition,
                                DAT_UnitsState.units[unitID].microYPosition,
                                DAT_UnitsState.units[unitID].buildingHeight
                                    + DAT_UnitsState.units[unitID].terrainOrClimbHeight,
                                0, 0, 0, OpenSHC::Map::Entities::ET_EXPLOSION, 0);
                        }
                        DAT_UnitsState.units[unitID].dying = 1;
                        DAT_UnitsState.units[unitID].movementStatus = 1;
                        DAT_UnitsState.units[unitID].animationCycleNumber = 0;
                        DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_STONE_DEATH_01;
                        // EntityType has no constant for 30.
                        DAT_EntityState.spawnProjectileEntity(0, 0, 0, DAT_UnitsState.units[unitID].microXPosition,
                            DAT_UnitsState.units[unitID].microYPosition,
                            DAT_UnitsState.units[unitID].buildingHeight
                                + DAT_UnitsState.units[unitID].terrainOrClimbHeight,
                            DAT_UnitsState.units[unitID].microXPosition + 1,
                            DAT_UnitsState.units[unitID].microYPosition + 1,
                            DAT_UnitsState.units[unitID].terrainOrClimbHeight
                                + DAT_UnitsState.units[unitID].buildingHeight,
                            (OpenSHC::Map::Entities::EntityType)30, 0);
                        DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[unitID].x, DAT_UnitsState.units[unitID].y,
                            OpenSHC::DE::SHCDE::FX_DEATH_CLUB2);
                        return;
                    }
                }
                DAT_TileMapState.buildingPlacementFailReason = Map::Buildings::BFRE_DEFAULT_CANT_PLACE_THAT_THERE;
                if (DAT_TileMapState.hasOwnFlagOrBrazierNearby(DAT_GameSynchronyState.currentPlayerSlotID,
                        DAT_TileMapState.DAT_ClickedTileX, DAT_TileMapState.DAT_ClickedTileY)) {
                    DAT_WallAndPitchState.countdown = 0;
                    DAT_GameSynchronyState.DAT_GameCommandParam0 = DAT_TileMapState.DAT_ClickedTileX;
                    DAT_GameSynchronyState.DAT_GameCommandParam1 = DAT_TileMapState.DAT_ClickedTileY;
                    // GameCommandType has no constant for 97.
                    DAT_GameSynchronyState.queueCommand((OpenSHC::Synchrony::GameCommandType)97);
                    return;
                }
                DAT_TileMapState.evaluateBuildingPlacementAtCursor(DAT_GameSynchronyState.currentPlayerSlotID,
                    DAT_TileMapState.DAT_ClickedTileX, DAT_TileMapState.DAT_ClickedTileY);
                if (DAT_TileMapState.buildingPlacementFail != 0) {
                    // BuildingFailReasonEnum has no constant for 1000.
                    if (DAT_TileMapState.buildingPlacementFailReason == 1000) {
                        DAT_BottomLeftTextDisplayState.setBottomLeftTextDisplayText(
                            1, OpenSHC::DE::SHCDE::TEXT_MISC2, 2, 0, 100, 6000);
                    } else if (DAT_TileMapState.buildingPlacementFailReason
                        != Map::Buildings::BFRE_DEFAULT_CANT_PLACE_THAT_THERE) {
                        DAT_BottomLeftTextDisplayState.setBottomLeftTextDisplayText(1,
                            OpenSHC::DE::SHCDE::TEXT_PANEL_FEEDBACK, DAT_TileMapState.buildingPlacementFailReason, 0,
                            100, 6000);
                    }
                    return;
                }
                DAT_WallAndPitchState.countdown = 0;
                int tile;
                if (DAT_TileMapState.placementOnMoat) {
                    tile = DAT_TileMapState.savedCursorTile;
                    DAT_GameSynchronyState.DAT_GameCommandParam1 = -1;
                } else {
                    DAT_GameSynchronyState.DAT_GameCommandParam1 = 50;
                    if (!DAT_TileMapState.placementOnWall) {
                        int const targetID = DAT_TileMapState.cursorTargetID;
                        DAT_GameSynchronyState.DAT_GameCommandParam0 = targetID;
                        if (targetID < 0) {
                            DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_TileMapState.pitchDitches[-targetID].uid;
                        } else {
                            DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_BuildingsState.buildings[targetID].uid;
                        }
                        DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_DESTROY_BUILDING);
                        return;
                    }
                    tile = DAT_ViewportRenderState.viewportState.cursorWallTile;
                }
                // 0x400 is MD_DESTROY_PENDING; MiscDisplay.hpp for its name moves
                // DisplayMapDescriptionAndAllocatePlayersToSlots, a later member of this unit: 96.5% -> 94.8%
                DAT_TileMapState.MiscDisplayLayer[tile] |= 0x400;
                DAT_GameSynchronyState.DAT_GameCommandParam0 = tile;
                DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_DESTROY);
            }

        }
    }
}
}
