#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/Buildings/BuildingFailReasonEnum.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/Enums/BuildingPlacementFailState.hpp"
#include "OpenSHC/Map/LogicHelpers/MiscDisplay.hpp"
#include "OpenSHC/Map/LogicHelpers/WallOwner.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Buildings::Enums::BPFS_BLOCKED;
    using OpenSHC::Map::Buildings::Enums::BPFS_NONE;

    using OpenSHC::Map::LogicHelpers::L_BUILDING;
    using OpenSHC::Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE;
    using OpenSHC::Map::LogicHelpers::L_MOAT;
    using OpenSHC::Map::LogicHelpers::L_STOCKPILEUnk;
    using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;

    using OpenSHC::Map::Buildings::BuildingFailReasonEnum;
    using OpenSHC::Map::LogicHelpers::MD_DESTROY_PENDING;
    using OpenSHC::Map::LogicHelpers::WO_OWNER_MASK;

    // FUNCTION: STRONGHOLDCRUSADER 0x00504A30
    void TileMapState::evaluateBuildingPlacementAtCursor(int playerID, uint x, uint y)
    {
        int moatTile = 0;
        bool const valid = x <= MC_MAP_XY_LIMIT_INCLUSIVE && y <= MC_MAP_XY_LIMIT_INCLUSIVE
            && DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[y * MC_MAP_XY_LIMIT + x] != 0;
        if (!valid) {
            this->buildingPlacementFail = BPFS_BLOCKED;
            return;
        }
        uint anchorX = x;
        uint anchorY = y;
        this->buildingPlacementFail = BPFS_NONE;
        int wallTile = DAT_ViewportRenderState::instance.viewportState.cursorWallTile;
        if (DAT_ViewportRenderState::instance.viewportState.field_0x3c != 0) {
            moatTile = DAT_ViewportRenderState::instance.viewportState.cursorTile;
            this->savedCursorTile = DAT_ViewportRenderState::instance.viewportState.cursorTile;
        }

        int buildingID;
        if (this->flatViewToggleValue1 != 0) {
            buildingID = this->BuildingLayer[DAT_ViewportRenderState::instance.viewportState.mouseFlatTile];
            wallTile = 0;
            if ((DAT_TileMapState::instance.LogicLayer[DAT_ViewportRenderState::instance.viewportState.mouseFlatTile]
                    & L_WALL_OR_GATEHOUSE)
                    != 0
                && ((DAT_TileMapState::instance
                            .LogicLayer[DAT_ViewportRenderState::instance.viewportState.mouseFlatTile]
                        & L_STOCKPILEUnk)
                        == 0
                    || buildingID == 0)) {
                wallTile = DAT_ViewportRenderState::instance.viewportState.mouseFlatTile;
                DAT_ViewportRenderState::instance.viewportState.cursorWallTile = wallTile;
            }
        } else {
            buildingID = DAT_ViewportRenderState::instance.viewportState.mouseRayBuildingID;
        }
        if (buildingID != 0) {
            anchorX = DAT_BuildingsState::instance.buildings[buildingID].x;
            anchorY = DAT_BuildingsState::instance.buildings[buildingID].y;
        }

        int const enemyDistance
            = DAT_GameSynchronyState::instance.currentGameMode != OpenSHC::Game::GM_SOLITARY ? 15 : 30;
        if (DAT_GameCore::instance.gameMode_2 != OpenSHC::Game::GM_EDITOR
            && DAT_GameCore::instance.gameMode_2 != OpenSHC::Game::GM_SIEGE_THAT
            && MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::isEnemyTooCloseUnk,
                DAT_PathFindingState::ptr)(playerID, anchorX, anchorY, enemyDistance)) {
            this->demolishBlocked = 1;
            this->buildingPlacementFail = BPFS_BLOCKED;
            this->buildingPlacementFailReason = OpenSHC::Map::Buildings::BRE_UNKNOWN_20;
            if (buildingID != 0) {
                if (DAT_BuildingsState::instance.buildings[buildingID].owner == playerID || playerID == 0) {
                    return;
                }
                this->buildingPlacementFailReason = OpenSHC::Map::Buildings::BFRE_DEFAULT_CANT_PLACE_THAT_THERE;
                return;
            }
            if (wallTile > 0) {
                if ((this->LogicLayer[wallTile] & L_WALL_OR_GATEHOUSE) == 0
                    || (this->WallOwnerLayer[wallTile] & WO_OWNER_MASK) + 1 == playerID) {
                    return;
                }
                this->buildingPlacementFailReason = OpenSHC::Map::Buildings::BFRE_DEFAULT_CANT_PLACE_THAT_THERE;
                return;
            }
            if (moatTile > 0 && (this->LogicLayer[moatTile] & L_MOAT) != 0) {
                int const moatID
                    = MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::returnOwnedMoatAtTile, this)(moatTile);
                if (moatID == 0) {
                    return;
                }
                if (DAT_GameState::instance.mapAndTime.playerTeams[this->moats[moatID].owner]
                    == DAT_GameState::instance.mapAndTime.playerTeams[playerID]) {
                    return;
                }
            }
            this->buildingPlacementFailReason = OpenSHC::Map::Buildings::BFRE_DEFAULT_CANT_PLACE_THAT_THERE;
            return;
        }

        if (DAT_ViewportRenderState::instance.viewportState.somePitchDitchID != 0) {
            if (this->pitchDitches[DAT_ViewportRenderState::instance.viewportState.somePitchDitchID].owner
                == DAT_GameSynchronyState::instance.currentPlayerSlotID) {
                this->cursorTargetID = -DAT_ViewportRenderState::instance.viewportState.somePitchDitchID;
                return;
            }
            this->buildingPlacementFail = BPFS_BLOCKED;
            return;
        }

        if (buildingID <= 0
            || (DAT_BuildingsState::instance.buildings[buildingID].owner != playerID && playerID != 0)) {
            this->buildingPlacementFail = BPFS_BLOCKED;
        }

        bool checkMoat = true;
        if (wallTile > 0) {
            if ((this->LogicLayer[wallTile] & L_WALL_OR_GATEHOUSE) != 0
                && (this->LogicLayer[wallTile] & L_STOCKPILEUnk) != 0) {
                this->buildingPlacementFail = BPFS_BLOCKED;
                return;
            }
            if ((this->LogicLayer[wallTile] & L_WALL_OR_GATEHOUSE) != 0 && this->BuildingLayer[wallTile] == 0
                && !this->placementOnMoat) {
                if ((this->WallOwnerLayer[wallTile] & WO_OWNER_MASK) + 1 != playerID) {
                    return;
                }
                this->buildingPlacementFail = BPFS_NONE;
                this->placementOnWall = TRUE;
                if ((this->MiscDisplayLayer[wallTile] & MD_DESTROY_PENDING) != 0) {
                    this->buildingPlacementFail = BPFS_BLOCKED;
                }
                checkMoat = false;
            }
        }
        if (checkMoat) {
            if (moatTile > 0 && (this->LogicLayer[moatTile] & L_MOAT) != 0 && buildingID == 0) {
                if (this->placementOnWall) {
                    this->buildingPlacementFail = BPFS_BLOCKED;
                } else {
                    int const moatID
                        = MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::returnOwnedMoatAtTile, this)(moatTile);
                    if (moatID == 0) {
                        return;
                    }
                    if (DAT_GameState::instance.mapAndTime.playerTeams[this->moats[moatID].owner]
                        != DAT_GameState::instance.mapAndTime.playerTeams[playerID]) {
                        return;
                    }
                    this->buildingPlacementFail = BPFS_NONE;
                    this->placementOnMoat = TRUE;
                    if ((this->MiscDisplayLayer[moatTile] & MD_DESTROY_PENDING) != 0) {
                        this->buildingPlacementFail = BPFS_BLOCKED;
                    }
                    wallTile = moatTile;
                }
            } else if (this->placementOnWall || this->placementOnMoat) {
                this->buildingPlacementFail = BPFS_BLOCKED;
            }
        }

        if (wallTile > 0 && this->UnitLayer[wallTile] != 0) {
            this->buildingPlacementFail = BPFS_BLOCKED;
        }
        if (buildingID != 0) {
            bool const isRegularGame = DAT_GameCore::instance.gameMode_2 != OpenSHC::Game::GM_EDITOR
                && DAT_GameCore::instance.gameMode_2 != OpenSHC::Game::GM_SIEGE_THAT;
            if (isRegularGame) {
                switch (DAT_BuildingsState::instance.buildings[buildingID].buildingType) {
                case OpenSHC::Map::Buildings::BT_UNKNOWN1:
                case OpenSHC::Map::Buildings::BT_MANORHOUSE:
                case OpenSHC::Map::Buildings::BT_STONEKEEP:
                case OpenSHC::Map::Buildings::BT_STRONGHOLD:
                case OpenSHC::Map::Buildings::BT_SIGNPOST:
                case OpenSHC::Map::Buildings::BT_CAMPGROUND:
                case OpenSHC::Map::Buildings::BT_KEEPDOOR_LEFT:
                case OpenSHC::Map::Buildings::BT_KEEPDOOR_RIGHT:
                case OpenSHC::Map::Buildings::BT_KEEPDOOR:
                case OpenSHC::Map::Buildings::BT_POND:
                    this->buildingPlacementFail = BPFS_BLOCKED;
                }
            } else if (DAT_GameCore::instance.gameMode_2 == OpenSHC::Game::GM_SIEGE_THAT) {
                if (DAT_BuildingsState::instance.buildings[buildingID].buildingType
                    == OpenSHC::Map::Buildings::BT_SIGNPOST) {
                    this->buildingPlacementFail = BPFS_BLOCKED;
                }
            }
            if (buildingID < 0) {
                this->cursorTargetID = buildingID;
                return;
            }
        }

        if ((this->LogicLayer[DAT_BuildingsState::instance.buildings[buildingID].currentTilePositionAdjusted]
                & (L_BUILDING | L_KEEP_NON_MANOR_HOUSE))
                == 0
            && DAT_BuildingsState::instance.buildings[buildingID].buildingType
                != OpenSHC::Map::Buildings::BT_GATEHOUSELARGE
            && DAT_BuildingsState::instance.buildings[buildingID].buildingType
                != OpenSHC::Map::Buildings::BT_GATEHOUSESMALL
            && DAT_BuildingsState::instance.buildings[buildingID].buildingType != OpenSHC::Map::Buildings::BT_WOODGATE1
            && DAT_BuildingsState::instance.buildings[buildingID].buildingType != OpenSHC::Map::Buildings::BT_WOODGATE2
            && DAT_BuildingsState::instance.buildings[buildingID].buildingType != OpenSHC::Map::Buildings::BT_KEEPDOOR
            && DAT_BuildingsState::instance.buildings[buildingID].buildingType != OpenSHC::Map::Buildings::BT_DRAWBRIDGE
            && DAT_BuildingsState::instance.buildings[buildingID].buildingType != OpenSHC::Map::Buildings::BT_KILLINGPIT
            && !this->placementOnWall && !this->placementOnMoat) {
            this->buildingPlacementFail = BPFS_BLOCKED;
        }
        this->cursorTargetID = buildingID;
    }

}
}
