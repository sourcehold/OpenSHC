#include "../UnitsState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADER 0x0053D3D0
        BOOLEnum UnitsState::setDestinationForUnit(int unitID, uint x, uint y, int reusePathingInfo)
        {
            // check by unit type
            int _ableToClimbTowers = DAT_UnitPropertiesDefinedData.ABLE_TO_CLIMB_TOWERS[this->units[unitID].unitType];
            // a flag, not the whole test in the if (inline, the exit moves out of line and loses the match)
            bool const _onMap = x <= MC_MAP_XY_LIMIT_INCLUSIVE && y <= MC_MAP_XY_LIMIT_INCLUSIVE
                && DAT_ViewportRenderState.DAT_BinaryTileMap400x400[y * MC_MAP_XY_LIMIT + x] != 0;
            if (!_onMap) {
                DAT_PathFindingState.allAssassinsUnk = 0;
                return FALSE;
            }
            this->teleportUnitToUnitXAndY(unitID);
            if (this->unitIsInMoat(unitID)) {
                DAT_PathFindingState.climbIsIllegal = 1;
            }
            int _unitX = this->units[unitID].x;
            this->units[unitID].climbDataID = 0;
            this->units[unitID].destinationX_2Unk = x;
            this->units[unitID].destinationY_2Unk = y;
            this->units[unitID].field_0x3f4 = 0;
            if (_unitX == x && this->units[unitID].y == y) {
                this->units[unitID].destinationYPosition = y;
                this->units[unitID].totalSizeOfPathPlan = 0;
                this->units[unitID].tunnelerFinishedDigging = 0;
                this->units[unitID].currentIndexInPathPlan = 0;
                this->units[unitID].destinationXPosition = x;
                this->units[unitID].destinationTilePosition
                    = (short)x + DAT_ViewportRenderState.translationMatrix[(short)y].addXgetTile;
                this->units[unitID].ladderExitXPosition = this->units[unitID].x;
                this->units[unitID].ladderExitYPosition = this->units[unitID].y;
                this->units[unitID].previousTilePosition
                    = DAT_ViewportRenderState.translationMatrix[this->units[unitID].y].addXgetTile + _unitX;
                DAT_PathFindingState.climbIsIllegal = 0;
                DAT_PathFindingState.allAssassinsUnk = 0;
                return TRUE;
            }
            dword _fromArea
                = DAT_TileMapState
                      .PathConnectionLayer[DAT_ViewportRenderState.translationMatrix[this->units[unitID].y].addXgetTile
                          + _unitX];
            int _destinationTile = DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x;
            dword _toArea = DAT_TileMapState.PathConnectionLayer[_destinationTile];
            if ((DAT_TileMapState.LogicLayer[_destinationTile] & (LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE))
                != 0) {
                DAT_PathFindingState.allAssassinsUnk = 0;
                return FALSE;
            }
            this->units[unitID].field_0x2a8 = _toArea;
            if (_ableToClimbTowers == 0
                && (DAT_TileMapState.LogicLayer[_destinationTile]
                       & (LogicHelpers::L_WALL_OR_GATEHOUSE | LogicHelpers::L_KEEP_NON_MANOR_HOUSE))
                    != 0) {
                DAT_PathFindingState.allAssassinsUnk = 0;
                return FALSE;
            }
            if (_fromArea != _toArea) {
                if (DAT_PathFindingState.climbIsIllegal != 0) {
                    _fromArea = DAT_PathFindingState.canNavigateFunctionReturnsArea(
                        this->units[unitID].owner, _toArea, this->units[unitID].x, this->units[unitID].y);
                    if (_fromArea != _toArea) {
                        this->units[unitID].field_0x2a8
                            = DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                                this->units[unitID].owner, _fromArea, _toArea, this->units[unitID].unitCanClimb);
                        if (this->units[unitID].field_0x2a8 == 0) {
                            DAT_PathFindingState.climbIsIllegal = 0;
                            DAT_PathFindingState.allAssassinsUnk = 0;
                            this->units[unitID].movementCooldown = 0;
                            this->despawnUnreachableUnit(unitID);
                            return FALSE;
                        }
                        this->units[unitID].climbDataID = DAT_PathFindingState.setClimbBasedOnClosestClimbData(
                            unitID, _fromArea, this->units[unitID].field_0x2a8);
                        // the no-climb exit as the else (written first, the shared despawn exit moves to the end)
                        if (this->units[unitID].climbDataID != 0) {
                            int const _registerResult
                                = DAT_PathFindingState.registerUnitOnClimbData(this->units[unitID].climbDataID, unitID);
                            if (_registerResult == 1) {
                                // walk to the climb first
                                x = DAT_PathFindingState.climbX;
                                y = DAT_PathFindingState.climbY;
                            } else if (_registerResult == -1) {
                                DAT_PathFindingState.climbIsIllegal = 0;
                                DAT_PathFindingState.allAssassinsUnk = 0;
                                this->units[unitID].movementCooldown = 0;
                                this->despawnUnreachableUnit(unitID);
                                return FALSE;
                            }
                        } else {
                            DAT_PathFindingState.climbIsIllegal = 0;
                            DAT_PathFindingState.allAssassinsUnk = 0;
                            this->units[unitID].movementCooldown = 0;
                            this->despawnUnreachableUnit(unitID);
                            return FALSE;
                        }
                    }
                } else if (DAT_PathFindingState.allAssassinsUnk == 0 && reusePathingInfo == 0) {
                    this->units[unitID].field_0x2a8
                        = DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                            this->units[unitID].owner, _fromArea, _toArea, this->units[unitID].unitCanClimb);
                    if (this->units[unitID].field_0x2a8 == 0) {
                        DAT_PathFindingState.climbIsIllegal = 0;
                        DAT_PathFindingState.allAssassinsUnk = 0;
                        this->units[unitID].movementCooldown = 0;
                        this->despawnUnreachableUnit(unitID);
                        return FALSE;
                    }
                    this->units[unitID].climbDataID = DAT_PathFindingState.setClimbBasedOnClosestClimbData(
                        unitID, _fromArea, this->units[unitID].field_0x2a8);
                    // the no-climb exit as the else (written first, the shared despawn exit moves to the end)
                    if (this->units[unitID].climbDataID != 0) {
                        int const _registerResult
                            = DAT_PathFindingState.registerUnitOnClimbData(this->units[unitID].climbDataID, unitID);
                        if (_registerResult == 1) {
                            // walk to the climb first
                            x = DAT_PathFindingState.climbX;
                            y = DAT_PathFindingState.climbY;
                        } else if (_registerResult == -1) {
                            DAT_PathFindingState.climbIsIllegal = 0;
                            DAT_PathFindingState.allAssassinsUnk = 0;
                            this->units[unitID].movementCooldown = 0;
                            this->despawnUnreachableUnit(unitID);
                            return FALSE;
                        }
                    } else {
                        DAT_PathFindingState.climbIsIllegal = 0;
                        DAT_PathFindingState.allAssassinsUnk = 0;
                        this->units[unitID].movementCooldown = 0;
                        this->despawnUnreachableUnit(unitID);
                        return FALSE;
                    }
                }
            }
            DAT_LowLevelMemory.copyData(sizeof(Unit), &this->units[unitID], this->units);
            DAT_LowLevelMemory.fillMemory_ByteValue(
                sizeof(this->units[unitID].pathPlanStart), '\0', this->units[unitID].pathPlanStart);
            DAT_PathFindingState.bindPathPlanToAlgorithmStateAndReset(this->units[unitID].pathPlanStart);
            DAT_PathFindingState.unitX = this->units[unitID].x;
            DAT_PathFindingState.unitY = this->units[unitID].y;
            DAT_PathFindingState.destinationX = x;
            DAT_PathFindingState.destinationY = y;
            if (this->units[unitID].isSelectable_OR_matchTime == 0) {
                DAT_PathFindingState.notAllAssassinsUnk = 1;
            }
            if (this->units[unitID].field_0x90 != 0) {
                DAT_PathFindingState.notAllAssassinsUnk = 1;
            }
            int _pathPlanSize;
            if (reusePathingInfo != 0) {
                _pathPlanSize = DAT_PathFindingState.retraceAndCommitPathPlan();
            } else {
                _pathPlanSize = DAT_PathFindingState.doPathfinding(this->units[unitID].owner, _ableToClimbTowers);
            }
            DAT_PathFindingState.notAllAssassinsUnk = 0;
            // the success path first (with the early exit first, its despawn exit is a copy, not the shared one)
            if (_pathPlanSize > 0) {
                this->units[unitID].totalSizeOfPathPlan = _pathPlanSize;
                this->units[unitID].tunnelerFinishedDigging = 2;
                this->units[unitID].currentIndexInPathPlan = 0;
                this->units[unitID].destinationXPosition = x;
                this->units[unitID].destinationYPosition = y;
                this->units[unitID].destinationTilePosition
                    = (short)x + DAT_ViewportRenderState.translationMatrix[(short)y].addXgetTile;
                this->units[unitID].ladderExitXPosition = this->units[unitID].x;
                this->units[unitID].ladderExitYPosition = this->units[unitID].y;
                this->units[unitID].previousTilePosition = this->units[unitID].x
                    + DAT_ViewportRenderState.translationMatrix[this->units[unitID].y].addXgetTile;
                this->units[unitID].cannotClimb = DAT_PathFindingState.climbIsIllegal != 0;
                DAT_PathFindingState.climbIsIllegal = 0;
                DAT_PathFindingState.allAssassinsUnk = 0;
                return TRUE;
            }
            DAT_PathFindingState.climbIsIllegal = 0;
            DAT_PathFindingState.allAssassinsUnk = 0;
            this->units[unitID].movementCooldown = 0;
            this->despawnUnreachableUnit(unitID);
            return FALSE;
        }

    }
}
}
