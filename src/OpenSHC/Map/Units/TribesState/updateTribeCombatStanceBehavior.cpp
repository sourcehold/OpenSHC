#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/Behavior/UnitStanceEnum.hpp"
#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/TribesStateConstants.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0052ABF0
        // FUNCTION: STRONGHOLDCRUSADER 0x0052A7D0
        void TribesState::updateTribeCombatStanceBehavior(int tribeID)
        {
            short* counter;
            int enemyUnitID;
            int attackUnitID;
            int unitID2;
            int index;
            short shortValue;
            int const targetUnitID = this->tribes[tribeID].selectionTargetUnitID;
            shortValue = this->tribes[tribeID].attackTargetUnitID;
            /*
              The non-zero arm comes first. The original tests the id sixteen bits wide
              and skips forward when it is zero - `test ax, ax; je 0x8d` - so the block
              that runs when the tribe still has a target unit is the fall-through.
              Written the other way round (`if (!id)`) that whole 25-instruction block,
              down to the UIT_UNIT_ATTACK_UNIT call, is emitted past the stance loop and
              every branch in it is displaced.
             */
            if (shortValue) {
                index = shortValue;
                if (DAT_UnitsState.units[index].uid == this->tribes[tribeID].attackTargetUID) {
                    BOOLEnum attack = TRUE;
                    if (DAT_UnitsState.units[index].requestedDestinationX
                            + DAT_ViewportRenderState
                                .translationMatrix[DAT_UnitsState.units[index].requestedDestinationY]
                                .addXgetTile
                        == this->tribes[tribeID].attackTargetDestinationTile) {
                        shortValue = this->tribes[tribeID].attackRepathCountdown;
                        if (shortValue) {
                            this->tribes[tribeID].attackRepathCountdown = shortValue - 1;
                            attack = FALSE;
                        } else if (DAT_UnitsState.units[index].tile == this->tribes[tribeID].attackTargetTile) {
                            attack = FALSE;
                        }
                    }
                    if (attack) {
                        this->giveTribeAnInstruction(
                            tribeID, Map::Units::UIT_UNIT_ATTACK_UNIT, index, this->tribes[tribeID].attackTargetUID, 1);
                    }
                } else {
                    this->tribes[tribeID].attackTargetUnitID = 0;
                }
            } else {
                if (this->tribes[tribeID].unitStance == Map::Units::Behavior::USE_AGGRESSIVE) {
                    // the ten most recent enemies, newest first
                    for (int i = 0; i < countof(this->tribes[tribeID].attackerUnitIDs); i++) {
                        enemyUnitID = this->tribes[tribeID]
                                          .attackerUnitIDs[(this->tribes[tribeID].attackerRingIndex - i + 10) % 10];
                        if (enemyUnitID) {
                            if (DAT_UnitsState.units[enemyUnitID].logicalState == Map::Units::ULS_NORMAL
                                && DAT_UnitsState.units[enemyUnitID].dying == 0
                                && DAT_UnitsState.units[enemyUnitID].uid
                                    == this->tribes[tribeID]
                                        .attackerUIDs[(this->tribes[tribeID].attackerRingIndex - i + 10) % 10]
                                && DAT_GameState.mapAndTime.playerTeams[DAT_UnitsState.units[targetUnitID].owner]
                                    != DAT_GameState.mapAndTime.playerTeams[DAT_UnitsState.units[enemyUnitID].owner]
                                && DAT_TileMapState.PathConnectionLayer[DAT_UnitsState.units[targetUnitID].tile]
                                    == DAT_TileMapState.PathConnectionLayer[DAT_UnitsState.units[enemyUnitID].tile]) {
                                // the distances reuse unitID2 and index: locals of their own change
                                // the code; y is read first, as in the original
                                int const dy = DAT_UnitsState.units[targetUnitID].microYPosition
                                    - DAT_UnitsState.units[enemyUnitID].microYPosition;
                                // Match-driven: two tests that fall away (three identical arms)
                                // raise dx at register colouring, so dy keeps edx and dx takes ecx
                                int dx;
                                if (dy > 12345678) {
                                    dx = DAT_UnitsState.units[targetUnitID].microXPosition
                                        - DAT_UnitsState.units[enemyUnitID].microXPosition;
                                } else if (dy > 87654321) {
                                    dx = DAT_UnitsState.units[targetUnitID].microXPosition
                                        - DAT_UnitsState.units[enemyUnitID].microXPosition;
                                } else {
                                    dx = DAT_UnitsState.units[targetUnitID].microXPosition
                                        - DAT_UnitsState.units[enemyUnitID].microXPosition;
                                }
                                // within the aggressive stance's engage distance
                                if (dx * dx + dy * dy
                                    < TCST_AGGRESSIVE_ENGAGE_MICRO_DISTANCE * TCST_AGGRESSIVE_ENGAGE_MICRO_DISTANCE) {
                                    // one tick before the aggressive stance check below
                                    if (this->tribes[tribeID].behaviorTickCounter == 0
                                        && this->tribes[tribeID].aggressiveStanceCounter
                                            == TCST_AGGRESSIVE_CHECK_TICKS - 1) {
                                        // the idle melee check sits out of line behind gotos: a flag
                                        // with the check after the loop costs 2.3 points (83.7
                                        // -> 81.4), inlined in the loop quick_diff 0.88 -> 0.76
                                        // match-driven: the unit to attack is a second variable. The
                                        // volatile read keeps the copy (the original reloads the id
                                        // here and stores it again)
                                        attackUnitID = *(int volatile*)&enemyUnitID;
                                        index = 0;
                                        // `<= 0`, not `< 1`: the original's jle
                                        if (this->tribes[tribeID].size <= 0) {
                                            goto attackEnemyUnit;
                                        }
                                        goto checkIdleMeleeUnits;
                                    }
                                    break;
                                }
                            } else {
                                this->tribes[tribeID]
                                    .attackerUnitIDs[(this->tribes[tribeID].attackerRingIndex - i + 10) % 10] = 0;
                            }
                        }
                    }
                }
            }
            goto updateCounters;
        // the out-of-line idle melee check the range test above jumps to (measured
        // there)
        checkIdleMeleeUnits:
            do {
                unitID2 = this->getUnitIDForIndexInTribe(tribeID, index);
                index++;
                if (DAT_UnitsState.units[unitID2].logicalState == Map::Units::ULS_NORMAL
                    && DAT_UnitsState.units[unitID2].dying == 0
                    && DAT_UnitsState.units[unitID2].state.generic != Map::Units::States::US_MELEE_ATTACK) {
                    switch (DAT_UnitsState.units[unitID2].unitType) {
                    case Map::Units::UT_TUNNELER:
                    case Map::Units::UT_E_SPEAR:
                    case Map::Units::UT_E_PIKE:
                    case Map::Units::UT_E_MACE:
                    case Map::Units::UT_E_SWORD:
                    case Map::Units::UT_E_KNIGHT:
                    case Map::Units::UT_E_MONK:
                    case Map::Units::UT_S_BATTERINGRAM:
                        if (DAT_UnitsState.units[unitID2].SA == 0) {
                            goto updateCounters;
                        }
                    }
                }
            } while (index < this->tribes[tribeID].size);
        // the tails the range test and the idle check share, as in the original
        attackEnemyUnit:
            // instruction 32 is handled like UIT_RANGED_SHOOT_UNIT by
            // giveTribeAnInstruction
            this->giveTribeAnInstruction(
                tribeID, Map::Units::UIT_UNKNOWN_32, attackUnitID, DAT_UnitsState.units[attackUnitID].uid, 0);
        updateCounters:
            counter = (short*)&this->tribes[tribeID].behaviorTickCounter;
            (*counter)++;
            /*
              Both counters are tested through the `short*` that incremented them. The
              original re-reads each field after the add (`movzx eax, word ptr
              [esi + 0x56]`, `cmp ax, 0x32`, signed `jle`). A fresh read of the ushort
              field folds into `cmp word ptr [mem]` instead, and the test is unsigned.
             */
            if (*counter > TCST_RALLY_CHECK_TICKS) {
                /*
                  The rallying arm comes first: `xor ebx, ebx; cmp word ptr [esi + 0x22e],
                  bx; je 0x109` jumps away when the flag is clear, so the tribe-is-rallying
                  body is the fall-through and the aggressive-stance body goes in the far
                  block.
                 */
                if (this->tribes[tribeID].rallyMode) {
                    BOOLEnum const arrived = this->allUnitsReachedTheirDestination(tribeID);
                    /*
                      The import had this guard with an empty body; nothing advances the
                      rally point until the tribe has arrived.
                     */
                    if (arrived) {
                        short const rallyPointCount = this->tribes[tribeID].rallyPointCount;
                        index = this->tribes[tribeID].currentRallyPointIndex + 1;
                        this->tribes[tribeID].behaviorTickCounter = 0;
                        if (index >= rallyPointCount) {
                            if (this->tribes[tribeID].rallyMode == -1) {
                                this->tribes[tribeID].currentRallyPointIndex = 0;
                                this->tribes[tribeID].rallyMode = 0;
                            }
                            index = 0;
                        }
                        if (this->tribes[tribeID].rallyMode != 0) {
                            uint const x1 = this->tribes[tribeID].rallyPointArray[index][0];
                            uint const y1 = this->tribes[tribeID].rallyPointArray[index][1];
                            this->tribes[tribeID].currentRallyPointIndex = (short)index;
                            UnitTypeShort const targetUnitType = DAT_UnitsState.units[targetUnitID].unitType;
                            if (targetUnitType == Map::Units::UT_E_ARCHER || targetUnitType == Map::Units::UT_E_XBOW
                                || targetUnitType == Map::Units::UT_A_ARCHER
                                || targetUnitType == Map::Units::UT_A_SLINGER
                                || targetUnitType == Map::Units::UT_A_FIRETHROWER) {
                                if (DAT_UnitsState.units[targetUnitID].closestEnemyMicroDistance
                                    > TCST_RALLY_RANGED_ENEMY_MICRO_DISTANCE) {
                                    this->giveTribeMoveInstruction(
                                        tribeID, x1, y1, 0, 0, Map::Units::Instructions::UMSE_0);
                                }
                            } else if (targetUnitType == Map::Units::UT_A_HARCHER) {
                                this->giveUnitSelectionMoveInstructionNoMatchedSpeed(tribeID, x1, y1, 0, 0);
                            } else if (DAT_UnitsState.units[targetUnitID].closestEnemyMicroDistance
                                    > TCST_RALLY_MELEE_ENEMY_MICRO_DISTANCE
                                || this->tribes[tribeID].unitStance != Map::Units::Behavior::USE_AGGRESSIVE) {
                                this->giveUnitSelectionMoveInstructionNoMatchedSpeed(tribeID, x1, y1, 0, 0);
                            }
                        }
                    } else {
                        // the original returns here: no scatter move while the tribe is under
                        // way
                        return;
                    }
                } else {
                    if (this->tribes[tribeID].unitStance == Map::Units::Behavior::USE_AGGRESSIVE) {
                        counter = &this->tribes[tribeID].aggressiveStanceCounter;
                        (*counter)++;
                        /*
                          The import had this guard with an empty body, so the counter was
                          reset and the arm entered on every tick. The original's
                          `cmp ax, 0x3c; jl` skips the whole arm.
                         */
                        if (*counter >= TCST_AGGRESSIVE_CHECK_TICKS) {
                            this->tribes[tribeID].aggressiveStanceCounter = 0;
                            // a tribe with an idle melee unit does not look for a building
                            BOOLEnum idleMelee = FALSE;
                            index = 0;
                            while (index < this->tribes[tribeID].size) {
                                unitID2 = this->getUnitIDForIndexInTribe(tribeID, index);
                                index++;
                                if (DAT_UnitsState.units[unitID2].logicalState == Map::Units::ULS_NORMAL
                                    && DAT_UnitsState.units[unitID2].dying == 0
                                    && DAT_UnitsState.units[unitID2].state.generic
                                        != Map::Units::States::US_MELEE_ATTACK) {
                                    switch (DAT_UnitsState.units[unitID2].unitType) {
                                    case Map::Units::UT_TUNNELER:
                                    case Map::Units::UT_E_SPEAR:
                                    case Map::Units::UT_E_PIKE:
                                    case Map::Units::UT_E_MACE:
                                    case Map::Units::UT_E_SWORD:
                                    case Map::Units::UT_E_KNIGHT:
                                    case Map::Units::UT_E_MONK:
                                    case Map::Units::UT_S_BATTERINGRAM:
                                    case Map::Units::UT_A_SLAVE:
                                    case Map::Units::UT_A_ASSASSIN:
                                    case Map::Units::UT_A_SWORDSMAN:
                                        if (DAT_UnitsState.units[unitID2].SA == 0) {
                                            idleMelee = TRUE;
                                        }
                                    }
                                }
                                if (idleMelee) {
                                    break;
                                }
                            }
                            if (!idleMelee) {
                                DAT_PathFindingState.aggressiveStanceTargetBuildingAtRange(
                                    targetUnitID, TCST_AGGRESSIVE_BUILDING_RANGE);
                                if (DAT_PathFindingState.ALG_ResultTile) {
                                    short const buildingID
                                        = DAT_TileMapState.BuildingLayer[DAT_PathFindingState.ALG_ResultTile];
                                    if (buildingID) {
                                        this->giveTribeAnInstruction(
                                            // instruction 38 takes a building id and uid
                                            tribeID, Map::Units::UIT_UNKNOWN_38, buildingID,
                                            DAT_BuildingsState.buildings[buildingID].uid, 0);
                                    } else {
                                        this->giveTribeAnInstruction(
                                            // instruction 37 takes a tile
                                            tribeID, Map::Units::UIT_UNKNOWN_37, DAT_PathFindingState.ALG_ResultTile, 0,
                                            0);
                                    }
                                }
                            }
                        } else {
                            // the original returns here as well
                            return;
                        }
                    }
                }
                if (this->tribes[tribeID].pendingScatterMove) {
                    this->moveTribeToIndexedNearbyTile(tribeID);
                    this->tribes[tribeID].pendingScatterMove = 0;
                }
            }
        }

    } // namespace Units
} // namespace Map
} // namespace OpenSHC
