#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Enums/ClimbDataType.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"

#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0054C5E0
        // FUNCTION: STRONGHOLDCRUSADER 0x0054C1C0
        void UnitsState::unitClimbing(int unitID)
        {
            /* Offsets:
               0x25E(0x364): climbingState (0 to 5, climbing stops at 5)
               0x6CE(0x0BA): groundHeight
               0x70A(0x0F6): currentIndexInPathPlan
               0x8B2(0x29E): unknown
               0x972(0x35E): climbingDirection */
            int _climbDataID = this->units[unitID].climbDataID;
            if (DAT_PathFindingState.climbData[_climbDataID].canBeUsed != 0
                && DAT_PathFindingState.climbData[_climbDataID].uid == this->units[unitID].climbDataUID) {
                if (DAT_PathFindingState.climbData[_climbDataID].type == OpenSHC::Map::Enums::CDT_LADDER) {
                    ++this->units[unitID].ladderStepProgress;
                    if (this->units[unitID].ladderStepProgress >= 96) {
                        this->units[unitID].climbingState += 1;
                        this->units[unitID].ladderStepProgress = 0;
                        if (this->units[unitID].climbingDirection == 1) {
                            /* Climbing up */
                            this->units[unitID].terrainOrClimbHeight -= 15;
                        } else {
                            /* Climbing down */
                            this->units[unitID].terrainOrClimbHeight += 15;
                        }
                        if (this->units[unitID].terrainOrClimbHeight > DAT_TileMapState
                                .HeightLayer[DAT_ViewportRenderState
                                                 .translationMatrix[this->units[unitID].mimicCurrentYPosition]
                                                 .addXgetTile
                                    + this->units[unitID].mimicCurrentXPosition]) {
                            this->units[unitID].climbingState = 5;
                        }
                    }
                    if (this->units[unitID].climbingDirection == 1) {
                        /* Climbing up */
                        if (this->units[unitID].facingDirectionMapOrientationCorrected == 0) {
                            this->units[unitID].climbDrawXOffset = (-4 - this->units[unitID].climbingState) * 2;
                        } else if (this->units[unitID].facingDirectionMapOrientationCorrected == 2) {
                            this->units[unitID].climbDrawXOffset = this->units[unitID].climbingState * -2;
                        } else if (this->units[unitID].facingDirectionMapOrientationCorrected == 4) {
                            this->units[unitID].climbDrawXOffset = this->units[unitID].climbingState * 2;
                        } else if (this->units[unitID].facingDirectionMapOrientationCorrected == 6) {
                            this->units[unitID].climbDrawXOffset = this->units[unitID].climbingState * 2 + 8;
                        }
                    } else {
                        /* Climbing down */
                        if (this->units[unitID].facingDirectionMapOrientationCorrected == 0) {
                            this->units[unitID].climbDrawXOffset = this->units[unitID].climbingState * 2 - 3;
                        } else if (this->units[unitID].facingDirectionMapOrientationCorrected == 2) {
                            this->units[unitID].climbDrawXOffset = this->units[unitID].climbingState * 2 - 8;
                        } else if (this->units[unitID].facingDirectionMapOrientationCorrected == 4) {
                            this->units[unitID].climbDrawXOffset = (-4 - this->units[unitID].climbingState) * 2;
                        } else if (this->units[unitID].facingDirectionMapOrientationCorrected == 6) {
                            this->units[unitID].climbDrawXOffset = (2 - this->units[unitID].climbingState) * 2;
                        }
                    }
                    if (this->units[unitID].climbingDirection == 1) {
                        /* Climbing up */
                        this->units[unitID].animationFrame
                            = DAT_UnitPropertiesDefinedData.animationFrames
                                  .unitClimbingUp[this->units[unitID].ladderStepProgress / 8];
                    } else {
                        /* Climbing down */
                        this->units[unitID].animationFrame
                            = DAT_UnitPropertiesDefinedData
                                  .unitClimbingDown[this->units[unitID].ladderStepProgress / 8];
                    }
                    this->units[unitID].gfxNumber = this->units[unitID].animationSheetFrameOffset
                        + this->units[unitID].animationFrame * 8 - 8
                        + this->units[unitID].facingDirectionMapOrientationCorrected;
                    this->units[unitID].vanish = 0;
                    if (this->units[unitID].facingDirectionMapOrientationCorrected == 0
                        || this->units[unitID].facingDirectionMapOrientationCorrected == 6) {
                        this->units[unitID].renderBatchMode = 2;
                    } else {
                        this->units[unitID].vanish = 1;
                    }
                    /* Stop climbing at climbingState = 5 */
                    if (this->units[unitID].climbingState < 5) {
                        return;
                    }
                    this->exitLadder(unitID);
                    this->units[unitID].state.generic = this->units[unitID].stateBeforeClimbing;
                    this->setDestinationForUnit(unitID, this->units[unitID].requestedDestinationX,
                        this->units[unitID].requestedDestinationY, 0);
                    this->changeDestinationByLeftover(unitID);
                    return;
                }
                if (DAT_PathFindingState.climbData[_climbDataID].type != OpenSHC::Map::Enums::CDT_6Unk
                    && DAT_PathFindingState.climbData[_climbDataID].type != OpenSHC::Map::Enums::CDT_BUILDING_5Unk
                    && DAT_PathFindingState.climbData[_climbDataID].type != OpenSHC::Map::Enums::CDT_GATEHOUSE_SMALL
                    && DAT_PathFindingState.climbData[_climbDataID].type != OpenSHC::Map::Enums::CDT_GATEHOUSE_LARGE
                    && DAT_PathFindingState.climbData[_climbDataID].type != OpenSHC::Map::Enums::CDT_BUILDING_7Unk) {
                    return;
                }
                if (this->units[unitID].state.generic == OpenSHC::Map::Units::States::US_UNKNOWN_108) {
                    this->units[unitID].dying = 1;
                    this->units[unitID].state.generic = OpenSHC::Map::Units::States::US_STONE_DEATH_01;
                    this->units[unitID].animationCycleNumber = 0;
                    return;
                }
                this->exitLadder(unitID);
                this->setDestinationForUnit(
                    unitID, this->units[unitID].requestedDestinationX, this->units[unitID].requestedDestinationY, 0);
                this->changeDestinationByLeftover(unitID);
                return;
            }
            if (this->units[unitID].usingTeleport == 1) {
                short const _climbingState = this->units[unitID].climbingState;
                this->units[unitID].animationCycleNumber = 0;
                this->units[unitID].movementStatus = 1;
                this->units[unitID].usingTeleport = 0;
                if (_climbingState >= 0) {
                    this->units[unitID].dying = 1;
                    this->units[unitID].state.generic = OpenSHC::Map::Units::States::US_DEATH_02;
                    return;
                }
                this->units[unitID].state.generic = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                return;
            }
            this->exitLadder(unitID);
            this->setDestinationForUnit(
                unitID, this->units[unitID].requestedDestinationX, this->units[unitID].requestedDestinationY, 0);
            this->changeDestinationByLeftover(unitID);
        }

    }
}
}
