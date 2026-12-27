#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsStateConstants.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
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

        using Map::Units::Instructions::UnitMatchSpeedEnum;
        using WindowsHelper::Enums::BOOLEnum;

        /*
          Written section by section against the original rather than the decompiler's
          output. What each part of the shape is for:
          - The tribe is always subscripted, never bound to a pointer or a reference: MSVC then
            keeps `this + tribeID * 0x334` in a stack slot and reads the fields at +0x5a, +0x5c, ...
            as the original does. A `Tribe*` or `Tribe&` folds the 0x28 into the base instead.
          - The original keeps `this` in memory at entry and in the second unit loop, and only loads
            it into a register in between (register pieces). That needs `this` to rank below x1, y1,
            the target unit and its offset in the first colouring round, and its rank comes almost
            entirely from the `++this->ALG_ResultTileIndex` in the arms of the first unit loop. Hence
            the shape of that chain: the fallback search is written once per branch behind a re-test
            of `storeAsRallyPoint`, `defensive || climbing` is one arm, and the last two arms share
            one increment. The compiler produces the same instructions for the longer spelling with
            a call and an increment in every arm, but then `this` takes a callee-saved register for
            the whole function.
          - One `targetArea` holds the target unit's area and then the result of
            canNavigateFunctionReturnsArea; one `defensive` flag is set by two separate
            tests of the logic word (0x526676 stores the same 1 into one slot twice).
          - `storeAsRallyPoint` is dead after the rally point is stored, and the original
            keeps the "fallback search started" state in its slot, so it is reused for that.
          - The filter reads `unitType` from the unit every time. Through a local, MSVC
            knows the type after each passing digTile test and threads the jump past the
            remaining type tests; the original tests them all in line.
          - The filter is written out in all three loops: one static helper for it,
            called from the first and third loop, cost 15 points (53.8% -> 38.4%).
          - The loops increment `index` right after reading the unit, not in the `for`
            header: the increment in the header costs 0.04 in quick_diff.
          - One `index` serves all three loops.
          - The move delay is stored from each arm so the multiply is done in 16 bits
            (`imul dx, dx, 3` / `add dx, dx`), as the original does. The delay index is read from
            the unit in each expression: as a named local it is one more value in the block that
            tests `isAnimalTribe`, and the tribe address then takes ebp from `tribeID` in that loop.
          - The locals are declared in the order of the original's stores at entry.
         */
        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005267C0
        // FUNCTION: STRONGHOLDCRUSADER 0x005263A0
        undefined4 TribesState::giveTribeMoveInstruction(
            int tribeID, uint x1, uint y1, int rallyBool, int storeAsRallyPoint, UnitMatchSpeedEnum speedMatching)
        {
            BOOLEnum defensive = FALSE;
            BOOLEnum climbing = FALSE;
            int index = 0;
            int searchBudget = 500;
            BOOLEnum crossArea = FALSE;
            int crossAreaTargetTile = 0;
            int crossAreaResultTile = 0;
            BOOLEnum allAssassins = FALSE;
            UnitStateShort unitState;
            if (x1 == 0) {
                if (y1 == 0) {
                    return 0;
                }
            } else {
                if ((int)x1 < 0) {
                    return 0;
                }
                if ((int)x1 >= MC_MAP_XY_LIMIT) {
                    return 0;
                }
            }
            if (y1 > MC_MAP_XY_LIMIT_MIN_1) {
                return 0;
            }
            if (DAT_ViewportRenderState.validTiles[y1 * MC_MAP_XY_LIMIT + x1] == 0) {
                return 0;
            }
            int targetUnitID = this->tribes[tribeID].selectionTargetUnitID;
            int const targetUnitX = DAT_UnitsState.units[targetUnitID].x;
            int const targetUnitY = DAT_UnitsState.units[targetUnitID].y;
            int targetArea = (short)DAT_TileMapState
                                 .PathConnectionLayer[DAT_ViewportRenderState.translationMatrix[targetUnitY].addXgetTile
                                     + targetUnitX];
            int const tile = DAT_ViewportRenderState.translationMatrix[y1].addXgetTile + x1;
            int const area = (short)DAT_TileMapState.PathConnectionLayer[tile];
            if (DAT_TileMapState.LogicLayer[tile] & (LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE)) {
                return 0;
            }
            DAT_PathFindingState.isReachedViaLadder = 0;
            ++this->fcn_mtribe;
            if (targetUnitID == this->getFirstUnitInTribeThatIsOnXTerrain(tribeID)) {
                targetArea = DAT_PathFindingState.canNavigateFunctionReturnsArea(this->tribes[tribeID].owner, area,
                    DAT_UnitsState.units[targetUnitID].x, DAT_UnitsState.units[targetUnitID].y);
                if (targetArea == 0) {
                    return this->applyMoveCommandOrRallyCommandToTribe(tribeID, x1, y1, rallyBool, storeAsRallyPoint);
                }
                targetUnitID = this->tribes[tribeID].selectionTargetUnitID;
                climbing = TRUE;
            } else if (targetArea == 0) {
                return this->applyMoveCommandOrRallyCommandToTribe(tribeID, x1, y1, rallyBool, storeAsRallyPoint);
            }
            if (area <= 0) {
                return 0;
            }
            if (this->isTribeAllAssassins(tribeID)) {
                allAssassins = TRUE;
            } else if (area != targetArea) {
                int const canClimb = this->tribeContainsUnitThatCanClimb(tribeID);
                int const climbArea = DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                    this->tribes[tribeID].owner, targetArea, area, canClimb);
                if (climbArea == 0) {
                    if (!DAT_PathFindingState.isUnitConfinedToWallsOrKeep(targetUnitID)) {
                        return 0;
                    }
                    if (!DAT_PathFindingState.findCrossAreaBridgeTileToTarget(targetUnitID, x1, y1)) {
                        return 0;
                    }
                    crossArea = TRUE;
                    crossAreaTargetTile = DAT_PathFindingState.ALG_TargetTile;
                    crossAreaResultTile = DAT_PathFindingState.ALG_ResultTile;
                } else if (!DAT_PathFindingState.setClimbBasedOnClosestClimbData(targetUnitID, targetArea, climbArea)) {
                    return 0;
                }
            }
            if (storeAsRallyPoint) {
                this->tribes[tribeID].rallyMode = (short)rallyBool;
                this->tribes[tribeID].rallyPointArray[0][0] = DAT_UnitsState.units[targetUnitID].x;
                this->tribes[tribeID].rallyPointArray[0][1] = DAT_UnitsState.units[targetUnitID].y;
                this->tribes[tribeID].rallyPointArray[1][0] = (short)x1;
                this->tribes[tribeID].rallyPointArray[1][1] = (short)y1;
                this->tribes[tribeID].currentRallyPointIndex = 1;
                this->tribes[tribeID].rallyPointCount = 2;
                this->tribes[tribeID].attackTargetIsRabbit = 0;
            }
            this->ALG_ResultTileIndex = 0;
            this->field_0x18 = 0;
            storeAsRallyPoint = 0;
            if (DAT_TileMapState.LogicLayer[tile] & LogicHelpers::L_WALL_OR_GATEHOUSE) {
                defensive = TRUE;
            }
            if (DAT_TileMapState.LogicLayer[tile] & LogicHelpers::L_KEEP_NON_MANOR_HOUSE) {
                defensive = TRUE;
            }
            rallyBool = 1;
            if (allAssassins) {
                DAT_PathFindingState.pathFindingWithBuildingsIncluded(x1, y1, -1, -1, 500, 0);
            } else if (climbing) {
                DAT_PathFindingState.findPathUsingClimbingWithHeightMargin16(x1, y1, -1, -1, 500, FALSE);
            } else {
                DAT_PathFindingState.findLinkageBasedPathOrWalkRadius(x1, y1, -1, -1, 500, FALSE);
            }
            BOOLEnum searchGaveUp = FALSE;
            // a for-loop stepping searchBudget instead changes 326 instructions (quick_diff 0.558 -> 0.549)
            while (!this->anyUnitsOfTribeAreOutsideCoverageOfPathFindingAlg(
                tribeID, DAT_PathFindingState.searchGeneration)) {
                searchBudget += 500;
                if (searchBudget >= MC_MAP_TILES_COUNT || ((climbing || defensive) && searchBudget >= 8000)) {
                    if (!DAT_PathFindingState.isReachedViaLadder) {
                        if (allAssassins) {
                            if (!DAT_PathFindingState.pathFindingWithBuildingsIncluded(
                                    x1, y1, targetUnitX, targetUnitY, 100000, 0)) {
                                return 0;
                            }
                        } else if (climbing) {
                            if (!DAT_PathFindingState.findPathUsingClimbingWithHeightMargin16(
                                    x1, y1, targetUnitX, targetUnitY, 100000, FALSE)) {
                                return 0;
                            }
                        } else if (!DAT_PathFindingState.findLinkageBasedPathOrWalkRadius(
                                       x1, y1, targetUnitX, targetUnitY, 100000, FALSE)) {
                            return 0;
                        }
                    }
                    this->applyMovementDistanceToUnitsInTribeBasedOnUnitNumberInTribe(tribeID);
                    searchGaveUp = TRUE;
                    break;
                }
                rallyBool = DAT_PathFindingState.searchQueue.currentDistance;
                if (allAssassins) {
                    DAT_PathFindingState.pathFindingWithBuildingsIncluded(x1, y1, -1, -1, searchBudget, 1);
                } else if (climbing) {
                    DAT_PathFindingState.findPathUsingClimbingWithHeightMargin16(x1, y1, 200, 0, searchBudget, TRUE);
                } else {
                    DAT_PathFindingState.findLinkageBasedPathOrWalkRadius(x1, y1, -1, -1, searchBudget, TRUE);
                }
            }
            if (!searchGaveUp) {
                this->applyMovementDistanceToUnitsInTribe(tribeID);
            }
            while (index < this->tribes[tribeID].size) {
                int const unitID = this->getUnitIDForIndexInTribe(tribeID, index);
                ++index;
                if (DAT_UnitsState.units[unitID].logicalState == Map::Units::ULS_NORMAL
                    && DAT_UnitsState.units[unitID].dying == 0 && DAT_UnitsState.units[unitID].usingTeleport == 0
                    && DAT_UnitsState.units[unitID].isRopeClimbing == 0
                    && DAT_UnitsState.units[unitID].state.generic != Map::Units::States::US_CHASE_PREY
                    && DAT_UnitsState.units[unitID].rallyRelatedFlag == 0
                    && DAT_UnitsState.units[unitID].moveRelatedFlag != 1 && DAT_UnitsState.units[unitID].isMovable != 0
                    && DAT_UnitsState.units[unitID].unitType != Map::Units::UT_S_TREBUCHET
                    && DAT_UnitsState.units[unitID].unitType != Map::Units::UT_S_MANGONEL
                    && DAT_UnitsState.units[unitID].unitType != Map::Units::UT_S_BALLISTA
                    && (DAT_UnitsState.units[unitID].unitType != Map::Units::UT_S_CATAPULT
                        || DAT_UnitsState.units[unitID]
                                .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                            == Buildings::SECR_CATAPULT)
                    && (DAT_UnitsState.units[unitID].unitType != Map::Units::UT_S_FBALLISTA
                        || DAT_UnitsState.units[unitID]
                                .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                            == Buildings::SECR_FIRE_BALLISTA)
                    && (DAT_UnitsState.units[unitID].unitType != Map::Units::UT_S_TOWER
                        || DAT_UnitsState.units[unitID]
                                .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                            == Buildings::SECR_SIEGE_TOWER)
                    && (DAT_UnitsState.units[unitID].unitType != Map::Units::UT_S_BATTERINGRAM
                        || DAT_UnitsState.units[unitID]
                                .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                            == Buildings::SECR_BATTERING_RAM)
                    && (DAT_UnitsState.units[unitID].unitType != Map::Units::UT_S_SHIELD
                        || DAT_UnitsState.units[unitID]
                                .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                            == Buildings::SECR_PORTABLE_SHIELD)) {
                    if (DAT_UnitsState.units[unitID].unitType == Map::Units::UT_E_ENGINEER) {
                        DAT_UnitsState.units[unitID].isHeatingOil = 0;
                    }
                    // storeAsRallyPoint is 0 until a search finds nothing and 1 from then on (see the comment
                    // above the function for why the fallback is behind a re-test and not in an else)
                    if (allAssassins) {
                        if (defensive) {
                            if (storeAsRallyPoint == 0) {
                                int const found = DAT_PathFindingState.pathFindingResultBased(1, x1, y1, rallyBool);
                                ++this->ALG_ResultTileIndex;
                                if (!found) {
                                    storeAsRallyPoint = 1;
                                    this->ALG_ResultTileIndex = 0;
                                }
                            }
                            if (storeAsRallyPoint == 1) {
                                DAT_PathFindingState.findNextTileInExistingSearchThatIsModuloDistanceAway(1, x1, y1);
                                ++this->ALG_ResultTileIndex;
                            }
                        } else {
                            if (storeAsRallyPoint == 0) {
                                int const found
                                    = DAT_PathFindingState
                                          .findNextTileByModuloAmongPreviousSearchNotOnDefensiveStructure(3, x1, y1);
                                ++this->ALG_ResultTileIndex;
                                if (!found) {
                                    storeAsRallyPoint = 1;
                                    this->ALG_ResultTileIndex = 0;
                                }
                            }
                            if (storeAsRallyPoint == 1) {
                                DAT_PathFindingState.findNextTileInExistingSearchThatIsModuloDistanceAway(3, x1, y1);
                                ++this->ALG_ResultTileIndex;
                            }
                        }
                    } else if (this->tribes[tribeID].isAnimalTribe) {
                        DAT_PathFindingState.findNextTileInExistingSearchThatIsModuloDistanceAway(3, x1, y1);
                        ++this->ALG_ResultTileIndex;
                    } else if (defensive || climbing) {
                        DAT_PathFindingState.findNextTileInExistingSearchThatIsModuloDistanceAway(1, x1, y1);
                        ++this->ALG_ResultTileIndex;
                    } else {
                        if (DAT_UnitsState.units[unitID].unitType == Map::Units::UT_S_CATAPULT
                            || DAT_UnitsState.units[unitID].unitType == Map::Units::UT_S_FBALLISTA
                            || DAT_UnitsState.units[unitID].unitType == Map::Units::UT_S_TOWER
                            || DAT_UnitsState.units[unitID].unitType == Map::Units::UT_S_BATTERINGRAM
                            || DAT_UnitsState.units[unitID].unitType == Map::Units::UT_S_SHIELD) {
                            DAT_PathFindingState.findNextTileInExistingSearchThatIsModuloDistanceAway(4, x1, y1);
                        } else {
                            DAT_PathFindingState.findNextTileInExistingSearchThatIsModuloDistanceAway(2, x1, y1);
                        }
                        ++this->ALG_ResultTileIndex;
                    }
                    if ((int)this->ALG_ResultTileIndex >= 4000) {
                        break;
                    }
                    DAT_UnitsState.units[unitID].plannedDestinationX = (short)this->ALG_ResultX;
                    DAT_UnitsState.units[unitID].plannedDestinationY = (short)this->ALG_ResultY;
                }
            }
            for (index = 0; index < this->tribes[tribeID].size;) {
                int const unitID = this->getUnitIDForIndexInTribe(tribeID, index);
                ++index;
                if (DAT_UnitsState.units[unitID].logicalState == Map::Units::ULS_NORMAL
                    && DAT_UnitsState.units[unitID].dying == 0 && DAT_UnitsState.units[unitID].usingTeleport == 0
                    && DAT_UnitsState.units[unitID].isRopeClimbing == 0
                    // state kept from the test: a local declared before the if or in the body costs 0.1
                    && (unitState = DAT_UnitsState.units[unitID].state.generic,
                        unitState != Map::Units::States::US_CHASE_PREY)
                    && DAT_UnitsState.units[unitID].rallyRelatedFlag == 0
                    && DAT_UnitsState.units[unitID].moveRelatedFlag != 1 && DAT_UnitsState.units[unitID].isMovable != 0
                    && DAT_UnitsState.units[unitID].unitType != Map::Units::UT_S_TREBUCHET
                    && DAT_UnitsState.units[unitID].unitType != Map::Units::UT_S_MANGONEL
                    && DAT_UnitsState.units[unitID].unitType != Map::Units::UT_S_BALLISTA
                    && (DAT_UnitsState.units[unitID].unitType != Map::Units::UT_S_CATAPULT
                        || DAT_UnitsState.units[unitID]
                                .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                            == Buildings::SECR_CATAPULT)
                    && (DAT_UnitsState.units[unitID].unitType != Map::Units::UT_S_FBALLISTA
                        || DAT_UnitsState.units[unitID]
                                .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                            == Buildings::SECR_FIRE_BALLISTA)
                    && (DAT_UnitsState.units[unitID].unitType != Map::Units::UT_S_TOWER
                        || DAT_UnitsState.units[unitID]
                                .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                            == Buildings::SECR_SIEGE_TOWER)
                    && (DAT_UnitsState.units[unitID].unitType != Map::Units::UT_S_BATTERINGRAM
                        || DAT_UnitsState.units[unitID]
                                .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                            == Buildings::SECR_BATTERING_RAM)
                    && (DAT_UnitsState.units[unitID].unitType != Map::Units::UT_S_SHIELD
                        || DAT_UnitsState.units[unitID]
                                .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                            == Buildings::SECR_PORTABLE_SHIELD)) {
                    if (unitState == Map::Units::States::US_MELEE_ATTACK) {
                        DAT_UnitsState.units[unitID].movementCooldown = DAT_UnitsState.units[unitID].movementSpeed * -4;
                    }
                    // an int copy: the original sign-extends the state here and tests the copy after the call
                    int const previousState = unitState;
                    DAT_UnitsState.units[unitID].state.generic = Map::Units::States::US_MOVE_TO_DESTINATION;
                    DAT_UnitsState.units[unitID].chasedEnemyUnitID = 0;
                    DAT_UnitsState.units[unitID].targetedBuildingTile = 0;
                    if (allAssassins) {
                        DAT_PathFindingState.isAssassinMove = 1;
                    } else if (climbing) {
                        DAT_PathFindingState.forceLinkagePathfinding = 0;
                    } else {
                        DAT_PathFindingState.forceLinkagePathfinding = !DAT_EntityState.fireCount;
                    }
                    DAT_UnitsState.units[unitID].savedDestinationX = 0;
                    DAT_UnitsState.units[unitID].savedDestinationY = 0;
                    DAT_GameSynchronyState.throttledMultiplayerSyncUpdate();
                    if (previousState != Map::Units::States::US_MELEE_ATTACK
                        && DAT_UnitsState.units[unitID].plannedDestinationX
                            == DAT_UnitsState.units[unitID].destinationXPosition
                        && DAT_UnitsState.units[unitID].plannedDestinationY
                            == DAT_UnitsState.units[unitID].destinationYPosition
                        && DAT_UnitsState.units[unitID].movementStatus == 2) {
                        DAT_UnitsState.units[unitID].destinationCursorCountdown = 16;
                    } else if (DAT_UnitsState.setDestinationForUnit(unitID,
                                   DAT_UnitsState.units[unitID].plannedDestinationX,
                                   DAT_UnitsState.units[unitID].plannedDestinationY, 0)) {
                        if (speedMatching != Map::Units::Instructions::UMSE_0) {
                            DAT_UnitsState.units[unitID].destinationCursorCountdown = 16;
                        }
                    } else if (crossArea
                        && (DAT_TileMapState.LogicLayer[DAT_UnitsState.units[unitID].tile]
                            & (LogicHelpers::L_WALL_OR_GATEHOUSE | LogicHelpers::L_KEEP_NON_MANOR_HOUSE))) {
                        /*
                          The unit cannot reach its planned tile, but the target is across an area border
                          on a wall or keep: send it to the bridge tile found earlier and let it appear there.
                         */
                        DAT_UnitsState.setDestinationForUnit(unitID,
                            crossAreaTargetTile
                                - DAT_ViewportRenderState
                                    .translationMatrix[DAT_ViewportRenderState
                                            .tileTranslationMatrix_YComponent[crossAreaTargetTile]]
                                    .addXgetTile,
                            DAT_ViewportRenderState.tileTranslationMatrix_YComponent[crossAreaTargetTile], 0);
                        DAT_UnitsState.units[unitID].state.generic = Map::Units::States::US_APPEAR;
                        DAT_UnitsState.units[unitID]
                            .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                            = crossAreaResultTile;
                        if (speedMatching != Map::Units::Instructions::UMSE_0) {
                            DAT_UnitsState.units[unitID].destinationCursorCountdown = 16;
                        }
                    }
                    DAT_PathFindingState.forceLinkagePathfinding = 0;
                    if (!DAT_PathFindingState.isDirectPath) {
                        ++this->field_0x18;
                    } else {
                        --this->field_0x18;
                    }
                }
            }
            this->applyUnitTopSpeedDelayBasedOnTribeSize(tribeID, FALSE);
            index = 0;
            this->tribes[tribeID].attackTargetUnitID = 0;
            while (index < this->tribes[tribeID].size) {
                int const unitID = this->getUnitIDForIndexInTribe(tribeID, index);
                ++index;
                if (DAT_UnitsState.units[unitID].logicalState == Map::Units::ULS_NORMAL
                    && DAT_UnitsState.units[unitID].dying == 0 && DAT_UnitsState.units[unitID].usingTeleport == 0
                    && DAT_UnitsState.units[unitID].isRopeClimbing == 0
                    && DAT_UnitsState.units[unitID].state.generic != Map::Units::States::US_CHASE_PREY
                    && DAT_UnitsState.units[unitID].rallyRelatedFlag == 0
                    && DAT_UnitsState.units[unitID].moveRelatedFlag != 1 && DAT_UnitsState.units[unitID].isMovable != 0
                    && DAT_UnitsState.units[unitID].unitType != Map::Units::UT_S_TREBUCHET
                    && DAT_UnitsState.units[unitID].unitType != Map::Units::UT_S_MANGONEL
                    && DAT_UnitsState.units[unitID].unitType != Map::Units::UT_S_BALLISTA
                    && (DAT_UnitsState.units[unitID].unitType != Map::Units::UT_S_CATAPULT
                        || DAT_UnitsState.units[unitID]
                                .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                            == Buildings::SECR_CATAPULT)
                    && (DAT_UnitsState.units[unitID].unitType != Map::Units::UT_S_FBALLISTA
                        || DAT_UnitsState.units[unitID]
                                .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                            == Buildings::SECR_FIRE_BALLISTA)
                    && (DAT_UnitsState.units[unitID].unitType != Map::Units::UT_S_TOWER
                        || DAT_UnitsState.units[unitID]
                                .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                            == Buildings::SECR_SIEGE_TOWER)
                    && (DAT_UnitsState.units[unitID].unitType != Map::Units::UT_S_BATTERINGRAM
                        || DAT_UnitsState.units[unitID]
                                .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                            == Buildings::SECR_BATTERING_RAM)
                    && (DAT_UnitsState.units[unitID].unitType != Map::Units::UT_S_SHIELD
                        || DAT_UnitsState.units[unitID]
                                .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                            == Buildings::SECR_PORTABLE_SHIELD)) {
                    if (this->tribes[tribeID].isAnimalTribe) {
                        DAT_UnitsState.units[unitID].moveInstructionSpeedDelayTracker
                            = (short)DAT_UnitSelectionDefinedData
                                  .UnitInstructionMoveDelay[DAT_UnitsState.units[unitID].topSpeedDelayIndex]
                            * 3;
                    } else if ((int)this->field_0x18 >= 0) {
                        DAT_UnitsState.units[unitID].moveInstructionSpeedDelayTracker
                            = (short)DAT_UnitSelectionDefinedData
                                  .UnitInstructionMoveDelay[DAT_UnitsState.units[unitID].topSpeedDelayIndex]
                            * 2;
                    } else {
                        DAT_UnitsState.units[unitID].moveInstructionSpeedDelayTracker
                            = (short)DAT_UnitSelectionDefinedData
                                  .UnitInstructionMoveDelay[DAT_UnitsState.units[unitID].topSpeedDelayIndex];
                    }
                    if ((int)this->field_0x18 >= 0) {
                        DAT_UnitsState.units[unitID].moveDelay
                            = (short)(DAT_UnitSelectionDefinedData
                                          .UnitMoveDelay[DAT_UnitsState.units[unitID].topSpeedDelayIndex]
                                / 2);
                    } else {
                        DAT_UnitsState.units[unitID].moveDelay = 0;
                    }
                    if (DAT_UnitsState.units[unitID].movementCooldown != 0) {
                        DAT_UnitsState.units[unitID].moveDelay = 0;
                    }
                    DAT_UnitsState.units[unitID].moveInstructionSpeedDelayTracker = 0;
                    DAT_UnitsState.units[unitID].moveDelay = 0;
                    DAT_UnitsState.units[unitID].horseArcherShootingVariation = 0;
                    DAT_UnitsState.units[unitID].targetingType = Map::Units::UIT_NO_TARGET;
                }
            }
            return 1;
        }
    }
}
}
