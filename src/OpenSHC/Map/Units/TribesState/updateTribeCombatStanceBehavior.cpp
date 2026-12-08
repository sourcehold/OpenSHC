#include "../../../Map.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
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

        using Map::Units::UnitInstructionType;
        using Map::Units::UnitLogicState;
        using Map::Units::UnitType;
        using Map::Units::Behavior::UnitStanceEnum;
        using Map::Units::Instructions::UnitMatchSpeedEnum;
        using Map::Units::States::UnitState;
        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADER 0x0052A7D0
        void TribesState::updateTribeCombatStanceBehavior(int tribeID)
        {
            short* counter;
            UnitTypeShort targetUnitType;
            int enemyUnitID;
            BOOLEnum arrived;
            int unitID2;
            int targetUnitID;
            int index;
            uint x1;
            uint y1;
            int i;
            short shortValue;
            targetUnitID = this->tribes[tribeID].selectionTargetUnitID;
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
                index = (int)shortValue;
                if (DAT_UnitsState::instance.units[index].uid == this->tribes[tribeID].someUnitUID) {
                    if ((int)DAT_UnitsState::instance.units[index].destinationX_2Unk
                            + DAT_ViewportRenderState::instance
                                .translationMatrix[DAT_UnitsState::instance.units[index].destinationY_2Unk]
                                .addXgetTile
                        == this->tribes[tribeID].someTile2) {
                        shortValue = this->tribes[tribeID].field_0x2be;
                        if (shortValue) {
                            this->tribes[tribeID].field_0x2be = shortValue + -1;
                            goto updateCounters;
                        }
                        if (DAT_UnitsState::instance.units[index].tile == this->tribes[tribeID].someTile)
                            goto updateCounters;
                    }
                    MACRO_CALL_MEMBER(Map::Units::TribesState_Func::giveTribeAnInstruction, this)(
                        tribeID, Map::Units::UIT_UNIT_ATTACK_UNIT, index, this->tribes[tribeID].someUnitUID, 1);
                } else {
                    this->tribes[tribeID].someUnitID = 0;
                }
            } else {
                if (this->tribes[tribeID].unitStance == Map::Units::Behavior::USE_AGGRESSIVE) {
                    i = 0;
                    do {
                        index = ((this->tribes[tribeID].someUnitArrayIndex - i) + 10) % 10;
                        enemyUnitID = (int)this->tribes[tribeID].someUnitArray[index];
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
                                unitID2 = (int)DAT_UnitsState::instance.units[targetUnitID].microYPosition
                                    - (int)DAT_UnitsState::instance.units[enemyUnitID].microYPosition;
                                index = (int)DAT_UnitsState::instance.units[targetUnitID].microXPosition
                                    - (int)DAT_UnitsState::instance.units[enemyUnitID].microXPosition;
                                if (index * index + unitID2 * unitID2 < 250000) {
                                    if ((this->tribes[tribeID].unknownAttackRelatedUpdateCounter == 0)
                                        && (this->tribes[tribeID].aggressiveStanceCounter == 0x3b)) {
                                        index = 0;
                                        /*
                                          Structurally closer form (commit rule: kept out because the raw score
                                          drops): the original tests `xor ebx, ebx; cmp word ptr [esi + 0x5c], bx;
                                          jle`, i.e. `size <= 0` against the zero that then becomes `index`. Written
                                          `<= 0` the compare and its zero come out the same (kind 0.977, delta 6 ->
                                          4), but reccmp drops 83.7% -> 75.2%: the zero/`index` piece takes ebp and
                                          the `tribeID` reload ebx, the reverse of the original, renaming every
                                          push and store in both melee loops and the rally arm. Still different in
                                          that form: the stance loop folds `+ 0xfe` into the hoisted
                                          `tribeID * 0x19a` base (the original keeps it in the `[edi + ecx*2 +
                                          0x1fc]` displacement and enters the rotated loop with a `jmp` past the
                                          base reload), and the original copies the found enemy id between two
                                          variables packed into one stack slot before this test.
                                         */
                                        if (this->tribes[tribeID].size < 1)
                                            goto attackEnemyUnit;
                                        goto checkIdleMeleeUnits;
                                    }
                                    break;
                                }
                            } else {
                                this->tribes[tribeID].someUnitArray[index] = 0;
                            }
                        }
                        i = i + 1;
                    } while (i < 10);
                }
            }
            goto updateCounters;
        checkIdleMeleeUnits:
            do {
                unitID2
                    = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(tribeID, index);
                index = index + 1;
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
                        if (DAT_UnitsState::instance.units[unitID2].SA == 0)
                            goto updateCounters;
                    }
                }
            } while (index < this->tribes[tribeID].size);
        attackEnemyUnit:
            MACRO_CALL_MEMBER(Map::Units::TribesState_Func::giveTribeAnInstruction, this)(
                tribeID, ((UnitInstructionType)0x20), enemyUnitID, DAT_UnitsState::instance.units[enemyUnitID].uid, 0);
        updateCounters:
            counter = (short*)&this->tribes[tribeID].unknownAttackRelatedUpdateCounter;
            *counter = *counter + 1;
            /*
              Both counters are tested through the `short*` that incremented them. The
              original re-reads each field after the add (`movzx eax, word ptr
              [esi + 0x56]`, `cmp ax, 0x32`, signed `jle`). A fresh read of the ushort
              field folds into `cmp word ptr [mem]` instead, and the test is unsigned.
             */
            if (0x32 < *counter) {
                /*
                  The rallying arm comes first: `xor ebx, ebx; cmp word ptr [esi + 0x22e],
                  bx; je 0x109` jumps away when the flag is clear, so the tribe-is-rallying
                  body is the fall-through and the aggressive-stance body goes in the far
                  block.
                 */
                if (this->tribes[tribeID].isRallyingUnk) {
                    arrived = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::allUnitsReachedTheirDestination, this)(
                        tribeID);
                    /*
                      The import had this guard with an empty body; nothing advances the
                      rally point until the tribe has arrived.
                     */
                    if (arrived) {
                        shortValue = this->tribes[tribeID].rallyPointCount;
                        index = this->tribes[tribeID].currentRallyPointIndex + 1;
                        this->tribes[tribeID].unknownAttackRelatedUpdateCounter = 0;
                        if (index >= shortValue) {
                            if (this->tribes[tribeID].isRallyingUnk == -1) {
                                this->tribes[tribeID].currentRallyPointIndex = 0;
                                this->tribes[tribeID].isRallyingUnk = 0;
                            }
                            index = 0;
                        }
                        if (this->tribes[tribeID].isRallyingUnk != 0) {
                            x1 = (uint)this->tribes[tribeID].rallyPointArray[index][0];
                            y1 = (uint)this->tribes[tribeID].rallyPointArray[index][1];
                            this->tribes[tribeID].currentRallyPointIndex = (short)index;
                            targetUnitType = DAT_UnitsState::instance.units[targetUnitID].unitType;
                            if (targetUnitType == Map::Units::UT_E_ARCHER || targetUnitType == Map::Units::UT_E_XBOW
                                || targetUnitType == Map::Units::UT_A_ARCHER
                                || targetUnitType == Map::Units::UT_A_SLINGER
                                || targetUnitType == Map::Units::UT_A_FIRETHROWER) {
                                if (0x1b0 < DAT_UnitsState::instance.units[targetUnitID].closestEnemyMicroDistance) {
                                    MACRO_CALL_MEMBER(Map::Units::TribesState_Func::giveTribeMoveInstruction, this)(
                                        tribeID, x1, y1, 0, 0, Map::Units::Instructions::UMSE_0);
                                }
                            } else if (targetUnitType == Map::Units::UT_A_HARCHER) {
                                MACRO_CALL_MEMBER(
                                    Map::Units::TribesState_Func::giveUnitSelectionMoveInstructionNoMatchedSpeed, this)(
                                    tribeID, x1, y1, 0, 0);
                            } else if ((0x60 < DAT_UnitsState::instance.units[targetUnitID].closestEnemyMicroDistance)
                                || (this->tribes[tribeID].unitStance != Map::Units::Behavior::USE_AGGRESSIVE)) {
                                MACRO_CALL_MEMBER(
                                    Map::Units::TribesState_Func::giveUnitSelectionMoveInstructionNoMatchedSpeed, this)(
                                    tribeID, x1, y1, 0, 0);
                            }
                        }
                    }
                } else {
                    if (this->tribes[tribeID].unitStance == Map::Units::Behavior::USE_AGGRESSIVE) {
                        counter = &this->tribes[tribeID].aggressiveStanceCounter;
                        *counter = *counter + 1;
                        /*
                          The import had this guard with an empty body, so the counter was
                          reset and the arm entered on every tick. The original's
                          `cmp ax, 0x3c; jl` skips the whole arm.
                         */
                        if (0x3c <= *counter) {
                            shortValue = this->tribes[tribeID].size;
                            this->tribes[tribeID].aggressiveStanceCounter = 0;
                            if (0 < shortValue) {
                                index = 0;
                                do {
                                    unitID2 = MACRO_CALL_MEMBER(
                                        Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(tribeID, index);
                                    index = index + 1;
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
                                            if (DAT_UnitsState::instance.units[unitID2].SA == 0)
                                                goto checkScatterMove;
                                        }
                                    }
                                } while (index < this->tribes[tribeID].size);
                            }
                            MACRO_CALL_MEMBER(
                                Map::Navigation::PathFindingState_Func::aggressiveStanceTargetBuildingAtRange,
                                DAT_PathFindingState::ptr)(targetUnitID, 15);
                            if (DAT_PathFindingState::instance.ALG_ResultTile) {
                                shortValue = DAT_TileMapState::instance
                                                 .BuildingLayer[DAT_PathFindingState::instance.ALG_ResultTile];
                                if (shortValue) {
                                    MACRO_CALL_MEMBER(Map::Units::TribesState_Func::giveTribeAnInstruction, this)(
                                        tribeID, (UnitInstructionType)0x26, (int)shortValue,
                                        DAT_BuildingsState::instance.buildings[shortValue].uid, 0);
                                } else {
                                    MACRO_CALL_MEMBER(Map::Units::TribesState_Func::giveTribeAnInstruction, this)(
                                        tribeID, (UnitInstructionType)0x25,
                                        DAT_PathFindingState::instance.ALG_ResultTile, 0, 0);
                                }
                            }
                        }
                    }
                }
            checkScatterMove:
                if (this->tribes[tribeID].pendingScatterMove != 0) {
                    MACRO_CALL_MEMBER(Map::Units::TribesState_Func::moveTribeToIndexedNearbyTile, this)(tribeID);
                    this->tribes[tribeID].pendingScatterMove = 0;
                }
            }
        }

    }
}
}
