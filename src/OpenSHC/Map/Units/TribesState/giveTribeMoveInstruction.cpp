#include "../../../Map.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitSelectionDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using Map::Units::UnitInstructionType;
        using Map::Units::UnitLogicState;
        using Map::Units::UnitType;
        using Map::Units::Instructions::UnitMatchSpeedEnum;
        using Map::Units::States::UnitState;
        using WindowsHelper::Enums::BOOLEnum;

        /*
          Written section by section against the original rather than the decompiler's
          output. What each part of the shape is for:
          - The tribe is always subscripted, never bound to a pointer: MSVC then keeps
            `this + tribeID * 0x334` and reads the fields at +0x5a, +0x5c, ... as the
            original does. A `Tribe*` makes it fold the 0x28 into the base instead.
          - One `targetArea` holds the target unit's area and then the result of
            canNavigateFunctionReturnsArea; one `defensive` flag is set by two separate
            tests of the logic word (0x526676 stores the same 1 into one slot twice).
          - `storeAsRallyPoint` is dead after the rally point is stored, and the original
            keeps the "fallback search started" state in its slot, so it is reused for that.
          - The filter reads `unitType` from the unit every time. Through a local, MSVC
            knows the type after each passing digTile test and threads the jump past the
            remaining type tests; the original tests them all in line.
          - One `index` serves all three loops.
          - The move delay is stored from each arm so the multiply is done in 16 bits
            (`imul dx, dx, 3` / `add dx, dx`), as the original does.
         */
        // FUNCTION: STRONGHOLDCRUSADER 0x005263A0
        undefined4 TribesState::giveTribeMoveInstruction(
            int tribeID, uint x1, uint y1, int rallyBool, int storeAsRallyPoint, UnitMatchSpeedEnum speedMatching)
        {
            int allAssassins = 0;
            int climbing = 0;
            int index = 0;
            int defensive = 0;
            int crossArea = 0;
            int crossAreaTargetTile = 0;
            int crossAreaResultTile = 0;
            int searchBudget = 500;
            int unitID;
            UnitStateShort unitState;
            int delayIndex;
            if (x1 == 0) {
                if (y1 == 0) {
                    return 0;
                }
            } else {
                if ((int)x1 < 0) {
                    return 0;
                }
                if ((int)x1 >= 400) {
                    return 0;
                }
            }
            if (y1 > 399) {
                return 0;
            }
            if (DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[y1 * 400 + x1] == 0) {
                return 0;
            }
            int targetUnitID = this->tribes[tribeID].selectionTargetUnitID;
            int const targetUnitX = DAT_UnitsState::instance.units[targetUnitID].x;
            int const targetUnitY = DAT_UnitsState::instance.units[targetUnitID].y;
            int targetArea
                = (short)DAT_TileMapState::instance
                      .PathConnectionLayer[DAT_ViewportRenderState::instance.translationMatrix[targetUnitY].addXgetTile
                          + targetUnitX];
            int const tile = DAT_ViewportRenderState::instance.translationMatrix[y1].addXgetTile + x1;
            int const area = (short)DAT_TileMapState::instance.PathConnectionLayer[tile];
            if (DAT_TileMapState::instance.LogicLayer[tile] & 0x30) {
                return 0;
            }
            DAT_PathFindingState::instance.field_0x98 = 0;
            ++this->fcn_mtribe;
            if (targetUnitID
                == MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getFirstUnitInTribeThatIsOnXTerrain, this)(
                    tribeID)) {
                targetArea = MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::canNavigateFunctionReturnsArea,
                    DAT_PathFindingState::ptr)(this->tribes[tribeID].owner, area,
                    DAT_UnitsState::instance.units[targetUnitID].x, DAT_UnitsState::instance.units[targetUnitID].y);
                if (targetArea == 0) {
                    return MACRO_CALL_MEMBER(Map::Units::TribesState_Func::applyMoveCommandOrRallyCommandToTribe, this)(
                        tribeID, x1, y1, rallyBool, storeAsRallyPoint);
                }
                targetUnitID = this->tribes[tribeID].selectionTargetUnitID;
                climbing = 1;
            } else if (targetArea == 0) {
                return MACRO_CALL_MEMBER(Map::Units::TribesState_Func::applyMoveCommandOrRallyCommandToTribe, this)(
                    tribeID, x1, y1, rallyBool, storeAsRallyPoint);
            }
            if (area <= 0) {
                return 0;
            }
            if (MACRO_CALL_MEMBER(Map::Units::TribesState_Func::isTribeAllAssassins, this)(tribeID)) {
                allAssassins = 1;
            } else if (targetArea != area) {
                int const canClimb
                    = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::tribeContainsUnitThatCanClimb, this)(tribeID);
                int const climbArea = MACRO_CALL_MEMBER(
                    Map::Navigation::PathFindingState_Func::calculateCanPlayerUnitsNavigateToAreaFromArea,
                    DAT_PathFindingState::ptr)(this->tribes[tribeID].owner, targetArea, area, canClimb);
                if (climbArea == 0) {
                    if (!MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::someBinaryAlgFunctionPathFinding,
                            DAT_PathFindingState::ptr)(targetUnitID)) {
                        return 0;
                    }
                    if (!MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::findCrossAreaBridgeTileToTarget,
                            DAT_PathFindingState::ptr)(targetUnitID, x1, y1)) {
                        return 0;
                    }
                    crossArea = 1;
                    crossAreaTargetTile = DAT_PathFindingState::instance.ALG_TargetTile;
                    crossAreaResultTile = DAT_PathFindingState::instance.ALG_ResultTile;
                } else if (!MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::setClimbBasedOnClosestClimbData,
                               DAT_PathFindingState::ptr)(targetUnitID, targetArea, climbArea)) {
                    return 0;
                }
            }
            if (storeAsRallyPoint) {
                this->tribes[tribeID].isRallyingUnk = (short)rallyBool;
                this->tribes[tribeID].rallyPointArray[0][0] = DAT_UnitsState::instance.units[targetUnitID].x;
                this->tribes[tribeID].rallyPointArray[0][1] = DAT_UnitsState::instance.units[targetUnitID].y;
                this->tribes[tribeID].rallyPointArray[1][0] = (short)x1;
                this->tribes[tribeID].rallyPointArray[1][1] = (short)y1;
                this->tribes[tribeID].currentRallyPointIndex = 1;
                this->tribes[tribeID].rallyPointCount = 2;
                this->tribes[tribeID].containsRabbit = 0;
            }
            this->ALG_ResultTileIndex = 0;
            this->field_0x18 = 0;
            if (DAT_TileMapState::instance.LogicLayer[tile] & 0x100) {
                defensive = 1;
            }
            storeAsRallyPoint = 0;
            if (DAT_TileMapState::instance.LogicLayer[tile] & 0x10000000) {
                defensive = 1;
            }
            rallyBool = 1;
            if (allAssassins) {
                MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::pathFindingWithBuildingsIncluded,
                    DAT_PathFindingState::ptr)(x1, y1, 0xffffffff, 0xffffffff, 500, 0);
            } else if (climbing) {
                MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::findPathUsingClimbingWithHeightMargin16,
                    DAT_PathFindingState::ptr)(x1, y1, 0xffffffff, 0xffffffff, 500, FALSE);
            } else {
                MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::findLinkageBasedPathOrWalkRadius,
                    DAT_PathFindingState::ptr)(x1, y1, -1, -1, 500, FALSE);
            }
            if (!MACRO_CALL_MEMBER(Map::Units::TribesState_Func::anyUnitsOfTribeAreOutsideCoverageOfPathFindingAlg,
                    this)(tribeID, DAT_PathFindingState::instance.searchGeneration)) {
                do {
                    searchBudget += 500;
                    if (searchBudget >= 0x13a10 || ((climbing || defensive) && searchBudget >= 8000)) {
                        if (!DAT_PathFindingState::instance.field_0x98) {
                            if (allAssassins) {
                                if (!MACRO_CALL_MEMBER(
                                        Map::Navigation::PathFindingState_Func::pathFindingWithBuildingsIncluded,
                                        DAT_PathFindingState::ptr)(x1, y1, targetUnitX, targetUnitY, 100000, 0)) {
                                    return 0;
                                }
                            } else if (climbing) {
                                if (!MACRO_CALL_MEMBER(
                                        Map::Navigation::PathFindingState_Func::findPathUsingClimbingWithHeightMargin16,
                                        DAT_PathFindingState::ptr)(x1, y1, targetUnitX, targetUnitY, 100000, FALSE)) {
                                    return 0;
                                }
                            } else if (!MACRO_CALL_MEMBER(
                                           Map::Navigation::PathFindingState_Func::findLinkageBasedPathOrWalkRadius,
                                           DAT_PathFindingState::ptr)(
                                           x1, y1, targetUnitX, targetUnitY, 100000, FALSE)) {
                                return 0;
                            }
                        }
                        MACRO_CALL_MEMBER(
                            Map::Units::TribesState_Func::applyMovementDistanceToUnitsInTribeBasedOnUnitNumberInTribe,
                            this)(tribeID);
                        goto planDestinations;
                    }
                    rallyBool = DAT_PathFindingState::instance.searchQueue.currentDistance;
                    if (allAssassins) {
                        MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::pathFindingWithBuildingsIncluded,
                            DAT_PathFindingState::ptr)(x1, y1, 0xffffffff, 0xffffffff, searchBudget, 1);
                    } else if (climbing) {
                        MACRO_CALL_MEMBER(
                            Map::Navigation::PathFindingState_Func::findPathUsingClimbingWithHeightMargin16,
                            DAT_PathFindingState::ptr)(x1, y1, 200, 0, searchBudget, TRUE);
                    } else {
                        MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::findLinkageBasedPathOrWalkRadius,
                            DAT_PathFindingState::ptr)(x1, y1, -1, -1, searchBudget, TRUE);
                    }
                } while (
                    !MACRO_CALL_MEMBER(Map::Units::TribesState_Func::anyUnitsOfTribeAreOutsideCoverageOfPathFindingAlg,
                        this)(tribeID, DAT_PathFindingState::instance.searchGeneration));
            }
            MACRO_CALL_MEMBER(Map::Units::TribesState_Func::applyMovementDistanceToUnitsInTribe, this)(tribeID);
        planDestinations:
            if (0 < this->tribes[tribeID].size) {
                do {
                    unitID = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(
                        tribeID, index);
                    ++index;
                    if (DAT_UnitsState::instance.units[unitID].logicalState == Map::Units::ULS_NORMAL
                        && DAT_UnitsState::instance.units[unitID].dying == 0
                        && DAT_UnitsState::instance.units[unitID].usingTeleport == 0
                        && DAT_UnitsState::instance.units[unitID].field_0x413 == 0
                        && DAT_UnitsState::instance.units[unitID].state.generic != (UnitStateShort)0xcf
                        && DAT_UnitsState::instance.units[unitID].rallyRelatedFlag == 0
                        && DAT_UnitsState::instance.units[unitID].moveRelatedFlag != 1
                        && DAT_UnitsState::instance.units[unitID].moveableUnk != 0
                        && DAT_UnitsState::instance.units[unitID].unitType != Map::Units::UT_S_TREBUCHET
                        && DAT_UnitsState::instance.units[unitID].unitType != Map::Units::UT_S_MANGONEL
                        && DAT_UnitsState::instance.units[unitID].unitType != Map::Units::UT_S_BALLISTA
                        && (DAT_UnitsState::instance.units[unitID].unitType != Map::Units::UT_S_CATAPULT
                            || DAT_UnitsState::instance.units[unitID]
                                    .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                                == 2)
                        && (DAT_UnitsState::instance.units[unitID].unitType != Map::Units::UT_S_FBALLISTA
                            || DAT_UnitsState::instance.units[unitID]
                                    .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                                == 2)
                        && (DAT_UnitsState::instance.units[unitID].unitType != Map::Units::UT_S_TOWER
                            || DAT_UnitsState::instance.units[unitID]
                                    .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                                == 4)
                        && (DAT_UnitsState::instance.units[unitID].unitType != Map::Units::UT_S_BATTERINGRAM
                            || DAT_UnitsState::instance.units[unitID]
                                    .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                                == 4)
                        && (DAT_UnitsState::instance.units[unitID].unitType != Map::Units::UT_S_SHIELD
                            || DAT_UnitsState::instance.units[unitID]
                                    .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                                == 1)) {
                        if (DAT_UnitsState::instance.units[unitID].unitType == Map::Units::UT_E_ENGINEER) {
                            DAT_UnitsState::instance.units[unitID].field_0x3c4 = 0;
                        }
                        if (allAssassins) {
                            if (defensive) {
                                if (storeAsRallyPoint == 0) {
                                    int const found = MACRO_CALL_MEMBER(
                                        Map::Navigation::PathFindingState_Func::pathFindingResultBased,
                                        DAT_PathFindingState::ptr)(1, x1, y1, rallyBool);
                                    ++this->ALG_ResultTileIndex;
                                    if (!found) {
                                        storeAsRallyPoint = 1;
                                        this->ALG_ResultTileIndex = 0;
                                        MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::
                                                              findNextTileInExistingSearchThatIsModuloDistanceAway,
                                            DAT_PathFindingState::ptr)(1, x1, y1);
                                        ++this->ALG_ResultTileIndex;
                                    }
                                } else if (storeAsRallyPoint == 1) {
                                    MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::
                                                          findNextTileInExistingSearchThatIsModuloDistanceAway,
                                        DAT_PathFindingState::ptr)(1, x1, y1);
                                    ++this->ALG_ResultTileIndex;
                                }
                            } else if (storeAsRallyPoint == 0) {
                                int const found = MACRO_CALL_MEMBER(
                                    Map::Navigation::PathFindingState_Func::
                                        findNextTileByModuloAmongPreviousSearchNotOnDefensiveStructure,
                                    DAT_PathFindingState::ptr)(3, x1, y1);
                                ++this->ALG_ResultTileIndex;
                                if (!found) {
                                    storeAsRallyPoint = 1;
                                    this->ALG_ResultTileIndex = 0;
                                    MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::
                                                          findNextTileInExistingSearchThatIsModuloDistanceAway,
                                        DAT_PathFindingState::ptr)(3, x1, y1);
                                    ++this->ALG_ResultTileIndex;
                                }
                            } else if (storeAsRallyPoint == 1) {
                                MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::
                                                      findNextTileInExistingSearchThatIsModuloDistanceAway,
                                    DAT_PathFindingState::ptr)(3, x1, y1);
                                ++this->ALG_ResultTileIndex;
                            }
                        } else if (this->tribes[tribeID].unkIsAnimalTribe) {
                            MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::
                                                  findNextTileInExistingSearchThatIsModuloDistanceAway,
                                DAT_PathFindingState::ptr)(3, x1, y1);
                            ++this->ALG_ResultTileIndex;
                        } else if (defensive || climbing) {
                            MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::
                                                  findNextTileInExistingSearchThatIsModuloDistanceAway,
                                DAT_PathFindingState::ptr)(1, x1, y1);
                            ++this->ALG_ResultTileIndex;
                        } else if (DAT_UnitsState::instance.units[unitID].unitType == Map::Units::UT_S_CATAPULT
                            || DAT_UnitsState::instance.units[unitID].unitType == Map::Units::UT_S_FBALLISTA
                            || DAT_UnitsState::instance.units[unitID].unitType == Map::Units::UT_S_TOWER
                            || DAT_UnitsState::instance.units[unitID].unitType == Map::Units::UT_S_BATTERINGRAM
                            || DAT_UnitsState::instance.units[unitID].unitType == Map::Units::UT_S_SHIELD) {
                            MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::
                                                  findNextTileInExistingSearchThatIsModuloDistanceAway,
                                DAT_PathFindingState::ptr)(4, x1, y1);
                            ++this->ALG_ResultTileIndex;
                        } else {
                            MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::
                                                  findNextTileInExistingSearchThatIsModuloDistanceAway,
                                DAT_PathFindingState::ptr)(2, x1, y1);
                            ++this->ALG_ResultTileIndex;
                        }
                        if ((int)this->ALG_ResultTileIndex >= 4000) {
                            break;
                        }
                        DAT_UnitsState::instance.units[unitID].plannedDestinationX = (short)this->ALG_ResultX;
                        DAT_UnitsState::instance.units[unitID].plannedDestinationY = (short)this->ALG_ResultY;
                    }
                } while (index < this->tribes[tribeID].size);
            }
            index = 0;
            if (0 < this->tribes[tribeID].size) {
                do {
                    unitID = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(
                        tribeID, index);
                    ++index;
                    if (DAT_UnitsState::instance.units[unitID].logicalState == Map::Units::ULS_NORMAL
                        && DAT_UnitsState::instance.units[unitID].dying == 0
                        && DAT_UnitsState::instance.units[unitID].usingTeleport == 0
                        && DAT_UnitsState::instance.units[unitID].field_0x413 == 0
                        && (unitState = DAT_UnitsState::instance.units[unitID].state.generic,
                            unitState != (UnitStateShort)0xcf)
                        && DAT_UnitsState::instance.units[unitID].rallyRelatedFlag == 0
                        && DAT_UnitsState::instance.units[unitID].moveRelatedFlag != 1
                        && DAT_UnitsState::instance.units[unitID].moveableUnk != 0
                        && DAT_UnitsState::instance.units[unitID].unitType != Map::Units::UT_S_TREBUCHET
                        && DAT_UnitsState::instance.units[unitID].unitType != Map::Units::UT_S_MANGONEL
                        && DAT_UnitsState::instance.units[unitID].unitType != Map::Units::UT_S_BALLISTA
                        && (DAT_UnitsState::instance.units[unitID].unitType != Map::Units::UT_S_CATAPULT
                            || DAT_UnitsState::instance.units[unitID]
                                    .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                                == 2)
                        && (DAT_UnitsState::instance.units[unitID].unitType != Map::Units::UT_S_FBALLISTA
                            || DAT_UnitsState::instance.units[unitID]
                                    .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                                == 2)
                        && (DAT_UnitsState::instance.units[unitID].unitType != Map::Units::UT_S_TOWER
                            || DAT_UnitsState::instance.units[unitID]
                                    .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                                == 4)
                        && (DAT_UnitsState::instance.units[unitID].unitType != Map::Units::UT_S_BATTERINGRAM
                            || DAT_UnitsState::instance.units[unitID]
                                    .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                                == 4)
                        && (DAT_UnitsState::instance.units[unitID].unitType != Map::Units::UT_S_SHIELD
                            || DAT_UnitsState::instance.units[unitID]
                                    .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                                == 1)) {
                        if (unitState == Map::Units::States::US_MELEE_ATTACK) {
                            DAT_UnitsState::instance.units[unitID].movementCooldown
                                = DAT_UnitsState::instance.units[unitID].movementSpeed * -4;
                        }
                        DAT_UnitsState::instance.units[unitID].state.generic
                            = Map::Units::States::US_MOVE_TO_DESTINATION;
                        DAT_UnitsState::instance.units[unitID].movementType_OR_targetUnitID = 0;
                        DAT_UnitsState::instance.units[unitID].targetedBuildingTile = 0;
                        if (allAssassins) {
                            DAT_PathFindingState::instance.allAssassinsUnk = 1;
                        } else if (climbing) {
                            DAT_PathFindingState::instance.notAllAssassinsUnk = 0;
                        } else {
                            DAT_PathFindingState::instance.notAllAssassinsUnk = !DAT_EntityState::instance.fireCount;
                        }
                        DAT_UnitsState::instance.units[unitID]._someX_2 = 0;
                        DAT_UnitsState::instance.units[unitID]._someY_2 = 0;
                        MACRO_CALL_MEMBER(Synchrony::GameSynchronyState_Func::throttledMultiplayerSyncUpdate,
                            DAT_GameSynchronyState::ptr)();
                        if (unitState != Map::Units::States::US_MELEE_ATTACK
                            && DAT_UnitsState::instance.units[unitID].plannedDestinationX
                                == DAT_UnitsState::instance.units[unitID].destinationXPosition
                            && DAT_UnitsState::instance.units[unitID].plannedDestinationY
                                == DAT_UnitsState::instance.units[unitID].destinationYPosition
                            && DAT_UnitsState::instance.units[unitID].tunnelerFinishedDigging == 2) {
                            DAT_UnitsState::instance.units[unitID].unitSpeedMatchingRelatedUnk = 0x10;
                        } else {
                            if (!MACRO_CALL_MEMBER(
                                    Map::Units::UnitsState_Func::setDestinationForUnit, DAT_UnitsState::ptr)(unitID,
                                    DAT_UnitsState::instance.units[unitID].plannedDestinationX,
                                    DAT_UnitsState::instance.units[unitID].plannedDestinationY, 0)) {
                                if (!crossArea
                                    || !(DAT_TileMapState::instance
                                             .LogicLayer[DAT_UnitsState::instance.units[unitID].tile]
                                        & 0x10000100)) {
                                    goto unitMoved;
                                }
                                MACRO_CALL_MEMBER(
                                    Map::Units::UnitsState_Func::setDestinationForUnit, DAT_UnitsState::ptr)(unitID,
                                    crossAreaTargetTile
                                        - DAT_ViewportRenderState::instance
                                            .translationMatrix[DAT_ViewportRenderState::instance
                                                    .tileTranslationMatrix_YComponent[crossAreaTargetTile]]
                                            .addXgetTile,
                                    DAT_ViewportRenderState::instance
                                        .tileTranslationMatrix_YComponent[crossAreaTargetTile],
                                    0);
                                DAT_UnitsState::instance.units[unitID].state.generic = Map::Units::States::US_APPEAR;
                                DAT_UnitsState::instance.units[unitID]
                                    .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                                    = crossAreaResultTile;
                            }
                            if (speedMatching != Map::Units::Instructions::UMSE_0) {
                                DAT_UnitsState::instance.units[unitID].unitSpeedMatchingRelatedUnk = 0x10;
                            }
                        }
                    unitMoved:
                        DAT_PathFindingState::instance.notAllAssassinsUnk = 0;
                        if (!DAT_PathFindingState::instance.field_0x7c) {
                            ++this->field_0x18;
                        } else {
                            --this->field_0x18;
                        }
                    }
                } while (index < this->tribes[tribeID].size);
            }
            MACRO_CALL_MEMBER(Map::Units::TribesState_Func::applyUnitTopSpeedDelayBasedOnTribeSize, this)(
                tribeID, FALSE);
            index = 0;
            this->tribes[tribeID].someUnitID = 0;
            if (0 < this->tribes[tribeID].size) {
                do {
                    unitID = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(
                        tribeID, index);
                    ++index;
                    if (DAT_UnitsState::instance.units[unitID].logicalState == Map::Units::ULS_NORMAL
                        && DAT_UnitsState::instance.units[unitID].dying == 0
                        && DAT_UnitsState::instance.units[unitID].usingTeleport == 0
                        && DAT_UnitsState::instance.units[unitID].field_0x413 == 0
                        && DAT_UnitsState::instance.units[unitID].state.generic != (UnitStateShort)0xcf
                        && DAT_UnitsState::instance.units[unitID].rallyRelatedFlag == 0
                        && DAT_UnitsState::instance.units[unitID].moveRelatedFlag != 1
                        && DAT_UnitsState::instance.units[unitID].moveableUnk != 0
                        && DAT_UnitsState::instance.units[unitID].unitType != Map::Units::UT_S_TREBUCHET
                        && DAT_UnitsState::instance.units[unitID].unitType != Map::Units::UT_S_MANGONEL
                        && DAT_UnitsState::instance.units[unitID].unitType != Map::Units::UT_S_BALLISTA
                        && (DAT_UnitsState::instance.units[unitID].unitType != Map::Units::UT_S_CATAPULT
                            || DAT_UnitsState::instance.units[unitID]
                                    .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                                == 2)
                        && (DAT_UnitsState::instance.units[unitID].unitType != Map::Units::UT_S_FBALLISTA
                            || DAT_UnitsState::instance.units[unitID]
                                    .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                                == 2)
                        && (DAT_UnitsState::instance.units[unitID].unitType != Map::Units::UT_S_TOWER
                            || DAT_UnitsState::instance.units[unitID]
                                    .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                                == 4)
                        && (DAT_UnitsState::instance.units[unitID].unitType != Map::Units::UT_S_BATTERINGRAM
                            || DAT_UnitsState::instance.units[unitID]
                                    .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                                == 4)
                        && (DAT_UnitsState::instance.units[unitID].unitType != Map::Units::UT_S_SHIELD
                            || DAT_UnitsState::instance.units[unitID]
                                    .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                                == 1)) {
                        delayIndex = DAT_UnitsState::instance.units[unitID].topSpeedDelayIndex;
                        if (this->tribes[tribeID].unkIsAnimalTribe) {
                            DAT_UnitsState::instance.units[unitID].moveInstructionSpeedDelayTracker
                                = (short)DAT_UnitSelectionDefinedData::instance.UnitInstructionMoveDelay[delayIndex]
                                * 3;
                        } else if ((int)this->field_0x18 >= 0) {
                            DAT_UnitsState::instance.units[unitID].moveInstructionSpeedDelayTracker
                                = (short)DAT_UnitSelectionDefinedData::instance.UnitInstructionMoveDelay[delayIndex]
                                * 2;
                        } else {
                            DAT_UnitsState::instance.units[unitID].moveInstructionSpeedDelayTracker
                                = (short)DAT_UnitSelectionDefinedData::instance.UnitInstructionMoveDelay[delayIndex];
                        }
                        if ((int)this->field_0x18 >= 0) {
                            DAT_UnitsState::instance.units[unitID].moveDelay
                                = (short)(DAT_UnitSelectionDefinedData::instance.UnitMoveDelay[delayIndex] / 2);
                        } else {
                            DAT_UnitsState::instance.units[unitID].moveDelay = 0;
                        }
                        if (DAT_UnitsState::instance.units[unitID].movementCooldown != 0) {
                            DAT_UnitsState::instance.units[unitID].moveDelay = 0;
                        }
                        DAT_UnitsState::instance.units[unitID].moveInstructionSpeedDelayTracker = 0;
                        DAT_UnitsState::instance.units[unitID].moveDelay = 0;
                        DAT_UnitsState::instance.units[unitID].horseArcherShootingVariation = 0;
                        DAT_UnitsState::instance.units[unitID].targetingType
                            = Map::Units::UIT_NO_INSTRUCTION_OR_MOVEUnk;
                    }
                } while (index < this->tribes[tribeID].size);
            }
            return 1;
        }
    }
}
}
