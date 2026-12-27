#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/LandscapeState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Map/Units/UnitsStateConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00579060
        // FUNCTION: STRONGHOLDCRUSADER 0x00578C40
        BOOLEnum UnitsState::processUnitMove(int unitID, int speedCategory)
        {
            if (this->units[unitID].unitType != OpenSHC::Map::Units::UT_BURNINGMAN) {
                if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_A_ASSASSIN
                    && (this->units[unitID].state.generic == OpenSHC::Map::Units::States::US_ASSASSIN_THROWING_HOOK
                        || this->units[unitID].state.generic
                            == OpenSHC::Map::Units::States::US_ASSASSIN_START_CLIMBING_DOWN
                        || this->units[unitID].state.generic == OpenSHC::Map::Units::States::US_ASSASSIN_CLIMBING_UP
                        || this->units[unitID].state.generic
                            == OpenSHC::Map::Units::States::US_ASSASSIN_CLIMBING_DOWN)) {
                    return FALSE;
                }
                if (this->units[unitID].dying != 0) {
                    return FALSE;
                }
            }
            if (this->units[unitID].movementStatus == 5) {
                this->setupUnitSharingCurrentTilePosition(unitID);
                this->commitPendingUnitPosition(unitID);
                this->units[unitID].faceViewer = 0;
                return FALSE;
            }
            if (this->units[unitID].movementStatus != 4 && this->units[unitID].movementStatus != 2) {
                this->units[unitID].stepProgress = 8;
                this->updateMicroPosition(unitID);
                if (this->units[unitID].climbDataID != 0 && !this->updateClimbing(unitID)) {
                    this->setDestinationForUnit(unitID, this->units[unitID].requestedDestinationX,
                        this->units[unitID].requestedDestinationY, 0);
                    this->changeDestinationByLeftover(unitID);
                }
                return FALSE;
            }
            this->units[unitID].faceViewer = 0;
            if (this->units[unitID].moveInstructionSpeedDelayTracker != 0) {
                --this->units[unitID].moveInstructionSpeedDelayTracker;
            }
            if (this->units[unitID].moveDelay > 1) {
                this->units[unitID].moveDelay -= UMVT_MOVE_DELAY_DECAY;
            } else {
                this->units[unitID].moveDelay = 0;
            }
            speedCategory += this->units[unitID].meleeAttackPending;
            for (int _step = 0; _step <= speedCategory; ++_step) {
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].hopMovementType == 1) {
                    if (this->units[DAT_CurrentUnitSlotID].loopFrame16 <= 3
                        || this->units[DAT_CurrentUnitSlotID].loopFrame16 >= 12) {
                        continue;
                    }
                } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].hopMovementType == 2) {
                    if (this->units[DAT_CurrentUnitSlotID].loopFrame16 <= 4) {
                        continue;
                    }
                    if (this->units[DAT_CurrentUnitSlotID].loopFrame16 >= 10) {
                        if (this->units[DAT_CurrentUnitSlotID].loopFrame16 >= 12) {
                            this->units[DAT_CurrentUnitSlotID].loopFrame16 = 3;
                        }
                        continue;
                    }
                }
                this->units[unitID].enteredNextTile = 0;
                ++this->units[unitID].stepProgress;
                if (this->units[unitID].stepProgress >= 8) {
                    short _pathIndex = this->units[unitID].currentIndexInPathPlan;
                    if (_pathIndex >= this->units[unitID].totalSizeOfPathPlan
                        && this->units[unitID].blockedWaitCountdown == 0) {
                        this->units[unitID].movementCooldown = 0;
                        this->units[unitID].movementStatus = 0;
                        this->units[unitID].stepProgress = 8;
                        this->units[unitID].requestedDestinationX = this->units[unitID].x;
                        this->units[unitID].requestedDestinationY = this->units[unitID].y;
                        return FALSE;
                    }
                    this->units[unitID].stepProgress = 0;
                    uint _direction = (char)this->units[unitID].pathPlanStart[_pathIndex / 2];
                    if ((_pathIndex & 1) != 0) {
                        _direction = (int)_direction >> 4;
                    } else {
                        _direction &= 0xf;
                    }
                    this->units[unitID].facingDirection = _direction;
                    if (this->units[unitID].blockedWaitCountdown == 0) {
                        this->units[unitID].currentIndexInPathPlan = _pathIndex + 1;
                    }
                    if (this->units[unitID].meleeAttackPending != 0) {
                        this->saveUnitStateBeforeInterruption(unitID);
                        this->units[unitID].stepProgress = 8;
                        this->units[unitID].lookForEnemy = 0;
                        this->units[unitID].state.generic = OpenSHC::Map::Units::States::US_MELEE_ATTACK;
                        this->units[unitID].SA = 0;
                        this->units[unitID].animationCycleNumber = 0;
                        return FALSE;
                    }
                    if (this->units[unitID].moveRelatedFlag != 1) {
                        if (this->units[unitID].blockedWaitCountdown != 0
                            || !DAT_PathFindingState.doMoveFromTileToTile(unitID, this->units[unitID].tile,
                                this->units[unitID].y, _direction, this->units[unitID].moveRelatedFlag,
                                this->units[unitID].cannotClimb)) {
                            this->units[unitID].stepProgress = 8;
                            if (this->units[unitID].blockedWaitCountdown > 0) {
                                --this->units[unitID].blockedWaitCountdown;
                                if (this->units[unitID].blockedWaitCountdown > 0) {
                                    return FALSE;
                                }
                            }
                            ++this->blockedMoveCounter;
                            int _destinationY = this->units[unitID].destinationYPosition;
                            int _destinationX = this->units[unitID].destinationXPosition;
                            /* an invalid destination keeps area 0 and is handled as an unreachable one */
                            int _currentArea = 0;
                            int _destinationArea = 0;
                            if (!DAT_ViewportRenderState.xyAreValid(_destinationX, _destinationY)) {
                                this->makeUnitStopWalkingByClearingPathProgressState(unitID);
                            } else {
                                _currentArea = DAT_TileMapState.PathConnectionLayer[this->units[unitID].tile];
                                _destinationArea
                                    = DAT_TileMapState.PathConnectionLayer
                                          [DAT_ViewportRenderState.translationMatrix[_destinationY].addXgetTile
                                              + _destinationX];
                            }
                            if (_destinationArea == 0) {
                                if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_LORD) {
                                    return FALSE;
                                }
                                if (this->units[unitID].isSelectable_OR_matchTime != 0) {
                                    return FALSE;
                                }
                                if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_CAGEDOG) {
                                    this->makeUnitStopWalkingByClearingPathProgressState(unitID);
                                    return FALSE;
                                }
                                if (this->units[unitID].state.generic != OpenSHC::Map::Units::States::US_DISAPPEAR) {
                                    this->units[unitID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
                                    this->units[unitID].updateTickTracker = 0;
                                    return FALSE;
                                }
                            } else if (DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                                           this->units[unitID].owner, _currentArea, _destinationArea, 0)
                                == 0) {
                                if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_LORD) {
                                    return FALSE;
                                }
                                if (this->units[unitID].isSelectable_OR_matchTime != 0) {
                                    return FALSE;
                                }
                                if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_CAGEDOG) {
                                    this->makeUnitStopWalkingByClearingPathProgressState(unitID);
                                    return FALSE;
                                }
                                if (this->units[unitID].state.generic != OpenSHC::Map::Units::States::US_DISAPPEAR) {
                                    this->units[unitID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
                                    this->units[unitID].updateTickTracker = 0;
                                    return FALSE;
                                }
                            }
                            if (!DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                                    this->units[unitID].destinationXPosition, this->units[unitID].destinationYPosition,
                                    0)) {
                                this->units[unitID].blockedWaitCountdown = UMVT_BLOCKED_WAIT_TICKS;
                                return FALSE;
                            }
                            this->changeDestinationByLeftover(unitID);
                            return FALSE;
                        }
                        DAT_LandscapeState.spawnCrowFromNearbyTree(unitID);
                    }
                    this->units[unitID].stepStartTile = this->units[unitID].tile;
                    this->units[unitID].nextTile
                        = DAT_TileMapState.directionTranslationMatrix[this->units[unitID].y][_direction]
                        + this->units[unitID].tile;
                    this->units[unitID].mimicCurrentXPosition
                        = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[_direction].short_.xOffset
                        + this->units[unitID].x;
                    this->units[unitID].mimicCurrentYPosition
                        = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[_direction].short_.yOffset
                        + this->units[unitID].y;
                    this->units[unitID].microXPosition = this->units[unitID].x * 8 + 4;
                    this->units[unitID].microYPosition = this->units[unitID].y * 8 + 4;
                } else if (this->units[unitID].stepProgress
                    >= DAT_UnitPropertiesDefinedData.field_0x119cc[this->units[unitID].facingDirection]) {
                    this->units[unitID].enteredNextTile = 1;
                }
                this->setupUnitSharingCurrentTilePosition(unitID);
                switch (this->units[unitID].facingDirection) {
                case 0:
                    --this->units[unitID].microYPosition;
                    break;
                case 1:
                    --this->units[unitID].microYPosition;
                case 2:
                    ++this->units[unitID].microXPosition;
                    break;
                case 3:
                    ++this->units[unitID].microYPosition;
                    ++this->units[unitID].microXPosition;
                    break;
                case 4:
                    ++this->units[unitID].microYPosition;
                    break;
                case 5:
                    ++this->units[unitID].microYPosition;
                case 6:
                    --this->units[unitID].microXPosition;
                    break;
                case 7:
                    --this->units[unitID].microYPosition;
                    --this->units[unitID].microXPosition;
                }
                this->commitPendingUnitPosition(unitID);
                if (this->units[unitID].enteredNextTile) {
                    this->updateMicroPosition(unitID);
                    DAT_BuildingsState.processDamageFromKillingPit(unitID);
                    int const _buildingID = DAT_TileMapState.BuildingLayer[DAT_UnitsState.units[unitID].tile];
                    if (_buildingID != 0) {
                        int const _buildingType = DAT_BuildingsState.buildings[_buildingID].buildingType;
                        if (_buildingType == OpenSHC::Map::Buildings::BT_TOWER1
                            || _buildingType == OpenSHC::Map::Buildings::BT_TOWER4) {
                            DAT_BuildingsState.buildings[_buildingID].hasUnitsOntop = 1;
                            DAT_BuildingsState.buildings[_buildingID].tileScanCountdown = UMVT_TOWER_SCAN_COUNTDOWN;
                        }
                    }
                } else {
                    this->stepMicroPositionAlongFacingDirection(unitID);
                }
                this->units[unitID].enteredNextTile = 0;
                DAT_UnitsState.updateUnitFadeAndVisibilityNearStructures(unitID);
            }
            return TRUE;
        }

    }
}
}
