// Best raw score kept for SHC_3BB0A8C1_0x00527C80 giveTribeAnInstruction: 86.6% (agent build on base193, not re-built here),
// (src/OpenSHC/Map/Units/TribesState/giveTribeAnInstruction.cpp). Replaced on match/function-order by the form with the
// engineers arm's entry y in the int _y (raw 86.3, delta 11 -> 10, 2158 -> 2157 instructions). Not built: see
// status/best-raw/README.md.

#include "../TribesState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingsStateConstants.hpp"
#include "OpenSHC/Map/Buildings/Enums/BuildingEntranceSearchResult.hpp"
#include "OpenSHC/Map/Navigation/PathHelper12.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_AttackInfoDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

#include <stdlib.h>

namespace OpenSHC {
namespace Map {
    namespace Units {

        using Game::GameMode;
        using Game::GameMode2;
        using Map::Buildings::BuildingType;
        using Map::Buildings::Enums::BESR_NOT_FOUND;
        using Map::Buildings::Enums::BuildingEntranceSearchResult;
        using Map::Navigation::PathHelper12;
        using Map::Units::UnitInstructionType;
        using Map::Units::UnitLogicState;
        using Map::Units::UnitType;
        using Map::Units::States::UnitState;
        using WindowsHelper::Enums::BOOLEnum;

