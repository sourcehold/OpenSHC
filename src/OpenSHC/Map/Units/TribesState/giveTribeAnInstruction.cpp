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

namespace OpenSHC {
namespace Map {
    namespace Units {

        using Game::GameMode;
        using Game::GameMode2;
        using Map::Buildings::BuildingType;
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
            BOOLEnum accessPointSearchedUnk;
            Unit* targetUnit;
            char entryAccessible;
            int shortScratchUnk;
            int _unitID_0x04;
            int _targetUnitID;
            uint _x_528565;
            UnitInstructionType unitInstruction;
            int targetIndexUnk;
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
            int _tileY5;
            int _tileY6;
            int _tileY7;
            int _tileY8;
            int _tileY9;
            int _tileY10;
            int _pathTileY;
            int _destY1;
            int _destY2;
            int _destY3;
            int _destY4;
            uint unitOrTileUnk;
            int pathTileUnk;
            int _laddermanID;
            undefined3 entryAccessibleUpper;
            int _unitID_0x1e;
            BOOLEnum callResult;
            uint _freeTileX;
            uint x;
            int _unitID_0x11;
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
            short _y;
            short _x;
            ushort _targetArea;
            targetIndexUnk = id;
            int const _tribeSize = this->tribes[tribeID].size;
            _param_4_unitUID_Y_copy = unitUID;
            int _ramOrHorse = 0;
            savedValueUnk = 0;
            accessPointSearchedUnk = FALSE;
            this->tribes[tribeID].someUnitID = 0;
            this->tribes[tribeID].containsRabbit = 0;
            unitOrTileUnk = id;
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
            case Map::Units::UIT_NO_INSTRUCTION_OR_MOVEUnk:
                _unitSelectionIndex = 0;
                if (0 < _tribeSize) {
                    do {
                        int const _unitID_0x03 = MACRO_CALL_MEMBER(
                            Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(tribeID, _unitSelectionIndex);
                        _unitSelectionIndex++;
                        if ((DAT_UnitsState::instance.units[_unitID_0x03].logicalState == Map::Units::ULS_NORMAL)
                            && (DAT_UnitsState::instance.units[_unitID_0x03].dying == 0)) {
                            DAT_UnitsState::instance.units[_unitID_0x03].field_0x3c5 = 3;
                            DAT_UnitsState::instance.units[_unitID_0x03].targetingType
                                = Map::Units::UIT_NO_INSTRUCTION_OR_MOVEUnk;
                            DAT_UnitsState::instance.units[_unitID_0x03].field_0x3b0 = 0;
                        }
                    } while (_unitSelectionIndex < this->tribes[tribeID].size);
                    return TRUE;
                }
                break;
            case Map::Units::UIT_STOP:
                targetIndexUnk = 0;
                this->tribes[tribeID].isRallyingUnk = 0;
                this->tribes[tribeID].someUnitID = 0;
                if (0 < _tribeSize) {
                    do {
                        unitIndexUnk = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(
                            tribeID, targetIndexUnk);
                        targetIndexUnk++;
                        if (DAT_UnitsState::instance.units[unitIndexUnk].logicalState == Map::Units::ULS_NORMAL
                            && DAT_UnitsState::instance.units[unitIndexUnk].dying == 0
                            && DAT_UnitsState::instance.units[unitIndexUnk].field_0x413 == 0) {
                            DAT_UnitsState::instance.units[unitIndexUnk].field_0x3c5 = 3;
                            DAT_UnitsState::instance.units[unitIndexUnk].targetingType
                                = Map::Units::UIT_NO_INSTRUCTION_OR_MOVEUnk;
                            DAT_UnitsState::instance.units[unitIndexUnk].field_0x3b0 = 0;
                            MACRO_CALL_MEMBER(
                                Map::Units::UnitsState_Func::makeUnitStopWalkingByClearingPathProgressState,
                                DAT_UnitsState::ptr)(unitIndexUnk);
                            DAT_UnitsState::instance.units[unitIndexUnk].targetedBuildingTile = 0;
                            DAT_UnitsState::instance.units[unitIndexUnk].movementType_OR_targetUnitID = 0;
                        }
                    } while (targetIndexUnk < this->tribes[tribeID].size);
                    return TRUE;
                }
                break;
            case Map::Units::UIT_UNIT_ATTACK_UNIT:
                int _pathTile;
                /*
                  unit attack target
                 */
                this->tribes[tribeID].isRallyingUnk = 0;
                targetUnit = DAT_UnitsState::instance.units + id;
                _unitTribeIndex = 0;
                /*
                  repurposed parameter: counts amount of melee units
                 */
                id = 0;
                if (targetUnit->uid != unitUID) {
                    return FALSE;
                }
                if (0 < _tribeSize) {
                    do {
                        _unitID_0x04 = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(
                            tribeID, _unitTribeIndex);
                        _unitTribeIndex++;
                        if (DAT_UnitsState::instance.units[_unitID_0x04].logicalState != Map::Units::ULS_NORMAL
                            || DAT_UnitsState::instance.units[_unitID_0x04].dying != 0
                            || DAT_UnitsState::instance.units[_unitID_0x04].field_0x413 != 0)
                            continue;
                        DAT_UnitsState::instance.units[_unitID_0x04]._someX_2 = 0;
                        DAT_UnitsState::instance.units[_unitID_0x04]._someY_2 = 0;
                        /*
                          Arm order from the dispatch at 0x52a258: five dword entries and a
                          0x49-entry byte index table at 0x52a26c, indexed by `unitType -
                          5`. By address the arms run 0x527eac (mangonel, ballista,
                          fire ballista), 0x527efd (the six ranged types), 0x527f4b (the
                          eleven melee types) and 0x527f6d (catapult, trebuchet), so the
                          siege pair the import had third is really last and the mangonel
                          group it had last is first.

                          checkRabbit sits inside the mangonel arm's tail, which is why
                          the ranged arm's `goto` is a backward jump in the original
                          (0x527efd to 0x527ee1). With that arm moved to the front the
                          label block needs an explicit `break` - the original ends it with
                          `jmp 0x527fab`, the switch's exit - or the melee labels below
                          would be fallen into.
                         */
                        switch (DAT_UnitsState::instance.units[_unitID_0x04].unitType) {
                        case Map::Units::UT_S_MANGONEL:
                        case Map::Units::UT_S_BALLISTA:
                        case Map::Units::UT_S_FBALLISTA:
                            DAT_UnitsState::instance.units[_unitID_0x04].targetingType
                                = Map::Units::UIT_UNIT_ATTACK_UNIT;
                            DAT_UnitsState::instance.units[_unitID_0x04]
                                .targetedUnitID__OR__engineerMannedSiegeEngineRef = (short)targetIndexUnk;
                            DAT_UnitsState::instance.units[_unitID_0x04]
                                .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                                = unitUID;
                            DAT_UnitsState::instance.units[_unitID_0x04].field_0x3f8 = 0;
                            MACRO_CALL_MEMBER(
                                Map::Units::UnitsState_Func::makeUnitStopWalkingByClearingPathProgressState,
                                DAT_UnitsState::ptr)(_unitID_0x04);
                            DAT_UnitsState::instance.units[_unitID_0x04].shootBeforeStop = 10;
                        // the stop-walking path joins the rabbit check here, as in the original
                        checkRabbit:
                            if (DAT_UnitsState::instance.units[targetIndexUnk].unitType == Map::Units::UT_RABBIT) {
                                this->tribes[tribeID].containsRabbit = 1;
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
                            if (DAT_UnitsState::instance.units[_unitID_0x04].state.generic == (UnitState)105) {
                                DAT_UnitsState::instance.units[_unitID_0x04].state.generic
                                    = Map::Units::States::US_MOVE_TO_DESTINATION;
                            }
                            DAT_UnitsState::instance.units[_unitID_0x04]
                                .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                                = unitUID;
                            DAT_UnitsState::instance.units[_unitID_0x04].targetUID = unitUID;
                            DAT_UnitsState::instance.units[_unitID_0x04].targetingType
                                = Map::Units::UIT_UNIT_ATTACK_UNIT;
                            DAT_UnitsState::instance.units[_unitID_0x04]
                                .targetedUnitID__OR__engineerMannedSiegeEngineRef = (short)targetIndexUnk;
                            DAT_UnitsState::instance.units[_unitID_0x04].shootTargetedUnit = (short)targetIndexUnk;
                            DAT_UnitsState::instance.units[_unitID_0x04].field_0x3f8 = 0;
                            MACRO_CALL_MEMBER(
                                Map::Units::UnitsState_Func::makeUnitStopWalkingByClearingPathProgressState,
                                DAT_UnitsState::ptr)(_unitID_0x04);
                            goto checkRabbit;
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
                            if (DAT_UnitsState::instance.units[targetIndexUnk].unitType != Map::Units::UT_ANTELOPESHDEER
                                && (param_5 != 1
                                    || (DAT_UnitsState::instance.units[targetIndexUnk].state.generic
                                        != Map::Units::States::US_MELEE_ATTACK))) {
                                id++;
                            }
                            break;
                        case Map::Units::UT_S_CATAPULT:
                        case Map::Units::UT_S_TREBUCHET:
                            DAT_UnitsState::instance.units[_unitID_0x04].field_0x3c5 = 5;
                            DAT_UnitsState::instance.units[_unitID_0x04].targetingType = Map::Units::UIT_ATTACK_LAND;
                            DAT_UnitsState::instance.units[_unitID_0x04].attackAtTileX
                                = DAT_UnitsState::instance.units[targetIndexUnk].x;
                            DAT_UnitsState::instance.units[_unitID_0x04].attackAtTileY
                                = DAT_UnitsState::instance.units[targetIndexUnk].y;
                            DAT_UnitsState::instance.units[_unitID_0x04].unkAttackRelated = 11;
                            DAT_UnitsState::instance.units[_unitID_0x04].shootBeforeStop = 10;
                            break;
                        }
                    } while (_unitTribeIndex < this->tribes[tribeID].size);
                    /*
                      `id` is zeroed before the loop and counted up in the melee arm, so
                      this asks whether the selection held any melee units. The original is
                      one `cmp dword ptr [esp + 0x38], 0` against that counter's slot; the
                      decompiler rendered it as `id | x | id != 0`, which read an
                      uninitialised local and raised C4700.
                     */
                    if (id != 0) {
                        /*
                          if there are melee units in the selection
                         */
                        _targetUnitID = (int)this->tribes[tribeID].selectionTargetUnitID;
                        savedValueUnk = (uint)DAT_UnitsState::instance.units[_targetUnitID].x;
                        unitInstructionType = (UnitInstructionType)DAT_UnitsState::instance.units[_targetUnitID].y;
                        MACRO_CALL_MEMBER(Map::Units::TribesState_Func::predictUnitInterceptPosition, this)(
                            _targetUnitID, targetIndexUnk, (int*)&savedValueUnk, (int*)&unitInstructionType);
                        MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::pathPlanningForTribe,
                            DAT_PathFindingState::ptr)(tribeID, (undefined4)((int)(targetIndexUnk)), savedValueUnk,
                            (uint)(unitInstructionType), id,
                            (dword)((int)((short)DAT_TileMapState::instance
                                    .PathConnectionLayer[DAT_UnitsState::instance.units[_targetUnitID].tile])),
                            (int)(DAT_UnitsState::instance.units[_targetUnitID].owner));
                        this->tribes[tribeID].someUnitID = (short)targetIndexUnk;
                        this->tribes[tribeID].someUnitUID = unitUID;
                        this->tribes[tribeID].someTile = DAT_UnitsState::instance.units[targetIndexUnk].tile;
                        unitIndexUnk = 0;
                        coordinateUnk = this->tribes[tribeID].size;
                        this->tribes[tribeID].someTile2
                            = (int)DAT_UnitsState::instance.units[targetIndexUnk].destinationX_2Unk
                            + DAT_ViewportRenderState::instance
                                  .translationMatrix[DAT_UnitsState::instance.units[targetIndexUnk].destinationY_2Unk]
                                  .addXgetTile;
                        unitInstructionType = ((UnitInstructionType)0);
                        if (0 < coordinateUnk) {
                            id = (int)&DAT_PathFindingState::instance.searchQueue.destinationsArray[0].tile1;
                            do {
                                _unitID_0x04 = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getUnitIDForIndexInTribe,
                                    this)(tribeID, unitIndexUnk);
                                unitIndexUnk++;
                                if (DAT_UnitsState::instance.units[_unitID_0x04].logicalState == Map::Units::ULS_NORMAL
                                    && DAT_UnitsState::instance.units[_unitID_0x04].dying == 0
                                    && DAT_UnitsState::instance.units[_unitID_0x04].field_0x413 == 0) {
                                    memberUnitType = DAT_UnitsState::instance.units[_unitID_0x04].unitType;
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
                                                || (DAT_UnitsState::instance.units[_unitID_0x04].state.generic
                                                    != Map::Units::States::US_MELEE_ATTACK))
                                            && (_pathTile = *(int*)id, _pathTile != 0)) {
                                            _pathTileY = DAT_ViewportRenderState::instance
                                                             .tileTranslationMatrix_YComponent[_pathTile];
                                            unitOrTileUnk = _pathTile
                                                - DAT_ViewportRenderState::instance.translationMatrix[_pathTileY]
                                                      .addXgetTile;
                                            if (*(int*)(id + 4) != 0) {
                                                DAT_UnitsState::instance.units[_unitID_0x04].targetingType
                                                    = Map::Units::UIT_UNIT_ATTACK_UNIT;
                                                DAT_UnitsState::instance.units[_unitID_0x04]
                                                    .targetedUnitID__OR__engineerMannedSiegeEngineRef
                                                    = (short)targetIndexUnk;
                                                DAT_UnitsState::instance.units[_unitID_0x04]
                                                    .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                                                    = unitUID;
                                            } else {
                                                DAT_UnitsState::instance.units[_unitID_0x04].targetingType
                                                    = ((UnitInstructionType)0);
                                                if (memberUnitType == Map::Units::UT_LORD)
                                                    break;
                                            }
                                            unitState = DAT_UnitsState::instance.units[_unitID_0x04].state.generic;
                                            DAT_UnitsState::instance.units[_unitID_0x04].plannedDestinationX
                                                = (short)unitOrTileUnk;
                                            DAT_UnitsState::instance.units[_unitID_0x04].plannedDestinationY
                                                = _pathTileY;
                                            DAT_UnitsState::instance.units[_unitID_0x04].targetedBuildingTile = 0;
                                            DAT_UnitsState::instance.units[_unitID_0x04].movementType_OR_targetUnitID
                                                = 0;
                                            if (unitState == Map::Units::States::US_MELEE_ATTACK) {
                                                DAT_UnitsState::instance.units[_unitID_0x04].movementCooldown
                                                    = DAT_UnitsState::instance.units[_unitID_0x04].movementSpeed * -4;
                                            }
                                            DAT_UnitsState::instance.units[_unitID_0x04].state.generic
                                                = Map::Units::States::US_MOVE_TO_DESTINATION;
                                            callResult = MACRO_CALL_MEMBER(
                                                Map::Units::TribesState_Func::isTribeAllAssassins, this)(tribeID);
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
                                                DAT_PathFindingState::instance.allAssassinsUnk = 1;
                                            } else {
                                                DAT_PathFindingState::instance.notAllAssassinsUnk = 1;
                                            }
                                            MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::setDestinationForUnit,
                                                DAT_UnitsState::ptr)(
                                                _unitID_0x04, unitOrTileUnk, (uint)(_pathTileY), 0);
                                            unitInstruction = (UnitInstructionType)((int)DAT_UnitsState::instance
                                                                                        .units[_unitID_0x04]
                                                                                        .totalSizeOfPathPlan
                                                / 2);
                                            DAT_UnitsState::instance.units[_unitID_0x04].lookForEnemy = -50;
                                            if ((int)unitInstruction > (int)unitInstructionType) {
                                                unitInstructionType = unitInstruction;
                                            }
                                            id += 12;
                                            DAT_PathFindingState::instance.notAllAssassinsUnk = 0;
                                        }
                                    }
                                }
                            } while (unitIndexUnk < this->tribes[tribeID].size);
                        }
                        targetIndexUnk = unitInstructionType * 8;
                        if (targetIndexUnk <= 8) {
                            targetIndexUnk = 8;
                        }
                        this->tribes[tribeID].field_0x2be = (short)targetIndexUnk;
                        return TRUE;
                    }
                }
                break;
            case ((UnitInstructionType)32):
            case Map::Units::UIT_SHOOT_TARGETUnk:
                // declared ahead of their first assignment: folding them in changes the code (each one measured)
                int _unitID_0x20;
                savedValueUnk = id * 1168;
                targetUnit = DAT_UnitsState::instance.units + id;
                _unitTribeIndex = 0;
                id = 0;
                if (targetUnit->uid != unitUID) {
                    return FALSE;
                }
                if (0 < _tribeSize) {
                    do {
                        unitIndexUnk = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(
                            tribeID, _unitTribeIndex);
                        _unitTribeIndex++;
                        if (DAT_UnitsState::instance.units[unitIndexUnk].logicalState == Map::Units::ULS_NORMAL
                            && DAT_UnitsState::instance.units[unitIndexUnk].dying == 0
                            && DAT_UnitsState::instance.units[unitIndexUnk].field_0x413 == 0
                            && (unitState = DAT_UnitsState::instance.units[unitIndexUnk].state.generic,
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
                            switch (DAT_UnitsState::instance.units[unitIndexUnk].unitType) {
                            case Map::Units::UT_S_MANGONEL:
                            case Map::Units::UT_S_BALLISTA:
                            case Map::Units::UT_S_FBALLISTA:
                                if (unitInstructionType == Map::Units::UIT_SHOOT_TARGETUnk) {
                                    break;
                                }
                                DAT_UnitsState::instance.units[unitIndexUnk].shootBeforeStop = 10;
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
                                if (unitState == (UnitState)105) {
                                    DAT_UnitsState::instance.units[unitIndexUnk].state.generic
                                        = Map::Units::States::US_MOVE_TO_DESTINATION;
                                }
                                DAT_UnitsState::instance.units[unitIndexUnk].targetingType
                                    = Map::Units::UIT_UNIT_ATTACK_UNIT;
                                DAT_UnitsState::instance.units[unitIndexUnk]
                                    .targetedUnitID__OR__engineerMannedSiegeEngineRef = (short)targetIndexUnk;
                                DAT_UnitsState::instance.units[unitIndexUnk]
                                    .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                                    = unitUID;
                                DAT_UnitsState::instance.units[unitIndexUnk].field_0x3f8 = 0;
                                if (DAT_UnitsState::instance.units[targetIndexUnk].unitType == Map::Units::UT_RABBIT) {
                                    this->tribes[tribeID].containsRabbit = 1;
                                }
                                if (DAT_UnitsState::instance.units[unitIndexUnk]._someX_2 == 0) {
                                    coordinateUnk = DAT_UnitsState::instance.units[unitIndexUnk].destinationY_2Unk;
                                    DAT_UnitsState::instance.units[unitIndexUnk]._someX_2
                                        = DAT_UnitsState::instance.units[unitIndexUnk].destinationX_2Unk;
                                    DAT_UnitsState::instance.units[unitIndexUnk]._someY_2 = coordinateUnk;
                                }
                                MACRO_CALL_MEMBER(
                                    Map::Units::UnitsState_Func::makeUnitStopWalkingByClearingPathProgressState,
                                    DAT_UnitsState::ptr)(unitIndexUnk);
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
                                if (unitInstructionType != Map::Units::UIT_SHOOT_TARGETUnk) {
                                    id++;
                                }
                                break;
                            case Map::Units::UT_S_CATAPULT:
                            case Map::Units::UT_S_TREBUCHET:
                                if (unitInstructionType != Map::Units::UIT_SHOOT_TARGETUnk) {
                                    coordinateUnk = DAT_UnitsState::instance.units[unitIndexUnk]._someX_2;
                                    DAT_UnitsState::instance.units[unitIndexUnk].field_0x3c5 = 5;
                                    DAT_UnitsState::instance.units[unitIndexUnk].targetingType
                                        = Map::Units::UIT_ATTACK_LAND;
                                    DAT_UnitsState::instance.units[unitIndexUnk].attackAtTileX
                                        = DAT_UnitsState::instance.units[targetIndexUnk].x;
                                    DAT_UnitsState::instance.units[unitIndexUnk].attackAtTileY
                                        = DAT_UnitsState::instance.units[targetIndexUnk].y;
                                    DAT_UnitsState::instance.units[unitIndexUnk].unkAttackRelated = 11;
                                    if (coordinateUnk == 0) {
                                        coordinateUnk = DAT_UnitsState::instance.units[unitIndexUnk].destinationY_2Unk;
                                        DAT_UnitsState::instance.units[unitIndexUnk]._someX_2
                                            = DAT_UnitsState::instance.units[unitIndexUnk].destinationX_2Unk;
                                        DAT_UnitsState::instance.units[unitIndexUnk]._someY_2 = coordinateUnk;
                                    }
                                    MACRO_CALL_MEMBER(
                                        Map::Units::UnitsState_Func::makeUnitStopWalkingByClearingPathProgressState,
                                        DAT_UnitsState::ptr)(unitIndexUnk);
                                    DAT_UnitsState::instance.units[unitIndexUnk].shootBeforeStop = 10;
                                }
                                break;
                            }
                        }
                    } while (_unitTribeIndex < this->tribes[tribeID].size);
                    /*
                      The melee counter against zero, as at the first site.
                     */
                    if (id != 0) {
                        unitIndexUnk = (int)this->tribes[tribeID].selectionTargetUnitID;
                        param_5 = (int)DAT_UnitsState::instance.units[unitIndexUnk].x;
                        unitInstructionType = (UnitInstructionType)DAT_UnitsState::instance.units[unitIndexUnk].y;
                        MACRO_CALL_MEMBER(Map::Units::TribesState_Func::predictUnitInterceptPosition, this)(
                            unitIndexUnk, targetIndexUnk, &param_5, (int*)&unitInstructionType);
                        MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::pathPlanningForTribe,
                            DAT_PathFindingState::ptr)(tribeID, (undefined4)((int)(targetIndexUnk)), (uint)(param_5),
                            (uint)(unitInstructionType), id,
                            (dword)((int)((short)DAT_TileMapState::instance
                                    .PathConnectionLayer[DAT_UnitsState::instance.units[unitIndexUnk].tile])),
                            (int)(DAT_UnitsState::instance.units[unitIndexUnk].owner));
                        this->tribes[tribeID].someUnitID = (short)targetIndexUnk;
                        this->tribes[tribeID].someUnitUID = unitUID;
                        this->tribes[tribeID].someTile = DAT_UnitsState::instance.units[targetIndexUnk].tile;
                        unitIndexUnk = 0;
                        coordinateUnk = this->tribes[tribeID].size;
                        this->tribes[tribeID].someTile2
                            = (int)DAT_UnitsState::instance.units[targetIndexUnk].destinationX_2Unk
                            + DAT_ViewportRenderState::instance
                                  .translationMatrix[DAT_UnitsState::instance.units[targetIndexUnk].destinationY_2Unk]
                                  .addXgetTile;
                        unitInstructionType = ((UnitInstructionType)0);
                        if (0 < coordinateUnk) {
                            id = (int)&DAT_PathFindingState::instance.searchQueue.destinationsArray[0].tile1;
                            do {
                                _unitID_0x20 = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getUnitIDForIndexInTribe,
                                    this)(tribeID, unitIndexUnk);
                                unitIndexUnk++;
                                if (DAT_UnitsState::instance.units[_unitID_0x20].logicalState == Map::Units::ULS_NORMAL
                                    && DAT_UnitsState::instance.units[_unitID_0x20].dying == 0
                                    && DAT_UnitsState::instance.units[_unitID_0x20].field_0x413 == 0
                                    && DAT_UnitsState::instance.units[_unitID_0x20].state.generic
                                        != Map::Units::States::US_MELEE_ATTACK) {
                                    switch (DAT_UnitsState::instance.units[_unitID_0x20].unitType) {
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
                                        _tile1_528565 = *(int*)id;
                                        if (_tile1_528565 != 0) {
                                            _y_528565 = DAT_ViewportRenderState::instance
                                                            .tileTranslationMatrix_YComponent[_tile1_528565];
                                            _x_528565 = _tile1_528565
                                                - DAT_ViewportRenderState::instance.translationMatrix[_y_528565]
                                                      .addXgetTile;
                                            if (*(int*)(id + 4) == 0) {
                                                DAT_UnitsState::instance.units[_unitID_0x20].targetingType
                                                    = ((UnitInstructionType)0);
                                                if (DAT_UnitsState::instance.units[_unitID_0x20].unitType
                                                    == Map::Units::UT_LORD)
                                                    break;
                                            } else {
                                                DAT_UnitsState::instance.units[_unitID_0x20].targetingType
                                                    = Map::Units::UIT_UNIT_ATTACK_UNIT;
                                                DAT_UnitsState::instance.units[_unitID_0x20]
                                                    .targetedUnitID__OR__engineerMannedSiegeEngineRef
                                                    = (short)targetIndexUnk;
                                                DAT_UnitsState::instance.units[_unitID_0x20]
                                                    .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                                                    = unitUID;
                                            }
                                            DAT_UnitsState::instance.units[_unitID_0x20].plannedDestinationX
                                                = (short)_x_528565;
                                            DAT_UnitsState::instance.units[_unitID_0x20].plannedDestinationY
                                                = _y_528565;
                                            DAT_UnitsState::instance.units[_unitID_0x20].targetedBuildingTile = 0;
                                            if (DAT_UnitsState::instance.units[_unitID_0x20].state.generic
                                                == Map::Units::States::US_MELEE_ATTACK) {
                                                DAT_UnitsState::instance.units[_unitID_0x20].movementCooldown
                                                    = DAT_UnitsState::instance.units[_unitID_0x20].movementSpeed * -4;
                                            }
                                            if (DAT_UnitsState::instance.units[_unitID_0x20]._someX_2 == 0) {
                                                DAT_UnitsState::instance.units[_unitID_0x20]._someX_2
                                                    = DAT_UnitsState::instance.units[_unitID_0x20].destinationX_2Unk;
                                                DAT_UnitsState::instance.units[_unitID_0x20]._someY_2
                                                    = DAT_UnitsState::instance.units[_unitID_0x20].destinationY_2Unk;
                                            }
                                            DAT_UnitsState::instance.units[_unitID_0x20].state.generic
                                                = Map::Units::States::US_MOVE_TO_DESTINATION;
                                            if (MACRO_CALL_MEMBER(
                                                    Map::Units::TribesState_Func::isTribeAllAssassins, this)(tribeID)
                                                != 0) {
                                                DAT_PathFindingState::instance.allAssassinsUnk = 1;
                                            } else {
                                                DAT_PathFindingState::instance.notAllAssassinsUnk = 1;
                                            }
                                            MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::setDestinationForUnit,
                                                DAT_UnitsState::ptr)(_unitID_0x20, _x_528565, (uint)(_y_528565), 0);
                                            DAT_UnitsState::instance.units[_unitID_0x20].moveDelay = 0;
                                            DAT_UnitsState::instance.units[_unitID_0x20].lookForEnemy = -50;
                                            if (DAT_UnitsState::instance.units[_unitID_0x20]
                                                    .movementType_OR_targetUnitID
                                                != targetIndexUnk) {
                                                DAT_UnitsState::instance.units[_unitID_0x20]
                                                    .movementType_OR_targetUnitID = (short)targetIndexUnk;
                                                huntedByField
                                                    = (short*)((int)&DAT_UnitsState::instance.units[0].huntedBy
                                                        + savedValueUnk);
                                                (*huntedByField)++;
                                            }
                                            unitInstruction = (UnitInstructionType)((int)DAT_UnitsState::instance
                                                                                        .units[_unitID_0x20]
                                                                                        .totalSizeOfPathPlan
                                                / 2);
                                            if ((int)unitInstruction > (int)unitInstructionType) {
                                                unitInstructionType = unitInstruction;
                                            }
                                            id += 12;
                                            DAT_PathFindingState::instance.notAllAssassinsUnk = 0;
                                        }
                                    }
                                }
                            } while (unitIndexUnk < this->tribes[tribeID].size);
                        }
                        targetIndexUnk = unitInstructionType * 8;
                        if (targetIndexUnk <= 8) {
                            targetIndexUnk = 8;
                        }
                        this->tribes[tribeID].field_0x2be = (short)targetIndexUnk;
                        return TRUE;
                    }
                }
                break;
            case Map::Units::UT_E_MACE:
                targetIndexUnk = 0;
                if (0 < _tribeSize) {
                    do {
                        unitIndexUnk = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(
                            tribeID, targetIndexUnk);
                        targetIndexUnk++;
                        if (DAT_UnitsState::instance.units[unitIndexUnk].logicalState == Map::Units::ULS_NORMAL
                            && DAT_UnitsState::instance.units[unitIndexUnk].dying == 0
                            && (int)(short)DAT_UnitsState::instance.units[unitIndexUnk].unitType - 39U < 2) {
                            DAT_UnitsState::instance.units[unitIndexUnk].field_0x3b0 = 1;
                        }
                    } while (targetIndexUnk < this->tribes[tribeID].size);
                    return TRUE;
                }
                break;
            case Map::Units::UIT_ATTACK_LAND:
            case Map::Units::UIT_THROW_COW:
                unitUID = this->tribes[tribeID].owner;
                this->tribes[tribeID].isRallyingUnk = 0;
                _unitTribeIndex = 0;
                if (0 < _tribeSize) {
                    do {
                        _unitID_0x05_0x16 = MACRO_CALL_MEMBER(
                            Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(tribeID, _unitTribeIndex);
                        _unitTribeIndex++;
                        if ((DAT_UnitsState::instance.units[_unitID_0x05_0x16].logicalState == Map::Units::ULS_NORMAL)
                            && (DAT_UnitsState::instance.units[_unitID_0x05_0x16].dying == 0)) {
                            switch (DAT_UnitsState::instance.units[_unitID_0x05_0x16].unitType) {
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
                                if (DAT_UnitsState::instance.units[_unitID_0x05_0x16].state.generic == (UnitState)105) {
                                    DAT_UnitsState::instance.units[_unitID_0x05_0x16].state.generic
                                        = Map::Units::States::US_MOVE_TO_DESTINATION;
                                }
                                DAT_UnitsState::instance.units[_unitID_0x05_0x16].field_0x3f8 = 0;
                                DAT_UnitsState::instance.units[_unitID_0x05_0x16].targetingType
                                    = (UnitInstructionTypeShort)unitInstructionType;
                            // the earlier unit setup joins here, as in the original
                            setInstructionByte:
                                DAT_UnitsState::instance.units[_unitID_0x05_0x16].field_0x3c5
                                    = (byte)unitInstructionType;
                                coordinateUnk = (short)_param_4_unitUID_Y_copy;
                                if (unitInstructionType == Map::Units::UIT_THROW_COW
                                    && (memberUnitType = DAT_UnitsState::instance.units[_unitID_0x05_0x16].unitType,
                                        memberUnitType == Map::Units::UT_S_CATAPULT
                                            || (memberUnitType == Map::Units::UT_S_TREBUCHET))) {
                                    if (DAT_GameState::instance.playerDataArray[unitUID].availableCows > 0) {
                                        DAT_UnitsState::instance.units[_unitID_0x05_0x16].targetingType
                                            = Map::Units::UIT_THROW_COW;
                                        DAT_UnitsState::instance.units[_unitID_0x05_0x16].shootTargetMicroX
                                            = (short)targetIndexUnk * 8;
                                        DAT_UnitsState::instance.units[_unitID_0x05_0x16].shootTargetMicroY
                                            = coordinateUnk * 8;
                                        DAT_UnitsState::instance.units[_unitID_0x05_0x16].shootTargetZ
                                            = (ushort)DAT_TileMapState::instance
                                                  .HeightLayer[DAT_ViewportRenderState::instance
                                                                   .translationMatrix[_param_4_unitUID_Y_copy]
                                                                   .addXgetTile
                                                      + targetIndexUnk];
                                    } else {
                                        DAT_UnitsState::instance.units[_unitID_0x05_0x16].field_0x3c5 = 5;
                                    }
                                }
                                DAT_UnitsState::instance.units[_unitID_0x05_0x16].attackAtTileX = (short)targetIndexUnk;
                                DAT_UnitsState::instance.units[_unitID_0x05_0x16].attackAtTileY = coordinateUnk;
                                DAT_UnitsState::instance.units[_unitID_0x05_0x16].unkAttackRelated = (short)param_5;
                                DAT_UnitsState::instance.units[_unitID_0x05_0x16]._someX_2 = 0;
                                DAT_UnitsState::instance.units[_unitID_0x05_0x16]._someY_2 = 0;
                                MACRO_CALL_MEMBER(
                                    Map::Units::UnitsState_Func::makeUnitStopWalkingByClearingPathProgressState,
                                    DAT_UnitsState::ptr)(_unitID_0x05_0x16);
                                DAT_UnitsState::instance.units[_unitID_0x05_0x16].shootBeforeStop = 10;
                                break;
                            case Map::Units::UT_S_CATAPULT:
                            case Map::Units::UT_S_TREBUCHET:
                                if (DAT_UnitsState::instance.units[_unitID_0x05_0x16]
                                        .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                                    != 0)
                                    goto setInstructionByte;
                            }
                        }
                        if (this->tribes[tribeID].size <= _unitTribeIndex) {
                            return TRUE;
                        }
                    } while (true);
                }
                break;
            case Map::Units::UIT_THROW_OIL:
                targetIndexUnk = 0;
                this->tribes[tribeID].isRallyingUnk = 0;
                if (0 < _tribeSize) {
                    do {
                        unitOrTileUnk = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(
                            tribeID, targetIndexUnk);
                        targetIndexUnk++;
                        if (DAT_UnitsState::instance.units[unitOrTileUnk].logicalState == Map::Units::ULS_NORMAL
                            && DAT_UnitsState::instance.units[unitOrTileUnk].dying == 0
                            && DAT_UnitsState::instance.units[unitOrTileUnk].unitType == Map::Units::UT_E_ENGINEER) {
                            DAT_UnitsState::instance.units[unitOrTileUnk].targetingType = Map::Units::UIT_THROW_OIL;
                            DAT_UnitsState::instance.units[unitOrTileUnk].attackAtTileX = (short)id;
                            DAT_UnitsState::instance.units[unitOrTileUnk].attackAtTileY = (short)unitUID;
                            DAT_UnitsState::instance.units[unitOrTileUnk].plannedDestinationX = (short)id;
                            DAT_UnitsState::instance.units[unitOrTileUnk].plannedDestinationY = (short)unitUID;
                            MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::deselectUnit, DAT_UnitsState::ptr)(
                                unitOrTileUnk);
                            MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::clearOrDeselectUnitFromSelection,
                                DAT_UnitsState::ptr)(this->tribes[tribeID].owner, unitOrTileUnk, 0);
                            DAT_UnitsState::instance.units[unitOrTileUnk]._someX_2 = 0;
                            DAT_UnitsState::instance.units[unitOrTileUnk]._someY_2 = 0;
                        }
                    } while (targetIndexUnk < this->tribes[tribeID].size);
                    return TRUE;
                }
                break;
            case Map::Units::UIT_LIGHT_PITCH:
                this->tribes[tribeID].isRallyingUnk = 0;
                _unitTribeIndex = 0;
                if ((DAT_TileMapState::instance.pitchDitches[id].uid == unitUID) && (0 < _tribeSize)) {
                    do {
                        unitIndexUnk = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(
                            tribeID, _unitTribeIndex);
                        _unitTribeIndex++;
                        if ((DAT_UnitsState::instance.units[unitIndexUnk].logicalState == Map::Units::ULS_NORMAL)
                            && (DAT_UnitsState::instance.units[unitIndexUnk].dying == 0)) {
                            DAT_UnitsState::instance.units[unitIndexUnk]._someX_2 = 0;
                            DAT_UnitsState::instance.units[unitIndexUnk]._someY_2 = 0;
                            memberUnitType = DAT_UnitsState::instance.units[unitIndexUnk].unitType;
                            if ((memberUnitType == Map::Units::UT_E_ARCHER)
                                || (memberUnitType == Map::Units::UT_A_ARCHER)) {
                                coordinateUnk = DAT_TileMapState::instance.pitchDitches[targetIndexUnk].y;
                                DAT_UnitsState::instance.units[unitIndexUnk].shootTargetMicroX
                                    = DAT_TileMapState::instance.pitchDitches[targetIndexUnk].x * 8 + 4;
                                int const _ditchTile = DAT_TileMapState::instance.pitchDitches[targetIndexUnk].tile;
                                DAT_UnitsState::instance.units[unitIndexUnk].shootTargetMicroY = coordinateUnk * 8 + 4;
                                DAT_UnitsState::instance.units[unitIndexUnk].shootTargetZ
                                    = (ushort)DAT_TileMapState::instance.HeightLayer[_ditchTile];
                                DAT_UnitsState::instance.units[unitIndexUnk].shootTargetedUnit = -1;
                                DAT_UnitsState::instance.units[unitIndexUnk].targetID_OR_targetBuildingID
                                    = (short)targetIndexUnk;
                                DAT_UnitsState::instance.units[unitIndexUnk]
                                    .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                                    = unitUID;
                                DAT_UnitsState::instance.units[unitIndexUnk].field_0x3c5 = 34;
                                DAT_UnitsState::instance.units[unitIndexUnk].targetingType
                                    = Map::Units::UIT_LIGHT_PITCH;
                                DAT_UnitsState::instance.units[unitIndexUnk].field_0x3f8 = 0;
                                MACRO_CALL_MEMBER(
                                    Map::Units::UnitsState_Func::makeUnitStopWalkingByClearingPathProgressState,
                                    DAT_UnitsState::ptr)(unitIndexUnk);
                                DAT_UnitsState::instance.units[unitIndexUnk].shootBeforeStop = 10;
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
                id = 0;
                this->tribes[tribeID].targetBuildingID = (short)targetIndexUnk;
                this->tribes[tribeID].targetBuildingUID = unitUID;
                this->tribes[tribeID].isRallyingUnk = 0;
                if (0 < _tribeSize) {
                    do {
                        unitIndexUnk = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(
                            tribeID, _unitTribeIndex);
                        _unitTribeIndex++;
                        if (DAT_UnitsState::instance.units[unitIndexUnk].logicalState != Map::Units::ULS_NORMAL
                            || DAT_UnitsState::instance.units[unitIndexUnk].dying != 0
                            || DAT_UnitsState::instance.units[unitIndexUnk].field_0x413 != 0)
                            continue;
                        DAT_UnitsState::instance.units[unitIndexUnk]._someX_2 = 0;
                        DAT_UnitsState::instance.units[unitIndexUnk]._someY_2 = 0;
                        /*
                          Arm order from 0x52a3fc: seven dwords, 0x49-entry byte table at
                          0x52a418, base 5. By address the arms are 0x528b7e (horse
                          archer), 0x528b83 (the other five ranged types), 0x528c76
                          (the five siege types), 0x528ca2 (battering ram), 0x528ccd
                          (knight) and 0x528ce4 (the ten melee types). The import had the
                          two fall-through pairs the wrong way round: knight-into-melee
                          first and horse-archer-into-ranged last.

                          setAttackBuilding is inside the horse archer arm's tail, which is why
                          the siege arm's `goto` is backward in the original (0x528c76 to
                          0x528c46). With that arm moved to the front it needs an explicit
                          `break` - the original ends it `jmp 0x528cfb`, the switch's exit.
                         */
                        switch (DAT_UnitsState::instance.units[unitIndexUnk].unitType) {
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
                                switch (DAT_BuildingsState::instance.buildings[targetIndexUnk].buildingType) {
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
                                if (DAT_UnitsState::instance.units[unitIndexUnk].state.generic == (UnitState)105) {
                                    DAT_UnitsState::instance.units[unitIndexUnk].state.generic
                                        = Map::Units::States::US_MOVE_TO_DESTINATION;
                                }
                                shortScratchUnk
                                    = (short)((int)(DAT_BuildingsState::instance.buildings[targetIndexUnk].widthOrHeight
                                                  * 8)
                                        / 2);
                                DAT_UnitsState::instance.units[unitIndexUnk].shootTargetMicroX
                                    = DAT_BuildingsState::instance.buildings[targetIndexUnk].x * 8 + shortScratchUnk;
                                coordinateUnk = DAT_BuildingsState::instance.buildings[targetIndexUnk].terrainHeightUnk;
                                DAT_UnitsState::instance.units[unitIndexUnk].shootTargetMicroY
                                    = DAT_BuildingsState::instance.buildings[targetIndexUnk].y * 8 + shortScratchUnk;
                                DAT_UnitsState::instance.units[unitIndexUnk].shootTargetZ = coordinateUnk;
                                DAT_UnitsState::instance.units[unitIndexUnk].shootTargetedUnit = -1;
                                DAT_UnitsState::instance.units[unitIndexUnk].targetID_OR_targetBuildingID
                                    = (short)targetIndexUnk;
                                DAT_UnitsState::instance.units[unitIndexUnk]
                                    .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                                    = unitUID;
                            // the UID store above joins the attack-building setup here, as in the original
                            setAttackBuilding:
                                DAT_UnitsState::instance.units[unitIndexUnk].field_0x3c5 = 9;
                                DAT_UnitsState::instance.units[unitIndexUnk].targetingType
                                    = Map::Units::UIT_ATTACK_BUILDING;
                                DAT_UnitsState::instance.units[unitIndexUnk].field_0x3f8 = 0;
                                MACRO_CALL_MEMBER(
                                    Map::Units::UnitsState_Func::makeUnitStopWalkingByClearingPathProgressState,
                                    DAT_UnitsState::ptr)(unitIndexUnk);
                                DAT_UnitsState::instance.units[unitIndexUnk].shootBeforeStop = 10;
                            }
                            break;
                        case Map::Units::UT_S_CATAPULT:
                        case Map::Units::UT_S_TREBUCHET:
                        case Map::Units::UT_S_MANGONEL:
                        case Map::Units::UT_S_BALLISTA:
                        case Map::Units::UT_S_FBALLISTA:
                            if (unitInstructionType == (UnitInstructionType)38
                                || DAT_BuildingsState::instance.buildings[targetIndexUnk].buildingType
                                    == Map::Buildings::BT_PITCHDITCH)
                                break;
                            DAT_UnitsState::instance.units[unitIndexUnk].targetID_OR_targetBuildingID
                                = (short)targetIndexUnk;
                            DAT_UnitsState::instance.units[unitIndexUnk]
                                .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                                = unitUID;
                            goto setAttackBuilding;
                        case Map::Units::UT_S_BATTERINGRAM:
                            if ((DAT_BuildingsState::instance.buildings[targetIndexUnk].buildingType
                                    != Map::Buildings::BT_PITCHDITCH)
                                && (DAT_UnitsState::instance.units[unitIndexUnk]
                                        .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                                    == 4)) {
                                id++;
                                _ramOrHorse++;
                            }
                            break;
                        case Map::Units::UT_E_KNIGHT:
                            if (DAT_BuildingsState::instance.buildings[targetIndexUnk].buildingType
                                != Map::Buildings::BT_PITCHDITCH) {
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
                            if (DAT_BuildingsState::instance.buildings[targetIndexUnk].buildingType
                                != Map::Buildings::BT_PITCHDITCH) {
                                id++;
                            }
                            break;
                        }
                    } while (_unitTribeIndex < this->tribes[tribeID].size);
                }
                if ((((DAT_GameSynchronyState::instance.currentGameMode == Game::GM_SOLITARY)
                         || (DAT_GameState::instance.mapAndTime.skirmishStrongWalls == 0))
                        || (4 < (int)(short)DAT_BuildingsState::instance.buildings[targetIndexUnk].buildingType - 74U))
                    /*
                      Again the melee counter against zero, which the decompiler rendered
                      as `id | x | id != 0`.
                     */
                    && (id != 0)) {
                    _selTargetUnitID1 = this->tribes[tribeID].selectionTargetUnitID;
                    if (unitInstructionType == Map::Units::UIT_ATTACK_BUILDING
                        || unitInstructionType == (UnitInstructionType)38) {
                        unitIndexUnk = (int)DAT_UnitsState::instance.units[_selTargetUnitID1].owner;
                    } else {
                        unitIndexUnk = 0;
                    }
                    MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::pathfindingForAttacksUnk,
                        DAT_PathFindingState::ptr)(tribeID, targetIndexUnk, id,
                        (dword)((int)((short)DAT_TileMapState::instance
                                .PathConnectionLayer[DAT_UnitsState::instance.units[_selTargetUnitID1].tile])),
                        unitIndexUnk);
                    MACRO_CALL_MEMBER(Map::Units::TribesState_Func::sortTribePathDestinationsByCost, this)(
                        tribeID, _ramOrHorse);
                    if ((DAT_PathFindingState::instance.searchQueue.destinationsArray[0].tile2OrAHelper != 0)
                        && (_unitTribeIndex = 0, 0 < this->tribes[tribeID].size)) {
                        id = (int)&DAT_PathFindingState::instance.searchQueue.destinationsArray[0].tile2OrAHelper;
                        do {
                            _unitID = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(
                                tribeID, _unitTribeIndex);
                            _unitTribeIndex++;
                            if (DAT_UnitsState::instance.units[_unitID].logicalState == Map::Units::ULS_NORMAL
                                && DAT_UnitsState::instance.units[_unitID].dying == 0
                                && DAT_UnitsState::instance.units[_unitID].field_0x413 == 0) {
                                memberUnitType = DAT_UnitsState::instance.units[_unitID].unitType;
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
                                    if (DAT_UnitsState::instance.units[_unitID]
                                            .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                                        != 4)
                                        break;
                                    if (accessPointSearchedUnk) {
                                    // three paths share the path-tile read, as in the original
                                    readPathTile:
                                        unitIndexUnk = *(int*)(id - 4);
                                        if (unitIndexUnk == 0)
                                            break;
                                        _destY1 = DAT_ViewportRenderState::instance
                                                      .tileTranslationMatrix_YComponent[unitIndexUnk];
                                        unitUID = unitIndexUnk
                                            - DAT_ViewportRenderState::instance.translationMatrix[_destY1].addXgetTile;
                                        DAT_UnitsState::instance.units[_unitID].targetingType
                                            = ((UnitInstructionType)0);
                                        DAT_UnitsState::instance.units[_unitID].plannedDestinationX = (short)unitUID;
                                        DAT_UnitsState::instance.units[_unitID].plannedDestinationY = _destY1;
                                        if (DAT_UnitsState::instance.units[_unitID].state.generic
                                            == Map::Units::States::US_MELEE_ATTACK) {
                                            DAT_UnitsState::instance.units[_unitID].movementCooldown
                                                = DAT_UnitsState::instance.units[_unitID].movementSpeed * -4;
                                        }
                                        DAT_UnitsState::instance.units[_unitID].state.generic
                                            = Map::Units::States::US_MOVE_TO_DESTINATION;
                                        callResult = MACRO_CALL_MEMBER(
                                            Map::Units::TribesState_Func::isTribeAllAssassins, this)(tribeID);
                                        if (callResult) {
                                            DAT_PathFindingState::instance.allAssassinsUnk = 1;
                                        } else {
                                            DAT_PathFindingState::instance.notAllAssassinsUnk = 1;
                                        }
                                        MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::setDestinationForUnit,
                                            DAT_UnitsState::ptr)(_unitID, (uint)(unitUID), (uint)(_destY1), 0);
                                        DAT_UnitsState::instance.units[_unitID].movementType_OR_targetUnitID = 0;
                                        DAT_PathFindingState::instance.notAllAssassinsUnk = 0;
                                        unitOrTileUnk = *(uint*)id;
                                        DAT_UnitsState::instance.units[_unitID].targetedBuildingTile = unitOrTileUnk;
                                        _tileY5 = DAT_ViewportRenderState::instance
                                                      .tileTranslationMatrix_YComponent[unitOrTileUnk];
                                        DAT_UnitsState::instance.units[_unitID].attackAtTileY = _tileY5;
                                        coordinateUnk = *(short*)id
                                            - (short)DAT_ViewportRenderState::instance.translationMatrix[_tileY5]
                                                  .addXgetTile;
                                        id += 12;
                                    } else {
                                        unitIndexUnk = MACRO_CALL_MEMBER(
                                            Map::Navigation::PathFindingState_Func::findBuildingAccessPoint,
                                            DAT_PathFindingState::ptr)(_unitID, targetIndexUnk, &param_5);
                                        accessPointSearchedUnk = TRUE;
                                        if (unitIndexUnk == 0)
                                            goto readPathTile;
                                        _destY2 = DAT_ViewportRenderState::instance
                                                      .tileTranslationMatrix_YComponent[unitIndexUnk];
                                        unitUID = unitIndexUnk
                                            - DAT_ViewportRenderState::instance.translationMatrix[_destY2].addXgetTile;
                                        callResult
                                            = MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::setDestinationForUnit,
                                                DAT_UnitsState::ptr)(_unitID, (uint)(unitUID), (uint)(_destY2), 0);
                                        if (!callResult)
                                            goto readPathTile;
                                        DAT_UnitsState::instance.units[_unitID].targetingType
                                            = ((UnitInstructionType)0);
                                        DAT_UnitsState::instance.units[_unitID].plannedDestinationX = (short)unitUID;
                                        DAT_UnitsState::instance.units[_unitID].plannedDestinationY = _destY2;
                                        if (DAT_UnitsState::instance.units[_unitID].state.generic
                                            == Map::Units::States::US_MELEE_ATTACK) {
                                            DAT_UnitsState::instance.units[_unitID].movementCooldown
                                                = DAT_UnitsState::instance.units[_unitID].movementSpeed * -4;
                                        }
                                        DAT_UnitsState::instance.units[_unitID].state.generic
                                            = Map::Units::States::US_MOVE_TO_DESTINATION;
                                        DAT_UnitsState::instance.units[_unitID].movementType_OR_targetUnitID = 0;
                                        DAT_PathFindingState::instance.notAllAssassinsUnk = 0;
                                        _tileY6 = DAT_ViewportRenderState::instance
                                                      .tileTranslationMatrix_YComponent[param_5];
                                        DAT_UnitsState::instance.units[_unitID].targetedBuildingTile = param_5;
                                        DAT_UnitsState::instance.units[_unitID].attackAtTileY = _tileY6;
                                        coordinateUnk = (short)param_5
                                            - (short)DAT_ViewportRenderState::instance.translationMatrix[_tileY6]
                                                  .addXgetTile;
                                    }
                                    DAT_UnitsState::instance.units[_unitID].attackAtTileX = coordinateUnk;
                                    break;
                                }
                            }
                            if (this->tribes[tribeID].size <= _unitTribeIndex) {
                                return TRUE;
                            }
                        } while (true);
                    }
                }
                break;
            case Map::Units::UIT_ATTACK_WALL:
            case ((UnitInstructionType)35):
            case ((UnitInstructionType)37):
                _unitTribeIndex = 0;
                id = 0;
                this->tribes[tribeID].isRallyingUnk = 0;
                if (0 < _tribeSize) {
                    do {
                        unitOrTileUnk = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(
                            tribeID, _unitTribeIndex);
                        _unitTribeIndex++;
                        if (DAT_UnitsState::instance.units[unitOrTileUnk].logicalState != Map::Units::ULS_NORMAL
                            || DAT_UnitsState::instance.units[unitOrTileUnk].dying != 0
                            || DAT_UnitsState::instance.units[unitOrTileUnk].field_0x413 != 0)
                            continue;
                        DAT_UnitsState::instance.units[unitOrTileUnk]._someX_2 = 0;
                        DAT_UnitsState::instance.units[unitOrTileUnk]._someY_2 = 0;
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
                        switch (DAT_UnitsState::instance.units[unitOrTileUnk].unitType) {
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
                                id++;
                            }
                            break;
                        case Map::Units::UT_S_CATAPULT:
                        case Map::Units::UT_S_TREBUCHET:
                        case Map::Units::UT_S_MANGONEL:
                        case Map::Units::UT_S_BALLISTA:
                        case Map::Units::UT_S_FBALLISTA:
                            if (unitInstructionType != (UnitInstructionType)37) {
                                _tileY7 = DAT_ViewportRenderState::instance
                                              .tileTranslationMatrix_YComponent[targetIndexUnk];
                                DAT_UnitsState::instance.units[unitOrTileUnk].targetID_OR_targetBuildingID
                                    = (short)targetIndexUnk;
                                DAT_UnitsState::instance.units[unitOrTileUnk]
                                    .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                                    = unitUID;
                                DAT_UnitsState::instance.units[unitOrTileUnk].attackAtTileY = _tileY7;
                                DAT_UnitsState::instance.units[unitOrTileUnk].attackAtTileX = (short)targetIndexUnk
                                    - (short)DAT_ViewportRenderState::instance.translationMatrix[_tileY7].addXgetTile;
                                DAT_UnitsState::instance.units[unitOrTileUnk].field_0x3c5 = 23;
                                DAT_UnitsState::instance.units[unitOrTileUnk].targetingType
                                    = Map::Units::UIT_ATTACK_WALL;
                                MACRO_CALL_MEMBER(
                                    Map::Units::UnitsState_Func::makeUnitStopWalkingByClearingPathProgressState,
                                    DAT_UnitsState::ptr)(unitOrTileUnk);
                                DAT_UnitsState::instance.units[unitOrTileUnk].shootBeforeStop = 10;
                            }
                            break;
                        case Map::Units::UT_S_TOWER:
                            valueUnk = MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::findFreeTileNearby,
                                DAT_UnitsState::ptr)(unitOrTileUnk, (uint)(targetIndexUnk));
                            if (valueUnk != 0) {
                                MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::setDestinationForUnit,
                                    DAT_UnitsState::ptr)(unitOrTileUnk,
                                    (uint)(valueUnk
                                        - DAT_ViewportRenderState::instance
                                            .translationMatrix[DAT_ViewportRenderState::instance
                                                    .tileTranslationMatrix_YComponent[valueUnk]]
                                            .addXgetTile),
                                    (uint)(DAT_ViewportRenderState::instance
                                            .tileTranslationMatrix_YComponent[valueUnk]),
                                    0);
                                _tileY8 = DAT_ViewportRenderState::instance
                                              .tileTranslationMatrix_YComponent[targetIndexUnk];
                                DAT_UnitsState::instance.units[unitOrTileUnk].targetingType
                                    = Map::Units::UIT_ATTACK_WALL;
                                DAT_UnitsState::instance.units[unitOrTileUnk].state.generic
                                    = Map::Units::States::US_MOVE_TO_DESTINATION;
                                DAT_UnitsState::instance.units[unitOrTileUnk].targetID_OR_targetBuildingID
                                    = (short)targetIndexUnk;
                                DAT_UnitsState::instance.units[unitOrTileUnk].targetedBuildingTile = targetIndexUnk;
                                DAT_UnitsState::instance.units[unitOrTileUnk].digTileTarget = valueUnk;
                                DAT_UnitsState::instance.units[unitOrTileUnk].attackAtTileY = _tileY8;
                                DAT_UnitsState::instance.units[unitOrTileUnk].attackAtTileX = (short)targetIndexUnk
                                    - (short)DAT_ViewportRenderState::instance.translationMatrix[_tileY8].addXgetTile;
                            }
                            break;
                        case Map::Units::UT_S_BATTERINGRAM:
                            if (DAT_UnitsState::instance.units[unitOrTileUnk]
                                    .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                                != 4) {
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
                            id++;
                            break;
                        }
                    } while (_unitTribeIndex < this->tribes[tribeID].size);
                }
                if ((DAT_GameSynchronyState::instance.currentGameMode != Game::GM_SOLITARY)
                    && (DAT_GameState::instance.mapAndTime.skirmishStrongWalls != 0)) {
                    id = savedValueUnk;
                }
                /*
                  The melee counter against zero again, as at the two sites above.
                 */
                if (id != 0) {
                    _selTargetUnitID2 = this->tribes[tribeID].selectionTargetUnitID;
                    if (unitInstructionType == Map::Units::UIT_ATTACK_WALL
                        || unitInstructionType == (UnitInstructionType)37) {
                        shortScratchUnk = DAT_UnitsState::instance.units[_selTargetUnitID2].facingDirection;
                        unitIndexUnk = (int)DAT_UnitsState::instance.units[_selTargetUnitID2].owner;
                    } else {
                        shortScratchUnk = DAT_UnitsState::instance.units[_selTargetUnitID2].facingDirection;
                        unitIndexUnk = 0;
                    }
                    MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::
                                          findFreeSpaceNextToEnemyDefensiveStructureInSameAreaWithinDistance,
                        DAT_PathFindingState::ptr)(targetIndexUnk, id,
                        (int)((short)DAT_TileMapState::instance
                                .PathConnectionLayer[DAT_UnitsState::instance.units[_selTargetUnitID2].tile]),
                        unitIndexUnk, 0, (int)(shortScratchUnk));
                    MACRO_CALL_MEMBER(Map::Units::TribesState_Func::sortTribePathDestinationsByCost, this)(
                        tribeID, _ramOrHorse);
                    if ((DAT_PathFindingState::instance.searchQueue.destinationsArray[0].tile2OrAHelper != 0)
                        && (unitIndexUnk = 0, 0 < this->tribes[tribeID].size)) {
                        id = (int)&DAT_PathFindingState::instance.searchQueue.destinationsArray[0].tile2OrAHelper;
                        do {
                            int const _unitID_attackWall = MACRO_CALL_MEMBER(
                                Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(tribeID, unitIndexUnk);
                            unitIndexUnk++;
                            if (DAT_UnitsState::instance.units[_unitID_attackWall].logicalState
                                    == Map::Units::ULS_NORMAL
                                && DAT_UnitsState::instance.units[_unitID_attackWall].dying == 0
                                && DAT_UnitsState::instance.units[_unitID_attackWall].field_0x413 == 0) {
                                memberUnitType = DAT_UnitsState::instance.units[_unitID_attackWall].unitType;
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
                                    if (DAT_GameSynchronyState::instance.currentGameMode != Game::GM_SOLITARY
                                        && DAT_GameState::instance.mapAndTime.skirmishStrongWalls != 0) {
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
                                        if (DAT_UnitsState::instance.units[_unitID_attackWall]
                                                .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                                            != 4)
                                            break;
                                        if (!accessPointSearchedUnk) {
                                            accessPointSearchedUnk = TRUE;
                                            pathTileUnk
                                                = MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::
                                                                        findUnitPreferredOrientationBasedConnectedTile,
                                                    DAT_PathFindingState::ptr)(_unitID_attackWall, targetIndexUnk);
                                            if (pathTileUnk != 0) {
                                                _destY3 = DAT_ViewportRenderState::instance
                                                              .tileTranslationMatrix_YComponent[pathTileUnk];
                                                unitUID = pathTileUnk
                                                    - DAT_ViewportRenderState::instance.translationMatrix[_destY3]
                                                          .addXgetTile;
                                                callResult = MACRO_CALL_MEMBER(
                                                    Map::Units::UnitsState_Func::setDestinationForUnit,
                                                    DAT_UnitsState::ptr)(
                                                    _unitID_attackWall, (uint)(unitUID), (uint)(_destY3), 0);
                                                if (callResult) {
                                                    DAT_UnitsState::instance.units[_unitID_attackWall].targetingType
                                                        = ((UnitInstructionType)0);
                                                    DAT_UnitsState::instance.units[_unitID_attackWall]
                                                        .plannedDestinationX = (short)unitUID;
                                                    DAT_UnitsState::instance.units[_unitID_attackWall]
                                                        .plannedDestinationY = _destY3;
                                                    if (DAT_UnitsState::instance.units[_unitID_attackWall].state.generic
                                                        == Map::Units::States::US_MELEE_ATTACK) {
                                                        DAT_UnitsState::instance.units[_unitID_attackWall]
                                                            .movementCooldown
                                                            = DAT_UnitsState::instance.units[_unitID_attackWall]
                                                                  .movementSpeed
                                                            * -4;
                                                    }
                                                    DAT_UnitsState::instance.units[_unitID_attackWall].state.generic
                                                        = Map::Units::States::US_MOVE_TO_DESTINATION;
                                                    DAT_UnitsState::instance.units[_unitID_attackWall]
                                                        .movementType_OR_targetUnitID = 0;
                                                    DAT_PathFindingState::instance.notAllAssassinsUnk = 0;
                                                    _tileY9 = DAT_ViewportRenderState::instance
                                                                  .tileTranslationMatrix_YComponent[targetIndexUnk];
                                                    DAT_UnitsState::instance.units[_unitID_attackWall]
                                                        .targetedBuildingTile = targetIndexUnk;
                                                    DAT_UnitsState::instance.units[_unitID_attackWall].attackAtTileY
                                                        = _tileY9;
                                                    DAT_UnitsState::instance.units[_unitID_attackWall].attackAtTileX
                                                        = (short)targetIndexUnk
                                                        - (short)DAT_ViewportRenderState::instance
                                                              .translationMatrix[_tileY9]
                                                              .addXgetTile;
                                                    break;
                                                }
                                            }
                                        }
                                    }
                                    pathTileUnk = *(int*)(id - 4);
                                    if (pathTileUnk != 0) {
                                        _destY4 = DAT_ViewportRenderState::instance
                                                      .tileTranslationMatrix_YComponent[pathTileUnk];
                                        unitOrTileUnk = pathTileUnk
                                            - DAT_ViewportRenderState::instance.translationMatrix[_destY4].addXgetTile;
                                        DAT_UnitsState::instance.units[_unitID_attackWall].targetingType
                                            = ((UnitInstructionType)0);
                                        DAT_UnitsState::instance.units[_unitID_attackWall].plannedDestinationX
                                            = (short)unitOrTileUnk;
                                        DAT_UnitsState::instance.units[_unitID_attackWall].plannedDestinationY
                                            = _destY4;
                                        DAT_PathFindingState::instance.notAllAssassinsUnk = 1;
                                        if (DAT_UnitsState::instance.units[_unitID_attackWall].state.generic
                                            == Map::Units::States::US_MELEE_ATTACK) {
                                            DAT_UnitsState::instance.units[_unitID_attackWall].movementCooldown
                                                = DAT_UnitsState::instance.units[_unitID_attackWall].movementSpeed * -4;
                                        }
                                        DAT_UnitsState::instance.units[_unitID_attackWall].state.generic
                                            = Map::Units::States::US_MOVE_TO_DESTINATION;
                                        MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::setDestinationForUnit,
                                            DAT_UnitsState::ptr)(_unitID_attackWall, unitOrTileUnk, (uint)(_destY4), 0);
                                        DAT_PathFindingState::instance.notAllAssassinsUnk = 0;
                                        unitOrTileUnk = *(uint*)id;
                                        coordinateUnk = *(short*)id;
                                        DAT_UnitsState::instance.units[_unitID_attackWall].movementType_OR_targetUnitID
                                            = 0;
                                        DAT_UnitsState::instance.units[_unitID_attackWall].targetedBuildingTile
                                            = unitOrTileUnk;
                                        shortScratchUnk = DAT_ViewportRenderState::instance
                                                              .tileTranslationMatrix_YComponent[unitOrTileUnk];
                                        DAT_UnitsState::instance.units[_unitID_attackWall].attackAtTileY
                                            = shortScratchUnk;
                                        id += 12;
                                        DAT_UnitsState::instance.units[_unitID_attackWall].attackAtTileX = coordinateUnk
                                            - (short)DAT_ViewportRenderState::instance
                                                  .translationMatrix[shortScratchUnk]
                                                  .addXgetTile;
                                    }
                                }
                            }
                            if (this->tribes[tribeID].size <= unitIndexUnk) {
                                return TRUE;
                            }
                        } while (true);
                    }
                }
                break;
            case Map::Units::UIT_SET_LADDER:
                unitIndexUnk = 0;
                id = 0;
                this->tribes[tribeID].isRallyingUnk = 0;
                if (0 < _tribeSize) {
                    do {
                        int const _unitID_setLadder = MACRO_CALL_MEMBER(
                            Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(tribeID, unitIndexUnk);
                        unitIndexUnk++;
                        if (DAT_UnitsState::instance.units[_unitID_setLadder].logicalState == Map::Units::ULS_NORMAL
                            && DAT_UnitsState::instance.units[_unitID_setLadder].dying == 0
                            && DAT_UnitsState::instance.units[_unitID_setLadder].unitType == Map::Units::UT_E_LADDER) {
                            id++;
                            DAT_UnitsState::instance.units[_unitID_setLadder]._someX_2 = 0;
                            DAT_UnitsState::instance.units[_unitID_setLadder]._someY_2 = 0;
                        }
                    } while (unitIndexUnk < this->tribes[tribeID].size);
                    /*
                      The melee counter against zero, as at the first site.
                     */
                    if (id != 0) {
                        _selTargetUnitID3 = this->tribes[tribeID].selectionTargetUnitID;
                        MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::
                                              populateDestinationsArrayWithWallTileAndFreeTilePairInSameArea,
                            DAT_PathFindingState::ptr)(targetIndexUnk, id,
                            (dword)((int)((short)DAT_TileMapState::instance
                                    .PathConnectionLayer[DAT_UnitsState::instance.units[_selTargetUnitID3].tile])),
                            (int)(DAT_UnitsState::instance.units[_selTargetUnitID3].owner));
                        MACRO_CALL_MEMBER(Map::Units::TribesState_Func::sortTribePathDestinationsByCost, this)(
                            tribeID, 0);
                        if ((DAT_PathFindingState::instance.searchQueue.destinationsArray[0].tile2OrAHelper != 0)
                            && (targetIndexUnk = 0, 0 < this->tribes[tribeID].size)) {
                            entryField
                                = &DAT_PathFindingState::instance.searchQueue.destinationsArray[0].tile2OrAHelper;
                            do {
                                _laddermanID = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getUnitIDForIndexInTribe,
                                    this)(tribeID, targetIndexUnk);
                                targetIndexUnk++;
                                if (DAT_UnitsState::instance.units[_laddermanID].logicalState == Map::Units::ULS_NORMAL
                                    && DAT_UnitsState::instance.units[_laddermanID].dying == 0
                                    && DAT_UnitsState::instance.units[_laddermanID].unitType == Map::Units::UT_E_LADDER
                                    && (_freeTile = ((PathHelper12*)(entryField - 1))->tile1, _freeTile != 0)) {
                                    /*
                                      set ladder men destination to free id next to defensive structure
                                     */
                                    _freeTileY
                                        = DAT_ViewportRenderState::instance.tileTranslationMatrix_YComponent[_freeTile];
                                    _freeTileX = _freeTile
                                        - DAT_ViewportRenderState::instance.translationMatrix[_freeTileY].addXgetTile;
                                    DAT_UnitsState::instance.units[_laddermanID].targetingType
                                        = ((UnitInstructionType)0);
                                    DAT_UnitsState::instance.units[_laddermanID].plannedDestinationX
                                        = (short)_freeTileX;
                                    DAT_UnitsState::instance.units[_laddermanID].plannedDestinationY = _freeTileY;
                                    DAT_PathFindingState::instance.notAllAssassinsUnk = 1;
                                    if (DAT_UnitsState::instance.units[_laddermanID].state.generic
                                        == Map::Units::States::US_MELEE_ATTACK) {
                                        DAT_UnitsState::instance.units[_laddermanID].movementCooldown
                                            = DAT_UnitsState::instance.units[_laddermanID].movementSpeed * -4;
                                    }
                                    DAT_UnitsState::instance.units[_laddermanID].state.generic
                                        = (ushort)(*entryField != 0) * 2 + Map::Units::States::US_MOVE_TO_DESTINATION;
                                    MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::setDestinationForUnit,
                                        DAT_UnitsState::ptr)(_laddermanID, _freeTileX, (uint)(_freeTileY), 0);
                                    DAT_PathFindingState::instance.notAllAssassinsUnk = 0;
                                    /*
                                      One local: the decompiler read the same `*entryField`
                                      into two.
                                     */
                                    _defensiveTile1 = *entryField;
                                    /*
                                      set ladder man ladder target id
                                     */
                                    DAT_UnitsState::instance.units[_laddermanID].targetedBuildingTile = _defensiveTile1;
                                    _tileY10 = DAT_ViewportRenderState::instance
                                                   .tileTranslationMatrix_YComponent[_defensiveTile1];
                                    DAT_UnitsState::instance.units[_laddermanID].attackAtTileY = _tileY10;
                                    entryField += 3;
                                    DAT_UnitsState::instance.units[_laddermanID].attackAtTileX = (short)_defensiveTile1
                                        - (short)DAT_ViewportRenderState::instance.translationMatrix[_tileY10]
                                              .addXgetTile;
                                }
                            } while (targetIndexUnk < this->tribes[tribeID].size);
                            return TRUE;
                        }
                    }
                }
                break;
            case Map::Units::UIT_FILL_MOAT:
                _targetArea = DAT_TileMapState::instance.PathConnectionLayer
                                  [DAT_UnitsState::instance.units[this->tribes[tribeID].selectionTargetUnitID].tile];
                this->tribes[tribeID].isRallyingUnk = 0;
                if ((int)(short)_targetArea != 0) {
                    targetIndexUnk
                        = MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::canNavigateFunctionReturnsArea,
                            DAT_PathFindingState::ptr)(this->tribes[tribeID].owner, (dword)((int)((short)_targetArea)),
                            (uint)(id), (uint)(unitUID));
                    if (targetIndexUnk == 0) {
                        return TRUE;
                    }
                    unitUID = DAT_PathFindingState::instance.climbY;
                    unitOrTileUnk = DAT_PathFindingState::instance.climbX;
                }
            case Map::Units::UIT_DIG_MOAT:
                targetIndexUnk = unitUID;
                unitIndexUnk = 0;
                this->tribes[tribeID].isRallyingUnk = 0;
                MACRO_CALL_MEMBER(Map::Units::TribesState_Func::giveUnitSelectionMoveInstructionNoMatchedSpeed, this)(
                    tribeID, unitOrTileUnk, (uint)(unitUID), 0, 1);
                if (0 < this->tribes[tribeID].size) {
                    do {
                        int const _unitID_digMoat = MACRO_CALL_MEMBER(
                            Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(tribeID, unitIndexUnk);
                        unitIndexUnk++;
                        if ((DAT_UnitsState::instance.units[_unitID_digMoat].logicalState == Map::Units::ULS_NORMAL)
                            && (DAT_UnitsState::instance.units[_unitID_digMoat].dying == 0)) {
                            switch (DAT_UnitsState::instance.units[_unitID_digMoat].unitType) {
                            case Map::Units::UT_E_ARCHER:
                            case Map::Units::UT_E_SPEAR:
                            case Map::Units::UT_E_PIKE:
                            case Map::Units::UT_E_MACE:
                            case Map::Units::UT_E_ENGINEER:
                            case Map::Units::UT_A_SLAVE:
                                if (DAT_UnitsState::instance.units[_unitID_digMoat].state.generic == (UnitState)105) {
                                    DAT_UnitsState::instance.units[_unitID_digMoat].state.generic
                                        = Map::Units::States::US_MOVE_TO_DESTINATION;
                                }
                                DAT_UnitsState::instance.units[_unitID_digMoat].targetingType
                                    = (undefined2)unitInstructionType;
                                DAT_UnitsState::instance.units[_unitID_digMoat].attackAtTileX = (short)unitOrTileUnk;
                                DAT_UnitsState::instance.units[_unitID_digMoat].attackAtTileY = (short)targetIndexUnk;
                                DAT_UnitsState::instance.units[_unitID_digMoat].targetX = (short)id;
                                DAT_UnitsState::instance.units[_unitID_digMoat].targetY
                                    = (UnitStateShort)_param_4_unitUID_Y_copy;
                                DAT_UnitsState::instance.units[_unitID_digMoat].targetedBuildingTile = 0;
                                DAT_UnitsState::instance.units[_unitID_digMoat].movementType_OR_targetUnitID = 0;
                                DAT_UnitsState::instance.units[_unitID_digMoat]._someX_2 = 0;
                                DAT_UnitsState::instance.units[_unitID_digMoat]._someY_2 = 0;
                            }
                        }
                    } while (unitIndexUnk < this->tribes[tribeID].size);
                    return TRUE;
                }
                break;
            case Map::Units::UIT_CONSTRUCT_SIEGE_EQUIPMENTOIL_DUTYENGINEERRELATED:
                int _buildingUID;
                this->tribes[tribeID].isRallyingUnk = 0;
                _y = DAT_BuildingsState::instance.buildings[id].buildingEntryY;
                _x = DAT_BuildingsState::instance.buildings[id].buildingEntryX;
                _unitTribeIndex = 0;
                callResult = MACRO_CALL_MEMBER(
                    Rendering::ViewportRenderState_Func::xyAreValid, DAT_ViewportRenderState::ptr)((int)_x, (uint)(_y));
                if (!callResult) {
                    return FALSE;
                }
                param_5 = (int)(short)DAT_TileMapState::instance
                              .PathConnectionLayer[DAT_ViewportRenderState::instance.translationMatrix[_y].addXgetTile
                                  + (int)_x];
                unitUID = MACRO_CALL_MEMBER(Map::Buildings::BuildingsState_Func::getRequiredEngineersCount,
                    DAT_BuildingsState::ptr)(targetIndexUnk);
                /*
                  `unitUID | unitUID != 0` is only ever truthy when unitUID is non-zero,
                  so this is that test written three ways at once - the same decompiler
                  artifact as the counter below, but harmless here.
                 */
                if ((unitUID != 0
                        || (DAT_BuildingsState::instance.buildings[targetIndexUnk].buildingType
                            == Map::Buildings::BT_OILSMELTER))
                    && 0 < this->tribes[tribeID].size) {
                    do {
                        unitOrTileUnk = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(
                            tribeID, _unitTribeIndex);
                        unitIndexUnk = _unitTribeIndex + 1;
                        if (DAT_UnitsState::instance.units[unitOrTileUnk].logicalState == Map::Units::ULS_NORMAL
                            && DAT_UnitsState::instance.units[unitOrTileUnk].dying == 0
                            && DAT_UnitsState::instance.units[unitOrTileUnk].unitType == Map::Units::UT_E_ENGINEER
                            && (unitState = DAT_UnitsState::instance.units[unitOrTileUnk].state.generic,
                                unitState != (Map::Units::States::US_STAND_UPUnk | Map::Units::States::US_IDLEUnk)
                                    && (unitState != ((UnitState)10)))
                            && unitState != Map::Units::States::US_SIT_DOWNUnk
                            && unitState
                                != (Map::Units::States::US_STAND_UPUnk | Map::Units::States::US_RELOAD_WEAPONUnk)
                            && unitState != (Map::Units::States::US_STAND_UPUnk | Map::Units::States::US_AIM_WEAPONUnk)
                            && unitState != (Map::Units::States::US_STAND_UPUnk | Map::Units::States::US_FIRE_WEAPONUnk)
                            && unitState
                                != (Map::Units::States::US_STAND_UPUnk | Map::Units::States::US_LOOK_AROUNDUnk)) {
                            DAT_UnitsState::instance.units[unitOrTileUnk]._someX_2 = 0;
                            DAT_UnitsState::instance.units[unitOrTileUnk]._someY_2 = 0;
                            entryAccessible = MACRO_CALL_MEMBER(
                                Map::Buildings::BuildingsState_Func::resolveBuildingEntryAccessibility,
                                DAT_BuildingsState::ptr)(targetIndexUnk, 1,
                                (int)(DAT_UnitsState::instance.units[unitOrTileUnk].x),
                                (int)(DAT_UnitsState::instance.units[unitOrTileUnk].y));
                            /*
                              The `entryAccessibleUpper` reassembly of the upper three bytes stays,
                              although it is a decompiler artifact: 0x421be0 really returns
                              0, 1 or 2 in the whole of EAX (0x421d4f sets ECX to 1 or 2),
                              and the original's test is `test eax, eax`. Our header
                              declares the callee `char`, so a plain `entryAccessible != 0` tests only
                              AL and costs 1.7 points (27.9% -> 26.2%). Fixing it properly
                              means giving BuildingsState::resolveBuildingEntryAccessibility
                              an `int` return, which is outside this namespace.
                             */
                            if (((((uint)(entryAccessibleUpper) & 0xffffff) << 8) | (uint)(byte)(entryAccessible)) != 0
                                && (_buildingUID = MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::
                                                                         calculateCanPlayerUnitsNavigateToAreaFromArea,
                                        DAT_PathFindingState::ptr)(
                                        (int)DAT_UnitsState::instance.units[unitOrTileUnk].owner,
                                        (dword)((int)(param_5)),
                                        (dword)((int)((short)DAT_TileMapState::instance.PathConnectionLayer
                                                [DAT_UnitsState::instance.units[unitOrTileUnk].tile])),
                                        0),
                                    _buildingUID != 0)) {
                                coordinateUnk = DAT_BuildingsState::instance.buildings[targetIndexUnk].buildingEntryY;
                                shortScratchUnk = DAT_BuildingsState::instance.buildings[targetIndexUnk].buildingEntryX;
                                _buildingUID = DAT_BuildingsState::instance.buildings[targetIndexUnk].uid;
                                DAT_UnitsState::instance.units[unitOrTileUnk].targetID_OR_targetBuildingID
                                    = (short)targetIndexUnk;
                                DAT_UnitsState::instance.units[unitOrTileUnk].targetUID = _buildingUID;
                                MACRO_CALL_MEMBER(
                                    Map::Units::UnitsState_Func::setDestinationForUnit, DAT_UnitsState::ptr)(
                                    unitOrTileUnk, (uint)(shortScratchUnk), (uint)(coordinateUnk), 0);
                                if (DAT_BuildingsState::instance.buildings[targetIndexUnk].buildingType
                                    == Map::Buildings::BT_OILSMELTER) {
                                    DAT_UnitsState::instance.units[unitOrTileUnk].state.generic
                                        = Map::Units::States::US_STAND_UPUnk | Map::Units::States::US_IDLEUnk;
                                    DAT_UnitsState::instance.units[unitOrTileUnk].workplaceBuildingID_1
                                        = (short)targetIndexUnk;
                                } else {
                                    DAT_UnitsState::instance.units[unitOrTileUnk].state.generic
                                        = Map::Units::States::US_STAND_UPUnk;
                                    DAT_UnitsState::instance.units[unitOrTileUnk].resourceToDeposit = 0;
                                    MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::deselectUnit, DAT_UnitsState::ptr)(
                                        unitOrTileUnk);
                                    MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::clearOrDeselectUnitFromSelection,
                                        DAT_UnitsState::ptr)(this->tribes[tribeID].owner, unitOrTileUnk, 0);
                                    unitUID--;
                                    unitIndexUnk = _unitTribeIndex;
                                    if (unitUID == 0) {
                                        return TRUE;
                                    }
                                }
                            }
                        }
                        _unitTribeIndex = unitIndexUnk;
                    } while (_unitTribeIndex < this->tribes[tribeID].size);
                    return TRUE;
                }
                break;
            case Map::Units::UIT_MAN_SIEGE_EQUIPMENT:
                int _siegeCrewIndex;
                /*
                  manning siege equipment?
                 */
                this->tribes[tribeID].isRallyingUnk = 0;
                if (DAT_UnitsState::instance.units[id].uid == unitUID
                    && (unitUID = MACRO_CALL_MEMBER(
                            Map::Units::UnitsState_Func::getRemainingRequiredEngineers, DAT_UnitsState::ptr)(id),
                        unitUID != 0)
                    && (unitIndexUnk = 0, 0 < this->tribes[tribeID].size)) {
                    do {
                        unitOrTileUnk = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(
                            tribeID, unitIndexUnk);
                        _siegeCrewIndex = unitIndexUnk + 1;
                        if (DAT_UnitsState::instance.units[unitOrTileUnk].logicalState == Map::Units::ULS_NORMAL
                            && DAT_UnitsState::instance.units[unitOrTileUnk].dying == 0
                            && DAT_UnitsState::instance.units[unitOrTileUnk].unitType == Map::Units::UT_E_ENGINEER) {
                            DAT_UnitsState::instance.units[targetIndexUnk]._someX_2 = 0;
                            DAT_UnitsState::instance.units[targetIndexUnk]._someY_2 = 0;
                            param_5 = (int)(short)DAT_TileMapState::instance
                                          .PathConnectionLayer[DAT_UnitsState::instance.units[unitOrTileUnk].tile];
                            unitInstructionType = ((UnitInstructionType)0);
                            do {
                                _siegeCrewIndex = (int)DAT_UnitsState::instance.units[targetIndexUnk]
                                                      .digTileY__OR__countLifeCycleEngineersSentToManSiegeEngine;
                                x = (int)
                                        DAT_AttackInfoDefinedData::instance.SiegeCrewPositionOffsets[_siegeCrewIndex][0]
                                    + (int)DAT_UnitsState::instance.units[targetIndexUnk].x;
                                y = (int)
                                        DAT_AttackInfoDefinedData::instance.SiegeCrewPositionOffsets[_siegeCrewIndex][1]
                                    + (int)DAT_UnitsState::instance.units[targetIndexUnk].y;
                                valueUnk = (_siegeCrewIndex + 1) % 16;
                                DAT_UnitsState::instance.units[targetIndexUnk]
                                    .digTileY__OR__countLifeCycleEngineersSentToManSiegeEngine = (short)valueUnk;
                                callResult = MACRO_CALL_MEMBER(Rendering::ViewportRenderState_Func::xyAreValid,
                                    DAT_ViewportRenderState::ptr)(x, y);
                                if (callResult) {
                                    _siegeCrewIndex
                                        = DAT_ViewportRenderState::instance.translationMatrix[y].addXgetTile + x;
                                    _param_4_unitUID_Y_copy
                                        = (dword)(short)DAT_TileMapState::instance.PathConnectionLayer[_siegeCrewIndex];
                                    valueUnk = MACRO_CALL_MEMBER(Map::TileMapState_Func::getTotalHeightAtTile,
                                        DAT_TileMapState::ptr)(_siegeCrewIndex);
                                    valueUnk = ((int)DAT_UnitsState::instance.units[targetIndexUnk].buildingHeight
                                                   + (int)DAT_UnitsState::instance.units[targetIndexUnk]
                                                       .terrainOrClimbHeight)
                                        - valueUnk;
                                    if (((int)valueUnk < 0 ? -(int)valueUnk : (int)valueUnk) <= 16
                                        && (_siegeCrewIndex
                                            = MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::
                                                                    calculateCanPlayerUnitsNavigateToAreaFromArea,
                                                DAT_PathFindingState::ptr)(
                                                (int)DAT_UnitsState::instance.units[targetIndexUnk].owner,
                                                (dword)((int)(param_5)), (dword)((int)(_param_4_unitUID_Y_copy)), 0),
                                            _siegeCrewIndex != 0))
                                        break;
                                }
                                unitInstructionType = (UnitInstructionType)(unitInstructionType + 1);
                            } while ((int)unitInstructionType < 16);
                            MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::setDestinationForUnit, DAT_UnitsState::ptr)(
                                unitOrTileUnk, x, y, 0);
                            DAT_UnitsState::instance.units[unitOrTileUnk].state.generic
                                = Map::Units::States::US_MOVE_TO_DESTINATION;
                            DAT_UnitsState::instance.units[unitOrTileUnk].targetingType
                                = Map::Units::UIT_MAN_SIEGE_EQUIPMENT;
                            DAT_UnitsState::instance.units[unitOrTileUnk]
                                .targetedUnitID__OR__engineerMannedSiegeEngineRef = (short)id;
                            DAT_UnitsState::instance.units[unitOrTileUnk].resourceToDeposit = 0;
                            MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::deselectUnit, DAT_UnitsState::ptr)(
                                unitOrTileUnk);
                            MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::clearOrDeselectUnitFromSelection,
                                DAT_UnitsState::ptr)(this->tribes[tribeID].owner, unitOrTileUnk, 0);
                            unitUID--;
                            _siegeCrewIndex = unitIndexUnk;
                            if (unitUID == 0) {
                                return TRUE;
                            }
                        }
                        unitIndexUnk = _siegeCrewIndex;
                        if (this->tribes[tribeID].size <= _siegeCrewIndex) {
                            return TRUE;
                        }
                    } while (true);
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
                _param_4_unitUID_Y_copy = param_5 != 0 ? 16 : 0;
                param_5 = (int)SEC_RNG::instance.currentNumber2 & 0x8000000f;
                if (param_5 < 0) {
                    param_5 = (param_5 - 1U | 0xfffffff0) + 1;
                }
                MACRO_CALL_MEMBER(Random::RNG_Func::nextRandomNumber2, SEC_RNG::ptr)();
                if (DAT_UnitsState::instance.units[targetIndexUnk].uid == unitUID) {
                    DAT_UnitsState::instance.units[targetIndexUnk].state.generic
                        = Map::Units::States::US_FIRE_WEAPONUnk;
                    unitInstructionType = ((UnitInstructionType)0);
                    if (0 < DAT_UnitsState::instance.units[targetIndexUnk]
                            .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300) {
                        short* _crew = DAT_UnitsState::instance.units[targetIndexUnk].manningEngineerRef;
                        do {
                            _unitID_0x11 = (int)*_crew;
                            *_crew = 0;
                            DAT_UnitsState::instance.units[_unitID_0x11].field_0x3c0 = 0;
                            DAT_UnitsState::instance.units[_unitID_0x11].field_0x3bc = 0;
                            DAT_UnitsState::instance.units[_unitID_0x11].animationCycleNumber = 0;
                            DAT_UnitsState::instance.units[_unitID_0x11].state.generic
                                = Map::Units::States::US_JESTER_ROAM_TO;
                            DAT_UnitsState::instance.units[_unitID_0x11].disappearFadeAlphaCountdown = 32;
                            DAT_UnitsState::instance.units[_unitID_0x11].engineerManningSiegeStateRef_checkType = 254;
                            DAT_UnitsState::instance.units[_unitID_0x11].cachedState
                                = (UnitStateShort)_param_4_unitUID_Y_copy;
                            memberUnitType = DAT_UnitsState::instance.units[targetIndexUnk].unitType;
                            if ((memberUnitType == Map::Units::UT_S_MANGONEL)
                                || (memberUnitType == Map::Units::UT_S_BALLISTA)) {
                                DAT_UnitsState::instance.units[_unitID_0x11].goToRallyPoint = 1;
                            }
                            DAT_UnitsState::instance.units[_unitID_0x11].updateTickTracker = 0;
                            DAT_UnitsState::instance.units[_unitID_0x11].field_0x58 = 1;
                            unitUID = 0;
                        // the crew setup is entered again from below for the next crew slot, as in the original
                        placeSiegeCrew:
                            do {
                                valueUnk = (int)DAT_AttackInfoDefinedData::instance.SiegeCrewPositionOffsets[param_5][0]
                                    + (int)DAT_UnitsState::instance.units[targetIndexUnk].x;
                                unitOrTileUnk
                                    = (int)DAT_AttackInfoDefinedData::instance.SiegeCrewPositionOffsets[param_5][1]
                                    + (int)DAT_UnitsState::instance.units[targetIndexUnk].y;
                                param_5 = param_5 + 1U & 0x8000000f;
                                if (param_5 < 0) {
                                    param_5 = (param_5 - 1U | 0xfffffff0) + 1;
                                }
                                MACRO_CALL_MEMBER(
                                    Map::Navigation::PathFindingState_Func::findWalkableTileThatDoesNotContainUnit,
                                    DAT_PathFindingState::ptr)(id, valueUnk, unitOrTileUnk, 1);
                                if (DAT_PathFindingState::instance.ALG_ResultTile == 0) {
                                    MACRO_CALL_MEMBER(
                                        Map::Navigation::PathFindingState_Func::findWalkableTileThatDoesNotContainUnit,
                                        DAT_PathFindingState::ptr)(id, valueUnk, unitOrTileUnk, 0);
                                    _spawnX = DAT_PathFindingState::instance.ALG_ResultX;
                                    _spawnY = DAT_PathFindingState::instance.ALG_ResultY;
                                    unitIndexUnk = DAT_PathFindingState::instance.ALG_ResultTile;
                                    if (DAT_PathFindingState::instance.ALG_ResultTile != 0)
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
                                    _spawnX = DAT_UnitsState::instance.units[targetIndexUnk].x;
                                    _spawnY = DAT_UnitsState::instance.units[targetIndexUnk].y;
                                    unitIndexUnk = DAT_UnitsState::instance.units[targetIndexUnk].tile;
                                } else {
                                    _spawnX = DAT_PathFindingState::instance.ALG_ResultX;
                                    _spawnY = DAT_PathFindingState::instance.ALG_ResultY;
                                    unitIndexUnk = DAT_PathFindingState::instance.ALG_ResultTile;
                                }
                            } while (unitIndexUnk == 0);
                            tileHeight = DAT_TileMapState::instance.HeightLayer[unitIndexUnk];
                            DAT_UnitsState::instance.units[_unitID_0x11].totalSizeOfPathPlan = 0;
                            DAT_UnitsState::instance.units[_unitID_0x11].x = (short)_spawnX;
                            DAT_UnitsState::instance.units[_unitID_0x11].mimicCurrentXPosition = (short)_spawnX;
                            DAT_UnitsState::instance.units[_unitID_0x11].y = (short)_spawnY;
                            DAT_UnitsState::instance.units[_unitID_0x11].mimicCurrentYPosition = (short)_spawnY;
                            DAT_UnitsState::instance.units[_unitID_0x11].terrainOrClimbHeight = (ushort)tileHeight;
                            DAT_UnitsState::instance.units[_unitID_0x11].tile = unitIndexUnk;
                            DAT_UnitsState::instance.units[_unitID_0x11].nextTileUnk = unitIndexUnk;
                            DAT_UnitsState::instance.units[_unitID_0x11].microXPosition = (short)(_spawnX * 8 + 4);
                            DAT_UnitsState::instance.units[_unitID_0x11].microYPosition = (short)(_spawnY * 8 + 4);
                            MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::updateMicroPosition, DAT_UnitsState::ptr)(
                                _unitID_0x11);
                            MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::resetUnitMovementState, DAT_UnitsState::ptr)(
                                _unitID_0x11);
                            _crew++;
                            DAT_UnitsState::instance.units[_unitID_0x11].animationSheetFrameOffset = 1;
                            DAT_UnitsState::instance.units[_unitID_0x11].field_0x30_animRelated = 16;
                            unitInstructionType = (UnitInstructionType)(unitInstructionType + 1);
                        } while ((int)unitInstructionType < (int)DAT_UnitsState::instance.units[targetIndexUnk]
                                     .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300);
                    }
                    DAT_UnitsState::instance.units[targetIndexUnk]
                        .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300 = 0;
                    MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::makeUnitStopWalkingByClearingPathProgressState,
                        DAT_UnitsState::ptr)(id);
                    return TRUE;
                }
                break;
            case Map::Units::UIT_DISBAND:
                /*
                  disband?
                 */
                this->tribes[tribeID].isRallyingUnk = 0;
                _unitTribeIndex = 0;
                if (0 < _tribeSize) {
                    do {
                        _unitID_0x1e = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(
                            tribeID, _unitTribeIndex);
                        _unitTribeIndex++;
                        if ((DAT_UnitsState::instance.units[_unitID_0x1e].logicalState == Map::Units::ULS_NORMAL)
                            && (DAT_UnitsState::instance.units[_unitID_0x1e].dying == 0)) {
                            switch (DAT_UnitsState::instance.units[_unitID_0x1e].unitType) {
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
                                MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::disbandUnit, DAT_UnitsState::ptr)(
                                    _unitID_0x1e);
                                break;
                            case Map::Units::UT_S_CATAPULT:
                            case Map::Units::UT_S_TREBUCHET:
                            case Map::Units::UT_S_MANGONEL:
                            case Map::Units::UT_S_TOWER:
                            case Map::Units::UT_S_BATTERINGRAM:
                            case Map::Units::UT_S_SHIELD:
                            case Map::Units::UT_S_BALLISTA:
                            case Map::Units::UT_S_FBALLISTA:
                                MACRO_CALL_MEMBER(Map::Units::TribesState_Func::giveTribeAnInstruction, this)(tribeID,
                                    Map::Units::UIT_EXIT_SIEGE_EQUIPMENT, _unitID_0x1e,
                                    DAT_UnitsState::instance.units[_unitID_0x1e].uid, 1);
                                _gamemodeSiegeThat = DAT_GameCore::instance.gameMode_2 == Game::GM_SIEGE_THAT;
                                DAT_UnitsState::instance.units[_unitID_0x1e].state.generic
                                    = Map::Units::States::US_DISAPPEAR;
                                if (_gamemodeSiegeThat) {
                                    int _disbandPrice;
                                    MACRO_CALL_MEMBER(Map::Buildings::BuildingsState_Func::getPriceForDisbandedUnitType,
                                        DAT_BuildingsState::ptr)(
                                        (Map::Units::UnitType)(DAT_UnitsState::instance.units[_unitID_0x1e].unitType),
                                        &_disbandPrice);
                                    entryField
                                        = DAT_GameState::instance
                                              .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                              .startResources
                                        + 15;
                                    *entryField += _disbandPrice;
                                }
                            }
                        }
                    } while (_unitTribeIndex < this->tribes[tribeID].size);
                }
                MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::deselectAllUnitsOneByOne, DAT_UnitsState::ptr)();
                MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::clearOrDeselectUnitFromSelection, DAT_UnitsState::ptr)(
                    this->tribes[tribeID].owner, 0, 0);
                return TRUE;
            case ((UnitInstructionType)21):
                this->tribes[tribeID].isRallyingUnk = 0;
                unitOrTileUnk = (uint)DAT_BuildingsState::instance.buildings[id].buildingEntryY;
                _unitTribeIndex = 0;
                callResult
                    = MACRO_CALL_MEMBER(Rendering::ViewportRenderState_Func::xyAreValid, DAT_ViewportRenderState::ptr)(
                        (int)DAT_BuildingsState::instance.buildings[id].buildingEntryX, unitOrTileUnk);
                if (!callResult) {
                    return FALSE;
                }
                param_5 = (int)(short)DAT_TileMapState::instance.PathConnectionLayer
                              [DAT_ViewportRenderState::instance.translationMatrix[unitOrTileUnk].addXgetTile
                                  + (int)DAT_BuildingsState::instance.buildings[targetIndexUnk].buildingEntryX];
                if (0 < _tribeSize) {
                    do {
                        unitOrTileUnk = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(
                            tribeID, _unitTribeIndex);
                        _unitTribeIndex++;
                        if (DAT_UnitsState::instance.units[unitOrTileUnk].logicalState == Map::Units::ULS_NORMAL
                            && DAT_UnitsState::instance.units[unitOrTileUnk].dying == 0
                            && DAT_UnitsState::instance.units[unitOrTileUnk].unitType == Map::Units::UT_TUNNELER) {
                            DAT_UnitsState::instance.units[unitOrTileUnk]._someX_2 = 0;
                            DAT_UnitsState::instance.units[unitOrTileUnk]._someY_2 = 0;
                            unitIndexUnk = MACRO_CALL_MEMBER(Map::Buildings::BuildingsState_Func::buildingIsAccessible,
                                DAT_BuildingsState::ptr)(targetIndexUnk, 1);
                            if (unitIndexUnk != 0
                                && (unitIndexUnk = MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::
                                                                         calculateCanPlayerUnitsNavigateToAreaFromArea,
                                        DAT_PathFindingState::ptr)(
                                        (int)DAT_UnitsState::instance.units[unitOrTileUnk].owner,
                                        (dword)((int)(param_5)),
                                        (dword)((int)((short)DAT_TileMapState::instance.PathConnectionLayer
                                                [DAT_UnitsState::instance.units[unitOrTileUnk].tile])),
                                        0),
                                    unitIndexUnk != 0)) {
                                coordinateUnk = DAT_BuildingsState::instance.buildings[targetIndexUnk].buildingEntryY;
                                shortScratchUnk = DAT_BuildingsState::instance.buildings[targetIndexUnk].buildingEntryX;
                                targetIndexUnk = DAT_BuildingsState::instance.buildings[targetIndexUnk].uid;
                                DAT_UnitsState::instance.units[unitOrTileUnk].workplaceBuildingID_1 = (short)id;
                                DAT_UnitsState::instance.units[unitOrTileUnk].targetID_OR_targetBuildingID = (short)id;
                                DAT_UnitsState::instance.units[unitOrTileUnk].targetUID = targetIndexUnk;
                                MACRO_CALL_MEMBER(
                                    Map::Units::UnitsState_Func::setDestinationForUnit, DAT_UnitsState::ptr)(
                                    unitOrTileUnk, (uint)(shortScratchUnk), (uint)(coordinateUnk), 0);
                                DAT_UnitsState::instance.units[unitOrTileUnk].state.generic
                                    = Map::Units::States::US_LOOK_AROUNDUnk;
                                DAT_UnitsState::instance.units[unitOrTileUnk].targetingType = ((UnitInstructionType)21);
                                MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::deselectUnit, DAT_UnitsState::ptr)(
                                    unitOrTileUnk);
                                MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::clearOrDeselectUnitFromSelection,
                                    DAT_UnitsState::ptr)(this->tribes[tribeID].owner, unitOrTileUnk, 0);
                                return TRUE;
                            }
                        }
                    } while (_unitTribeIndex < this->tribes[tribeID].size);
                }
                DAT_TileMapState::instance.showNoRubbleWhenDestroyingBuilding = 1;
                MACRO_CALL_MEMBER(Map::Buildings::BuildingsState_Func::destroyBuilding, DAT_BuildingsState::ptr)(
                    targetIndexUnk);
                break;
            }
            return TRUE;
        }

    }
}
}
