#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/Behavior/UnitStanceEnum.hpp"
#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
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

        // FUNCTION: STRONGHOLDCRUSADER 0x0052A7D0
        void TribesState::updateTribeCombatStanceBehavior(int tribeID)
        {
            short* counter;
            int enemyUnitID;
            int unitID2;
            int index;
            short shortValue;
            int const targetUnitID = this->tribes[tribeID].selectionTargetUnitID;
            shortValue = this->tribes[tribeID].someUnitID;
            /*
              The non-zero arm comes first. The original tests the id sixteen bits wide
              and skips forward when it is zero - `test ax, ax; je 0x8d` - so the block
              that runs when the tribe still has a target unit is the fall-through. Written
              the other way round (`if (!id)`) that whole 25-instruction block, down to the
              UIT_UNIT_ATTACK_UNIT call, is emitted past the stance loop and every branch
              in it is displaced.
             */
            if (shortValue) {
                index = shortValue;
                if (DAT_UnitsState::instance.units[index].uid == this->tribes[tribeID].someUnitUID) {
                    BOOLEnum attack = TRUE;
                    if (DAT_UnitsState::instance.units[index].destinationX_2Unk
                            + DAT_ViewportRenderState::instance
                                .translationMatrix[DAT_UnitsState::instance.units[index].destinationY_2Unk]
                                .addXgetTile
                        == this->tribes[tribeID].someTile2) {
                        shortValue = this->tribes[tribeID].field_0x2be;
                        if (shortValue) {
                            this->tribes[tribeID].field_0x2be = shortValue - 1;
                            attack = FALSE;
                        } else if (DAT_UnitsState::instance.units[index].tile == this->tribes[tribeID].someTile) {
                            attack = FALSE;
                        }
                    }
                    if (attack) {
                        MACRO_CALL_MEMBER(Map::Units::TribesState_Func::giveTribeAnInstruction, this)(
                            tribeID, Map::Units::UIT_UNIT_ATTACK_UNIT, index, this->tribes[tribeID].someUnitUID, 1);
                    }
                } else {
                    this->tribes[tribeID].someUnitID = 0;
                }
            } else {
                if (this->tribes[tribeID].unitStance == Map::Units::Behavior::USE_AGGRESSIVE) {
                    // the ten most recent enemies, newest first
                    for (int i = 0; i < countof(this->tribes[tribeID].someUnitArray); i++) {
                        index = (this->tribes[tribeID].someUnitArrayIndex - i
                                    + countof(this->tribes[tribeID].someUnitArray))
                            % countof(this->tribes[tribeID].someUnitArray);
                        enemyUnitID = this->tribes[tribeID].someUnitArray[index];
                        if (enemyUnitID) {
                            if (DAT_UnitsState::instance.units[enemyUnitID].logicalState == Map::Units::ULS_NORMAL
                                && DAT_UnitsState::instance.units[enemyUnitID].dying == 0
                                && DAT_UnitsState::instance.units[enemyUnitID].uid
                                    == this->tribes[tribeID].someUnitUIDArray[index]
                                && DAT_GameState::instance.mapAndTime
                                        .playerTeams[DAT_UnitsState::instance.units[targetUnitID].owner]
                                    != DAT_GameState::instance.mapAndTime
                                        .playerTeams[DAT_UnitsState::instance.units[enemyUnitID].owner]
                                && DAT_TileMapState::instance
                                        .PathConnectionLayer[DAT_UnitsState::instance.units[targetUnitID].tile]
                                    == DAT_TileMapState::instance
                                        .PathConnectionLayer[DAT_UnitsState::instance.units[enemyUnitID].tile]) {
                                // the distances reuse unitID2 and index: locals of their own change the code
                                unitID2 = DAT_UnitsState::instance.units[targetUnitID].microYPosition
                                    - DAT_UnitsState::instance.units[enemyUnitID].microYPosition;
                                index = DAT_UnitsState::instance.units[targetUnitID].microXPosition
                                    - DAT_UnitsState::instance.units[enemyUnitID].microXPosition;
                                // closer than 500 micro units
                                if (index * index + unitID2 * unitID2 < 500 * 500) {
                                    // one tick before the aggressive stance counter below reaches 60
                                    if (this->tribes[tribeID].unknownAttackRelatedUpdateCounter == 0
                                        && this->tribes[tribeID].aggressiveStanceCounter == 59) {
                                        // the idle melee check sits out of line behind gotos: a flag with the check
                                        // after the loop costs 2.3 points (83.7 -> 81.4), inlined in the loop
                                        // quick_diff 0.88 -> 0.76
                                        index = 0;
                                        if (this->tribes[tribeID].size < 1) {
                                            goto attackEnemyUnit;
                                        }
                                        goto checkIdleMeleeUnits;
                                    }
                                    break;
                                }
                            } else {
                                this->tribes[tribeID].someUnitArray[index] = 0;
                            }
                        }
                    }
                }
            }
            goto updateCounters;
        // the out-of-line idle melee check the range test above jumps to (measured there)
        checkIdleMeleeUnits:
            do {
                unitID2
                    = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(tribeID, index);
                index++;
                if (DAT_UnitsState::instance.units[unitID2].logicalState == Map::Units::ULS_NORMAL
                    && DAT_UnitsState::instance.units[unitID2].dying == 0
                    && DAT_UnitsState::instance.units[unitID2].state.generic != Map::Units::States::US_MELEE_ATTACK) {
                    switch (DAT_UnitsState::instance.units[unitID2].unitType) {
                    case Map::Units::UT_TUNNELER:
                    case Map::Units::UT_E_SPEAR:
                    case Map::Units::UT_E_PIKE:
                    case Map::Units::UT_E_MACE:
                    case Map::Units::UT_E_SWORD:
                    case Map::Units::UT_E_KNIGHT:
                    case Map::Units::UT_E_MONK:
                    case Map::Units::UT_S_BATTERINGRAM:
                        if (DAT_UnitsState::instance.units[unitID2].SA == 0) {
                            goto updateCounters;
                        }
                    }
                }
            } while (index < this->tribes[tribeID].size);
        // the tails the range test and the idle check share, as in the original
        attackEnemyUnit:
            // instruction 32 is handled like UIT_SHOOT_TARGETUnk by giveTribeAnInstruction
            MACRO_CALL_MEMBER(Map::Units::TribesState_Func::giveTribeAnInstruction, this)(
                tribeID, Map::Units::UIT_UNKNOWN_32, enemyUnitID, DAT_UnitsState::instance.units[enemyUnitID].uid, 0);
        updateCounters:
            counter = (short*)&this->tribes[tribeID].unknownAttackRelatedUpdateCounter;
            (*counter)++;
            /*
              Both counters are tested through the `short*` that incremented them. The
              original re-reads each field after the add (`movzx eax, word ptr
              [esi + 0x56]`, `cmp ax, 0x32`, signed `jle`). A fresh read of the ushort
              field folds into `cmp word ptr [mem]` instead, and the test is unsigned.
             */
            if (*counter > 50) {
                /*
                  The rallying arm comes first: `xor ebx, ebx; cmp word ptr [esi + 0x22e],
                  bx; je 0x109` jumps away when the flag is clear, so the tribe-is-rallying
                  body is the fall-through and the aggressive-stance body goes in the far
                  block.
                 */
                if (this->tribes[tribeID].isRallyingUnk) {
                    BOOLEnum const arrived = MACRO_CALL_MEMBER(
                        Map::Units::TribesState_Func::allUnitsReachedTheirDestination, this)(tribeID);
                    /*
                      The import had this guard with an empty body; nothing advances the
                      rally point until the tribe has arrived.
                     */
                    if (arrived) {
                        short const rallyPointCount = this->tribes[tribeID].rallyPointCount;
                        index = this->tribes[tribeID].currentRallyPointIndex + 1;
                        this->tribes[tribeID].unknownAttackRelatedUpdateCounter = 0;
                        if (index >= rallyPointCount) {
                            if (this->tribes[tribeID].isRallyingUnk == -1) {
                                this->tribes[tribeID].currentRallyPointIndex = 0;
                                this->tribes[tribeID].isRallyingUnk = 0;
                            }
                            index = 0;
                        }
                        if (this->tribes[tribeID].isRallyingUnk != 0) {
                            uint const x1 = this->tribes[tribeID].rallyPointArray[index][0];
                            uint const y1 = this->tribes[tribeID].rallyPointArray[index][1];
                            this->tribes[tribeID].currentRallyPointIndex = (short)index;
                            UnitTypeShort const targetUnitType = DAT_UnitsState::instance.units[targetUnitID].unitType;
                            if (targetUnitType == Map::Units::UT_E_ARCHER || targetUnitType == Map::Units::UT_E_XBOW
                                || targetUnitType == Map::Units::UT_A_ARCHER
                                || targetUnitType == Map::Units::UT_A_SLINGER
                                || targetUnitType == Map::Units::UT_A_FIRETHROWER) {
                                if (DAT_UnitsState::instance.units[targetUnitID].closestEnemyMicroDistance > 432) {
                                    MACRO_CALL_MEMBER(Map::Units::TribesState_Func::giveTribeMoveInstruction, this)(
                                        tribeID, x1, y1, 0, 0, Map::Units::Instructions::UMSE_0);
                                }
                            } else if (targetUnitType == Map::Units::UT_A_HARCHER) {
                                MACRO_CALL_MEMBER(
                                    Map::Units::TribesState_Func::giveUnitSelectionMoveInstructionNoMatchedSpeed, this)(
                                    tribeID, x1, y1, 0, 0);
                            } else if (DAT_UnitsState::instance.units[targetUnitID].closestEnemyMicroDistance > 96
                                || this->tribes[tribeID].unitStance != Map::Units::Behavior::USE_AGGRESSIVE) {
                                MACRO_CALL_MEMBER(
                                    Map::Units::TribesState_Func::giveUnitSelectionMoveInstructionNoMatchedSpeed, this)(
                                    tribeID, x1, y1, 0, 0);
                            }
                        }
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
                        if (*counter >= 60) {
                            short const tribeSize = this->tribes[tribeID].size;
                            this->tribes[tribeID].aggressiveStanceCounter = 0;
                            // a tribe with an idle melee unit does not look for a building
                            BOOLEnum idleMelee = FALSE;
                            if (tribeSize > 0) {
                                index = 0;
                                do {
                                    unitID2 = MACRO_CALL_MEMBER(
                                        Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(tribeID, index);
                                    index++;
                                    if (DAT_UnitsState::instance.units[unitID2].logicalState == Map::Units::ULS_NORMAL
                                        && DAT_UnitsState::instance.units[unitID2].dying == 0
                                        && DAT_UnitsState::instance.units[unitID2].state.generic
                                            != Map::Units::States::US_MELEE_ATTACK) {
                                        switch (DAT_UnitsState::instance.units[unitID2].unitType) {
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
                                            if (DAT_UnitsState::instance.units[unitID2].SA == 0) {
                                                idleMelee = TRUE;
                                            }
                                        }
                                    }
                                    if (idleMelee) {
                                        break;
                                    }
                                } while (index < this->tribes[tribeID].size);
                            }
                            if (!idleMelee) {
                                MACRO_CALL_MEMBER(
                                    Map::Navigation::PathFindingState_Func::aggressiveStanceTargetBuildingAtRange,
                                    DAT_PathFindingState::ptr)(targetUnitID, 15);
                                if (DAT_PathFindingState::instance.ALG_ResultTile) {
                                    short const buildingID
                                        = DAT_TileMapState::instance
                                              .BuildingLayer[DAT_PathFindingState::instance.ALG_ResultTile];
                                    if (buildingID) {
                                        MACRO_CALL_MEMBER(Map::Units::TribesState_Func::giveTribeAnInstruction, this)(
                                            // instruction 38 takes a building id and uid
                                            tribeID, Map::Units::UIT_UNKNOWN_38, buildingID,
                                            DAT_BuildingsState::instance.buildings[buildingID].uid, 0);
                                    } else {
                                        MACRO_CALL_MEMBER(Map::Units::TribesState_Func::giveTribeAnInstruction, this)(
                                            // instruction 37 takes a tile
                                            tribeID, Map::Units::UIT_UNKNOWN_37,
                                            DAT_PathFindingState::instance.ALG_ResultTile, 0, 0);
                                    }
                                }
                            }
                        }
                    }
                }
                if (this->tribes[tribeID].pendingScatterMove) {
                    MACRO_CALL_MEMBER(Map::Units::TribesState_Func::moveTribeToIndexedNearbyTile, this)(tribeID);
                    this->tribes[tribeID].pendingScatterMove = 0;
                }
            }
        }

    }
}
}