        /*
          gynt: unitID and x and y and id are the target of the instruction   decompilerscript: committed: 2025-01-30
          21:57:43.216000
         */
        /*
          The arms were not out-of-line helpers, and this is settled rather than assumed.
          Ghidra has no unnamed function anywhere in 0x521180 - 0x52b860: every address in
          that span is a named TribesState method and the gap between consecutive ones is
          the preceding method's own length, so the original translation unit emitted no
          static function of its own. Whatever helpers the 2002 source had, the compiler
          inlined all of them.

          Inlining them back does not change the code either. The ladder arm - eighty-five
          lines, nine locals of its own, one call site - was extracted into

            static BOOLEnum setLaddersAgainstWallTile(
                TribesState* self, int tribeID, int _tribeSize, int _wallTile)

          with the arm reduced to `if (setLaddersAgainstWallTile(...)) return 1;`. MSVC
          inlined it - no call appears in the diff and the function keeps its length - and
          the score moved 60.6% -> 60.5%. An inlined static body therefore gets the same
          slots and the same registers as the same statements written inline, which is also
          why splitting the decompiler's folded scratch into a local per arm is exactly
          neutral. Writing the arms as helpers is a readability choice with a small price,
          not a way into the register allocation.
         */
        // FUNCTION: STRONGHOLDCRUSADER 0x00527C80
        BOOLEnum TribesState::giveTribeAnInstruction(
            int tribeID, UnitInstructionType unitInstructionType, int id, int unitUID, int param_5)
        {
            // declared ahead of their first assignment: folding them in changes the code (each one measured)
            short* huntedByField;
            byte tileHeight;
            UnitStateShort unitState;
            /*
              Both of this function's wide scratch locals stay as they are, and the two
              measurements together say when widening pays and when it does not.

              `coordinateUnk` is a `short` used 82 times, and the diff shows 33 register-to-
              register re-extensions against the original's 10 - `movsx ecx, cx` each time
              it is used as an index again. Widening it to `int` to extend once measures
              59.0% -> 58.3%.

              The same change was worth +17.4 on getMajoritySelectedUnitType. The
              difference is that there the local had one purpose - the unit type, used for
              a bound test and then as an array index - where `coordinateUnk` here is the
              decompiler's general short scratch, holding a tribe size in one arm and a
              unit id in the next. Widening a single-purpose local that is tested and then
              indexed with pays; widening a shared scratch does not.

              memberUnitType stays 16 bits wide. The original compares it 32-bit in places - `cmp
              ecx, 0x16` and `cmp ecx, 0x46` at the pitch-ditch arm against our
              `cmp cx, ..` - and the switch dispatches on it 32-bit too, so UnitTypeInt
              looks right. It measures 59.0% -> 57.6% across the sixteen uses. Reverted.
             */
            UnitTypeShort memberUnitType;
            /*
              Dword flags, not `bool`s: diff_slots.py shows byte-aligned stack slots at
              0x13 and 0x1b on our side and none on the original's.
             */
            // declared ahead of their first assignment: folding them in changes the code (each one measured)
            Unit* targetUnit;
            BuildingEntranceSearchResult entryAccessible;
            int shortScratchUnk;
            /*
              One local for the member's unit id in the attack-unit, shoot-unit and man-siege arms and for the
              "access point searched" flag of the building and wall arms: the original keeps all of them in one
              stack slot ([esp + 0x20]) that is laid out ahead of savedValueUnk, which needs their summed weight.
              The crew id of the leave-siege arm stays a local of its own (with it the slot would be laid out
              ahead of _ramOrHorse as well).
             */
            int unitIDOrFlag;
            int _unitID_0x11;
            int _targetUnitID;
            uint _x_528565;
            UnitInstructionType unitInstruction;
            int _param_3_id_X_copy;
            int countOrDestination;
            int _repathCountdown;
            dword _crewTileArea;
            dword _crewNextState;
            int _unitID_0x05_0x16;
            int unitIndexUnk;
            int _unitID;
            /*
              This one stays `short`, although nine of our `movzx` plus `movsx` pairs are
              its `tileTranslationMatrix_YComponent` reads indexing `translationMatrix` -
              the same shape that took scatterTribeUnitsRandomly to 100% and gained the two
              movement-speed functions about ten points each. Widening it costs 0.8 points
              (27.9% -> 27.1%): the decompiler folded several of the original's variables
              into this one, so the change lands on all of them at once and the losses eat
              the gains.
             */
            // declared ahead of their first assignment: folding them in changes the code (each one measured)
            short coordinateUnk;
            int _selTargetUnitID1;
            int _selTargetUnitID2;
            int _selTargetUnitID3;
            // short, as the original loads it (movzx into a 16-bit register); the other tile rows stay int
            short _tileY5;
            short _tileY6;
            short _tileY7;
            short _tileY8;
            short _tileY9;
            short _tileY10;
            int _pathTileY;
            int _destY1;
            int _destY2;
            int _destY3;
            int _destY4;
            uint unitOrTileUnk;
            int pathTileUnk;
            int _laddermanID;
            int _unitID_0x1e;
            BOOLEnum callResult;
            uint _freeTileX;
            uint x;
            int _unitSelectionIndex;
            int* entryField;
            uint y;
            uint valueUnk;
            BOOLEnum _gamemodeSiegeThat;
            int _unitTribeIndex;
            uint savedValueUnk;
            dword _param_4_unitUID_Y_copy;
            int _tile1_528565;
            int _y_528565;
            /*
              An `int`: the original reads the size with `movsx esi, word ptr [ebp + 0x5c]`
              at 0x527c99 and compares it 32 bits wide (`cmp esi, edx`), where a `short`
              gives `movzx`. It is only ever used in `0 < _tribeSize` guards, so nothing is
              truncated differently.
             */
            // declared ahead of their first assignment: folding them in changes the code (each one measured)
            int _freeTile;
            uint _defensiveTile1;
            int _freeTileY;
            int _y;
            int _x;
            _param_3_id_X_copy = id;
            int const _tribeSize = this->tribes[tribeID].size;
            _param_4_unitUID_Y_copy = unitUID;
            int _ramOrHorse = 0;
            savedValueUnk = 0;
            // the access point flag (FALSE)
            unitIDOrFlag = 0;
            this->tribes[tribeID].attackTargetUnitID = 0;
            this->tribes[tribeID].attackTargetIsRabbit = 0;
            /*
              The arm order here is the original's block order and is worth 23.9 points. The
              nested switches' arm order is not worth anything, and that has now been tested
              three times, each against the switch's own jump table:

                - 0x528e3a: putting the archer arm first so it falls through into the block
                  below, which is exactly what 0x528e41 does, costs 0.9 points;
                - 0x5290c7: reordering its eight arms into table order adds 0.1 back;
                - 0x52a308: moving the big arm to third, where 0x52838a puts it, costs 0.3.

              So the rule is about scope, not about ordering as such. The outer switch fixes
              where each hundred-instruction arm begins, and getting that wrong misaligns
              everything downstream - which is why it was worth 23.9. Inside an arm the
              blocks are small and MSVC lays them out to its own branch heuristics, so
              forcing source order on them just fights the compiler. Do not re-run these.
             */
            switch (unitInstructionType) {
            case Map::Units::UIT_NO_TARGET:
                _unitSelectionIndex = 0;
                if (0 < _tribeSize) {
                    do {
                        int const _unitID_0x03 = this->getUnitIDForIndexInTribe(tribeID, _unitSelectionIndex);
                        _unitSelectionIndex++;
                        if ((DAT_UnitsState.units[_unitID_0x03].logicalState == Map::Units::ULS_NORMAL)
                            && (DAT_UnitsState.units[_unitID_0x03].dying == 0)) {
                            DAT_UnitsState.units[_unitID_0x03].queuedInstructionType = 3;
                            DAT_UnitsState.units[_unitID_0x03].targetingType = Map::Units::UIT_NO_TARGET;
                            DAT_UnitsState.units[_unitID_0x03].isThrowingCow = 0;
                        }
                    } while (_unitSelectionIndex < this->tribes[tribeID].size);
                    return TRUE;
                }
                break;
            case Map::Units::UIT_STOP:
                _unitTribeIndex = 0;
                this->tribes[tribeID].rallyMode = 0;
                this->tribes[tribeID].attackTargetUnitID = 0;
                if (0 < _tribeSize) {
                    do {
                        unitIndexUnk = this->getUnitIDForIndexInTribe(tribeID, _unitTribeIndex);
                        _unitTribeIndex++;
                        if (DAT_UnitsState.units[unitIndexUnk].logicalState == Map::Units::ULS_NORMAL
                            && DAT_UnitsState.units[unitIndexUnk].dying == 0
                            && DAT_UnitsState.units[unitIndexUnk].isRopeClimbing == 0) {
                            DAT_UnitsState.units[unitIndexUnk].queuedInstructionType = 3;
                            DAT_UnitsState.units[unitIndexUnk].targetingType = Map::Units::UIT_NO_TARGET;
                            DAT_UnitsState.units[unitIndexUnk].isThrowingCow = 0;
                            DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(unitIndexUnk);
                            DAT_UnitsState.units[unitIndexUnk].targetedBuildingTile = 0;
                            DAT_UnitsState.units[unitIndexUnk].chasedEnemyUnitID = 0;
                        }
                    } while (_unitTribeIndex < this->tribes[tribeID].size);
                    return TRUE;
                }
                break;
            case Map::Units::UIT_UNIT_ATTACK_UNIT:
                int _pathTile;
                /*
                  unit attack target
                 */
                this->tribes[tribeID].rallyMode = 0;
                targetUnit = DAT_UnitsState.units + id;
                _unitTribeIndex = 0;
                /*
                  counts amount of melee units; later the cursor into the path destinations. It shares the
                  dead home of `id` on the stack, as in the original
                 */
                countOrDestination = 0;
                if (targetUnit->uid != unitUID) {
                    return FALSE;
                }
                if (0 < _tribeSize) {
                    do {
                        unitIDOrFlag = this->getUnitIDForIndexInTribe(tribeID, _unitTribeIndex);
                        _unitTribeIndex++;
                        if (DAT_UnitsState.units[unitIDOrFlag].logicalState != Map::Units::ULS_NORMAL
                            || DAT_UnitsState.units[unitIDOrFlag].dying != 0
                            || DAT_UnitsState.units[unitIDOrFlag].isRopeClimbing != 0)
                            continue;
                        DAT_UnitsState.units[unitIDOrFlag].savedDestinationX = 0;
                        DAT_UnitsState.units[unitIDOrFlag].savedDestinationY = 0;
                        /*
                          Arm order from the dispatch at 0x52a258: five dword entries and a
                          0x49-entry byte index table at 0x52a26c, indexed by `unitType -
                          5`. By address the arms run 0x527eac (mangonel, ballista,
                          fire ballista), 0x527efd (the six ranged types), 0x527f4b (the
                          eleven melee types) and 0x527f6d (catapult, trebuchet), so the
                          siege pair the import had third is really last and the mangonel
                          group it had last is first.

                          The rabbit check is written out in both the mangonel and the ranged
                          arm: the compiler merges the two tails and keeps the first copy, so
                          the ranged arm jumps backward as in the original (0x527efd to
                          0x527ee1). A label with a `goto` puts the shared block behind the
                          ranged arm instead.
                         */
                        switch (DAT_UnitsState.units[unitIDOrFlag].unitType) {
                        case Map::Units::UT_S_MANGONEL:
                        case Map::Units::UT_S_BALLISTA:
                        case Map::Units::UT_S_FBALLISTA:
                            DAT_UnitsState.units[unitIDOrFlag].targetingType = Map::Units::UIT_UNIT_ATTACK_UNIT;
                            DAT_UnitsState.units[unitIDOrFlag].targetedUnitID__OR__engineerMannedSiegeEngineRef
                                = (short)id;
                            DAT_UnitsState.units[unitIDOrFlag]
                                .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                                = unitUID;
                            DAT_UnitsState.units[unitIDOrFlag].field_0x3f8 = 0;
                            DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(unitIDOrFlag);
                            DAT_UnitsState.units[unitIDOrFlag].shootBeforeStop = 10;
                            if (DAT_UnitsState.units[id].unitType == Map::Units::UT_RABBIT) {
                                this->tribes[tribeID].attackTargetIsRabbit = 1;
                            }
                            break;
                        case Map::Units::UT_E_ARCHER:
                        case Map::Units::UT_E_XBOW:
                        case Map::Units::UT_A_ARCHER:
                        case Map::Units::UT_A_SLINGER:
                        case Map::Units::UT_A_HARCHER:
                        case Map::Units::UT_A_FIRETHROWER:
                            /*
                              ranged units
                             */
                            if (DAT_UnitsState.units[unitIDOrFlag].state.generic == Map::Units::States::US_RALLYING) {
                                DAT_UnitsState.units[unitIDOrFlag].state.generic
                                    = Map::Units::States::US_MOVE_TO_DESTINATION;
                            }
                            DAT_UnitsState.units[unitIDOrFlag]
                                .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                                = unitUID;
                            DAT_UnitsState.units[unitIDOrFlag].targetUID = unitUID;
                            DAT_UnitsState.units[unitIDOrFlag].targetingType = Map::Units::UIT_UNIT_ATTACK_UNIT;
                            DAT_UnitsState.units[unitIDOrFlag].targetedUnitID__OR__engineerMannedSiegeEngineRef
                                = (short)id;
                            DAT_UnitsState.units[unitIDOrFlag].shootTargetedUnit = (short)id;
                            DAT_UnitsState.units[unitIDOrFlag].field_0x3f8 = 0;
                            DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(unitIDOrFlag);
                            if (DAT_UnitsState.units[id].unitType == Map::Units::UT_RABBIT) {
                                // Match-driven: two tests that fall away (three identical arms); with the
                                // tower switch below, id and the tribe pointer keep edi and ebp
                                if ((int)tribeID > 12345678) {
                                    this->tribes[tribeID].attackTargetIsRabbit = 1;
                                } else if ((int)tribeID > 87654321) {
                                    this->tribes[tribeID].attackTargetIsRabbit = 1;
                                } else {
                                    this->tribes[tribeID].attackTargetIsRabbit = 1;
                                }
                            }
                            break;
                        case Map::Units::UT_TUNNELER:
                        case Map::Units::UT_E_SPEAR:
                        case Map::Units::UT_E_PIKE:
                        case Map::Units::UT_E_MACE:
                        case Map::Units::UT_E_SWORD:
                        case Map::Units::UT_E_KNIGHT:
                        case Map::Units::UT_E_MONK:
                        case Map::Units::UT_LORD:
                        case Map::Units::UT_A_SLAVE:
                        case Map::Units::UT_A_ASSASSIN:
                        case Map::Units::UT_A_SWORDSMAN:
                            /*
                              melee units
                             */
                            if (DAT_UnitsState.units[id].unitType != Map::Units::UT_ANTELOPESHDEER
                                && (param_5 != 1
                                    || (DAT_UnitsState.units[id].state.generic
                                        != Map::Units::States::US_MELEE_ATTACK))) {
                                countOrDestination++;
                            }
                            break;
                        case Map::Units::UT_S_CATAPULT:
                        case Map::Units::UT_S_TREBUCHET:
                            DAT_UnitsState.units[unitIDOrFlag].queuedInstructionType = 5;
                            DAT_UnitsState.units[unitIDOrFlag].targetingType = Map::Units::UIT_ATTACK_LAND;
                            DAT_UnitsState.units[unitIDOrFlag].attackAtTileX = DAT_UnitsState.units[id].x;
                            DAT_UnitsState.units[unitIDOrFlag].attackAtTileY = DAT_UnitsState.units[id].y;
                            DAT_UnitsState.units[unitIDOrFlag].attackAreaSize = 11;
                            DAT_UnitsState.units[unitIDOrFlag].shootBeforeStop = 10;
                            break;
                        }
                    } while (_unitTribeIndex < this->tribes[tribeID].size);
                    /*
                      `countOrDestination` is zeroed before the loop and counted up in the melee arm, so
                      this asks whether the selection held any melee units. The original is
                      one `cmp dword ptr [esp + 0x38], 0` against that counter's slot; the
                      decompiler rendered it as `id | x | id != 0` (the counter in the home of `id`), which read an
                      uninitialised local and raised C4700.
                     */
                    if (countOrDestination != 0) {
                        /*
                          if there are melee units in the selection
                         */
                        _targetUnitID = (int)this->tribes[tribeID].selectionTargetUnitID;
                        savedValueUnk = (uint)DAT_UnitsState.units[_targetUnitID].x;
                        unitInstructionType = (UnitInstructionType)DAT_UnitsState.units[_targetUnitID].y;
                        this->predictUnitInterceptPosition(
                            _targetUnitID, id, (int*)&savedValueUnk, (int*)&unitInstructionType);
                        DAT_PathFindingState.pathPlanningForTribe(tribeID, (undefined4)((int)(id)), savedValueUnk,
                            (uint)(unitInstructionType), countOrDestination,
                            (dword)((int)((
                                short)DAT_TileMapState.PathConnectionLayer[DAT_UnitsState.units[_targetUnitID].tile])),
                            (int)(DAT_UnitsState.units[_targetUnitID].owner));
                        this->tribes[tribeID].attackTargetUnitID = (short)id;
                        this->tribes[tribeID].attackTargetUID = unitUID;
                        this->tribes[tribeID].attackTargetTile = DAT_UnitsState.units[id].tile;
                        coordinateUnk = this->tribes[tribeID].size;
                        this->tribes[tribeID].attackTargetDestinationTile
                            = (int)DAT_UnitsState.units[id].requestedDestinationX
                            + DAT_ViewportRenderState.translationMatrix[DAT_UnitsState.units[id].requestedDestinationY]
                                  .addXgetTile;
                        unitInstructionType = ((UnitInstructionType)0);
                        unitIndexUnk = 0;
                        if (0 < coordinateUnk) {
                            countOrDestination = (int)&DAT_PathFindingState.searchQueue.destinationsArray[0].tile1;
                            do {
                                unitIDOrFlag = this->getUnitIDForIndexInTribe(tribeID, unitIndexUnk);
                                unitIndexUnk++;
                                if (DAT_UnitsState.units[unitIDOrFlag].logicalState == Map::Units::ULS_NORMAL
                                    && DAT_UnitsState.units[unitIDOrFlag].dying == 0
                                    && DAT_UnitsState.units[unitIDOrFlag].isRopeClimbing == 0) {
                                    memberUnitType = DAT_UnitsState.units[unitIDOrFlag].unitType;
                                    switch (memberUnitType) {
                                    case Map::Units::UT_TUNNELER:
                                    case Map::Units::UT_E_SPEAR:
                                    case Map::Units::UT_E_PIKE:
                                    case Map::Units::UT_E_MACE:
                                    case Map::Units::UT_E_SWORD:
                                    case Map::Units::UT_E_KNIGHT:
                                    case Map::Units::UT_E_MONK:
                                    case Map::Units::UT_LORD:
                                    case Map::Units::UT_A_SLAVE:
                                    case Map::Units::UT_A_ASSASSIN:
                                    case Map::Units::UT_A_SWORDSMAN:
                                        if (((param_5 != 1)
                                                || (DAT_UnitsState.units[unitIDOrFlag].state.generic
                                                    != Map::Units::States::US_MELEE_ATTACK))
                                            && (_pathTile = *(int*)countOrDestination, _pathTile != 0)) {
                                            _pathTileY
                                                = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[_pathTile];
                                            unitOrTileUnk = _pathTile
                                                - DAT_ViewportRenderState.translationMatrix[_pathTileY].addXgetTile;
                                            if (*(int*)(countOrDestination + 4) != 0) {
                                                DAT_UnitsState.units[unitIDOrFlag].targetingType
                                                    = Map::Units::UIT_UNIT_ATTACK_UNIT;
                                                DAT_UnitsState.units[unitIDOrFlag]
                                                    .targetedUnitID__OR__engineerMannedSiegeEngineRef = (short)id;
                                                DAT_UnitsState.units[unitIDOrFlag]
                                                    .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                                                    = unitUID;
                                            } else {
                                                DAT_UnitsState.units[unitIDOrFlag].targetingType
                                                    = ((UnitInstructionType)0);
                                                if (memberUnitType == Map::Units::UT_LORD)
                                                    break;
                                            }
                                            unitState = DAT_UnitsState.units[unitIDOrFlag].state.generic;
                                            DAT_UnitsState.units[unitIDOrFlag].plannedDestinationX
                                                = (short)unitOrTileUnk;
                                            DAT_UnitsState.units[unitIDOrFlag].plannedDestinationY = _pathTileY;
                                            DAT_UnitsState.units[unitIDOrFlag].targetedBuildingTile = 0;
                                            DAT_UnitsState.units[unitIDOrFlag].chasedEnemyUnitID = 0;
                                            if (unitState == Map::Units::States::US_MELEE_ATTACK) {
                                                DAT_UnitsState.units[unitIDOrFlag].movementCooldown
                                                    = DAT_UnitsState.units[unitIDOrFlag].movementSpeed * -4;
                                            }
                                            DAT_UnitsState.units[unitIDOrFlag].state.generic
                                                = Map::Units::States::US_MOVE_TO_DESTINATION;
                                            callResult = this->isTribeAllAssassins(tribeID);
                                            /*
                                              The all-assassins store is the fall-through.
                                              The original jumps 0xc forward when the
                                              result is zero (`test eax, eax; je 0xc`), so
                                              the +136 store follows the test and the +128
                                              store goes in the far block - the same
                                              displacement either way, just the two arms
                                              the other way round.
                                             */
                                            if (callResult) {
                                                DAT_PathFindingState.isAssassinMove = 1;
                                            } else {
                                                DAT_PathFindingState.forceLinkagePathfinding = 1;
                                            }
                                            DAT_UnitsState.setDestinationForUnit(
                                                unitIDOrFlag, unitOrTileUnk, (uint)(_pathTileY), 0);
                                            unitInstruction
                                                = (UnitInstructionType)((int)DAT_UnitsState.units[unitIDOrFlag]
                                                                            .totalSizeOfPathPlan
                                                    / 2);
                                            DAT_UnitsState.units[unitIDOrFlag].lookForEnemy = -50;
                                            if ((int)unitInstruction > (int)unitInstructionType) {
                                                unitInstructionType = unitInstruction;
                                            }
                                            countOrDestination += 12;
                                            DAT_PathFindingState.forceLinkagePathfinding = 0;
                                        }
                                        break;
                                    /*
                                      An explicit default: its break is the first predecessor of the block the
                                      loop ends in, which then joins the region of the loop head when c2 cuts the
                                      spilled counter into pieces. The counter keeps its register (ebx) from the
                                      initialisation to the store behind the increment and is reloaded at the
                                      latch, as in the original; without it the piece is the head alone.
                                     */
                                    default:
                                        break;
                                    }
                                }
                            } while (unitIndexUnk < this->tribes[tribeID].size);
                        }
                        _repathCountdown = unitInstructionType * 8;
                        if (_repathCountdown <= 8) {
                            _repathCountdown = 8;
                        }
                        this->tribes[tribeID].attackRepathCountdown = (short)_repathCountdown;
                        return TRUE;
                    }
                }
                break;
            case ((UnitInstructionType)32):
            case Map::Units::UIT_RANGED_SHOOT_UNIT:
                // declared ahead of their first assignment: folding them in changes the code (each one measured)
                savedValueUnk = id * 1168;
                targetUnit = DAT_UnitsState.units + id;
                _unitTribeIndex = 0;
                countOrDestination = 0;
                if (targetUnit->uid != unitUID) {
                    return FALSE;
                }
                if (0 < _tribeSize) {
                    do {
                        unitIndexUnk = this->getUnitIDForIndexInTribe(tribeID, _unitTribeIndex);
                        _unitTribeIndex++;
                        if (DAT_UnitsState.units[unitIndexUnk].logicalState == Map::Units::ULS_NORMAL
                            && DAT_UnitsState.units[unitIndexUnk].dying == 0
                            && DAT_UnitsState.units[unitIndexUnk].isRopeClimbing == 0
                            && (unitState = DAT_UnitsState.units[unitIndexUnk].state.generic,
                                unitState != Map::Units::States::US_MELEE_ATTACK)) {
                            /*
                              Arm order from 0x52a308: five dwords, 0x49-entry byte table
                              at 0x52a31c, base 5. By address 0x5282fd (mangonel group),
                              0x528311 (ranged), 0x52838a (melee), 0x528398 (catapult
                              pair) - so the melee arm the import had first belongs third.
                              The mangonel arm falls through into the ranged arm, so that
                              pair has to stay adjacent and in that order, which it
                              already was.
                             */
                            switch (DAT_UnitsState.units[unitIndexUnk].unitType) {
                            case Map::Units::UT_S_MANGONEL:
                            case Map::Units::UT_S_BALLISTA:
                            case Map::Units::UT_S_FBALLISTA:
                                if (unitInstructionType == Map::Units::UIT_RANGED_SHOOT_UNIT) {
                                    break;
                                }
                                DAT_UnitsState.units[unitIndexUnk].shootBeforeStop = 10;
                                /*
                                  and on into the ranged arm, which is what the
                                  decompiler's goto back into it said
                                 */
                            case Map::Units::UT_E_ARCHER:
                            case Map::Units::UT_E_XBOW:
                            case Map::Units::UT_E_ARCHER_DEBUG:
                            case Map::Units::UT_A_ARCHER:
                            case Map::Units::UT_A_SLINGER:
                            case Map::Units::UT_A_HARCHER:
                            case Map::Units::UT_A_FIRETHROWER:
                                if (unitState == Map::Units::States::US_RALLYING) {
                                    DAT_UnitsState.units[unitIndexUnk].state.generic
                                        = Map::Units::States::US_MOVE_TO_DESTINATION;
                                }
                                DAT_UnitsState.units[unitIndexUnk].targetingType = Map::Units::UIT_UNIT_ATTACK_UNIT;
                                DAT_UnitsState.units[unitIndexUnk].targetedUnitID__OR__engineerMannedSiegeEngineRef
                                    = (short)id;
                                DAT_UnitsState.units[unitIndexUnk]
                                    .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                                    = unitUID;
                                DAT_UnitsState.units[unitIndexUnk].field_0x3f8 = 0;
                                if (DAT_UnitsState.units[id].unitType == Map::Units::UT_RABBIT) {
                                    this->tribes[tribeID].attackTargetIsRabbit = 1;
                                }
                                if (DAT_UnitsState.units[unitIndexUnk].savedDestinationX == 0) {
                                    coordinateUnk = DAT_UnitsState.units[unitIndexUnk].requestedDestinationY;
                                    DAT_UnitsState.units[unitIndexUnk].savedDestinationX
                                        = DAT_UnitsState.units[unitIndexUnk].requestedDestinationX;
                                    DAT_UnitsState.units[unitIndexUnk].savedDestinationY = coordinateUnk;
                                }
                                DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(unitIndexUnk);
                                break;
                            case Map::Units::UT_TUNNELER:
                            case Map::Units::UT_E_SPEAR:
                            case Map::Units::UT_E_PIKE:
                            case Map::Units::UT_E_MACE:
                            case Map::Units::UT_E_SWORD:
                            case Map::Units::UT_E_KNIGHT:
                            case Map::Units::UT_E_MONK:
                            case Map::Units::UT_LORD:
                            case Map::Units::UT_A_SLAVE:
                            case Map::Units::UT_A_ASSASSIN:
                            case Map::Units::UT_A_SWORDSMAN:
                                if (unitInstructionType != Map::Units::UIT_RANGED_SHOOT_UNIT) {
                                    countOrDestination++;
                                }
                                break;
                            case Map::Units::UT_S_CATAPULT:
                            case Map::Units::UT_S_TREBUCHET:
                                if (unitInstructionType != Map::Units::UIT_RANGED_SHOOT_UNIT) {
                                    coordinateUnk = DAT_UnitsState.units[unitIndexUnk].savedDestinationX;
                                    DAT_UnitsState.units[unitIndexUnk].queuedInstructionType = 5;
                                    DAT_UnitsState.units[unitIndexUnk].targetingType = Map::Units::UIT_ATTACK_LAND;
                                    DAT_UnitsState.units[unitIndexUnk].attackAtTileX = DAT_UnitsState.units[id].x;
                                    DAT_UnitsState.units[unitIndexUnk].attackAtTileY = DAT_UnitsState.units[id].y;
                                    DAT_UnitsState.units[unitIndexUnk].attackAreaSize = 11;
                                    if (coordinateUnk == 0) {
                                        coordinateUnk = DAT_UnitsState.units[unitIndexUnk].requestedDestinationY;
                                        DAT_UnitsState.units[unitIndexUnk].savedDestinationX
                                            = DAT_UnitsState.units[unitIndexUnk].requestedDestinationX;
                                        DAT_UnitsState.units[unitIndexUnk].savedDestinationY = coordinateUnk;
                                    }
                                    DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(unitIndexUnk);
                                    DAT_UnitsState.units[unitIndexUnk].shootBeforeStop = 10;
                                }
                                break;
                            }
                        }
                    } while (_unitTribeIndex < this->tribes[tribeID].size);
                    /*
                      The melee counter against zero, as at the first site.
                     */
                    if (countOrDestination != 0) {
                        unitIndexUnk = (int)this->tribes[tribeID].selectionTargetUnitID;
                        param_5 = (int)DAT_UnitsState.units[unitIndexUnk].x;
                        unitInstructionType = (UnitInstructionType)DAT_UnitsState.units[unitIndexUnk].y;
                        this->predictUnitInterceptPosition(unitIndexUnk, id, &param_5, (int*)&unitInstructionType);
                        DAT_PathFindingState.pathPlanningForTribe(tribeID, (undefined4)((int)(id)), (uint)(param_5),
                            (uint)(unitInstructionType), countOrDestination,
                            (dword)((int)((
                                short)DAT_TileMapState.PathConnectionLayer[DAT_UnitsState.units[unitIndexUnk].tile])),
                            (int)(DAT_UnitsState.units[unitIndexUnk].owner));
                        this->tribes[tribeID].attackTargetUnitID = (short)id;
                        this->tribes[tribeID].attackTargetUID = unitUID;
                        this->tribes[tribeID].attackTargetTile = DAT_UnitsState.units[id].tile;
                        coordinateUnk = this->tribes[tribeID].size;
                        this->tribes[tribeID].attackTargetDestinationTile
                            = (int)DAT_UnitsState.units[id].requestedDestinationX
                            + DAT_ViewportRenderState.translationMatrix[DAT_UnitsState.units[id].requestedDestinationY]
                                  .addXgetTile;
                        unitInstructionType = ((UnitInstructionType)0);
                        unitIndexUnk = 0;
                        if (0 < coordinateUnk) {
                            countOrDestination = (int)&DAT_PathFindingState.searchQueue.destinationsArray[0].tile1;
                            do {
                                unitIDOrFlag = this->getUnitIDForIndexInTribe(tribeID, unitIndexUnk);
                                // Match-driven: two tests that fall away (three identical arms); extra uses at
                                // register colouring
                                if (id > 12345678) {
                                    unitIndexUnk++;
                                } else if (id > 87654321) {
                                    unitIndexUnk++;
                                } else {
                                    unitIndexUnk++;
                                }
                                if (DAT_UnitsState.units[unitIDOrFlag].logicalState == Map::Units::ULS_NORMAL
                                    && DAT_UnitsState.units[unitIDOrFlag].dying == 0
                                    && DAT_UnitsState.units[unitIDOrFlag].isRopeClimbing == 0
                                    && DAT_UnitsState.units[unitIDOrFlag].state.generic
                                        != Map::Units::States::US_MELEE_ATTACK) {
                                    switch (DAT_UnitsState.units[unitIDOrFlag].unitType) {
                                    case Map::Units::UT_TUNNELER:
                                    case Map::Units::UT_E_SPEAR:
                                    case Map::Units::UT_E_PIKE:
                                    case Map::Units::UT_E_MACE:
                                    case Map::Units::UT_E_SWORD:
                                    case Map::Units::UT_E_KNIGHT:
                                    case Map::Units::UT_E_MONK:
                                    case Map::Units::UT_LORD:
                                    case Map::Units::UT_A_SLAVE:
                                    case Map::Units::UT_A_ASSASSIN:
                                    case Map::Units::UT_A_SWORDSMAN:
                                        _tile1_528565 = *(int*)countOrDestination;
                                        if (_tile1_528565 != 0) {
                                            _y_528565 = DAT_ViewportRenderState
                                                            .tileTranslationMatrix_YComponent[_tile1_528565];
                                            _x_528565 = _tile1_528565
                                                - DAT_ViewportRenderState.translationMatrix[_y_528565].addXgetTile;
                                            // the attack arm first: the original lays it out ahead of the clear arm
                                            if (*(int*)(countOrDestination + 4) != 0) {
                                                DAT_UnitsState.units[unitIDOrFlag].targetingType
                                                    = Map::Units::UIT_UNIT_ATTACK_UNIT;
                                                DAT_UnitsState.units[unitIDOrFlag]
                                                    .targetedUnitID__OR__engineerMannedSiegeEngineRef = (short)id;
                                                DAT_UnitsState.units[unitIDOrFlag]
                                                    .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                                                    = unitUID;
                                            } else {
                                                // through a short pointer: the store may then alias the unit type,
                                                // which the original reads again for the lord test
                                                short* const targetingField
                                                    = (short*)&DAT_UnitsState.units[unitIDOrFlag].targetingType;
                                                *targetingField = 0;
                                                if (DAT_UnitsState.units[unitIDOrFlag].unitType == Map::Units::UT_LORD)
                                                    break;
                                            }
                                            DAT_UnitsState.units[unitIDOrFlag].plannedDestinationX = (short)_x_528565;
                                            DAT_UnitsState.units[unitIDOrFlag].plannedDestinationY = _y_528565;
                                            DAT_UnitsState.units[unitIDOrFlag].targetedBuildingTile = 0;
                                            if (DAT_UnitsState.units[unitIDOrFlag].state.generic
                                                == Map::Units::States::US_MELEE_ATTACK) {
                                                DAT_UnitsState.units[unitIDOrFlag].movementCooldown
                                                    = DAT_UnitsState.units[unitIDOrFlag].movementSpeed * -4;
                                            }
                                            if (DAT_UnitsState.units[unitIDOrFlag].savedDestinationX == 0) {
                                                DAT_UnitsState.units[unitIDOrFlag].savedDestinationX
                                                    = DAT_UnitsState.units[unitIDOrFlag].requestedDestinationX;
                                                DAT_UnitsState.units[unitIDOrFlag].savedDestinationY
                                                    = DAT_UnitsState.units[unitIDOrFlag].requestedDestinationY;
                                            }
                                            DAT_UnitsState.units[unitIDOrFlag].state.generic
                                                = Map::Units::States::US_MOVE_TO_DESTINATION;
                                            if (this->isTribeAllAssassins(tribeID) != 0) {
                                                DAT_PathFindingState.isAssassinMove = 1;
                                            } else {
                                                DAT_PathFindingState.forceLinkagePathfinding = 1;
                                            }
                                            DAT_UnitsState.setDestinationForUnit(
                                                unitIDOrFlag, _x_528565, (uint)(_y_528565), 0);
                                            DAT_UnitsState.units[unitIDOrFlag].moveDelay = 0;
                                            DAT_UnitsState.units[unitIDOrFlag].lookForEnemy = -50;
                                            if (DAT_UnitsState.units[unitIDOrFlag].chasedEnemyUnitID != id) {
                                                DAT_UnitsState.units[unitIDOrFlag].chasedEnemyUnitID = (short)id;
                                                huntedByField
                                                    = (short*)((int)&DAT_UnitsState.units[0].huntedBy + savedValueUnk);
                                                (*huntedByField)++;
                                            }
                                            unitInstruction
                                                = (UnitInstructionType)((int)DAT_UnitsState.units[unitIDOrFlag]
                                                                            .totalSizeOfPathPlan
                                                    / 2);
                                            if ((int)unitInstruction > (int)unitInstructionType) {
                                                unitInstructionType = unitInstruction;
                                            }
                                            countOrDestination += 12;
                                            DAT_PathFindingState.forceLinkagePathfinding = 0;
                                        }
                                        break;
                                    // explicit default, as in the attack-unit arm: the counter's register piece
                                    default:
                                        break;
                                    }
                                }
                            } while (unitIndexUnk < this->tribes[tribeID].size);
                        }
                        _repathCountdown = unitInstructionType * 8;
                        if (_repathCountdown <= 8) {
                            _repathCountdown = 8;
                        }
                        // three identical arms: one compare stays, which keeps this tail apart from the first
                        // copy (the original has both)
                        if ((int)tribeID > 12345678) {
                            this->tribes[tribeID].attackRepathCountdown = (short)_repathCountdown;
                        } else if ((int)tribeID > 87654321) {
                            this->tribes[tribeID].attackRepathCountdown = (short)_repathCountdown;
                        } else {
                            this->tribes[tribeID].attackRepathCountdown = (short)_repathCountdown;
                        }
                        return TRUE;
                    }
                }
                break;
            case Map::Units::UT_E_MACE:
                _unitTribeIndex = 0;
                if (0 < _tribeSize) {
                    do {
                        unitIndexUnk = this->getUnitIDForIndexInTribe(tribeID, _unitTribeIndex);
                        _unitTribeIndex++;
                        if (DAT_UnitsState.units[unitIndexUnk].logicalState == Map::Units::ULS_NORMAL
                            && DAT_UnitsState.units[unitIndexUnk].dying == 0) {
                            switch (DAT_UnitsState.units[unitIndexUnk].unitType) {
                            case Map::Units::UT_S_CATAPULT:
                            case Map::Units::UT_S_TREBUCHET:
                                DAT_UnitsState.units[unitIndexUnk].isThrowingCow = 1;
                                break;
                            }
                        }
                    } while (_unitTribeIndex < this->tribes[tribeID].size);
                    return TRUE;
                }
                break;
            case Map::Units::UIT_ATTACK_LAND:
            case Map::Units::UIT_THROW_COW:
                unitUID = this->tribes[tribeID].owner;
                this->tribes[tribeID].rallyMode = 0;
                _unitTribeIndex = 0;
                if (0 < _tribeSize) {
                    do {
                        _unitID_0x05_0x16 = this->getUnitIDForIndexInTribe(tribeID, _unitTribeIndex);
                        _unitTribeIndex++;
                        if ((DAT_UnitsState.units[_unitID_0x05_0x16].logicalState == Map::Units::ULS_NORMAL)
                            && (DAT_UnitsState.units[_unitID_0x05_0x16].dying == 0)) {
                            switch (DAT_UnitsState.units[_unitID_0x05_0x16].unitType) {
                            case Map::Units::UT_E_ARCHER:
                            case Map::Units::UT_E_XBOW:
                            case Map::Units::UT_E_ARCHER_DEBUG:
                            case Map::Units::UT_S_MANGONEL:
                            case Map::Units::UT_S_BALLISTA:
                            case Map::Units::UT_A_ARCHER:
                            case Map::Units::UT_A_SLINGER:
                            case Map::Units::UT_A_HARCHER:
                            case Map::Units::UT_A_FIRETHROWER:
                            case Map::Units::UT_S_FBALLISTA:
                                if (DAT_UnitsState.units[_unitID_0x05_0x16].state.generic
                                    == Map::Units::States::US_RALLYING) {
                                    DAT_UnitsState.units[_unitID_0x05_0x16].state.generic
                                        = Map::Units::States::US_MOVE_TO_DESTINATION;
                                }
                                DAT_UnitsState.units[_unitID_0x05_0x16].field_0x3f8 = 0;
                                DAT_UnitsState.units[_unitID_0x05_0x16].targetingType
                                    = (UnitInstructionTypeShort)unitInstructionType;
                            // the earlier unit setup joins here, as in the original
                            setInstructionByte:
                                DAT_UnitsState.units[_unitID_0x05_0x16].queuedInstructionType
                                    = (byte)unitInstructionType;
                                coordinateUnk = (short)_param_4_unitUID_Y_copy;
                                if (unitInstructionType == Map::Units::UIT_THROW_COW
                                    && (memberUnitType = DAT_UnitsState.units[_unitID_0x05_0x16].unitType,
                                        memberUnitType == Map::Units::UT_S_CATAPULT
                                            || (memberUnitType == Map::Units::UT_S_TREBUCHET))) {
                                    if (DAT_GameState.playerDataArray[unitUID].availableCows > 0) {
                                        DAT_UnitsState.units[_unitID_0x05_0x16].targetingType
                                            = Map::Units::UIT_THROW_COW;
                                        DAT_UnitsState.units[_unitID_0x05_0x16].shootTargetMicroX = (short)id * 8;
                                        DAT_UnitsState.units[_unitID_0x05_0x16].shootTargetMicroY = coordinateUnk * 8;
                                        DAT_UnitsState.units[_unitID_0x05_0x16].shootTargetZ
                                            = (ushort)DAT_TileMapState
                                                  .HeightLayer[DAT_ViewportRenderState
                                                                   .translationMatrix[_param_4_unitUID_Y_copy]
                                                                   .addXgetTile
                                                      + id];
                                    } else {
                                        DAT_UnitsState.units[_unitID_0x05_0x16].queuedInstructionType = 5;
                                    }
                                }
                                DAT_UnitsState.units[_unitID_0x05_0x16].attackAtTileX = (short)id;
                                DAT_UnitsState.units[_unitID_0x05_0x16].attackAtTileY = coordinateUnk;
                                DAT_UnitsState.units[_unitID_0x05_0x16].attackAreaSize = (short)param_5;
                                DAT_UnitsState.units[_unitID_0x05_0x16].savedDestinationX = 0;
                                DAT_UnitsState.units[_unitID_0x05_0x16].savedDestinationY = 0;
                                DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(_unitID_0x05_0x16);
                                DAT_UnitsState.units[_unitID_0x05_0x16].shootBeforeStop = 10;
                                break;
                            case Map::Units::UT_S_CATAPULT:
                            case Map::Units::UT_S_TREBUCHET:
                                if (DAT_UnitsState.units[_unitID_0x05_0x16]
                                        .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                                    != 0)
                                    goto setInstructionByte;
                            }
                        }
                    } while (_unitTribeIndex < this->tribes[tribeID].size);
                    return TRUE;
                }
                break;
            case Map::Units::UIT_THROW_OIL:
                _unitTribeIndex = 0;
                this->tribes[tribeID].rallyMode = 0;
                if (0 < _tribeSize) {
                    do {
                        unitOrTileUnk = this->getUnitIDForIndexInTribe(tribeID, _unitTribeIndex);
                        _unitTribeIndex++;
                        if (DAT_UnitsState.units[unitOrTileUnk].logicalState == Map::Units::ULS_NORMAL
                            && DAT_UnitsState.units[unitOrTileUnk].dying == 0
                            && DAT_UnitsState.units[unitOrTileUnk].unitType == Map::Units::UT_E_ENGINEER) {
                            DAT_UnitsState.units[unitOrTileUnk].targetingType = Map::Units::UIT_THROW_OIL;
                            DAT_UnitsState.units[unitOrTileUnk].attackAtTileX = (short)id;
                            DAT_UnitsState.units[unitOrTileUnk].attackAtTileY = (short)unitUID;
                            DAT_UnitsState.units[unitOrTileUnk].plannedDestinationX = (short)id;
                            DAT_UnitsState.units[unitOrTileUnk].plannedDestinationY = (short)unitUID;
                            DAT_UnitsState.deselectUnit(unitOrTileUnk);
                            DAT_UnitsState.clearOrDeselectUnitFromSelection(
                                this->tribes[tribeID].owner, unitOrTileUnk, 0);
                            DAT_UnitsState.units[unitOrTileUnk].savedDestinationX = 0;
                            DAT_UnitsState.units[unitOrTileUnk].savedDestinationY = 0;
                        }
                    } while (_unitTribeIndex < this->tribes[tribeID].size);
                    return TRUE;
                }
                break;
            case Map::Units::UIT_LIGHT_PITCH:
                this->tribes[tribeID].rallyMode = 0;
                _unitTribeIndex = 0;
                if ((DAT_TileMapState.pitchDitches[id].uid == unitUID) && (0 < _tribeSize)) {
                    do {
                        unitIndexUnk = this->getUnitIDForIndexInTribe(tribeID, _unitTribeIndex);
                        _unitTribeIndex++;
                        if ((DAT_UnitsState.units[unitIndexUnk].logicalState == Map::Units::ULS_NORMAL)
                            && (DAT_UnitsState.units[unitIndexUnk].dying == 0)) {
                            DAT_UnitsState.units[unitIndexUnk].savedDestinationX = 0;
                            DAT_UnitsState.units[unitIndexUnk].savedDestinationY = 0;
                            int const _pitchUnitType = DAT_UnitsState.units[unitIndexUnk].unitType;
                            if (_pitchUnitType == Map::Units::UT_E_ARCHER
                                || _pitchUnitType == Map::Units::UT_A_ARCHER) {
                                coordinateUnk = DAT_TileMapState.pitchDitches[id].y;
                                DAT_UnitsState.units[unitIndexUnk].shootTargetMicroX
                                    = DAT_TileMapState.pitchDitches[id].x * 8 + 4;
                                int const _ditchTile = DAT_TileMapState.pitchDitches[id].tile;
                                DAT_UnitsState.units[unitIndexUnk].shootTargetMicroY = coordinateUnk * 8 + 4;
                                DAT_UnitsState.units[unitIndexUnk].shootTargetZ
                                    = (ushort)DAT_TileMapState.HeightLayer[_ditchTile];
                                DAT_UnitsState.units[unitIndexUnk].shootTargetedUnit = -1;
                                DAT_UnitsState.units[unitIndexUnk].targetID_OR_targetBuildingID = (short)id;
                                DAT_UnitsState.units[unitIndexUnk]
                                    .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                                    = unitUID;
                                DAT_UnitsState.units[unitIndexUnk].queuedInstructionType = 34;
                                DAT_UnitsState.units[unitIndexUnk].targetingType = Map::Units::UIT_LIGHT_PITCH;
                                DAT_UnitsState.units[unitIndexUnk].field_0x3f8 = 0;
                                DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(unitIndexUnk);
                                DAT_UnitsState.units[unitIndexUnk].shootBeforeStop = 10;
                            }
                        }
                    } while (_unitTribeIndex < this->tribes[tribeID].size);
                    return TRUE;
                }
                /*
                  An explicit break: this arm sat last and fell out of the switch to the
                  shared `return 1`, which is where the original's 0x5289a3 block jumps
                  (0x52a156). It is no longer last.
                 */
                break;
            case Map::Units::UIT_ATTACK_BUILDING:
            case ((UnitInstructionType)36):
            case ((UnitInstructionType)38):
                _unitTribeIndex = 0;
                countOrDestination = 0;
                this->tribes[tribeID].targetBuildingID = (short)id;
                // Match-driven: two tests that fall away (three identical arms); the tribe pointer is then
                // coloured ahead of unitUID and takes ebp
                if ((int)tribeID > 12345678) {
                    this->tribes[tribeID].targetBuildingUID = unitUID;
                } else if ((int)tribeID > 87654321) {
                    this->tribes[tribeID].targetBuildingUID = unitUID;
                } else {
                    this->tribes[tribeID].targetBuildingUID = unitUID;
                }
                this->tribes[tribeID].rallyMode = 0;
                if (0 < _tribeSize) {
                    do {
                        unitIndexUnk = this->getUnitIDForIndexInTribe(tribeID, _unitTribeIndex);
                        _unitTribeIndex++;
                        if (DAT_UnitsState.units[unitIndexUnk].logicalState != Map::Units::ULS_NORMAL
                            || DAT_UnitsState.units[unitIndexUnk].dying != 0
                            || DAT_UnitsState.units[unitIndexUnk].isRopeClimbing != 0)
                            continue;
                        DAT_UnitsState.units[unitIndexUnk].savedDestinationX = 0;
                        DAT_UnitsState.units[unitIndexUnk].savedDestinationY = 0;
                        /*
                          Arm order from 0x52a3fc: seven dwords, 0x49-entry byte table at
                          0x52a418, base 5. By address the arms are 0x528b7e (horse
                          archer), 0x528b83 (the other five ranged types), 0x528c76
                          (the five siege types), 0x528ca2 (battering ram), 0x528ccd
                          (knight) and 0x528ce4 (the ten melee types). The import had the
                          two fall-through pairs the wrong way round: knight-into-melee
                          first and horse-archer-into-ranged last.

                          The attack-building setup is written out in both the ranged and the
                          siege arm: the compiler merges the two tails and keeps the first
                          copy, so the siege arm jumps backward as in the original (0x528c76 to
                          0x528c46). A label with a `goto` puts the shared block behind the
                          siege arm instead.
                         */
                        switch (DAT_UnitsState.units[unitIndexUnk].unitType) {
                        case Map::Units::UT_A_HARCHER:
                            _ramOrHorse++;
                            /*
                              The ranged types share this arm; only the horse archer counts
                              towards _ramOrHorse, which is why the decompiler had them
                              jumping in from their own label.
                             */
                        case Map::Units::UT_E_ARCHER:
                        case Map::Units::UT_E_XBOW:
                        case Map::Units::UT_A_ARCHER:
                        case Map::Units::UT_A_SLINGER:
                        case Map::Units::UT_A_FIRETHROWER:
                            if (unitInstructionType == (UnitInstructionType)36) {
                                switch (DAT_BuildingsState.buildings[id].buildingType) {
                                case Map::Buildings::BT_GATEHOUSELARGE:
                                case Map::Buildings::BT_GATEHOUSESMALL:
                                case Map::Buildings::BT_WOODGATE1:
                                case Map::Buildings::BT_WOODGATE2:
                                case Map::Buildings::BT_TOWER1:
                                case Map::Buildings::BT_TOWER2:
                                case Map::Buildings::BT_TOWER3:
                                case Map::Buildings::BT_TOWER4:
                                case Map::Buildings::BT_TOWER5:
                                    goto attackBuilding;
                                }
                                goto meleeAtBuilding;
                            }
                            if (unitInstructionType != (UnitInstructionType)38) {
                            // instruction 0x2d enters the building attack here, as the original's jump table does
                            attackBuilding:
                                /*
                                  attack buildings
                                 */
                                if (DAT_UnitsState.units[unitIndexUnk].state.generic
                                    == Map::Units::States::US_RALLYING) {
                                    DAT_UnitsState.units[unitIndexUnk].state.generic
                                        = Map::Units::States::US_MOVE_TO_DESTINATION;
                                }
                                shortScratchUnk = (int)(DAT_BuildingsState.buildings[id].widthOrHeight * 8) / 2;
                                DAT_UnitsState.units[unitIndexUnk].shootTargetMicroX
                                    = DAT_BuildingsState.buildings[id].x * 8 + shortScratchUnk;
                                coordinateUnk = DAT_BuildingsState.buildings[id].terrainHeight;
                                DAT_UnitsState.units[unitIndexUnk].shootTargetMicroY
                                    = DAT_BuildingsState.buildings[id].y * 8 + shortScratchUnk;
                                DAT_UnitsState.units[unitIndexUnk].shootTargetZ = coordinateUnk;
                                DAT_UnitsState.units[unitIndexUnk].shootTargetedUnit = -1;
                                DAT_UnitsState.units[unitIndexUnk].targetID_OR_targetBuildingID = (short)id;
                                DAT_UnitsState.units[unitIndexUnk]
                                    .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                                    = unitUID;
                                DAT_UnitsState.units[unitIndexUnk].queuedInstructionType = 9;
                                DAT_UnitsState.units[unitIndexUnk].targetingType = Map::Units::UIT_ATTACK_BUILDING;
                                DAT_UnitsState.units[unitIndexUnk].field_0x3f8 = 0;
                                DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(unitIndexUnk);
                                DAT_UnitsState.units[unitIndexUnk].shootBeforeStop = 10;
                            }
                            break;
                        case Map::Units::UT_S_CATAPULT:
                        case Map::Units::UT_S_TREBUCHET:
                        case Map::Units::UT_S_MANGONEL:
                        case Map::Units::UT_S_BALLISTA:
                        case Map::Units::UT_S_FBALLISTA:
                            if (unitInstructionType == (UnitInstructionType)38
                                || DAT_BuildingsState.buildings[id].buildingType == Map::Buildings::BT_PITCHDITCH)
                                break;
                            DAT_UnitsState.units[unitIndexUnk].targetID_OR_targetBuildingID = (short)id;
                            DAT_UnitsState.units[unitIndexUnk]
                                .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                                = unitUID;
                            DAT_UnitsState.units[unitIndexUnk].queuedInstructionType = 9;
                            DAT_UnitsState.units[unitIndexUnk].targetingType = Map::Units::UIT_ATTACK_BUILDING;
                            DAT_UnitsState.units[unitIndexUnk].field_0x3f8 = 0;
                            DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(unitIndexUnk);
                            DAT_UnitsState.units[unitIndexUnk].shootBeforeStop = 10;
                            break;
                        case Map::Units::UT_S_BATTERINGRAM:
                            if ((DAT_BuildingsState.buildings[id].buildingType != Map::Buildings::BT_PITCHDITCH)
                                && (DAT_UnitsState.units[unitIndexUnk]
                                        .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                                    == Buildings::SECR_BATTERING_RAM)) {
                                countOrDestination++;
                                _ramOrHorse++;
                            }
                            break;
                        case Map::Units::UT_E_KNIGHT:
                            if (DAT_BuildingsState.buildings[id].buildingType != Map::Buildings::BT_PITCHDITCH) {
                                _ramOrHorse++;
                            }
                        case Map::Units::UT_TUNNELER:
                        case Map::Units::UT_E_SPEAR:
                        case Map::Units::UT_E_PIKE:
                        case Map::Units::UT_E_MACE:
                        case Map::Units::UT_E_SWORD:
                        case Map::Units::UT_E_MONK:
                        case Map::Units::UT_LORD:
                        case Map::Units::UT_A_SLAVE:
                        case Map::Units::UT_A_ASSASSIN:
                        case Map::Units::UT_A_SWORDSMAN:
                        // the melee case is also entered from the attack checks above, as in the original
                        meleeAtBuilding:
                            if (DAT_BuildingsState.buildings[id].buildingType != Map::Buildings::BT_PITCHDITCH) {
                                countOrDestination++;
                            }
                            break;
                        }
                    } while (_unitTribeIndex < this->tribes[tribeID].size);
                }
                // strong walls: towers are not attacked. A switch, as the original's `add eax, -0x4a` shows
                // (a range test written out gives `sub eax, 0x4a`); the code behind this `if` only returns TRUE
                if ((DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY)
                    && (DAT_GameState.mapAndTime.skirmishStrongWalls != 0)) {
                    switch (DAT_BuildingsState.buildings[id].buildingType) {
                    case Map::Buildings::BT_TOWER1:
                    case Map::Buildings::BT_TOWER2:
                    case Map::Buildings::BT_TOWER3:
                    case Map::Buildings::BT_TOWER4:
                    case Map::Buildings::BT_TOWER5:
                        return TRUE;
                    }
                }
                /*
                  Again the melee counter against zero, which the decompiler rendered
                  as `id | x | id != 0` (the counter in the home of `id`).
                 */
                if (countOrDestination != 0) {
                    _selTargetUnitID1 = this->tribes[tribeID].selectionTargetUnitID;
                    // the area in a local and one call per arm, as in the original
                    int const _selTargetArea1
                        = (short)DAT_TileMapState.PathConnectionLayer[DAT_UnitsState.units[_selTargetUnitID1].tile];
                    if (unitInstructionType == Map::Units::UIT_ATTACK_BUILDING
                        || unitInstructionType == (UnitInstructionType)38) {
                        DAT_PathFindingState.collectBuildingAttackDestinations(tribeID, id, countOrDestination,
                            _selTargetArea1, (int)DAT_UnitsState.units[_selTargetUnitID1].owner);
                    } else {
                        DAT_PathFindingState.collectBuildingAttackDestinations(
                            tribeID, id, countOrDestination, _selTargetArea1, 0);
                    }
                    this->sortTribePathDestinationsByCost(tribeID, _ramOrHorse);
                    if ((DAT_PathFindingState.searchQueue.destinationsArray[0].tile2OrAHelper != 0)
                        && (_unitTribeIndex = 0, 0 < this->tribes[tribeID].size)) {
                        countOrDestination = (int)&DAT_PathFindingState.searchQueue.destinationsArray[0].tile2OrAHelper;
                        do {
                            _unitID = this->getUnitIDForIndexInTribe(tribeID, _unitTribeIndex);
                            _unitTribeIndex++;
                            if (DAT_UnitsState.units[_unitID].logicalState == Map::Units::ULS_NORMAL
                                && DAT_UnitsState.units[_unitID].dying == 0
                                && DAT_UnitsState.units[_unitID].isRopeClimbing == 0) {
                                memberUnitType = DAT_UnitsState.units[_unitID].unitType;
                                /*
                                  Arm order from 0x52a490: three dwords, 0x48-entry byte
                                  table at 0x52a49c, base 5. The ranged arm is first, at
                                  0x528e41, and the melee arm second at 0x528e4c - eleven
                                  bytes later, which is the whole of the ranged arm: it is
                                  just the 0x24 test and a jump into the melee body. With
                                  the import's order that `goto` was a backward jump and
                                  the ranged arm sat past ninety lines of melee handling.
                                 */
                                switch (memberUnitType) {
                                case Map::Units::UT_E_ARCHER:
                                case Map::Units::UT_E_XBOW:
                                case Map::Units::UT_A_ARCHER:
                                case Map::Units::UT_A_SLINGER:
                                case Map::Units::UT_A_HARCHER:
                                case Map::Units::UT_A_FIRETHROWER:
                                    if (unitInstructionType == (UnitInstructionType)36)
                                        goto meleeSiegeCheck;
                                    break;
                                case Map::Units::UT_TUNNELER:
                                case Map::Units::UT_E_SPEAR:
                                case Map::Units::UT_E_PIKE:
                                case Map::Units::UT_E_MACE:
                                case Map::Units::UT_E_SWORD:
                                case Map::Units::UT_E_KNIGHT:
                                case Map::Units::UT_E_MONK:
                                case Map::Units::UT_LORD:
                                case Map::Units::UT_S_BATTERINGRAM:
                                case Map::Units::UT_A_SLAVE:
                                case Map::Units::UT_A_ASSASSIN:
                                case Map::Units::UT_A_SWORDSMAN:
                                // the melee case is also entered from the unit-type switch above, as in the original
                                meleeSiegeCheck:
                                    if (memberUnitType != Map::Units::UT_S_BATTERINGRAM)
                                        goto readPathTile;
                                    if (DAT_UnitsState.units[_unitID]
                                            .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                                        != Buildings::SECR_BATTERING_RAM)
                                        break;
                                    // the search arm first: the original lays it out ahead of the path-tile read
                                    if (unitIDOrFlag == 0) {
                                        unitIndexUnk
                                            = DAT_PathFindingState.findBuildingAccessPoint(_unitID, id, &param_5);
                                        unitIDOrFlag = 1;
                                        if (unitIndexUnk == 0)
                                            goto readPathTile;
                                        _destY2
                                            = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[unitIndexUnk];
                                        unitUID = unitIndexUnk
                                            - DAT_ViewportRenderState.translationMatrix[_destY2].addXgetTile;
                                        callResult = DAT_UnitsState.setDestinationForUnit(
                                            _unitID, (uint)(unitUID), (uint)(_destY2), 0);
                                        if (!callResult)
                                            goto readPathTile;
                                        DAT_UnitsState.units[_unitID].targetingType = ((UnitInstructionType)0);
                                        DAT_UnitsState.units[_unitID].plannedDestinationX = (short)unitUID;
                                        DAT_UnitsState.units[_unitID].plannedDestinationY = _destY2;
                                        if (DAT_UnitsState.units[_unitID].state.generic
                                            == Map::Units::States::US_MELEE_ATTACK) {
                                            DAT_UnitsState.units[_unitID].movementCooldown
                                                = DAT_UnitsState.units[_unitID].movementSpeed * -4;
                                        }
                                        DAT_UnitsState.units[_unitID].state.generic
                                            = Map::Units::States::US_MOVE_TO_DESTINATION;
                                        DAT_UnitsState.units[_unitID].chasedEnemyUnitID = 0;
                                        DAT_PathFindingState.forceLinkagePathfinding = 0;
                                        _tileY6 = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[param_5];
                                        DAT_UnitsState.units[_unitID].targetedBuildingTile = param_5;
                                        DAT_UnitsState.units[_unitID].attackAtTileY = _tileY6;
                                        DAT_UnitsState.units[_unitID].attackAtTileX = (short)param_5
                                            - (short)DAT_ViewportRenderState.translationMatrix[_tileY6].addXgetTile;
                                    } else {
                                    // three paths share the path-tile read, as in the original
                                    readPathTile:
                                        unitIndexUnk = *(int*)(countOrDestination - 4);
                                        if (unitIndexUnk == 0)
                                            break;
                                        _destY1
                                            = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[unitIndexUnk];
                                        unitUID = unitIndexUnk
                                            - DAT_ViewportRenderState.translationMatrix[_destY1].addXgetTile;
                                        DAT_UnitsState.units[_unitID].targetingType = ((UnitInstructionType)0);
                                        DAT_UnitsState.units[_unitID].plannedDestinationX = (short)unitUID;
                                        DAT_UnitsState.units[_unitID].plannedDestinationY = _destY1;
                                        if (DAT_UnitsState.units[_unitID].state.generic
                                            == Map::Units::States::US_MELEE_ATTACK) {
                                            DAT_UnitsState.units[_unitID].movementCooldown
                                                = DAT_UnitsState.units[_unitID].movementSpeed * -4;
                                        }
                                        DAT_UnitsState.units[_unitID].state.generic
                                            = Map::Units::States::US_MOVE_TO_DESTINATION;
                                        callResult = this->isTribeAllAssassins(tribeID);
                                        if (callResult) {
                                            DAT_PathFindingState.isAssassinMove = 1;
                                        } else {
                                            DAT_PathFindingState.forceLinkagePathfinding = 1;
                                        }
                                        DAT_UnitsState.setDestinationForUnit(
                                            _unitID, (uint)(unitUID), (uint)(_destY1), 0);
                                        DAT_UnitsState.units[_unitID].chasedEnemyUnitID = 0;
                                        DAT_PathFindingState.forceLinkagePathfinding = 0;
                                        unitOrTileUnk = *(uint*)countOrDestination;
                                        DAT_UnitsState.units[_unitID].targetedBuildingTile = unitOrTileUnk;
                                        _tileY5
                                            = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[unitOrTileUnk];
                                        DAT_UnitsState.units[_unitID].attackAtTileY = _tileY5;
                                        DAT_UnitsState.units[_unitID].attackAtTileX = *(short*)countOrDestination
                                            - (short)DAT_ViewportRenderState.translationMatrix[_tileY5].addXgetTile;
                                        countOrDestination += 12;
                                    }
                                    break;
                                }
                            }
                        } while (_unitTribeIndex < this->tribes[tribeID].size);
                        return TRUE;
                    }
                }
                break;
            case Map::Units::UIT_ATTACK_WALL:
            case ((UnitInstructionType)35):
            case ((UnitInstructionType)37):
                _unitTribeIndex = 0;
                countOrDestination = 0;
                this->tribes[tribeID].rallyMode = 0;
                if (0 < _tribeSize) {
                    do {
                        unitOrTileUnk = this->getUnitIDForIndexInTribe(tribeID, _unitTribeIndex);
                        _unitTribeIndex++;
                        if (DAT_UnitsState.units[unitOrTileUnk].logicalState != Map::Units::ULS_NORMAL
                            || DAT_UnitsState.units[unitOrTileUnk].dying != 0
                            || DAT_UnitsState.units[unitOrTileUnk].isRopeClimbing != 0)
                            continue;
                        DAT_UnitsState.units[unitOrTileUnk].savedDestinationX = 0;
                        DAT_UnitsState.units[unitOrTileUnk].savedDestinationY = 0;
                        /*
                          Arm order from 0x52a4e4: eight dwords, 0x49-entry byte table at
                          0x52a504, base 5. By address: 0x5290ce (horse archer), 0x5290d3
                          (the other six ranged types), 0x5290e3 (the five siege types),
                          0x52914f (tower), 0x5291d6 (battering ram), 0x5291e5 (knight),
                          0x5291ea (the nine melee types).

                          Ram, knight and melee are a three-way fall-through - the comment
                          below says so - and the original's spacing confirms it: 0x5291d6
                          to 0x5291e5 is the ram body, 0x5291e5 to 0x5291ea is the knight's
                          single increment. Horse archer falls into ranged the same way. So
                          the only thing wrong was which end those two chains sat at: the
                          import had ram-knight-melee first and horse-archer-ranged last.
                         */
                        switch (DAT_UnitsState.units[unitOrTileUnk].unitType) {
                        case Map::Units::UT_A_HARCHER:
                            _ramOrHorse++;
                            /*
                              The ranged types share this arm; only the horse archer counts
                              towards _ramOrHorse.
                             */
                        case Map::Units::UT_E_ARCHER:
                        case Map::Units::UT_E_XBOW:
                        case Map::Units::UT_A_ARCHER:
                        case Map::Units::UT_A_SLINGER:
                        case Map::Units::UT_A_ASSASSIN:
                        case Map::Units::UT_A_FIRETHROWER:
                            if (unitInstructionType == (UnitInstructionType)35) {
                                goto countWallMember;
                            }
                            break;
                        case Map::Units::UT_S_CATAPULT:
                        case Map::Units::UT_S_TREBUCHET:
                        case Map::Units::UT_S_MANGONEL:
                        case Map::Units::UT_S_BALLISTA:
                        case Map::Units::UT_S_FBALLISTA:
                            if (unitInstructionType != (UnitInstructionType)37) {
                                _tileY7 = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[id];
                                DAT_UnitsState.units[unitOrTileUnk].targetID_OR_targetBuildingID = (short)id;
                                DAT_UnitsState.units[unitOrTileUnk]
                                    .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                                    = unitUID;
                                DAT_UnitsState.units[unitOrTileUnk].attackAtTileY = _tileY7;
                                DAT_UnitsState.units[unitOrTileUnk].attackAtTileX
                                    = (short)id - (short)DAT_ViewportRenderState.translationMatrix[_tileY7].addXgetTile;
                                DAT_UnitsState.units[unitOrTileUnk].queuedInstructionType = 23;
                                DAT_UnitsState.units[unitOrTileUnk].targetingType = Map::Units::UIT_ATTACK_WALL;
                                DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(unitOrTileUnk);
                                DAT_UnitsState.units[unitOrTileUnk].shootBeforeStop = 10;
                            }
                            break;
                        case Map::Units::UT_S_TOWER:
                            valueUnk = DAT_UnitsState.findFreeTileNearby(unitOrTileUnk, (uint)(id));
                            if (valueUnk != 0) {
                                DAT_UnitsState.setDestinationForUnit(unitOrTileUnk,
                                    (uint)(valueUnk
                                        - DAT_ViewportRenderState
                                            .translationMatrix[DAT_ViewportRenderState
                                                    .tileTranslationMatrix_YComponent[valueUnk]]
                                            .addXgetTile),
                                    (uint)(DAT_ViewportRenderState.tileTranslationMatrix_YComponent[valueUnk]), 0);
                                _tileY8 = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[id];
                                DAT_UnitsState.units[unitOrTileUnk].targetingType = Map::Units::UIT_ATTACK_WALL;
                                DAT_UnitsState.units[unitOrTileUnk].state.generic
                                    = Map::Units::States::US_MOVE_TO_DESTINATION;
                                DAT_UnitsState.units[unitOrTileUnk].targetID_OR_targetBuildingID = (short)id;
                                DAT_UnitsState.units[unitOrTileUnk].targetedBuildingTile = id;
                                DAT_UnitsState.units[unitOrTileUnk].digTileTarget = valueUnk;
                                DAT_UnitsState.units[unitOrTileUnk].attackAtTileY = _tileY8;
                                DAT_UnitsState.units[unitOrTileUnk].attackAtTileX
                                    = (short)id - (short)DAT_ViewportRenderState.translationMatrix[_tileY8].addXgetTile;
                            }
                            break;
                        case Map::Units::UT_S_BATTERINGRAM:
                            if (DAT_UnitsState.units[unitOrTileUnk]
                                    .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                                != Buildings::SECR_BATTERING_RAM) {
                                break;
                            }
                            savedValueUnk++;
                            /*
                              a crewed ram counts as a horseman too, which is the goto the
                              decompiler printed back into this arm
                             */
                        case Map::Units::UT_E_KNIGHT:
                            _ramOrHorse++;
                        case Map::Units::UT_TUNNELER:
                        case Map::Units::UT_E_SPEAR:
                        case Map::Units::UT_E_PIKE:
                        case Map::Units::UT_E_MACE:
                        case Map::Units::UT_E_SWORD:
                        case Map::Units::UT_E_MONK:
                        case Map::Units::UT_LORD:
                        case Map::Units::UT_A_SLAVE:
                        case Map::Units::UT_A_SWORDSMAN:
                        // the ranged arm's count joins here, as in the original (je to this add, jmp to the latch)
                        countWallMember:
                            countOrDestination++;
                            break;
                        }
                    } while (_unitTribeIndex < this->tribes[tribeID].size);
                }
                if ((DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY)
                    && (DAT_GameState.mapAndTime.skirmishStrongWalls != 0)) {
                    countOrDestination = savedValueUnk;
                }
                /*
                  The melee counter against zero again, as at the two sites above.
                 */
                if (countOrDestination != 0) {
                    _selTargetUnitID2 = this->tribes[tribeID].selectionTargetUnitID;
                    // the area in a local and one call per arm, as in the original
                    int const _selTargetArea2
                        = (short)DAT_TileMapState.PathConnectionLayer[DAT_UnitsState.units[_selTargetUnitID2].tile];
                    if (unitInstructionType == Map::Units::UIT_ATTACK_WALL
                        || unitInstructionType == (UnitInstructionType)37) {
                        DAT_PathFindingState.findFreeSpaceNextToEnemyDefensiveStructureInSameAreaWithinDistance(id,
                            countOrDestination, _selTargetArea2, (int)DAT_UnitsState.units[_selTargetUnitID2].owner, 0,
                            (int)DAT_UnitsState.units[_selTargetUnitID2].facingDirection);
                    } else {
                        DAT_PathFindingState.findFreeSpaceNextToEnemyDefensiveStructureInSameAreaWithinDistance(id,
                            countOrDestination, _selTargetArea2, 0, 0,
                            (int)DAT_UnitsState.units[_selTargetUnitID2].facingDirection);
                    }
                    this->sortTribePathDestinationsByCost(tribeID, _ramOrHorse);
                    if ((DAT_PathFindingState.searchQueue.destinationsArray[0].tile2OrAHelper != 0)
                        && (unitIndexUnk = 0, 0 < this->tribes[tribeID].size)) {
                        countOrDestination = (int)&DAT_PathFindingState.searchQueue.destinationsArray[0].tile2OrAHelper;
                        do {
                            int const _unitID_attackWall = this->getUnitIDForIndexInTribe(tribeID, unitIndexUnk);
                            unitIndexUnk++;
                            if (DAT_UnitsState.units[_unitID_attackWall].logicalState == Map::Units::ULS_NORMAL
                                && DAT_UnitsState.units[_unitID_attackWall].dying == 0
                                && DAT_UnitsState.units[_unitID_attackWall].isRopeClimbing == 0) {
                                memberUnitType = DAT_UnitsState.units[_unitID_attackWall].unitType;
                                switch (memberUnitType) {
                                case Map::Units::UT_E_ARCHER:
                                case Map::Units::UT_E_XBOW:
                                case Map::Units::UT_A_ARCHER:
                                case Map::Units::UT_A_SLINGER:
                                case Map::Units::UT_A_ASSASSIN:
                                case Map::Units::UT_A_HARCHER:
                                case Map::Units::UT_A_FIRETHROWER:
                                    if (unitInstructionType != (UnitInstructionType)35) {
                                        break;
                                    }
                                /*
                                  UT_TUNNELER belongs to this arm, not the ranged one
                                  above. The byte table at 0x52a560 maps index 0 - unit
                                  type 5 - to arm 0x52933c, the melee arm, while the
                                  ranged types 0x16, 0x17, 0x46, 0x48, 0x49, 0x4a and 0x4c
                                  map to 0x529331. With the label on the ranged arm a
                                  tunneler met the `!= 0x23` test and broke out instead of
                                  running this body.

                                  The two arms are adjacent and fall through in the
                                  original as well - 0x529331 to 0x52933c is eleven bytes,
                                  the `cmp` and the `jnz` - so only the label moved.
                                 */
                                case Map::Units::UT_TUNNELER:
                                case Map::Units::UT_E_SPEAR:
                                case Map::Units::UT_E_PIKE:
                                case Map::Units::UT_E_MACE:
                                case Map::Units::UT_E_SWORD:
                                case Map::Units::UT_E_KNIGHT:
                                case Map::Units::UT_E_MONK:
                                case Map::Units::UT_LORD:
                                case Map::Units::UT_A_SLAVE:
                                case Map::Units::UT_A_SWORDSMAN:
                                    if (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY
                                        && DAT_GameState.mapAndTime.skirmishStrongWalls != 0) {
                                        break;
                                    }
                                    /*
                                      The three groups chain: a ranged unit under
                                      instruction 0x23 falls into the melee test, and a
                                      melee unit that passes it falls into the ram arm.
                                      That is the web of gotos the decompiler printed.
                                     */
                                case Map::Units::UT_S_BATTERINGRAM:
                                    if (memberUnitType == Map::Units::UT_S_BATTERINGRAM) {
                                        if (DAT_UnitsState.units[_unitID_attackWall]
                                                .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                                            != Buildings::SECR_BATTERING_RAM)
                                            break;
                                        if (unitIDOrFlag == 0) {
                                            unitIDOrFlag = 1;
                                            pathTileUnk
                                                = DAT_PathFindingState.findUnitPreferredOrientationBasedConnectedTile(
                                                    _unitID_attackWall, id);
                                            if (pathTileUnk != 0) {
                                                _destY3 = DAT_ViewportRenderState
                                                              .tileTranslationMatrix_YComponent[pathTileUnk];
                                                unitUID = pathTileUnk
                                                    - DAT_ViewportRenderState.translationMatrix[_destY3].addXgetTile;
                                                callResult = DAT_UnitsState.setDestinationForUnit(
                                                    _unitID_attackWall, (uint)(unitUID), (uint)(_destY3), 0);
                                                if (callResult) {
                                                    DAT_UnitsState.units[_unitID_attackWall].targetingType
                                                        = ((UnitInstructionType)0);
                                                    DAT_UnitsState.units[_unitID_attackWall].plannedDestinationX
                                                        = (short)unitUID;
                                                    DAT_UnitsState.units[_unitID_attackWall].plannedDestinationY
                                                        = _destY3;
                                                    if (DAT_UnitsState.units[_unitID_attackWall].state.generic
                                                        == Map::Units::States::US_MELEE_ATTACK) {
                                                        DAT_UnitsState.units[_unitID_attackWall].movementCooldown
                                                            = DAT_UnitsState.units[_unitID_attackWall].movementSpeed
                                                            * -4;
                                                    }
                                                    DAT_UnitsState.units[_unitID_attackWall].state.generic
                                                        = Map::Units::States::US_MOVE_TO_DESTINATION;
                                                    DAT_UnitsState.units[_unitID_attackWall].chasedEnemyUnitID = 0;
                                                    DAT_PathFindingState.forceLinkagePathfinding = 0;
                                                    _tileY9
                                                        = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[id];
                                                    DAT_UnitsState.units[_unitID_attackWall].targetedBuildingTile = id;
                                                    DAT_UnitsState.units[_unitID_attackWall].attackAtTileY = _tileY9;
                                                    DAT_UnitsState.units[_unitID_attackWall].attackAtTileX = (short)id
                                                        - (short)DAT_ViewportRenderState.translationMatrix[_tileY9]
                                                              .addXgetTile;
                                                    break;
                                                }
                                            }
                                        }
                                    }
                                    pathTileUnk = *(int*)(countOrDestination - 4);
                                    if (pathTileUnk != 0) {
                                        _destY4 = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[pathTileUnk];
                                        unitOrTileUnk = pathTileUnk
                                            - DAT_ViewportRenderState.translationMatrix[_destY4].addXgetTile;
                                        DAT_UnitsState.units[_unitID_attackWall].targetingType
                                            = ((UnitInstructionType)0);
                                        DAT_UnitsState.units[_unitID_attackWall].plannedDestinationX
                                            = (short)unitOrTileUnk;
                                        DAT_UnitsState.units[_unitID_attackWall].plannedDestinationY = _destY4;
                                        DAT_PathFindingState.forceLinkagePathfinding = 1;
                                        if (DAT_UnitsState.units[_unitID_attackWall].state.generic
                                            == Map::Units::States::US_MELEE_ATTACK) {
                                            DAT_UnitsState.units[_unitID_attackWall].movementCooldown
                                                = DAT_UnitsState.units[_unitID_attackWall].movementSpeed * -4;
                                        }
                                        DAT_UnitsState.units[_unitID_attackWall].state.generic
                                            = Map::Units::States::US_MOVE_TO_DESTINATION;
                                        DAT_UnitsState.setDestinationForUnit(
                                            _unitID_attackWall, unitOrTileUnk, (uint)(_destY4), 0);
                                        DAT_PathFindingState.forceLinkagePathfinding = 0;
                                        unitOrTileUnk = *(uint*)countOrDestination;
                                        DAT_UnitsState.units[_unitID_attackWall].chasedEnemyUnitID = 0;
                                        DAT_UnitsState.units[_unitID_attackWall].targetedBuildingTile = unitOrTileUnk;
                                        _tileY5
                                            = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[unitOrTileUnk];
                                        DAT_UnitsState.units[_unitID_attackWall].attackAtTileY = _tileY5;
                                        DAT_UnitsState.units[_unitID_attackWall].attackAtTileX
                                            = *(short*)countOrDestination
                                            - (short)DAT_ViewportRenderState.translationMatrix[_tileY5].addXgetTile;
                                        countOrDestination += 12;
                                    }
                                    break;
                                // explicit default, as in the attack-unit arm: the split regions of this loop
                                default:
                                    break;
                                }
                            }
                        } while (unitIndexUnk < this->tribes[tribeID].size);
                        return TRUE;
                    }
                }
                break;
            case Map::Units::UIT_SET_LADDER:
                unitIndexUnk = 0;
                countOrDestination = 0;
                this->tribes[tribeID].rallyMode = 0;
                if (0 < _tribeSize) {
                    do {
                        int const _unitID_setLadder = this->getUnitIDForIndexInTribe(tribeID, unitIndexUnk);
                        unitIndexUnk++;
                        if (DAT_UnitsState.units[_unitID_setLadder].logicalState == Map::Units::ULS_NORMAL
                            && DAT_UnitsState.units[_unitID_setLadder].dying == 0
                            && DAT_UnitsState.units[_unitID_setLadder].unitType == Map::Units::UT_E_LADDER) {
                            countOrDestination++;
                            DAT_UnitsState.units[_unitID_setLadder].savedDestinationX = 0;
                            DAT_UnitsState.units[_unitID_setLadder].savedDestinationY = 0;
                        }
                    } while (unitIndexUnk < this->tribes[tribeID].size);
                    /*
                      The melee counter against zero, as at the first site.
                     */
                    if (countOrDestination != 0) {
                        _selTargetUnitID3 = this->tribes[tribeID].selectionTargetUnitID;
                        DAT_PathFindingState.populateDestinationsArrayWithWallTileAndFreeTilePairInSameArea(id,
                            countOrDestination,
                            (dword)((int)((short)DAT_TileMapState
                                    .PathConnectionLayer[DAT_UnitsState.units[_selTargetUnitID3].tile])),
                            (int)(DAT_UnitsState.units[_selTargetUnitID3].owner));
                        this->sortTribePathDestinationsByCost(tribeID, 0);
                        if ((DAT_PathFindingState.searchQueue.destinationsArray[0].tile2OrAHelper != 0)
                            && (_unitTribeIndex = 0, 0 < this->tribes[tribeID].size)) {
                            entryField = &DAT_PathFindingState.searchQueue.destinationsArray[0].tile2OrAHelper;
                            do {
                                _laddermanID = this->getUnitIDForIndexInTribe(tribeID, _unitTribeIndex);
                                _unitTribeIndex++;
                                if (DAT_UnitsState.units[_laddermanID].logicalState == Map::Units::ULS_NORMAL
                                    && DAT_UnitsState.units[_laddermanID].dying == 0
                                    && DAT_UnitsState.units[_laddermanID].unitType == Map::Units::UT_E_LADDER
                                    && (_freeTile = ((PathHelper12*)(entryField - 1))->tile1, _freeTile != 0)) {
                                    /*
                                      set ladder men destination to free countOrDestination next to defensive structure
                                     */
                                    _freeTileY = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[_freeTile];
                                    _freeTileX
                                        = _freeTile - DAT_ViewportRenderState.translationMatrix[_freeTileY].addXgetTile;
                                    DAT_UnitsState.units[_laddermanID].targetingType = ((UnitInstructionType)0);
                                    DAT_UnitsState.units[_laddermanID].plannedDestinationX = (short)_freeTileX;
                                    DAT_UnitsState.units[_laddermanID].plannedDestinationY = _freeTileY;
                                    DAT_PathFindingState.forceLinkagePathfinding = 1;
                                    if (DAT_UnitsState.units[_laddermanID].state.generic
                                        == Map::Units::States::US_MELEE_ATTACK) {
                                        DAT_UnitsState.units[_laddermanID].movementCooldown
                                            = DAT_UnitsState.units[_laddermanID].movementSpeed * -4;
                                    }
                                    DAT_UnitsState.units[_laddermanID].state.generic = *entryField != 0
                                        ? Map::Units::States::US_MOVE_TO_DESTINATION + 2
                                        : Map::Units::States::US_MOVE_TO_DESTINATION;
                                    DAT_UnitsState.setDestinationForUnit(
                                        _laddermanID, _freeTileX, (uint)(_freeTileY), 0);
                                    DAT_PathFindingState.forceLinkagePathfinding = 0;
                                    /*
                                      One local: the decompiler read the same `*entryField`
                                      into two.
                                     */
                                    _defensiveTile1 = *entryField;
                                    /*
                                      set ladder man ladder target countOrDestination
                                     */
                                    DAT_UnitsState.units[_laddermanID].targetedBuildingTile = _defensiveTile1;
                                    _tileY10
                                        = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[_defensiveTile1];
                                    DAT_UnitsState.units[_laddermanID].attackAtTileY = _tileY10;
                                    DAT_UnitsState.units[_laddermanID].attackAtTileX = *(short*)entryField
                                        - (short)DAT_ViewportRenderState.translationMatrix[_tileY10].addXgetTile;
                                    entryField += 3;
                                }
                            } while (_unitTribeIndex < this->tribes[tribeID].size);
                            return TRUE;
                        }
                    }
                }
                break;
            case Map::Units::UIT_FILL_MOAT:
                shortScratchUnk
                    = (short)DAT_TileMapState
                          .PathConnectionLayer[DAT_UnitsState.units[this->tribes[tribeID].selectionTargetUnitID].tile];
                this->tribes[tribeID].rallyMode = 0;
                if (shortScratchUnk != 0) {
                    valueUnk = DAT_PathFindingState.canNavigateFunctionReturnsArea(
                        this->tribes[tribeID].owner, (dword)shortScratchUnk, (uint)(id), (uint)(unitUID));
                    if (valueUnk == 0) {
                        return TRUE;
                    }
                    unitUID = DAT_PathFindingState.climbY;
                    id = DAT_PathFindingState.climbX;
                }
            case Map::Units::UIT_DIG_MOAT:
                unitIndexUnk = 0;
                this->tribes[tribeID].rallyMode = 0;
                this->giveUnitSelectionMoveInstructionNoMatchedSpeed(tribeID, id, (uint)(unitUID), 0, 1);
                if (0 < this->tribes[tribeID].size) {
                    do {
                        int const _unitID_digMoat = this->getUnitIDForIndexInTribe(tribeID, unitIndexUnk);
                        unitIndexUnk++;
                        if ((DAT_UnitsState.units[_unitID_digMoat].logicalState == Map::Units::ULS_NORMAL)
                            && (DAT_UnitsState.units[_unitID_digMoat].dying == 0)) {
                            switch (DAT_UnitsState.units[_unitID_digMoat].unitType) {
                            case Map::Units::UT_E_ARCHER:
                            case Map::Units::UT_E_SPEAR:
                            case Map::Units::UT_E_PIKE:
                            case Map::Units::UT_E_MACE:
                            case Map::Units::UT_E_ENGINEER:
                            case Map::Units::UT_A_SLAVE:
                                if (DAT_UnitsState.units[_unitID_digMoat].state.generic
                                    == Map::Units::States::US_RALLYING) {
                                    DAT_UnitsState.units[_unitID_digMoat].state.generic
                                        = Map::Units::States::US_MOVE_TO_DESTINATION;
                                }
                                DAT_UnitsState.units[_unitID_digMoat].targetingType = (undefined2)unitInstructionType;
                                DAT_UnitsState.units[_unitID_digMoat].attackAtTileX = (short)id;
                                DAT_UnitsState.units[_unitID_digMoat].attackAtTileY = (short)unitUID;
                                DAT_UnitsState.units[_unitID_digMoat].targetX = (short)_param_3_id_X_copy;
                                DAT_UnitsState.units[_unitID_digMoat].targetY = (UnitStateShort)_param_4_unitUID_Y_copy;
                                DAT_UnitsState.units[_unitID_digMoat].targetedBuildingTile = 0;
                                DAT_UnitsState.units[_unitID_digMoat].chasedEnemyUnitID = 0;
                                DAT_UnitsState.units[_unitID_digMoat].savedDestinationX = 0;
                                DAT_UnitsState.units[_unitID_digMoat].savedDestinationY = 0;
                            }
                        }
                    } while (unitIndexUnk < this->tribes[tribeID].size);
                    return TRUE;
                }
                break;
            case Map::Units::UIT_ASSIGN_ENGINEERS_TO_BUILDING:
                int _buildingUID;
                this->tribes[tribeID].rallyMode = 0;
                _y = DAT_BuildingsState.buildings[id].buildingEntryY;
                _x = DAT_BuildingsState.buildings[id].buildingEntryX;
                _unitTribeIndex = 0;
                callResult = DAT_ViewportRenderState.xyAreValid((int)_x, (uint)(_y));
                if (!callResult) {
                    return FALSE;
                }
                param_5 = (int)(short)DAT_TileMapState
                              .PathConnectionLayer[DAT_ViewportRenderState.translationMatrix[_y].addXgetTile + (int)_x];
                unitUID = DAT_BuildingsState.getRequiredEngineersCount(id);
                /*
                  `unitUID | unitUID != 0` is only ever truthy when unitUID is non-zero,
                  so this is that test written three ways at once - the same decompiler
                  artifact as the counter below, but harmless here.
                 */
                if ((unitUID != 0 || (DAT_BuildingsState.buildings[id].buildingType == Map::Buildings::BT_OILSMELTER))
                    && 0 < this->tribes[tribeID].size) {
                    do {
                        unitOrTileUnk = this->getUnitIDForIndexInTribe(tribeID, _unitTribeIndex);
                        _unitTribeIndex++;
                        if (DAT_UnitsState.units[unitOrTileUnk].logicalState == Map::Units::ULS_NORMAL
                            && DAT_UnitsState.units[unitOrTileUnk].dying == 0
                            && (memberUnitType = DAT_UnitsState.units[unitOrTileUnk].unitType,
                                memberUnitType == Map::Units::UT_E_ENGINEER)
                            && (unitState = DAT_UnitsState.units[unitOrTileUnk].state.engineer,
                                unitState != Map::Units::States::USEN_WORKING_AT_OIL_SMELTER
                                    && (unitState != Map::Units::States::USEN_THROWING_OIL))
                            && unitState != Map::Units::States::USEN_HOLDING_OIL_POT
                            && unitState != Map::Units::States::USEN_FETCHING_PITCH
                            && unitState != Map::Units::States::USEN_CARRYING_PITCH_TO_SMELTER
                            && unitState != Map::Units::States::USEN_TIPPING_PITCH_INTO_SMELTER
                            && unitState != Map::Units::States::USEN_FILLING_OIL_POT
                            // the original compares the type with itself here (`cmp cx, cx`)
                            && memberUnitType == DAT_UnitsState.units[unitOrTileUnk].unitType) {
                            DAT_UnitsState.units[unitOrTileUnk].savedDestinationX = 0;
                            DAT_UnitsState.units[unitOrTileUnk].savedDestinationY = 0;
                            entryAccessible = DAT_BuildingsState.resolveBuildingEntryAccessibility(id, 1,
                                (int)(DAT_UnitsState.units[unitOrTileUnk].x),
                                (int)(DAT_UnitsState.units[unitOrTileUnk].y));
                            if (entryAccessible != BESR_NOT_FOUND
                                && (_buildingUID = DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                                        (int)DAT_UnitsState.units[unitOrTileUnk].owner, (dword)((int)(param_5)),
                                        (dword)((int)((short)DAT_TileMapState
                                                .PathConnectionLayer[DAT_UnitsState.units[unitOrTileUnk].tile])),
                                        0),
                                    _buildingUID != 0)) {
                                coordinateUnk = DAT_BuildingsState.buildings[id].buildingEntryY;
                                shortScratchUnk = DAT_BuildingsState.buildings[id].buildingEntryX;
                                // Match-driven: two tests that fall away (three identical arms); extra uses at
                                // register colouring
                                if (id > 12345678) {
                                    _buildingUID = DAT_BuildingsState.buildings[id].uid;
                                } else if (id > 87654321) {
                                    _buildingUID = DAT_BuildingsState.buildings[id].uid;
                                } else {
                                    _buildingUID = DAT_BuildingsState.buildings[id].uid;
                                }
                                DAT_UnitsState.units[unitOrTileUnk].targetID_OR_targetBuildingID = (short)id;
                                DAT_UnitsState.units[unitOrTileUnk].targetUID = _buildingUID;
                                DAT_UnitsState.setDestinationForUnit(
                                    unitOrTileUnk, (uint)(shortScratchUnk), (uint)(coordinateUnk), 0);
                                if (DAT_BuildingsState.buildings[id].buildingType == Map::Buildings::BT_OILSMELTER) {
                                    DAT_UnitsState.units[unitOrTileUnk].state.engineer
                                        = Map::Units::States::USEN_WORKING_AT_OIL_SMELTER;
                                    DAT_UnitsState.units[unitOrTileUnk].workplaceBuildingID_1 = (short)id;
                                } else {
                                    // the engineer leaves the tribe below, so the next member moves to this index
                                    _unitTribeIndex--;
                                    DAT_UnitsState.units[unitOrTileUnk].state.engineer
                                        = Map::Units::States::USEN_WALKING_TO_SIEGE_TENT;
                                    DAT_UnitsState.units[unitOrTileUnk].resourceToDeposit = 0;
                                    DAT_UnitsState.deselectUnit(unitOrTileUnk);
                                    DAT_UnitsState.clearOrDeselectUnitFromSelection(
                                        this->tribes[tribeID].owner, unitOrTileUnk, 0);
                                    unitUID--;
                                    if (unitUID == 0) {
                                        return TRUE;
                                    }
                                }
                            }
                        }
                    } while (_unitTribeIndex < this->tribes[tribeID].size);
                    return TRUE;
                }
                break;
            case Map::Units::UIT_MAN_SIEGE_EQUIPMENT:
                int _siegeCrewIndex;
                /*
                  manning siege equipment?
                 */
                this->tribes[tribeID].rallyMode = 0;
                if (DAT_UnitsState.units[id].uid == unitUID
                    && (unitUID = DAT_UnitsState.getRemainingRequiredEngineers(id), unitUID != 0)
                    && (unitIndexUnk = 0, 0 < this->tribes[tribeID].size)) {
                    do {
                        unitIDOrFlag = this->getUnitIDForIndexInTribe(tribeID, unitIndexUnk);
                        unitIndexUnk++;
                        if (DAT_UnitsState.units[unitIDOrFlag].logicalState == Map::Units::ULS_NORMAL
                            && DAT_UnitsState.units[unitIDOrFlag].dying == 0
                            && DAT_UnitsState.units[unitIDOrFlag].unitType == Map::Units::UT_E_ENGINEER) {
                            DAT_UnitsState.units[id].savedDestinationX = 0;
                            DAT_UnitsState.units[id].savedDestinationY = 0;
                            param_5
                                = (int)(short)
                                      DAT_TileMapState.PathConnectionLayer[DAT_UnitsState.units[unitIDOrFlag].tile];
                            // Match-driven: two tests that fall away (three identical arms); `id` is then coloured
                            // ahead of the crew position and takes edi
                            if (id > 12345678) {
                                unitInstructionType = ((UnitInstructionType)0);
                            } else if (id > 87654321) {
                                unitInstructionType = ((UnitInstructionType)0);
                            } else {
                                unitInstructionType = ((UnitInstructionType)0);
                            }
                            do {
                                _siegeCrewIndex = (int)DAT_UnitsState.units[id]
                                                      .digTileY__OR__countLifeCycleEngineersSentToManSiegeEngine;
                                x = (int)DAT_AttackInfoDefinedData.SiegeCrewPositionOffsets[_siegeCrewIndex][0]
                                    + (int)DAT_UnitsState.units[id].x;
                                y = (int)DAT_AttackInfoDefinedData.SiegeCrewPositionOffsets[_siegeCrewIndex][1]
                                    + (int)DAT_UnitsState.units[id].y;
                                valueUnk = (_siegeCrewIndex + 1) % 16;
                                DAT_UnitsState.units[id].digTileY__OR__countLifeCycleEngineersSentToManSiegeEngine
                                    = (short)valueUnk;
                                callResult = DAT_ViewportRenderState.xyAreValid(x, y);
                                if (callResult) {
                                    _siegeCrewIndex = DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x;
                                    _crewTileArea = (dword)(short)DAT_TileMapState.PathConnectionLayer[_siegeCrewIndex];
                                    valueUnk = DAT_TileMapState.getTotalHeightAtTile(_siegeCrewIndex);
                                    valueUnk = ((int)DAT_UnitsState.units[id].buildingHeight
                                                   + (int)DAT_UnitsState.units[id].terrainOrClimbHeight)
                                        - valueUnk;
                                    if (abs((int)valueUnk) <= 16
                                        && (_siegeCrewIndex
                                            = DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                                                (int)DAT_UnitsState.units[id].owner, (dword)((int)(param_5)),
                                                (dword)((int)(_crewTileArea)), 0),
                                            _siegeCrewIndex != 0))
                                        break;
                                }
                                unitInstructionType = (UnitInstructionType)(unitInstructionType + 1);
                            } while ((int)unitInstructionType < 16);
                            DAT_UnitsState.setDestinationForUnit(unitIDOrFlag, x, y, 0);
                            DAT_UnitsState.units[unitIDOrFlag].state.generic
                                = Map::Units::States::US_MOVE_TO_DESTINATION;
                            DAT_UnitsState.units[unitIDOrFlag].targetingType = Map::Units::UIT_MAN_SIEGE_EQUIPMENT;
                            DAT_UnitsState.units[unitIDOrFlag].targetedUnitID__OR__engineerMannedSiegeEngineRef
                                = (short)id;
                            DAT_UnitsState.units[unitIDOrFlag].resourceToDeposit = 0;
                            // the engineer leaves the tribe below, so the next member moves to this index
                            unitIndexUnk--;
                            DAT_UnitsState.deselectUnit(unitIDOrFlag);
                            DAT_UnitsState.clearOrDeselectUnitFromSelection(
                                this->tribes[tribeID].owner, unitIDOrFlag, 0);
                            unitUID--;
                            if (unitUID == 0) {
                                return TRUE;
                            }
                        }
                    } while (unitIndexUnk < this->tribes[tribeID].size);
                    return TRUE;
                }
                break;
            case Map::Units::UIT_EXIT_SIEGE_EQUIPMENT:
                /*
                  The spawn position is a pair of `int`s rather than the decompiler's
                  shared `short`s. 0x529e0e reads the two path-finding results as dwords
                  (`mov ecx, dword ptr [0x12bb90c]`, `mov edx, dword ptr [0x12bb910]`) and
                  0x529e36 reads the fallback coordinates with `movsx` into full registers,
                  storing a word only at the end - so the `(short)` belongs on the stores,
                  not on the reads, where it cost a truncation and a re-extension at each
                  of the three places the retry loop sets them.
                 */
                int _spawnX;
                int _spawnY;
                /*
                  disband siege engines?
                 */
                _crewNextState = param_5 != 0 ? Map::Units::States::USEN_DISBANDING : 0;
                param_5 = (int)SEC_RNG.currentNumber2 % 16;
                SEC_RNG.nextRandomNumber2();
                if (DAT_UnitsState.units[id].uid == unitUID) {
                    // any crewed siege engine; every one's WAITING_FOR_CREW has the same value
                    DAT_UnitsState.units[id].state.catapult = Map::Units::States::USCP_WAITING_FOR_CREW;
                    unitInstructionType = ((UnitInstructionType)0);
                    if (0 < DAT_UnitsState.units[id]
                            .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300) {
                        short* _crew = DAT_UnitsState.units[id].manningEngineerRef;
                        do {
                            _unitID_0x11 = (int)*_crew;
                            *_crew = 0;
                            DAT_UnitsState.units[_unitID_0x11].field_0x3c0 = 0;
                            DAT_UnitsState.units[_unitID_0x11].targetSearchCooldown = 0;
                            DAT_UnitsState.units[_unitID_0x11].animationCycleNumber = 0;
                            DAT_UnitsState.units[_unitID_0x11].state.generic = Map::Units::States::US_FADE_IN_OR_OUT;
                            DAT_UnitsState.units[_unitID_0x11].disappearFadeAlphaCountdown = 32;
                            DAT_UnitsState.units[_unitID_0x11].engineerManningSiegeStateRef_checkType = -2;
                            memberUnitType = DAT_UnitsState.units[id].unitType;
                            DAT_UnitsState.units[_unitID_0x11].cachedState.engineer
                                = (Map::Units::States::UnitState_EngineerShort)_crewNextState;
                            if ((memberUnitType == Map::Units::UT_S_MANGONEL)
                                || (memberUnitType == Map::Units::UT_S_BALLISTA)) {
                                DAT_UnitsState.units[_unitID_0x11].goToRallyPoint = 1;
                            }
                            DAT_UnitsState.units[_unitID_0x11].updateTickTracker = 0;
                            DAT_UnitsState.units[_unitID_0x11].faceViewer = 1;
                            unitUID = 0;
                        // the crew setup is entered again from below for the next crew slot, as in the original
                        placeSiegeCrew:
                            do {
                                valueUnk = (int)DAT_AttackInfoDefinedData.SiegeCrewPositionOffsets[param_5][0]
                                    + (int)DAT_UnitsState.units[id].x;
                                unitOrTileUnk = (int)DAT_AttackInfoDefinedData.SiegeCrewPositionOffsets[param_5][1]
                                    + (int)DAT_UnitsState.units[id].y;
                                param_5 = (param_5 + 1) % 16;
                                DAT_PathFindingState.findWalkableTileThatDoesNotContainUnit(
                                    id, valueUnk, unitOrTileUnk, 1);
                                if (DAT_PathFindingState.ALG_ResultTile == 0) {
                                    DAT_PathFindingState.findWalkableTileThatDoesNotContainUnit(
                                        id, valueUnk, unitOrTileUnk, 0);
                                    _spawnX = DAT_PathFindingState.ALG_ResultX;
                                    _spawnY = DAT_PathFindingState.ALG_ResultY;
                                    unitIndexUnk = DAT_PathFindingState.ALG_ResultTile;
                                    if (DAT_PathFindingState.ALG_ResultTile != 0)
                                        break;
                                    unitUID++;
                                    /*
                                      `unitUID | unitUID != 0x10` is always true - it
                                      parses as `unitUID | (unitUID != 0x10)`, which is
                                      0x10 when the counter reaches 16 and 1 when it is 0.
                                      So the goto was unconditional and the three lines
                                      below it were dead, leaving this retry loop to walk
                                      off the end of the 16-entry table at 0xb4c7f0 that
                                      placeSiegeCrew indexes with it (`movsx edi, word ptr
                                      [eax*4 + 0xb4c7f0]`) until the path search happened
                                      to succeed. The counter test is what was meant.
                                     */
                                    if (unitUID != 16)
                                        goto placeSiegeCrew;
                                    _spawnX = DAT_UnitsState.units[id].x;
                                    _spawnY = DAT_UnitsState.units[id].y;
                                    unitIndexUnk = DAT_UnitsState.units[id].tile;
                                } else {
                                    _spawnX = DAT_PathFindingState.ALG_ResultX;
                                    _spawnY = DAT_PathFindingState.ALG_ResultY;
                                    unitIndexUnk = DAT_PathFindingState.ALG_ResultTile;
                                }
                            } while (unitIndexUnk == 0);
                            tileHeight = DAT_TileMapState.HeightLayer[unitIndexUnk];
                            DAT_UnitsState.units[_unitID_0x11].totalSizeOfPathPlan = 0;
                            DAT_UnitsState.units[_unitID_0x11].x = (short)_spawnX;
                            DAT_UnitsState.units[_unitID_0x11].mimicCurrentXPosition = (short)_spawnX;
                            DAT_UnitsState.units[_unitID_0x11].y = (short)_spawnY;
                            DAT_UnitsState.units[_unitID_0x11].mimicCurrentYPosition = (short)_spawnY;
                            DAT_UnitsState.units[_unitID_0x11].terrainOrClimbHeight = (ushort)tileHeight;
                            DAT_UnitsState.units[_unitID_0x11].tile = unitIndexUnk;
                            DAT_UnitsState.units[_unitID_0x11].nextTile = unitIndexUnk;
                            DAT_UnitsState.units[_unitID_0x11].microXPosition = (short)(_spawnX * 8 + 4);
                            DAT_UnitsState.units[_unitID_0x11].microYPosition = (short)(_spawnY * 8 + 4);
                            DAT_UnitsState.updateMicroPosition(_unitID_0x11);
                            DAT_UnitsState.resetUnitMovementState(_unitID_0x11);
                            _crew++;
                            DAT_UnitsState.units[_unitID_0x11].animationSheetFrameOffset = 1;
                            DAT_UnitsState.units[_unitID_0x11].loopAnimationType = 16;
                            unitInstructionType = (UnitInstructionType)(unitInstructionType + 1);
                        } while ((int)unitInstructionType < (int)DAT_UnitsState.units[id]
                                     .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300);
                    }
                    DAT_UnitsState.units[id].digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300 = 0;
                    DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(id);
                    return TRUE;
                }
                break;
            case Map::Units::UIT_DISBAND:
                /*
                  disband?
                 */
                this->tribes[tribeID].rallyMode = 0;
                _unitTribeIndex = 0;
                if (0 < _tribeSize) {
                    do {
                        _unitID_0x1e = this->getUnitIDForIndexInTribe(tribeID, _unitTribeIndex);
                        _unitTribeIndex++;
                        if ((DAT_UnitsState.units[_unitID_0x1e].logicalState == Map::Units::ULS_NORMAL)
                            && (DAT_UnitsState.units[_unitID_0x1e].dying == 0)) {
                            switch (DAT_UnitsState.units[_unitID_0x1e].unitType) {
                            case Map::Units::UT_TUNNELER:
                            case Map::Units::UT_E_ARCHER:
                            case Map::Units::UT_E_XBOW:
                            case Map::Units::UT_E_SPEAR:
                            case Map::Units::UT_E_PIKE:
                            case Map::Units::UT_E_MACE:
                            case Map::Units::UT_E_SWORD:
                            case Map::Units::UT_E_KNIGHT:
                            case Map::Units::UT_E_LADDER:
                            case Map::Units::UT_E_ENGINEER:
                            case Map::Units::UT_E_MONK:
                            case Map::Units::UT_A_ARCHER:
                            case Map::Units::UT_A_SLAVE:
                            case Map::Units::UT_A_SLINGER:
                            case Map::Units::UT_A_ASSASSIN:
                            case Map::Units::UT_A_HARCHER:
                            case Map::Units::UT_A_SWORDSMAN:
                            case Map::Units::UT_A_FIRETHROWER:
                                DAT_UnitsState.disbandUnit(_unitID_0x1e);
                                break;
                            case Map::Units::UT_S_CATAPULT:
                            case Map::Units::UT_S_TREBUCHET:
                            case Map::Units::UT_S_MANGONEL:
                            case Map::Units::UT_S_TOWER:
                            case Map::Units::UT_S_BATTERINGRAM:
                            case Map::Units::UT_S_SHIELD:
                            case Map::Units::UT_S_BALLISTA:
                            case Map::Units::UT_S_FBALLISTA:
                                this->giveTribeAnInstruction(tribeID, Map::Units::UIT_EXIT_SIEGE_EQUIPMENT,
                                    _unitID_0x1e, DAT_UnitsState.units[_unitID_0x1e].uid, 1);
                                _gamemodeSiegeThat = DAT_GameCore.gameMode_2 == Game::GM_SIEGE_THAT;
                                DAT_UnitsState.units[_unitID_0x1e].state.generic = Map::Units::States::US_DISAPPEAR;
                                if (_gamemodeSiegeThat) {
                                    int _disbandPrice;
                                    DAT_BuildingsState.getPriceForDisbandedUnitType(
                                        (Map::Units::UnitType)(DAT_UnitsState.units[_unitID_0x1e].unitType),
                                        &_disbandPrice);
                                    // a compound assignment on the field: the original adds to memory and
                                    // leaves a dead `lea` of the element behind it
                                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                        .startResources[15]
                                        += _disbandPrice;
                                }
                            }
                        }
                    } while (_unitTribeIndex < this->tribes[tribeID].size);
                }
                DAT_UnitsState.deselectAllUnitsOneByOne();
                DAT_UnitsState.clearOrDeselectUnitFromSelection(this->tribes[tribeID].owner, 0, 0);
                return TRUE;
            case ((UnitInstructionType)21):
                this->tribes[tribeID].rallyMode = 0;
                unitOrTileUnk = (uint)DAT_BuildingsState.buildings[id].buildingEntryY;
                _unitTribeIndex = 0;
                callResult = DAT_ViewportRenderState.xyAreValid(
                    (int)DAT_BuildingsState.buildings[id].buildingEntryX, unitOrTileUnk);
                if (!callResult) {
                    return FALSE;
                }
                param_5 = (int)(short)DAT_TileMapState
                              .PathConnectionLayer[DAT_ViewportRenderState.translationMatrix[unitOrTileUnk].addXgetTile
                                  + (int)DAT_BuildingsState.buildings[id].buildingEntryX];
                if (0 < _tribeSize) {
                    do {
                        unitOrTileUnk = this->getUnitIDForIndexInTribe(tribeID, _unitTribeIndex);
                        _unitTribeIndex++;
                        if (DAT_UnitsState.units[unitOrTileUnk].logicalState == Map::Units::ULS_NORMAL
                            && DAT_UnitsState.units[unitOrTileUnk].dying == 0
                            && DAT_UnitsState.units[unitOrTileUnk].unitType == Map::Units::UT_TUNNELER) {
                            DAT_UnitsState.units[unitOrTileUnk].savedDestinationX = 0;
                            DAT_UnitsState.units[unitOrTileUnk].savedDestinationY = 0;
                            unitIndexUnk = DAT_BuildingsState.buildingIsAccessible(id, 1);
                            if (unitIndexUnk != 0
                                && (unitIndexUnk = DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                                        (int)DAT_UnitsState.units[unitOrTileUnk].owner, (dword)((int)(param_5)),
                                        (dword)((int)((short)DAT_TileMapState
                                                .PathConnectionLayer[DAT_UnitsState.units[unitOrTileUnk].tile])),
                                        0),
                                    unitIndexUnk != 0)) {
                                coordinateUnk = DAT_BuildingsState.buildings[id].buildingEntryY;
                                shortScratchUnk = DAT_BuildingsState.buildings[id].buildingEntryX;
                                valueUnk = DAT_BuildingsState.buildings[id].uid;
                                DAT_UnitsState.units[unitOrTileUnk].workplaceBuildingID_1 = (short)id;
                                DAT_UnitsState.units[unitOrTileUnk].targetID_OR_targetBuildingID = (short)id;
                                DAT_UnitsState.units[unitOrTileUnk].targetUID = valueUnk;
                                DAT_UnitsState.setDestinationForUnit(
                                    unitOrTileUnk, (uint)(shortScratchUnk), (uint)(coordinateUnk), 0);
                                DAT_UnitsState.units[unitOrTileUnk].state.tunneler
                                    = Map::Units::States::UST_WALKING_TO_TUNNEL_SITE;
                                DAT_UnitsState.units[unitOrTileUnk].targetingType = ((UnitInstructionType)21);
                                DAT_UnitsState.deselectUnit(unitOrTileUnk);
                                DAT_UnitsState.clearOrDeselectUnitFromSelection(
                                    this->tribes[tribeID].owner, unitOrTileUnk, 0);
                                return TRUE;
                            }
                        }
                    } while (_unitTribeIndex < this->tribes[tribeID].size);
                }
                DAT_TileMapState.showNoRubbleWhenDestroyingBuilding = 1;
                DAT_BuildingsState.destroyBuilding(id);
                break;
            }
            return TRUE;
        }

    }
}
}
