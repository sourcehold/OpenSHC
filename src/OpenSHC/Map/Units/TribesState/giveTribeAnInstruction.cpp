#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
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
          The subscript stays, and this is the measurement that says why nothing else here
          is worth trying from the instruction counts.

          The original has exactly one `imul .., 0x334` in the whole function; we have 63,
          because every `this->tribes[tribeID].` recomputes the stride. Caching the base as
          a shifted `TribesState*` - which keeps the field displacements identical to the
          subscript's, unlike a `Tribe&` - fixes that completely and brings three separate
          measures of closeness almost exactly into line:

            imul 0x334        63   -> 1    (original: 1)
            instructions    2628   -> 2514 (original: 2501)
            quick_diff     0.4296 -> 0.4622

          reccmp scores it 60.4% -> 55.6%. And it is not register naming: the
          register-blind ratio diff_regalloc.py computes goes 66.6% -> 66.4%, flat. So the
          instruction sequence is no closer at all, even with the counts and the mnemonic
          histogram matching. Three independent "looks closer" signals can all improve
          while the actual alignment does not; only reccmp decides, and the 21-site pointer
          hoist on attackerID that was tried alongside this did not even change the imul
          count - MSVC was already common-subexpressioning those.

          All thirteen switch dispatches in this function have been checked against their
          tables, so this does not need redoing. They are at 0x52a1e8, 0x52a258, 0x52a2b8,
          0x52a308, 0x52a368, 0x52a3b8, 0x52a3fc, 0x52a464, 0x52a490, 0x52a4e4, 0x52a550,
          0x52a5a8 and 0x52a5e4 - found by searching the function for the indirect
          `jmp dword ptr [reg*4 + disp]` rather than hunting them one at a time.

          Corrected: the outer switch's arm order (worth 23.9 earlier), then the second,
          fourth, seventh, ninth and tenth, and one wrong label on the eleventh
          (UT_TUNNELER, a behaviour bug). Already correct and left alone: the third,
          fifth, eighth and twelfth have a single real arm each; the sixth and thirteenth
          match in both order and labels.

          Every label set matched the import except the eleventh's, so the
          catapult-for-mangonel class of mistake found in playUnitSelectionSound is not
          widespread here.

          What is left in this function is cold-block placement and register allocation -
          UIT_MAN_SIEGE_EQUIPMENT is emitted after our epilogue where the original has it
          inline at 0x529a8b - which no arrangement of the source reaches.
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
                TribesState* self, int tribeID, int tribeSize, int _wallTile)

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
            /*
              The locals declared up here are shared by several arms. They are the
              decompiler's folded scratch and they stay shared: giving UIT_STOP its own unit
              id or its own loop index costs 0.01 to 0.02 each. What they hold:
                targetID              the `id` argument (target unit, building or wall tile);
                                      arms that are done with it reuse it as a loop index, a
                                      unit id or an intermediate result
                memberUnitID          a tribe member's unit id, or the loop index
                unitIDOrX             a tribe member's unit id, or an x coordinate
                shortValueA/B         16-bit coordinates, sizes and directions
                tileOrHeight          a free tile, a crew position or a height difference
                succeeded             the result of the last BOOLEnum call
                interceptXOrRamCount  the intercept x in UIT_UNIT_ATTACK_UNIT, the crewed rams
                                      in the wall arm
                unitUIDCopy           the `unitUID` argument (a y coordinate in the land
                                      arms); an area and a cached state in the siege arms
              The arguments are reused the same way: `id` counts the melee units in the
              attack arms, `unitInstructionType` holds the longest half path plan and the
              crew loop counter, `unitUID` the owner, an x coordinate or the engineers still
              needed, and
              `tribeID` receives the disband price.
             */
            UnitStateShort unitState;
            /*
              Both of this function's wide scratch locals stay as they are, and the two
              measurements together say when widening pays and when it does not.

              `shortValueB` is a `short` used 82 times, and the diff shows 33 register-to-
              register re-extensions against the original's 10 - `movsx ecx, cx` each time
              it is used as an index again. Widening it to `int` to extend once measures
              59.0% -> 58.3%.

              The same change was worth +17.4 on getMajoritySelectedUnitType. The
              difference is that there the local had one purpose - the unit type, used for
              a bound test and then as an array index - where `shortValueB` here is the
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
            Unit* targetUnit;
            int shortValueA;
            // declared here, not at its two assignments: that costs 0.01
            UnitInstructionType halfPathPlanSize;
            int memberUnitID;
            /*
              This one stays `short`, although nine of our `movzx` plus `movsx` pairs are
              its `tileTranslationMatrix_YComponent` reads indexing `translationMatrix` -
              the same shape that took scatterTribeUnitsRandomly to 100% and gained the two
              movement-speed functions about ten points each. Widening it costs 0.8 points
              (27.9% -> 27.1%): the decompiler folded several of the original's variables
              into this one, so the change lands on all of them at once and the losses eat
              the gains.
             */
            short shortValueB;
            uint unitIDOrX;
            int approachTile;
            undefined3 extraout_var;
            BOOLEnum succeeded;
            uint crewX;
            uint crewY;
            uint tileOrHeight;
            int tribeMemberIndex;
            /*
              An `int`: the original reads the size with `movsx esi, word ptr [ebp + 0x5c]`
              at 0x527c99 and compares it 32 bits wide (`cmp esi, edx`), where a `short`
              gives `movzx`. It is only ever used in `0 < tribeSize` guards, so nothing is
              truncated differently.
             */
            int freeTile;
            int targetID = id;
            /*
              Two things here make our frame exactly the original's 0x1c, down from 0x28,
              and diff_slots.py reports the same sixteen slots on both sides with nothing
              left over: the tribeID copy is gone, the subscripts having been its only real
              users, and the two unitUID copies are one (`unitUIDCopy`), because the first
              was read only in the ATTACK_LAND arm and the second only in the siege arms,
              so their live ranges never overlap.

              What must NOT be done is bind the subscripts to a `Tribe&`. The original does
              take the tribe's address once (`lea ebp, [eax + ecx]` at 0x527c93, spilled to
              [esp + 0x18]), which makes a reference look right, and it is not needed for
              the frame anyway - these two changes get there on their own. But its base is
              `this + tribeID * 0x334` with the 0x28 `tribes` offset folded into every
              displacement, so the size is `[ebp + 0x5c]`. A reference rebases onto
              `&tribes[tribeID]` and the same field becomes `[eax + 0x34]` - the same
              address, a different encoding, on all 74 tribe field accesses. That is worth
              4.8 points (56.8% against 52.0%), and it is what the plain subscript emits.

              This also explains two earlier measurements that had been put down to the
              frame: the reference costing 2.8 points on its own, and the frame fix netting
              only 0.1 when it was bundled with the reference - it got the frame exactly
              right and broke every displacement at the same time, so the two cancelled.

              Caching the base while keeping the displacement does not work either, though
              the slot census makes it look inviting: the original touches its tribeID
              argument 36 times where the plain subscript touches it 90, because it holds
              `this + tribeID * 0x334` in EBP. Shifting a TribesState pointer by whole Tribe
              strides and subscripting at zero gives the right address with the right
              encoding and one base to cache - and it loses. Measured twice, because the
              first run was on the build where tribeSize had lost its initialisation: on
              corrected code it is 52.0% against the subscript's 56.8%, which is also what
              the `Tribe&` scored. Caching the base costs 4.8 points whichever way the
              displacement is written.

              The instructive part is that every cheap signal said the opposite. Caching
              takes the function from 2312 instructions to 2187 against the original's 2157,
              and lifts quick_diff from 0.4296 to 0.4622 - fewer instructions, closer
              length, better ratio, worse score. The plain subscript re-derives
              `tribeID * 0x334` at all 74 accesses and is still the better match, so do not
              trust instruction count or quick_diff here without confirming on reccmp.

              The paradox resolves into register selection, which no source form reaches.
              The UNIT_ATTACK_UNIT arm shows the original reading the size as
              `movsx eax, word ptr [ebp + 0x5c]` - base cached in EBP, no imul - so it
              really does cache. It also materialises zero in EAX (`xor eax, eax`) where we
              use EDI and EDX. Asking for a cached base gets us one, but MSVC puts it in a
              register of its own choosing and that cascades through everything else; the
              re-derived form happens to leave the other registers where the original has
              them. That is the whole of the remaining gap in this arm, together with cold
              blocks: MAN_SIEGE_EQUIPMENT is emitted after the epilogue here and inline at
              0x529a8b in the original, with the arm order already matching the table.
             */
            /*
              Declaration order is a dead end here, and this can be shown rather than
              measured, so do not run perm_decls.py over this run. The frame matches, so
              diff_slots.py reports the same seven local slots on both sides - but the
              access counts per slot are

                original   6, 9, 10, 14, 24, 25, 53   (total 141)
                ours       6, 14, 19, 21, 25, 29, 32  (total 146)

              and reordering declarations only permutes which slot carries which count. The
              two multisets are not equal, so no order can make them agree. What differs is
              the distribution: the original's hottest local takes 53 accesses - from the
              prologue that slot is its `id` copy, `mov edi, [esp + 0x38]` at 0x527ca6 then
              `mov [esp + 0x10], edi` at 0x527cb0 - where ours tops out at 32, and its three
              zeroed counters take 9, 10 and 14 against our 19, 21 and 29. The original
              holds those values in registers across stretches where we spill them, which is
              register allocation and not something declaration order reaches.

              The obvious-looking repair does not exist either: our `targetID` and `unitIDOrX` are
              not further copies of `id` that could be merged into one hot local, they are
              the decompiler's general scratch, reassigned at fifteen and twelve sites.
             */
            int const tribeSize = this->tribes[tribeID].size;
            dword unitUIDCopy = unitUID;
            int mountedOrRamCount = 0;
            uint interceptXOrRamCount = 0;
            BOOLEnum ramApproachSearched = FALSE;
            this->tribes[tribeID].someUnitID = 0;
            this->tribes[tribeID].containsRabbit = 0;
            short const shortID = (short)id;
            unitIDOrX = id;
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
            // the tribe loops keep `if (0 < tribeSize) do ... while`: as a `for` (tried on UIT_STOP) they cost 0.1
            switch (unitInstructionType) {
            case Map::Units::UIT_NO_INSTRUCTION_OR_MOVEUnk: {
                int memberIndex = 0;
                if (0 < tribeSize) {
                    do {
                        int const moveUnitID = MACRO_CALL_MEMBER(
                            Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(tribeID, memberIndex);
                        ++memberIndex;
                        if ((DAT_UnitsState::instance.units[moveUnitID].logicalState == Map::Units::ULS_NORMAL)
                            && (DAT_UnitsState::instance.units[moveUnitID].dying == 0)) {
                            DAT_UnitsState::instance.units[moveUnitID].field_0x3c5
                                = Map::Units::UIT_NO_INSTRUCTION_OR_MOVEUnk;
                            DAT_UnitsState::instance.units[moveUnitID].targetingType
                                = Map::Units::UIT_NO_INSTRUCTION_OR_MOVEUnk;
                            DAT_UnitsState::instance.units[moveUnitID].field_0x3b0 = 0;
                        }
                    } while (memberIndex < this->tribes[tribeID].size);
                    return TRUE;
                }
                break;
            }
            case Map::Units::UIT_STOP:
                targetID = 0;
                this->tribes[tribeID].isRallyingUnk = 0;
                this->tribes[tribeID].someUnitID = 0;
                if (0 < tribeSize) {
                    do {
                        memberUnitID = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(
                            tribeID, targetID);
                        ++targetID;
                        if (DAT_UnitsState::instance.units[memberUnitID].logicalState == Map::Units::ULS_NORMAL
                            && DAT_UnitsState::instance.units[memberUnitID].dying == 0
                            && DAT_UnitsState::instance.units[memberUnitID].field_0x413 == 0) {
                            DAT_UnitsState::instance.units[memberUnitID].field_0x3c5
                                = Map::Units::UIT_NO_INSTRUCTION_OR_MOVEUnk;
                            DAT_UnitsState::instance.units[memberUnitID].targetingType
                                = Map::Units::UIT_NO_INSTRUCTION_OR_MOVEUnk;
                            DAT_UnitsState::instance.units[memberUnitID].field_0x3b0 = 0;
                            MACRO_CALL_MEMBER(
                                Map::Units::UnitsState_Func::makeUnitStopWalkingByClearingPathProgressState,
                                DAT_UnitsState::ptr)(memberUnitID);
                            DAT_UnitsState::instance.units[memberUnitID].targetedBuildingTile = 0;
                            DAT_UnitsState::instance.units[memberUnitID].movementType_OR_targetUnitID = 0;
                        }
                    } while (targetID < this->tribes[tribeID].size);
                    return TRUE;
                }
                break;
            case Map::Units::UIT_UNIT_ATTACK_UNIT:
                int pathTile;
                /*
                  unit attack target
                 */
                this->tribes[tribeID].isRallyingUnk = 0;
                targetUnit = DAT_UnitsState::instance.units + id;
                tribeMemberIndex = 0;
                /*
                  repurposed parameter: counts amount of melee units
                 */
                id = 0;
                if (targetUnit->uid != unitUID) {
                    return FALSE;
                }
                if (0 < tribeSize) {
                    do {
                        int const attackerID = MACRO_CALL_MEMBER(
                            Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(tribeID, tribeMemberIndex);
                        ++tribeMemberIndex;
                        if (DAT_UnitsState::instance.units[attackerID].logicalState != Map::Units::ULS_NORMAL
                            || DAT_UnitsState::instance.units[attackerID].dying != 0
                            || DAT_UnitsState::instance.units[attackerID].field_0x413 != 0)
                            continue;
                        DAT_UnitsState::instance.units[attackerID]._someX_2 = 0;
                        DAT_UnitsState::instance.units[attackerID]._someY_2 = 0;
                        /*
                          Arm order from the dispatch at 0x52a258: five dword entries and a
                          0x49-entry byte index table at 0x52a26c, indexed by `unitType -
                          5`. By address the arms run 0x527eac (mangonel, ballista,
                          fire ballista), 0x527efd (the six ranged types), 0x527f4b (the
                          eleven melee types) and 0x527f6d (catapult, trebuchet), so the
                          siege pair the import had third is really last and the mangonel
                          group it had last is first.

                          markRabbitTarget sits inside the mangonel arm's tail, which is why
                          the ranged arm's `goto` is a backward jump in the original
                          (0x527efd to 0x527ee1). With that arm moved to the front the
                          label block needs an explicit `break` - the original ends it with
                          `jmp 0x527fab`, the switch's exit - or the melee labels below
                          would be fallen into.
                         */
                        switch (DAT_UnitsState::instance.units[attackerID].unitType) {
                        case Map::Units::UT_S_MANGONEL:
                        case Map::Units::UT_S_BALLISTA:
                        case Map::Units::UT_S_FBALLISTA:
                            DAT_UnitsState::instance.units[attackerID].targetingType = Map::Units::UIT_UNIT_ATTACK_UNIT;
                            DAT_UnitsState::instance.units[attackerID].targetedUnitID__OR__engineerMannedSiegeEngineRef
                                = shortID;
                            DAT_UnitsState::instance.units[attackerID]
                                .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                                = unitUID;
                            DAT_UnitsState::instance.units[attackerID].field_0x3f8 = 0;
                            MACRO_CALL_MEMBER(
                                Map::Units::UnitsState_Func::makeUnitStopWalkingByClearingPathProgressState,
                                DAT_UnitsState::ptr)(attackerID);
                            DAT_UnitsState::instance.units[attackerID].shootBeforeStop = 10;
                        markRabbitTarget:
                            if (DAT_UnitsState::instance.units[targetID].unitType == Map::Units::UT_RABBIT) {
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
                            if (DAT_UnitsState::instance.units[attackerID].state.generic
                                == Map::Units::States::US_RALLYING) {
                                DAT_UnitsState::instance.units[attackerID].state.generic
                                    = Map::Units::States::US_MOVE_TO_DESTINATION;
                            }
                            DAT_UnitsState::instance.units[attackerID]
                                .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                                = unitUID;
                            DAT_UnitsState::instance.units[attackerID].targetUID = unitUID;
                            DAT_UnitsState::instance.units[attackerID].targetingType = Map::Units::UIT_UNIT_ATTACK_UNIT;
                            DAT_UnitsState::instance.units[attackerID].targetedUnitID__OR__engineerMannedSiegeEngineRef
                                = shortID;
                            DAT_UnitsState::instance.units[attackerID].shootTargetedUnit = shortID;
                            DAT_UnitsState::instance.units[attackerID].field_0x3f8 = 0;
                            MACRO_CALL_MEMBER(
                                Map::Units::UnitsState_Func::makeUnitStopWalkingByClearingPathProgressState,
                                DAT_UnitsState::ptr)(attackerID);
                            // shared tail, as in the original: writing it out here costs 0.8
                            goto markRabbitTarget;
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
                            if (DAT_UnitsState::instance.units[targetID].unitType != Map::Units::UT_ANTELOPESHDEER
                                && (param_5 != 1
                                    || (DAT_UnitsState::instance.units[targetID].state.generic
                                        != Map::Units::States::US_MELEE_ATTACK))) {
                                ++id;
                            }
                            break;
                        case Map::Units::UT_S_CATAPULT:
                        case Map::Units::UT_S_TREBUCHET:
                            DAT_UnitsState::instance.units[attackerID].field_0x3c5 = Map::Units::UIT_ATTACK_LAND;
                            DAT_UnitsState::instance.units[attackerID].targetingType = Map::Units::UIT_ATTACK_LAND;
                            DAT_UnitsState::instance.units[attackerID].attackAtTileX
                                = DAT_UnitsState::instance.units[targetID].x;
                            DAT_UnitsState::instance.units[attackerID].attackAtTileY
                                = DAT_UnitsState::instance.units[targetID].y;
                            DAT_UnitsState::instance.units[attackerID].unkAttackRelated = 11;
                            DAT_UnitsState::instance.units[attackerID].shootBeforeStop = 10;
                            break;
                        }
                    } while (tribeMemberIndex < this->tribes[tribeID].size);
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
                        int const targetUnitID = (int)this->tribes[tribeID].selectionTargetUnitID;
                        interceptXOrRamCount = (uint)DAT_UnitsState::instance.units[targetUnitID].x;
                        unitInstructionType = (UnitInstructionType)DAT_UnitsState::instance.units[targetUnitID].y;
                        MACRO_CALL_MEMBER(Map::Units::TribesState_Func::predictUnitInterceptPosition, this)(
                            targetUnitID, targetID, (int*)&interceptXOrRamCount, (int*)&unitInstructionType);
                        MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::pathPlanningForTribe,
                            DAT_PathFindingState::ptr)(tribeID, targetID, interceptXOrRamCount, unitInstructionType, id,
                            (short)DAT_TileMapState::instance
                                .PathConnectionLayer[DAT_UnitsState::instance.units[targetUnitID].tile],
                            DAT_UnitsState::instance.units[targetUnitID].owner);
                        this->tribes[tribeID].someUnitID = shortID;
                        this->tribes[tribeID].someUnitUID = unitUID;
                        this->tribes[tribeID].someTile = DAT_UnitsState::instance.units[targetID].tile;
                        memberUnitID = 0;
                        shortValueB = this->tribes[tribeID].size;
                        this->tribes[tribeID].someTile2
                            = (int)DAT_UnitsState::instance.units[targetID].destinationX_2Unk
                            + DAT_ViewportRenderState::instance
                                  .translationMatrix[DAT_UnitsState::instance.units[targetID].destinationY_2Unk]
                                  .addXgetTile;
                        unitInstructionType = Map::Units::UIT_NONE;
                        if (0 < shortValueB) {
                            Navigation::PathHelper12* destination
                                = DAT_PathFindingState::instance.searchQueue.destinationsArray;
                            do {
                                targetID = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getUnitIDForIndexInTribe,
                                    this)(tribeID, memberUnitID);
                                ++memberUnitID;
                                if (DAT_UnitsState::instance.units[targetID].logicalState == Map::Units::ULS_NORMAL
                                    && DAT_UnitsState::instance.units[targetID].dying == 0
                                    && DAT_UnitsState::instance.units[targetID].field_0x413 == 0) {
                                    memberUnitType = DAT_UnitsState::instance.units[targetID].unitType;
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
                                                || (DAT_UnitsState::instance.units[targetID].state.generic
                                                    != Map::Units::States::US_MELEE_ATTACK))
                                            && (pathTile = destination->tile1, pathTile != 0)) {
                                            int const pathTileY = DAT_ViewportRenderState::instance
                                                                      .tileTranslationMatrix_YComponent[pathTile];
                                            unitIDOrX = pathTile
                                                - DAT_ViewportRenderState::instance.translationMatrix[pathTileY]
                                                      .addXgetTile;
                                            if (destination->tile2OrAHelper == 0) {
                                                DAT_UnitsState::instance.units[targetID].targetingType
                                                    = Map::Units::UIT_NONE;
                                                if (memberUnitType == Map::Units::UT_LORD)
                                                    break;
                                            } else {
                                                DAT_UnitsState::instance.units[targetID].targetingType
                                                    = Map::Units::UIT_UNIT_ATTACK_UNIT;
                                                DAT_UnitsState::instance.units[targetID]
                                                    .targetedUnitID__OR__engineerMannedSiegeEngineRef = shortID;
                                                DAT_UnitsState::instance.units[targetID]
                                                    .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                                                    = unitUID;
                                            }
                                            unitState = DAT_UnitsState::instance.units[targetID].state.generic;
                                            DAT_UnitsState::instance.units[targetID].plannedDestinationX
                                                = (short)unitIDOrX;
                                            DAT_UnitsState::instance.units[targetID].plannedDestinationY = pathTileY;
                                            DAT_UnitsState::instance.units[targetID].targetedBuildingTile = 0;
                                            DAT_UnitsState::instance.units[targetID].movementType_OR_targetUnitID = 0;
                                            if (unitState == Map::Units::States::US_MELEE_ATTACK) {
                                                DAT_UnitsState::instance.units[targetID].movementCooldown
                                                    = DAT_UnitsState::instance.units[targetID].movementSpeed * -4;
                                            }
                                            DAT_UnitsState::instance.units[targetID].state.generic
                                                = Map::Units::States::US_MOVE_TO_DESTINATION;
                                            succeeded = MACRO_CALL_MEMBER(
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
                                            if (succeeded) {
                                                DAT_PathFindingState::instance.allAssassinsUnk = 1;
                                            } else {
                                                DAT_PathFindingState::instance.notAllAssassinsUnk = 1;
                                            }
                                            MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::setDestinationForUnit,
                                                DAT_UnitsState::ptr)(targetID, unitIDOrX, pathTileY, 0);
                                            halfPathPlanSize
                                                = (UnitInstructionType)((int)DAT_UnitsState::instance.units[targetID]
                                                                            .totalSizeOfPathPlan
                                                    / 2);
                                            DAT_UnitsState::instance.units[targetID].lookForEnemy = -50;
                                            if ((int)halfPathPlanSize > (int)unitInstructionType) {
                                                unitInstructionType = halfPathPlanSize;
                                            }
                                            ++destination;
                                            DAT_PathFindingState::instance.notAllAssassinsUnk = 0;
                                        }
                                    }
                                }
                            } while (memberUnitID < this->tribes[tribeID].size);
                        }
                        targetID = unitInstructionType * 8;
                        /*
                          `< 9` stays, against the asm. The original has `cmp eax, 8` with
                          a `jg` at 0x52822b, where this gives `cmp 9` and a `jge`, and the
                          same at the other copy of this block. The height test further
                          down is the same story: 0x529bdb is `cmp eax, 0x10; jg` where
                          `< 0x11` gives `cmp 0x11; jge`, and 0x529bd6 is `cdq; xor eax,
                          edx; sub eax, edx` - a plain `x < 0 ? -x : x` - where the
                          decompiler's shift-and-xor gives the `sar` it was read back from.

                          All four instructions are wrong in our output and correcting them
                          costs the same 0.9 points whichever subset is applied: the
                          constants alone, the absolute value alone, and all of them
                          together each measure 60.6% -> 59.7%. They sit in the same two
                          blocks, and the jump lengths those blocks are reached by are
                          worth more than the instructions themselves.
                         */
                        if (targetID < 9) {
                            targetID = 8;
                        }
                        this->tribes[tribeID].field_0x2be = (short)targetID;
                        return TRUE;
                    }
                }
                break;
            case Map::Units::UIT_UNKNOWN_32:
            case Map::Units::UIT_SHOOT_TARGETUnk:
                targetUnit = DAT_UnitsState::instance.units + id;
                tribeMemberIndex = 0;
                id = 0;
                if (targetUnit->uid != unitUID) {
                    return FALSE;
                }
                if (0 < tribeSize) {
                    do {
                        memberUnitID = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(
                            tribeID, tribeMemberIndex);
                        ++tribeMemberIndex;
                        if (DAT_UnitsState::instance.units[memberUnitID].logicalState == Map::Units::ULS_NORMAL
                            && DAT_UnitsState::instance.units[memberUnitID].dying == 0
                            && DAT_UnitsState::instance.units[memberUnitID].field_0x413 == 0
                            && (unitState = DAT_UnitsState::instance.units[memberUnitID].state.generic,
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
                            switch (DAT_UnitsState::instance.units[memberUnitID].unitType) {
                            case Map::Units::UT_S_MANGONEL:
                            case Map::Units::UT_S_BALLISTA:
                            case Map::Units::UT_S_FBALLISTA:
                                if (unitInstructionType == Map::Units::UIT_SHOOT_TARGETUnk) {
                                    break;
                                }
                                DAT_UnitsState::instance.units[memberUnitID].shootBeforeStop = 10;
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
                                    DAT_UnitsState::instance.units[memberUnitID].state.generic
                                        = Map::Units::States::US_MOVE_TO_DESTINATION;
                                }
                                DAT_UnitsState::instance.units[memberUnitID].targetingType
                                    = Map::Units::UIT_UNIT_ATTACK_UNIT;
                                DAT_UnitsState::instance.units[memberUnitID]
                                    .targetedUnitID__OR__engineerMannedSiegeEngineRef = shortID;
                                DAT_UnitsState::instance.units[memberUnitID]
                                    .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                                    = unitUID;
                                DAT_UnitsState::instance.units[memberUnitID].field_0x3f8 = 0;
                                if (DAT_UnitsState::instance.units[targetID].unitType == Map::Units::UT_RABBIT) {
                                    this->tribes[tribeID].containsRabbit = 1;
                                }
                                if (DAT_UnitsState::instance.units[memberUnitID]._someX_2 == 0) {
                                    shortValueB = DAT_UnitsState::instance.units[memberUnitID].destinationY_2Unk;
                                    DAT_UnitsState::instance.units[memberUnitID]._someX_2
                                        = DAT_UnitsState::instance.units[memberUnitID].destinationX_2Unk;
                                    DAT_UnitsState::instance.units[memberUnitID]._someY_2 = shortValueB;
                                }
                                MACRO_CALL_MEMBER(
                                    Map::Units::UnitsState_Func::makeUnitStopWalkingByClearingPathProgressState,
                                    DAT_UnitsState::ptr)(memberUnitID);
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
                                    ++id;
                                }
                                break;
                            case Map::Units::UT_S_CATAPULT:
                            case Map::Units::UT_S_TREBUCHET:
                                if (unitInstructionType != Map::Units::UIT_SHOOT_TARGETUnk) {
                                    shortValueB = DAT_UnitsState::instance.units[memberUnitID]._someX_2;
                                    DAT_UnitsState::instance.units[memberUnitID].field_0x3c5
                                        = Map::Units::UIT_ATTACK_LAND;
                                    DAT_UnitsState::instance.units[memberUnitID].targetingType
                                        = Map::Units::UIT_ATTACK_LAND;
                                    DAT_UnitsState::instance.units[memberUnitID].attackAtTileX
                                        = DAT_UnitsState::instance.units[targetID].x;
                                    DAT_UnitsState::instance.units[memberUnitID].attackAtTileY
                                        = DAT_UnitsState::instance.units[targetID].y;
                                    DAT_UnitsState::instance.units[memberUnitID].unkAttackRelated = 11;
                                    if (shortValueB == 0) {
                                        shortValueB = DAT_UnitsState::instance.units[memberUnitID].destinationY_2Unk;
                                        DAT_UnitsState::instance.units[memberUnitID]._someX_2
                                            = DAT_UnitsState::instance.units[memberUnitID].destinationX_2Unk;
                                        DAT_UnitsState::instance.units[memberUnitID]._someY_2 = shortValueB;
                                    }
                                    MACRO_CALL_MEMBER(
                                        Map::Units::UnitsState_Func::makeUnitStopWalkingByClearingPathProgressState,
                                        DAT_UnitsState::ptr)(memberUnitID);
                                    DAT_UnitsState::instance.units[memberUnitID].shootBeforeStop = 10;
                                }
                                break;
                            }
                        }
                    } while (tribeMemberIndex < this->tribes[tribeID].size);
                    /*
                      The melee counter against zero, as at the first site.
                     */
                    if (id != 0) {
                        memberUnitID = (int)this->tribes[tribeID].selectionTargetUnitID;
                        param_5 = (int)DAT_UnitsState::instance.units[memberUnitID].x;
                        unitInstructionType = (UnitInstructionType)DAT_UnitsState::instance.units[memberUnitID].y;
                        MACRO_CALL_MEMBER(Map::Units::TribesState_Func::predictUnitInterceptPosition, this)(
                            memberUnitID, targetID, &param_5, (int*)&unitInstructionType);
                        MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::pathPlanningForTribe,
                            DAT_PathFindingState::ptr)(tribeID, targetID, param_5, unitInstructionType, id,
                            (short)DAT_TileMapState::instance
                                .PathConnectionLayer[DAT_UnitsState::instance.units[memberUnitID].tile],
                            DAT_UnitsState::instance.units[memberUnitID].owner);
                        this->tribes[tribeID].someUnitID = shortID;
                        this->tribes[tribeID].someUnitUID = unitUID;
                        this->tribes[tribeID].someTile = DAT_UnitsState::instance.units[targetID].tile;
                        memberUnitID = 0;
                        shortValueB = this->tribes[tribeID].size;
                        this->tribes[tribeID].someTile2
                            = (int)DAT_UnitsState::instance.units[targetID].destinationX_2Unk
                            + DAT_ViewportRenderState::instance
                                  .translationMatrix[DAT_UnitsState::instance.units[targetID].destinationY_2Unk]
                                  .addXgetTile;
                        unitInstructionType = Map::Units::UIT_NONE;
                        if (0 < shortValueB) {
                            Navigation::PathHelper12* destination
                                = DAT_PathFindingState::instance.searchQueue.destinationsArray;
                            do {
                                int const shooterID
                                    = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(
                                        tribeID, memberUnitID);
                                ++memberUnitID;
                                if (DAT_UnitsState::instance.units[shooterID].logicalState == Map::Units::ULS_NORMAL
                                    && DAT_UnitsState::instance.units[shooterID].dying == 0
                                    && DAT_UnitsState::instance.units[shooterID].field_0x413 == 0
                                    && DAT_UnitsState::instance.units[shooterID].state.generic
                                        != Map::Units::States::US_MELEE_ATTACK) {
                                    switch (DAT_UnitsState::instance.units[shooterID].unitType) {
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
                                        int const shootDestinationTile = destination->tile1;
                                        if (shootDestinationTile != 0) {
                                            int const shootDestinationY
                                                = DAT_ViewportRenderState::instance
                                                      .tileTranslationMatrix_YComponent[shootDestinationTile];
                                            uint const shootDestinationX = shootDestinationTile
                                                - DAT_ViewportRenderState::instance.translationMatrix[shootDestinationY]
                                                      .addXgetTile;
                                            if (destination->tile2OrAHelper == 0) {
                                                DAT_UnitsState::instance.units[shooterID].targetingType
                                                    = Map::Units::UIT_NONE;
                                                if (DAT_UnitsState::instance.units[shooterID].unitType
                                                    == Map::Units::UT_LORD)
                                                    break;
                                            } else {
                                                DAT_UnitsState::instance.units[shooterID].targetingType
                                                    = Map::Units::UIT_UNIT_ATTACK_UNIT;
                                                DAT_UnitsState::instance.units[shooterID]
                                                    .targetedUnitID__OR__engineerMannedSiegeEngineRef = shortID;
                                                DAT_UnitsState::instance.units[shooterID]
                                                    .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                                                    = unitUID;
                                            }
                                            DAT_UnitsState::instance.units[shooterID].plannedDestinationX
                                                = (short)shootDestinationX;
                                            DAT_UnitsState::instance.units[shooterID].plannedDestinationY
                                                = shootDestinationY;
                                            DAT_UnitsState::instance.units[shooterID].targetedBuildingTile = 0;
                                            if (DAT_UnitsState::instance.units[shooterID].state.generic
                                                == Map::Units::States::US_MELEE_ATTACK) {
                                                DAT_UnitsState::instance.units[shooterID].movementCooldown
                                                    = DAT_UnitsState::instance.units[shooterID].movementSpeed * -4;
                                            }
                                            if (DAT_UnitsState::instance.units[shooterID]._someX_2 == 0) {
                                                DAT_UnitsState::instance.units[shooterID]._someX_2
                                                    = DAT_UnitsState::instance.units[shooterID].destinationX_2Unk;
                                                DAT_UnitsState::instance.units[shooterID]._someY_2
                                                    = DAT_UnitsState::instance.units[shooterID].destinationY_2Unk;
                                            }
                                            DAT_UnitsState::instance.units[shooterID].state.generic
                                                = Map::Units::States::US_MOVE_TO_DESTINATION;
                                            if (MACRO_CALL_MEMBER(
                                                    Map::Units::TribesState_Func::isTribeAllAssassins, this)(tribeID)
                                                == 0) {
                                                DAT_PathFindingState::instance.notAllAssassinsUnk = 1;
                                            } else {
                                                DAT_PathFindingState::instance.allAssassinsUnk = 1;
                                            }
                                            MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::setDestinationForUnit,
                                                DAT_UnitsState::ptr)(
                                                shooterID, shootDestinationX, shootDestinationY, 0);
                                            DAT_UnitsState::instance.units[shooterID].moveDelay = 0;
                                            DAT_UnitsState::instance.units[shooterID].lookForEnemy = -50;
                                            if (DAT_UnitsState::instance.units[shooterID].movementType_OR_targetUnitID
                                                != targetID) {
                                                DAT_UnitsState::instance.units[shooterID].movementType_OR_targetUnitID
                                                    = shortID;
                                                ++DAT_UnitsState::instance.units[targetID].huntedBy;
                                            }
                                            halfPathPlanSize
                                                = (UnitInstructionType)((int)DAT_UnitsState::instance.units[shooterID]
                                                                            .totalSizeOfPathPlan
                                                    / 2);
                                            if ((int)halfPathPlanSize > (int)unitInstructionType) {
                                                unitInstructionType = halfPathPlanSize;
                                            }
                                            ++destination;
                                            DAT_PathFindingState::instance.notAllAssassinsUnk = 0;
                                        }
                                    }
                                }
                            } while (memberUnitID < this->tribes[tribeID].size);
                        }
                        targetID = unitInstructionType * 8;
                        if (targetID < 9) {
                            targetID = 8;
                        }
                        this->tribes[tribeID].field_0x2be = (short)targetID;
                        return TRUE;
                    }
                }
                break;
            case Map::Units::UIT_UNKNOWN_26:
                targetID = 0;
                if (0 < tribeSize) {
                    do {
                        memberUnitID = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(
                            tribeID, targetID);
                        ++targetID;
                        if (DAT_UnitsState::instance.units[memberUnitID].logicalState == Map::Units::ULS_NORMAL
                            && DAT_UnitsState::instance.units[memberUnitID].dying == 0
                            && (DAT_UnitsState::instance.units[memberUnitID].unitType == Map::Units::UT_S_CATAPULT
                                || DAT_UnitsState::instance.units[memberUnitID].unitType
                                    == Map::Units::UT_S_TREBUCHET)) {

                            DAT_UnitsState::instance.units[memberUnitID].field_0x3b0 = 1;
                        }
                    } while (targetID < this->tribes[tribeID].size);
                    return TRUE;
                }
                break;
            case Map::Units::UIT_ATTACK_LAND:
            case Map::Units::UIT_THROW_COW:
                unitUID = this->tribes[tribeID].owner;
                this->tribes[tribeID].isRallyingUnk = 0;
                tribeMemberIndex = 0;
                if (0 < tribeSize) {
                    do {
                        int const landAttackerID = MACRO_CALL_MEMBER(
                            Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(tribeID, tribeMemberIndex);
                        ++tribeMemberIndex;
                        if ((DAT_UnitsState::instance.units[landAttackerID].logicalState == Map::Units::ULS_NORMAL)
                            && (DAT_UnitsState::instance.units[landAttackerID].dying == 0)) {
                            switch (DAT_UnitsState::instance.units[landAttackerID].unitType) {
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
                                if (DAT_UnitsState::instance.units[landAttackerID].state.generic
                                    == Map::Units::States::US_RALLYING) {
                                    DAT_UnitsState::instance.units[landAttackerID].state.generic
                                        = Map::Units::States::US_MOVE_TO_DESTINATION;
                                }
                                DAT_UnitsState::instance.units[landAttackerID].field_0x3f8 = 0;
                                DAT_UnitsState::instance.units[landAttackerID].targetingType
                                    = (UnitInstructionTypeShort)unitInstructionType;
                            orderLandAttack:
                                DAT_UnitsState::instance.units[landAttackerID].field_0x3c5 = (byte)unitInstructionType;
                                shortValueB = (short)unitUIDCopy;
                                if (unitInstructionType == Map::Units::UIT_THROW_COW
                                    && (memberUnitType = DAT_UnitsState::instance.units[landAttackerID].unitType,
                                        memberUnitType == Map::Units::UT_S_CATAPULT
                                            || (memberUnitType == Map::Units::UT_S_TREBUCHET))) {
                                    if (DAT_GameState::instance.playerDataArray[unitUID].availableCows <= 0) {
                                        DAT_UnitsState::instance.units[landAttackerID].field_0x3c5
                                            = Map::Units::UIT_ATTACK_LAND;
                                    } else {
                                        DAT_UnitsState::instance.units[landAttackerID].targetingType
                                            = Map::Units::UIT_THROW_COW;
                                        DAT_UnitsState::instance.units[landAttackerID].shootTargetMicroX = shortID * 8;
                                        DAT_UnitsState::instance.units[landAttackerID].shootTargetMicroY
                                            = shortValueB * 8;
                                        DAT_UnitsState::instance.units[landAttackerID].shootTargetZ
                                            = DAT_TileMapState::instance.HeightLayer[DAT_ViewportRenderState::instance
                                                                                         .translationMatrix[unitUIDCopy]
                                                                                         .addXgetTile
                                                + targetID];
                                    }
                                }
                                DAT_UnitsState::instance.units[landAttackerID].attackAtTileX = shortID;
                                DAT_UnitsState::instance.units[landAttackerID].attackAtTileY = shortValueB;
                                DAT_UnitsState::instance.units[landAttackerID].unkAttackRelated = (short)param_5;
                                DAT_UnitsState::instance.units[landAttackerID]._someX_2 = 0;
                                DAT_UnitsState::instance.units[landAttackerID]._someY_2 = 0;
                                MACRO_CALL_MEMBER(
                                    Map::Units::UnitsState_Func::makeUnitStopWalkingByClearingPathProgressState,
                                    DAT_UnitsState::ptr)(landAttackerID);
                                DAT_UnitsState::instance.units[landAttackerID].shootBeforeStop = 10;
                                break;
                            case Map::Units::UT_S_CATAPULT:
                            case Map::Units::UT_S_TREBUCHET:
                                if (DAT_UnitsState::instance.units[landAttackerID]
                                        .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                                    != 0)
                                    // shared tail, as in the original (writing a shared tail out costs 0.8 to 1.0)
                                    goto orderLandAttack;
                            }
                        }
                    } while (tribeMemberIndex < this->tribes[tribeID].size);
                    return TRUE;
                }
                break;
            case Map::Units::UIT_THROW_OIL:
                targetID = 0;
                this->tribes[tribeID].isRallyingUnk = 0;
                if (0 < tribeSize) {
                    do {
                        unitIDOrX = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(
                            tribeID, targetID);
                        ++targetID;
                        if (DAT_UnitsState::instance.units[unitIDOrX].logicalState == Map::Units::ULS_NORMAL
                            && DAT_UnitsState::instance.units[unitIDOrX].dying == 0
                            && DAT_UnitsState::instance.units[unitIDOrX].unitType == Map::Units::UT_E_ENGINEER) {
                            DAT_UnitsState::instance.units[unitIDOrX].targetingType = Map::Units::UIT_THROW_OIL;
                            DAT_UnitsState::instance.units[unitIDOrX].attackAtTileX = shortID;
                            DAT_UnitsState::instance.units[unitIDOrX].attackAtTileY = (short)unitUID;
                            DAT_UnitsState::instance.units[unitIDOrX].plannedDestinationX = shortID;
                            DAT_UnitsState::instance.units[unitIDOrX].plannedDestinationY = (short)unitUID;
                            MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::deselectUnit, DAT_UnitsState::ptr)(
                                unitIDOrX);
                            MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::clearOrDeselectUnitFromSelection,
                                DAT_UnitsState::ptr)(this->tribes[tribeID].owner, unitIDOrX, 0);
                            DAT_UnitsState::instance.units[unitIDOrX]._someX_2 = 0;
                            DAT_UnitsState::instance.units[unitIDOrX]._someY_2 = 0;
                        }
                    } while (targetID < this->tribes[tribeID].size);
                    return TRUE;
                }
                break;
            case Map::Units::UIT_LIGHT_PITCH:
                this->tribes[tribeID].isRallyingUnk = 0;
                tribeMemberIndex = 0;
                if ((DAT_TileMapState::instance.pitchDitches[id].uid == unitUID) && (0 < tribeSize)) {
                    do {
                        memberUnitID = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(
                            tribeID, tribeMemberIndex);
                        ++tribeMemberIndex;
                        if ((DAT_UnitsState::instance.units[memberUnitID].logicalState == Map::Units::ULS_NORMAL)
                            && (DAT_UnitsState::instance.units[memberUnitID].dying == 0)) {
                            DAT_UnitsState::instance.units[memberUnitID]._someX_2 = 0;
                            DAT_UnitsState::instance.units[memberUnitID]._someY_2 = 0;
                            memberUnitType = DAT_UnitsState::instance.units[memberUnitID].unitType;
                            if ((memberUnitType == Map::Units::UT_E_ARCHER)
                                || (memberUnitType == Map::Units::UT_A_ARCHER)) {
                                shortValueB = DAT_TileMapState::instance.pitchDitches[targetID].y;
                                DAT_UnitsState::instance.units[memberUnitID].shootTargetMicroX
                                    = DAT_TileMapState::instance.pitchDitches[targetID].x * 8 + 4;
                                int const ditchTile = DAT_TileMapState::instance.pitchDitches[targetID].tile;
                                DAT_UnitsState::instance.units[memberUnitID].shootTargetMicroY = shortValueB * 8 + 4;
                                DAT_UnitsState::instance.units[memberUnitID].shootTargetZ
                                    = (ushort)DAT_TileMapState::instance.HeightLayer[ditchTile];
                                DAT_UnitsState::instance.units[memberUnitID].shootTargetedUnit = -1;
                                DAT_UnitsState::instance.units[memberUnitID].targetID_OR_targetBuildingID = shortID;
                                DAT_UnitsState::instance.units[memberUnitID]
                                    .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                                    = unitUID;
                                DAT_UnitsState::instance.units[memberUnitID].field_0x3c5 = Map::Units::UIT_LIGHT_PITCH;
                                DAT_UnitsState::instance.units[memberUnitID].targetingType
                                    = Map::Units::UIT_LIGHT_PITCH;
                                DAT_UnitsState::instance.units[memberUnitID].field_0x3f8 = 0;
                                MACRO_CALL_MEMBER(
                                    Map::Units::UnitsState_Func::makeUnitStopWalkingByClearingPathProgressState,
                                    DAT_UnitsState::ptr)(memberUnitID);
                                DAT_UnitsState::instance.units[memberUnitID].shootBeforeStop = 10;
                            }
                        }
                    } while (tribeMemberIndex < this->tribes[tribeID].size);
                    return TRUE;
                }
                /*
                  An explicit break: this arm sat last and fell out of the switch to the
                  shared `return 1`, which is where the original's 0x5289a3 block jumps
                  (0x52a156). It is no longer last.
                 */
                break;
            case Map::Units::UIT_ATTACK_BUILDING:
            case (Map::Units::UIT_UNKNOWN_36):
            case Map::Units::UIT_UNKNOWN_38:
                tribeMemberIndex = 0;
                id = 0;
                this->tribes[tribeID].targetBuildingID = shortID;
                this->tribes[tribeID].targetBuildingUID = unitUID;
                this->tribes[tribeID].isRallyingUnk = 0;
                if (0 < tribeSize) {
                    do {
                        memberUnitID = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(
                            tribeID, tribeMemberIndex);
                        ++tribeMemberIndex;
                        if (DAT_UnitsState::instance.units[memberUnitID].logicalState != Map::Units::ULS_NORMAL
                            || DAT_UnitsState::instance.units[memberUnitID].dying != 0
                            || DAT_UnitsState::instance.units[memberUnitID].field_0x413 != 0)
                            continue;
                        DAT_UnitsState::instance.units[memberUnitID]._someX_2 = 0;
                        DAT_UnitsState::instance.units[memberUnitID]._someY_2 = 0;
                        /*
                          Arm order from 0x52a3fc: seven dwords, 0x49-entry byte table at
                          0x52a418, base 5. By address the arms are 0x528b7e (horse
                          archer), 0x528b83 (the other five ranged types), 0x528c76
                          (the five siege types), 0x528ca2 (battering ram), 0x528ccd
                          (knight) and 0x528ce4 (the ten melee types). The import had the
                          two fall-through pairs the wrong way round: knight-into-melee
                          first and horse-archer-into-ranged last.

                          orderBuildingAttack is inside the horse archer arm's tail, which is why
                          the siege arm's `goto` is backward in the original (0x528c76 to
                          0x528c46). With that arm moved to the front it needs an explicit
                          `break` - the original ends it `jmp 0x528cfb`, the switch's exit.
                         */
                        switch (DAT_UnitsState::instance.units[memberUnitID].unitType) {
                        case Map::Units::UT_A_HARCHER:
                            ++mountedOrRamCount;
                            /*
                              The ranged types share this arm; only the horse archer counts
                              towards mountedOrRamCount, which is why the decompiler had them
                              jumping in from their own label.
                             */
                        case Map::Units::UT_E_ARCHER:
                        case Map::Units::UT_E_XBOW:
                        case Map::Units::UT_A_ARCHER:
                        case Map::Units::UT_A_SLINGER:
                        case Map::Units::UT_A_FIRETHROWER:
                            if (unitInstructionType == Map::Units::UIT_UNKNOWN_36) {
                                switch (DAT_BuildingsState::instance.buildings[targetID].buildingType) {
                                case Map::Buildings::BT_GATEHOUSELARGE:
                                case Map::Buildings::BT_GATEHOUSESMALL:
                                case Map::Buildings::BT_WOODGATE1:
                                case Map::Buildings::BT_WOODGATE2:
                                case Map::Buildings::BT_TOWER1:
                                case Map::Buildings::BT_TOWER2:
                                case Map::Buildings::BT_TOWER3:
                                case Map::Buildings::BT_TOWER4:
                                case Map::Buildings::BT_TOWER5:
                                    // these two jump into shared tails, as in the original (writing one out costs 0.8
                                    // to 1.0)
                                    goto shootAtBuilding;
                                }
                                goto countMeleeAttacker;
                            }
                            if (unitInstructionType != Map::Units::UIT_UNKNOWN_38) {
                            shootAtBuilding:
                                /*
                                  attack buildings
                                 */
                                if (DAT_UnitsState::instance.units[memberUnitID].state.generic
                                    == Map::Units::States::US_RALLYING) {
                                    DAT_UnitsState::instance.units[memberUnitID].state.generic
                                        = Map::Units::States::US_MOVE_TO_DESTINATION;
                                }
                                shortValueA
                                    = (short)((int)(DAT_BuildingsState::instance.buildings[targetID].widthOrHeight * 8)
                                        / 2);
                                DAT_UnitsState::instance.units[memberUnitID].shootTargetMicroX
                                    = DAT_BuildingsState::instance.buildings[targetID].x * 8 + shortValueA;
                                shortValueB = DAT_BuildingsState::instance.buildings[targetID].terrainHeightUnk;
                                DAT_UnitsState::instance.units[memberUnitID].shootTargetMicroY
                                    = DAT_BuildingsState::instance.buildings[targetID].y * 8 + shortValueA;
                                DAT_UnitsState::instance.units[memberUnitID].shootTargetZ = shortValueB;
                                DAT_UnitsState::instance.units[memberUnitID].shootTargetedUnit = -1;
                                DAT_UnitsState::instance.units[memberUnitID].targetID_OR_targetBuildingID = shortID;
                                DAT_UnitsState::instance.units[memberUnitID]
                                    .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                                    = unitUID;
                            orderBuildingAttack:
                                DAT_UnitsState::instance.units[memberUnitID].field_0x3c5
                                    = Map::Units::UIT_ATTACK_BUILDING;
                                DAT_UnitsState::instance.units[memberUnitID].targetingType
                                    = Map::Units::UIT_ATTACK_BUILDING;
                                DAT_UnitsState::instance.units[memberUnitID].field_0x3f8 = 0;
                                MACRO_CALL_MEMBER(
                                    Map::Units::UnitsState_Func::makeUnitStopWalkingByClearingPathProgressState,
                                    DAT_UnitsState::ptr)(memberUnitID);
                                DAT_UnitsState::instance.units[memberUnitID].shootBeforeStop = 10;
                            }
                            break;
                        case Map::Units::UT_S_CATAPULT:
                        case Map::Units::UT_S_TREBUCHET:
                        case Map::Units::UT_S_MANGONEL:
                        case Map::Units::UT_S_BALLISTA:
                        case Map::Units::UT_S_FBALLISTA:
                            if (unitInstructionType == Map::Units::UIT_UNKNOWN_38
                                || DAT_BuildingsState::instance.buildings[targetID].buildingType
                                    == Map::Buildings::BT_PITCHDITCH)
                                break;
                            DAT_UnitsState::instance.units[memberUnitID].targetID_OR_targetBuildingID = shortID;
                            DAT_UnitsState::instance.units[memberUnitID]
                                .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                                = unitUID;
                            // shared tail, as in the original: writing it out here costs 1.0
                            goto orderBuildingAttack;
                        case Map::Units::UT_S_BATTERINGRAM:
                            if ((DAT_BuildingsState::instance.buildings[targetID].buildingType
                                    != Map::Buildings::BT_PITCHDITCH)
                                && (DAT_UnitsState::instance.units[memberUnitID]
                                        .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                                    == 4)) {
                                ++id;
                                ++mountedOrRamCount;
                            }
                            break;
                        case Map::Units::UT_E_KNIGHT:
                            if (DAT_BuildingsState::instance.buildings[targetID].buildingType
                                != Map::Buildings::BT_PITCHDITCH) {
                                ++mountedOrRamCount;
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
                        countMeleeAttacker:
                            if (DAT_BuildingsState::instance.buildings[targetID].buildingType
                                != Map::Buildings::BT_PITCHDITCH) {
                                ++id;
                            }
                            break;
                        }
                    } while (tribeMemberIndex < this->tribes[tribeID].size);
                }
                if ((((DAT_GameSynchronyState::instance.currentGameMode == Game::GM_SOLITARY)
                         || (DAT_GameState::instance.mapAndTime.skirmishStrongWalls == 0))
                        || (uint)(DAT_BuildingsState::instance.buildings[targetID].buildingType
                               // not a tower; the range written as two comparisons costs 0.1
                               - Map::Buildings::BT_TOWER1)
                            > Map::Buildings::BT_TOWER5 - Map::Buildings::BT_TOWER1)

                    /*
                      Again the melee counter against zero, which the decompiler rendered
                      as `id | x | id != 0`.
                     */
                    && (id != 0)) {
                    int const buildingSelectionTargetID = this->tribes[tribeID].selectionTargetUnitID;
                    if (unitInstructionType == Map::Units::UIT_ATTACK_BUILDING
                        || unitInstructionType == Map::Units::UIT_UNKNOWN_38) {
                        memberUnitID = (int)DAT_UnitsState::instance.units[buildingSelectionTargetID].owner;
                    } else {
                        memberUnitID = 0;
                    }
                    MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::pathfindingForAttacksUnk,
                        DAT_PathFindingState::ptr)(tribeID, targetID, id,
                        (short)DAT_TileMapState::instance
                            .PathConnectionLayer[DAT_UnitsState::instance.units[buildingSelectionTargetID].tile],
                        memberUnitID);
                    MACRO_CALL_MEMBER(Map::Units::TribesState_Func::sortTribePathDestinationsByCost, this)(
                        tribeID, mountedOrRamCount);
                    if ((DAT_PathFindingState::instance.searchQueue.destinationsArray[0].tile2OrAHelper != 0)
                        && (tribeMemberIndex = 0, 0 < this->tribes[tribeID].size)) {
                        Navigation::PathHelper12* destination
                            = DAT_PathFindingState::instance.searchQueue.destinationsArray;
                        do {
                            int const buildingAttackerID
                                = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(
                                    tribeID, tribeMemberIndex);
                            ++tribeMemberIndex;
                            if (DAT_UnitsState::instance.units[buildingAttackerID].logicalState
                                    == Map::Units::ULS_NORMAL
                                && DAT_UnitsState::instance.units[buildingAttackerID].dying == 0
                                && DAT_UnitsState::instance.units[buildingAttackerID].field_0x413 == 0) {
                                memberUnitType = DAT_UnitsState::instance.units[buildingAttackerID].unitType;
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
                                    if (unitInstructionType == Map::Units::UIT_UNKNOWN_36)
                                        // the original jumps into the melee arm (not measured here; writing other
                                        // shared tails out cost 0.8 to 1.0)
                                        goto sendToBuilding;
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
                                sendToBuilding:
                                    if (memberUnitType != Map::Units::UT_S_BATTERINGRAM)
                                        // one shared block, as in the original; each goto below reaches it too
                                        goto takeNextDestination;
                                    if (DAT_UnitsState::instance.units[buildingAttackerID]
                                            .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                                        != 4)
                                        break;
                                    if (ramApproachSearched) {
                                    takeNextDestination:
                                        memberUnitID = destination->tile1;
                                        if (memberUnitID == 0)
                                            break;
                                        int const standTileY = DAT_ViewportRenderState::instance
                                                                   .tileTranslationMatrix_YComponent[memberUnitID];
                                        unitUID = memberUnitID
                                            - DAT_ViewportRenderState::instance.translationMatrix[standTileY]
                                                  .addXgetTile;
                                        DAT_UnitsState::instance.units[buildingAttackerID].targetingType
                                            = Map::Units::UIT_NONE;
                                        DAT_UnitsState::instance.units[buildingAttackerID].plannedDestinationX
                                            = (short)unitUID;
                                        DAT_UnitsState::instance.units[buildingAttackerID].plannedDestinationY
                                            = standTileY;
                                        if (DAT_UnitsState::instance.units[buildingAttackerID].state.generic
                                            == Map::Units::States::US_MELEE_ATTACK) {
                                            DAT_UnitsState::instance.units[buildingAttackerID].movementCooldown
                                                = DAT_UnitsState::instance.units[buildingAttackerID].movementSpeed * -4;
                                        }
                                        DAT_UnitsState::instance.units[buildingAttackerID].state.generic
                                            = Map::Units::States::US_MOVE_TO_DESTINATION;
                                        succeeded = MACRO_CALL_MEMBER(
                                            Map::Units::TribesState_Func::isTribeAllAssassins, this)(tribeID);
                                        if (!succeeded) {
                                            DAT_PathFindingState::instance.notAllAssassinsUnk = 1;
                                        } else {
                                            DAT_PathFindingState::instance.allAssassinsUnk = 1;
                                        }
                                        MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::setDestinationForUnit,
                                            DAT_UnitsState::ptr)(buildingAttackerID, unitUID, standTileY, 0);
                                        DAT_UnitsState::instance.units[buildingAttackerID].movementType_OR_targetUnitID
                                            = 0;
                                        DAT_PathFindingState::instance.notAllAssassinsUnk = 0;
                                        unitIDOrX = destination->tile2OrAHelper;
                                        DAT_UnitsState::instance.units[buildingAttackerID].targetedBuildingTile
                                            = unitIDOrX;
                                        int const attackTileY = DAT_ViewportRenderState::instance
                                                                    .tileTranslationMatrix_YComponent[unitIDOrX];
                                        DAT_UnitsState::instance.units[buildingAttackerID].attackAtTileY = attackTileY;
                                        shortValueB = (short)destination->tile2OrAHelper
                                            - (short)DAT_ViewportRenderState::instance.translationMatrix[attackTileY]
                                                  .addXgetTile;
                                        ++destination;
                                    } else {
                                        memberUnitID = MACRO_CALL_MEMBER(
                                            Map::Navigation::PathFindingState_Func::findBuildingAccessPoint,
                                            DAT_PathFindingState::ptr)(buildingAttackerID, targetID, &param_5);
                                        ramApproachSearched = TRUE;
                                        if (memberUnitID == 0)
                                            goto takeNextDestination;
                                        int const accessTileY = DAT_ViewportRenderState::instance
                                                                    .tileTranslationMatrix_YComponent[memberUnitID];
                                        unitUID = memberUnitID
                                            - DAT_ViewportRenderState::instance.translationMatrix[accessTileY]
                                                  .addXgetTile;
                                        succeeded
                                            = MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::setDestinationForUnit,
                                                DAT_UnitsState::ptr)(buildingAttackerID, unitUID, accessTileY, 0);
                                        if (!succeeded)
                                            goto takeNextDestination;
                                        DAT_UnitsState::instance.units[buildingAttackerID].targetingType
                                            = Map::Units::UIT_NONE;
                                        DAT_UnitsState::instance.units[buildingAttackerID].plannedDestinationX
                                            = (short)unitUID;
                                        DAT_UnitsState::instance.units[buildingAttackerID].plannedDestinationY
                                            = accessTileY;
                                        if (DAT_UnitsState::instance.units[buildingAttackerID].state.generic
                                            == Map::Units::States::US_MELEE_ATTACK) {
                                            DAT_UnitsState::instance.units[buildingAttackerID].movementCooldown
                                                = DAT_UnitsState::instance.units[buildingAttackerID].movementSpeed * -4;
                                        }
                                        DAT_UnitsState::instance.units[buildingAttackerID].state.generic
                                            = Map::Units::States::US_MOVE_TO_DESTINATION;
                                        DAT_UnitsState::instance.units[buildingAttackerID].movementType_OR_targetUnitID
                                            = 0;
                                        DAT_PathFindingState::instance.notAllAssassinsUnk = 0;
                                        int const accessAttackTileY = DAT_ViewportRenderState::instance
                                                                          .tileTranslationMatrix_YComponent[param_5];
                                        DAT_UnitsState::instance.units[buildingAttackerID].targetedBuildingTile
                                            = param_5;
                                        DAT_UnitsState::instance.units[buildingAttackerID].attackAtTileY
                                            = accessAttackTileY;
                                        shortValueB = (short)param_5
                                            - (short)DAT_ViewportRenderState::instance
                                                  .translationMatrix[accessAttackTileY]
                                                  .addXgetTile;
                                    }
                                    DAT_UnitsState::instance.units[buildingAttackerID].attackAtTileX = shortValueB;
                                    break;
                                }
                            }
                        } while (tribeMemberIndex < this->tribes[tribeID].size);
                        return TRUE;
                    }
                }
                break;
            case Map::Units::UIT_ATTACK_WALL:
            case Map::Units::UIT_UNKNOWN_35:
            case Map::Units::UIT_UNKNOWN_37:
                tribeMemberIndex = 0;
                id = 0;
                this->tribes[tribeID].isRallyingUnk = 0;
                if (0 < tribeSize) {
                    do {
                        unitIDOrX = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(
                            tribeID, tribeMemberIndex);
                        ++tribeMemberIndex;
                        if (DAT_UnitsState::instance.units[unitIDOrX].logicalState != Map::Units::ULS_NORMAL
                            || DAT_UnitsState::instance.units[unitIDOrX].dying != 0
                            || DAT_UnitsState::instance.units[unitIDOrX].field_0x413 != 0)
                            continue;
                        DAT_UnitsState::instance.units[unitIDOrX]._someX_2 = 0;
                        DAT_UnitsState::instance.units[unitIDOrX]._someY_2 = 0;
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
                        switch (DAT_UnitsState::instance.units[unitIDOrX].unitType) {
                        case Map::Units::UT_A_HARCHER:
                            ++mountedOrRamCount;
                            /*
                              The ranged types share this arm; only the horse archer counts
                              towards mountedOrRamCount.
                             */
                        case Map::Units::UT_E_ARCHER:
                        case Map::Units::UT_E_XBOW:
                        case Map::Units::UT_A_ARCHER:
                        case Map::Units::UT_A_SLINGER:
                        case Map::Units::UT_A_ASSASSIN:
                        case Map::Units::UT_A_FIRETHROWER:
                            if (unitInstructionType == Map::Units::UIT_UNKNOWN_35) {
                                ++id;
                            }
                            break;
                        case Map::Units::UT_S_CATAPULT:
                        case Map::Units::UT_S_TREBUCHET:
                        case Map::Units::UT_S_MANGONEL:
                        case Map::Units::UT_S_BALLISTA:
                        case Map::Units::UT_S_FBALLISTA:
                            if (unitInstructionType != Map::Units::UIT_UNKNOWN_37) {
                                int const wallTileY
                                    = DAT_ViewportRenderState::instance.tileTranslationMatrix_YComponent[targetID];
                                DAT_UnitsState::instance.units[unitIDOrX].targetID_OR_targetBuildingID = shortID;
                                DAT_UnitsState::instance.units[unitIDOrX]
                                    .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                                    = unitUID;
                                DAT_UnitsState::instance.units[unitIDOrX].attackAtTileY = wallTileY;
                                DAT_UnitsState::instance.units[unitIDOrX].attackAtTileX = shortID
                                    - (short)DAT_ViewportRenderState::instance.translationMatrix[wallTileY].addXgetTile;
                                DAT_UnitsState::instance.units[unitIDOrX].field_0x3c5 = Map::Units::UIT_ATTACK_WALL;
                                DAT_UnitsState::instance.units[unitIDOrX].targetingType = Map::Units::UIT_ATTACK_WALL;
                                MACRO_CALL_MEMBER(
                                    Map::Units::UnitsState_Func::makeUnitStopWalkingByClearingPathProgressState,
                                    DAT_UnitsState::ptr)(unitIDOrX);
                                DAT_UnitsState::instance.units[unitIDOrX].shootBeforeStop = 10;
                            }
                            break;
                        case Map::Units::UT_S_TOWER:
                            tileOrHeight = MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::findFreeTileNearby,
                                DAT_UnitsState::ptr)(unitIDOrX, targetID);
                            if (tileOrHeight != 0) {
                                MACRO_CALL_MEMBER(
                                    Map::Units::UnitsState_Func::setDestinationForUnit, DAT_UnitsState::ptr)(unitIDOrX,
                                    tileOrHeight
                                        - DAT_ViewportRenderState::instance
                                            .translationMatrix[DAT_ViewportRenderState::instance
                                                    .tileTranslationMatrix_YComponent[tileOrHeight]]
                                            .addXgetTile,
                                    DAT_ViewportRenderState::instance.tileTranslationMatrix_YComponent[tileOrHeight],
                                    0);
                                int const towerWallTileY
                                    = DAT_ViewportRenderState::instance.tileTranslationMatrix_YComponent[targetID];
                                DAT_UnitsState::instance.units[unitIDOrX].targetingType = Map::Units::UIT_ATTACK_WALL;
                                DAT_UnitsState::instance.units[unitIDOrX].state.generic
                                    = Map::Units::States::US_MOVE_TO_DESTINATION;
                                DAT_UnitsState::instance.units[unitIDOrX].targetID_OR_targetBuildingID = shortID;
                                DAT_UnitsState::instance.units[unitIDOrX].targetedBuildingTile = targetID;
                                DAT_UnitsState::instance.units[unitIDOrX].digTileTarget = tileOrHeight;
                                DAT_UnitsState::instance.units[unitIDOrX].attackAtTileY = towerWallTileY;
                                DAT_UnitsState::instance.units[unitIDOrX].attackAtTileX = shortID
                                    - (short)DAT_ViewportRenderState::instance.translationMatrix[towerWallTileY]
                                          .addXgetTile;
                            }
                            break;
                        case Map::Units::UT_S_BATTERINGRAM:
                            if (DAT_UnitsState::instance.units[unitIDOrX]
                                    .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                                != 4) {
                                break;
                            }
                            ++interceptXOrRamCount;
                            /*
                              a crewed ram counts as a horseman too, which is the goto the
                              decompiler printed back into this arm
                             */
                        case Map::Units::UT_E_KNIGHT:
                            ++mountedOrRamCount;
                        case Map::Units::UT_TUNNELER:
                        case Map::Units::UT_E_SPEAR:
                        case Map::Units::UT_E_PIKE:
                        case Map::Units::UT_E_MACE:
                        case Map::Units::UT_E_SWORD:
                        case Map::Units::UT_E_MONK:
                        case Map::Units::UT_LORD:
                        case Map::Units::UT_A_SLAVE:
                        case Map::Units::UT_A_SWORDSMAN:
                            ++id;
                            break;
                        }
                    } while (tribeMemberIndex < this->tribes[tribeID].size);
                }
                if ((DAT_GameSynchronyState::instance.currentGameMode != Game::GM_SOLITARY)
                    && (DAT_GameState::instance.mapAndTime.skirmishStrongWalls != 0)) {
                    id = interceptXOrRamCount;
                }
                /*
                  The melee counter against zero again, as at the two sites above.
                 */
                if (id != 0) {
                    int const wallSelectionTargetID = this->tribes[tribeID].selectionTargetUnitID;
                    if (unitInstructionType == Map::Units::UIT_ATTACK_WALL
                        || unitInstructionType == Map::Units::UIT_UNKNOWN_37) {
                        shortValueA = DAT_UnitsState::instance.units[wallSelectionTargetID].facingDirection;
                        memberUnitID = (int)DAT_UnitsState::instance.units[wallSelectionTargetID].owner;
                    } else {
                        shortValueA = DAT_UnitsState::instance.units[wallSelectionTargetID].facingDirection;
                        memberUnitID = 0;
                    }
                    MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::
                                          findFreeSpaceNextToEnemyDefensiveStructureInSameAreaWithinDistance,
                        DAT_PathFindingState::ptr)(targetID, id,
                        (short)DAT_TileMapState::instance
                            .PathConnectionLayer[DAT_UnitsState::instance.units[wallSelectionTargetID].tile],
                        memberUnitID, 0, shortValueA);
                    MACRO_CALL_MEMBER(Map::Units::TribesState_Func::sortTribePathDestinationsByCost, this)(
                        tribeID, mountedOrRamCount);
                    if ((DAT_PathFindingState::instance.searchQueue.destinationsArray[0].tile2OrAHelper != 0)
                        && (memberUnitID = 0, 0 < this->tribes[tribeID].size)) {
                        Navigation::PathHelper12* destination
                            = DAT_PathFindingState::instance.searchQueue.destinationsArray;
                        do {
                            int const wallAttackerID = MACRO_CALL_MEMBER(
                                Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(tribeID, memberUnitID);
                            ++memberUnitID;
                            if (DAT_UnitsState::instance.units[wallAttackerID].logicalState == Map::Units::ULS_NORMAL
                                && DAT_UnitsState::instance.units[wallAttackerID].dying == 0
                                && DAT_UnitsState::instance.units[wallAttackerID].field_0x413 == 0) {
                                memberUnitType = DAT_UnitsState::instance.units[wallAttackerID].unitType;
                                switch (memberUnitType) {
                                case Map::Units::UT_E_ARCHER:
                                case Map::Units::UT_E_XBOW:
                                case Map::Units::UT_A_ARCHER:
                                case Map::Units::UT_A_SLINGER:
                                case Map::Units::UT_A_ASSASSIN:
                                case Map::Units::UT_A_HARCHER:
                                case Map::Units::UT_A_FIRETHROWER:
                                    if (unitInstructionType != Map::Units::UIT_UNKNOWN_35) {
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
                                        if (DAT_UnitsState::instance.units[wallAttackerID]
                                                .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                                            != 4)
                                            break;
                                        if (!ramApproachSearched) {
                                            ramApproachSearched = TRUE;
                                            approachTile
                                                = MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::
                                                                        findUnitPreferredOrientationBasedConnectedTile,
                                                    DAT_PathFindingState::ptr)(wallAttackerID, targetID);
                                            if (approachTile != 0) {
                                                int const ramTileY
                                                    = DAT_ViewportRenderState::instance
                                                          .tileTranslationMatrix_YComponent[approachTile];
                                                unitUID = approachTile
                                                    - DAT_ViewportRenderState::instance.translationMatrix[ramTileY]
                                                          .addXgetTile;
                                                succeeded = MACRO_CALL_MEMBER(
                                                    Map::Units::UnitsState_Func::setDestinationForUnit,
                                                    DAT_UnitsState::ptr)(wallAttackerID, unitUID, ramTileY, 0);
                                                if (succeeded) {
                                                    DAT_UnitsState::instance.units[wallAttackerID].targetingType
                                                        = Map::Units::UIT_NONE;
                                                    DAT_UnitsState::instance.units[wallAttackerID].plannedDestinationX
                                                        = (short)unitUID;
                                                    DAT_UnitsState::instance.units[wallAttackerID].plannedDestinationY
                                                        = ramTileY;
                                                    if (DAT_UnitsState::instance.units[wallAttackerID].state.generic
                                                        == Map::Units::States::US_MELEE_ATTACK) {
                                                        DAT_UnitsState::instance.units[wallAttackerID].movementCooldown
                                                            = DAT_UnitsState::instance.units[wallAttackerID]
                                                                  .movementSpeed
                                                            * -4;
                                                    }
                                                    DAT_UnitsState::instance.units[wallAttackerID].state.generic
                                                        = Map::Units::States::US_MOVE_TO_DESTINATION;
                                                    DAT_UnitsState::instance.units[wallAttackerID]
                                                        .movementType_OR_targetUnitID = 0;
                                                    DAT_PathFindingState::instance.notAllAssassinsUnk = 0;
                                                    int const ramWallTileY
                                                        = DAT_ViewportRenderState::instance
                                                              .tileTranslationMatrix_YComponent[targetID];
                                                    DAT_UnitsState::instance.units[wallAttackerID].targetedBuildingTile
                                                        = targetID;
                                                    DAT_UnitsState::instance.units[wallAttackerID].attackAtTileY
                                                        = ramWallTileY;
                                                    DAT_UnitsState::instance.units[wallAttackerID].attackAtTileX
                                                        = shortID
                                                        - (short)DAT_ViewportRenderState::instance
                                                              .translationMatrix[ramWallTileY]
                                                              .addXgetTile;
                                                    break;
                                                }
                                            }
                                        }
                                    }
                                    approachTile = destination->tile1;
                                    if (approachTile != 0) {
                                        int const wallStandTileY = DAT_ViewportRenderState::instance
                                                                       .tileTranslationMatrix_YComponent[approachTile];
                                        unitIDOrX = approachTile
                                            - DAT_ViewportRenderState::instance.translationMatrix[wallStandTileY]
                                                  .addXgetTile;
                                        DAT_UnitsState::instance.units[wallAttackerID].targetingType
                                            = Map::Units::UIT_NONE;
                                        DAT_UnitsState::instance.units[wallAttackerID].plannedDestinationX
                                            = (short)unitIDOrX;
                                        DAT_UnitsState::instance.units[wallAttackerID].plannedDestinationY
                                            = wallStandTileY;
                                        DAT_PathFindingState::instance.notAllAssassinsUnk = 1;
                                        if (DAT_UnitsState::instance.units[wallAttackerID].state.generic
                                            == Map::Units::States::US_MELEE_ATTACK) {
                                            DAT_UnitsState::instance.units[wallAttackerID].movementCooldown
                                                = DAT_UnitsState::instance.units[wallAttackerID].movementSpeed * -4;
                                        }
                                        DAT_UnitsState::instance.units[wallAttackerID].state.generic
                                            = Map::Units::States::US_MOVE_TO_DESTINATION;
                                        MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::setDestinationForUnit,
                                            DAT_UnitsState::ptr)(wallAttackerID, unitIDOrX, wallStandTileY, 0);
                                        DAT_PathFindingState::instance.notAllAssassinsUnk = 0;
                                        unitIDOrX = destination->tile2OrAHelper;
                                        shortValueB = (short)destination->tile2OrAHelper;
                                        DAT_UnitsState::instance.units[wallAttackerID].movementType_OR_targetUnitID = 0;
                                        DAT_UnitsState::instance.units[wallAttackerID].targetedBuildingTile = unitIDOrX;
                                        shortValueA = DAT_ViewportRenderState::instance
                                                          .tileTranslationMatrix_YComponent[unitIDOrX];
                                        DAT_UnitsState::instance.units[wallAttackerID].attackAtTileY = shortValueA;
                                        ++destination;
                                        DAT_UnitsState::instance.units[wallAttackerID].attackAtTileX = shortValueB
                                            - (short)DAT_ViewportRenderState::instance.translationMatrix[shortValueA]
                                                  .addXgetTile;
                                    }
                                }
                            }
                        } while (memberUnitID < this->tribes[tribeID].size);
                        return TRUE;
                    }
                }
                break;
            case Map::Units::UIT_SET_LADDER:
                memberUnitID = 0;
                id = 0;
                this->tribes[tribeID].isRallyingUnk = 0;
                if (0 < tribeSize) {
                    do {
                        int const ladderUnitID = MACRO_CALL_MEMBER(
                            Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(tribeID, memberUnitID);
                        ++memberUnitID;
                        if (DAT_UnitsState::instance.units[ladderUnitID].logicalState == Map::Units::ULS_NORMAL
                            && DAT_UnitsState::instance.units[ladderUnitID].dying == 0
                            && DAT_UnitsState::instance.units[ladderUnitID].unitType == Map::Units::UT_E_LADDER) {
                            ++id;
                            DAT_UnitsState::instance.units[ladderUnitID]._someX_2 = 0;
                            DAT_UnitsState::instance.units[ladderUnitID]._someY_2 = 0;
                        }
                    } while (memberUnitID < this->tribes[tribeID].size);
                    /*
                      The melee counter against zero, as at the first site.
                     */
                    if (id != 0) {
                        int const ladderSelectionTargetID = this->tribes[tribeID].selectionTargetUnitID;
                        MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::
                                              populateDestinationsArrayWithWallTileAndFreeTilePairInSameArea,
                            DAT_PathFindingState::ptr)(targetID, id,
                            (short)DAT_TileMapState::instance
                                .PathConnectionLayer[DAT_UnitsState::instance.units[ladderSelectionTargetID].tile],
                            DAT_UnitsState::instance.units[ladderSelectionTargetID].owner);
                        MACRO_CALL_MEMBER(Map::Units::TribesState_Func::sortTribePathDestinationsByCost, this)(
                            tribeID, 0);
                        if ((DAT_PathFindingState::instance.searchQueue.destinationsArray[0].tile2OrAHelper != 0)
                            && (targetID = 0, 0 < this->tribes[tribeID].size)) {
                            PathHelper12* destination = DAT_PathFindingState::instance.searchQueue.destinationsArray;
                            do {
                                int const laddermanID = MACRO_CALL_MEMBER(
                                    Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(tribeID, targetID);
                                ++targetID;
                                if (DAT_UnitsState::instance.units[laddermanID].logicalState == Map::Units::ULS_NORMAL
                                    && DAT_UnitsState::instance.units[laddermanID].dying == 0
                                    && DAT_UnitsState::instance.units[laddermanID].unitType == Map::Units::UT_E_LADDER
                                    && (freeTile = destination->tile1, freeTile != 0)) {
                                    /*
                                      set ladder men destination to free id next to defensive structure
                                     */
                                    int const freeTileY
                                        = DAT_ViewportRenderState::instance.tileTranslationMatrix_YComponent[freeTile];
                                    uint const freeTileX = freeTile
                                        - DAT_ViewportRenderState::instance.translationMatrix[freeTileY].addXgetTile;
                                    DAT_UnitsState::instance.units[laddermanID].targetingType = Map::Units::UIT_NONE;
                                    DAT_UnitsState::instance.units[laddermanID].plannedDestinationX = (short)freeTileX;
                                    DAT_UnitsState::instance.units[laddermanID].plannedDestinationY = freeTileY;
                                    DAT_PathFindingState::instance.notAllAssassinsUnk = 1;
                                    if (DAT_UnitsState::instance.units[laddermanID].state.generic
                                        == Map::Units::States::US_MELEE_ATTACK) {
                                        DAT_UnitsState::instance.units[laddermanID].movementCooldown
                                            = DAT_UnitsState::instance.units[laddermanID].movementSpeed * -4;
                                    }
                                    if (destination->tile2OrAHelper != 0) {
                                        DAT_UnitsState::instance.units[laddermanID].state.generic
                                            = Map::Units::States::US_UNKNOWN_103;
                                    } else {
                                        DAT_UnitsState::instance.units[laddermanID].state.generic
                                            = Map::Units::States::US_MOVE_TO_DESTINATION;
                                    }
                                    MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::setDestinationForUnit,
                                        DAT_UnitsState::ptr)(laddermanID, freeTileX, freeTileY, 0);
                                    DAT_PathFindingState::instance.notAllAssassinsUnk = 0;
                                    /*
                                      One local: the decompiler read the same `tile2OrAHelper`
                                      into two.
                                     */
                                    uint const ladderWallTile = destination->tile2OrAHelper;
                                    /*
                                      set ladder man ladder target id
                                     */
                                    DAT_UnitsState::instance.units[laddermanID].targetedBuildingTile = ladderWallTile;
                                    int const ladderWallTileY = DAT_ViewportRenderState::instance
                                                                    .tileTranslationMatrix_YComponent[ladderWallTile];
                                    DAT_UnitsState::instance.units[laddermanID].attackAtTileY = ladderWallTileY;
                                    ++destination;
                                    DAT_UnitsState::instance.units[laddermanID].attackAtTileX = (short)ladderWallTile
                                        - (short)DAT_ViewportRenderState::instance.translationMatrix[ladderWallTileY]
                                              .addXgetTile;
                                }
                            } while (targetID < this->tribes[tribeID].size);
                            return TRUE;
                        }
                    }
                }
                break;
            case Map::Units::UIT_FILL_MOAT: {
                ushort targetArea
                    = DAT_TileMapState::instance.PathConnectionLayer
                          [DAT_UnitsState::instance.units[this->tribes[tribeID].selectionTargetUnitID].tile];
                this->tribes[tribeID].isRallyingUnk = 0;
                if ((int)(short)targetArea != 0) {
                    targetID = MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::canNavigateFunctionReturnsArea,
                        DAT_PathFindingState::ptr)(this->tribes[tribeID].owner, (short)targetArea, id, unitUID);
                    if (targetID == 0) {
                        return TRUE;
                    }
                    unitUID = DAT_PathFindingState::instance.climbY;
                    unitIDOrX = DAT_PathFindingState::instance.climbX;
                }
            }
            case Map::Units::UIT_DIG_MOAT:
                targetID = unitUID;
                memberUnitID = 0;
                this->tribes[tribeID].isRallyingUnk = 0;
                MACRO_CALL_MEMBER(Map::Units::TribesState_Func::giveUnitSelectionMoveInstructionNoMatchedSpeed, this)(
                    tribeID, unitIDOrX, unitUID, 0, 1);
                if (0 < this->tribes[tribeID].size) {
                    do {
                        int const diggerID = MACRO_CALL_MEMBER(
                            Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(tribeID, memberUnitID);
                        ++memberUnitID;
                        if ((DAT_UnitsState::instance.units[diggerID].logicalState == Map::Units::ULS_NORMAL)
                            && (DAT_UnitsState::instance.units[diggerID].dying == 0)) {
                            switch (DAT_UnitsState::instance.units[diggerID].unitType) {
                            case Map::Units::UT_E_ARCHER:
                            case Map::Units::UT_E_SPEAR:
                            case Map::Units::UT_E_PIKE:
                            case Map::Units::UT_E_MACE:
                            case Map::Units::UT_E_ENGINEER:
                            case Map::Units::UT_A_SLAVE:
                                if (DAT_UnitsState::instance.units[diggerID].state.generic
                                    == Map::Units::States::US_RALLYING) {
                                    DAT_UnitsState::instance.units[diggerID].state.generic
                                        = Map::Units::States::US_MOVE_TO_DESTINATION;
                                }
                                DAT_UnitsState::instance.units[diggerID].targetingType
                                    = (undefined2)unitInstructionType;
                                DAT_UnitsState::instance.units[diggerID].attackAtTileX = (short)unitIDOrX;
                                DAT_UnitsState::instance.units[diggerID].attackAtTileY = (short)targetID;
                                DAT_UnitsState::instance.units[diggerID].targetX = shortID;
                                DAT_UnitsState::instance.units[diggerID].targetY = (UnitStateShort)unitUIDCopy;
                                DAT_UnitsState::instance.units[diggerID].targetedBuildingTile = 0;
                                DAT_UnitsState::instance.units[diggerID].movementType_OR_targetUnitID = 0;
                                DAT_UnitsState::instance.units[diggerID]._someX_2 = 0;
                                DAT_UnitsState::instance.units[diggerID]._someY_2 = 0;
                            }
                        }
                    } while (memberUnitID < this->tribes[tribeID].size);
                    return TRUE;
                }
                break;
            case Map::Units::UIT_CONSTRUCT_SIEGE_EQUIPMENTOIL_DUTYENGINEERRELATED: {
                int buildingUID;
                this->tribes[tribeID].isRallyingUnk = 0;
                short const entryY = DAT_BuildingsState::instance.buildings[id].buildingEntryY;
                short const entryX = DAT_BuildingsState::instance.buildings[id].buildingEntryX;
                tribeMemberIndex = 0;
                succeeded = MACRO_CALL_MEMBER(
                    Rendering::ViewportRenderState_Func::xyAreValid, DAT_ViewportRenderState::ptr)((int)entryX, entryY);
                if (!succeeded) {
                    return FALSE;
                }
                param_5
                    = (int)(short)DAT_TileMapState::instance
                          .PathConnectionLayer[DAT_ViewportRenderState::instance.translationMatrix[entryY].addXgetTile
                              + (int)entryX];
                unitUID = MACRO_CALL_MEMBER(
                    Map::Buildings::BuildingsState_Func::getRequiredEngineersCount, DAT_BuildingsState::ptr)(targetID);
                /*
                  `unitUID | unitUID != 0` is only ever truthy when unitUID is non-zero,
                  so this is that test written three ways at once - the same decompiler
                  artifact as the counter below, but harmless here.
                 */
                if ((unitUID != 0
                        || (DAT_BuildingsState::instance.buildings[targetID].buildingType
                            == Map::Buildings::BT_OILSMELTER))
                    && 0 < this->tribes[tribeID].size) {
                    do {
                        unitIDOrX = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(
                            tribeID, tribeMemberIndex);
                        memberUnitID = tribeMemberIndex + 1;
                        if (DAT_UnitsState::instance.units[unitIDOrX].logicalState == Map::Units::ULS_NORMAL
                            && DAT_UnitsState::instance.units[unitIDOrX].dying == 0
                            && DAT_UnitsState::instance.units[unitIDOrX].unitType == Map::Units::UT_E_ENGINEER
                            && (unitState = DAT_UnitsState::instance.units[unitIDOrX].state.generic,
                                unitState != Map::Units::States::US_STATE_9Unk
                                    && (unitState != Map::Units::States::US_UNKNOWN_10))
                            && unitState != Map::Units::States::US_SIT_DOWNUnk
                            && unitState != Map::Units::States::US_STATE_12Unk
                            && unitState != Map::Units::States::US_UNKNOWN_13
                            && unitState != Map::Units::States::US_UNKNOWN_14
                            && unitState != Map::Units::States::US_UNKNOWN_15) {
                            DAT_UnitsState::instance.units[unitIDOrX]._someX_2 = 0;
                            DAT_UnitsState::instance.units[unitIDOrX]._someY_2 = 0;
                            char const entryAccessibility = MACRO_CALL_MEMBER(
                                Map::Buildings::BuildingsState_Func::resolveBuildingEntryAccessibility,
                                DAT_BuildingsState::ptr)(targetID, 1, DAT_UnitsState::instance.units[unitIDOrX].x,
                                DAT_UnitsState::instance.units[unitIDOrX].y);
                            /*
                              The `extraout_var` reassembly of the upper three bytes stays,
                              although it is a decompiler artifact: 0x421be0 really returns
                              0, 1 or 2 in the whole of EAX (0x421d4f sets ECX to 1 or 2),
                              and the original's test is `test eax, eax`. Our header
                              declares the callee `char`, so a plain `entryAccessibility != 0` tests only
                              AL and costs 1.7 points (27.9% -> 26.2%). Fixing it properly
                              means giving BuildingsState::resolveBuildingEntryAccessibility
                              an `int` return, which is outside this namespace.
                             */
                            if (((((uint)(extraout_var) & 0xffffff) << 8) | (uint)(byte)(entryAccessibility)) != 0
                                && (buildingUID = MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::
                                                                        calculateCanPlayerUnitsNavigateToAreaFromArea,
                                        DAT_PathFindingState::ptr)((int)DAT_UnitsState::instance.units[unitIDOrX].owner,
                                        param_5,
                                        (short)DAT_TileMapState::instance
                                            .PathConnectionLayer[DAT_UnitsState::instance.units[unitIDOrX].tile],
                                        0),
                                    buildingUID != 0)) {
                                shortValueB = DAT_BuildingsState::instance.buildings[targetID].buildingEntryY;
                                shortValueA = DAT_BuildingsState::instance.buildings[targetID].buildingEntryX;
                                buildingUID = DAT_BuildingsState::instance.buildings[targetID].uid;
                                DAT_UnitsState::instance.units[unitIDOrX].targetID_OR_targetBuildingID = shortID;
                                DAT_UnitsState::instance.units[unitIDOrX].targetUID = buildingUID;
                                MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::setDestinationForUnit,
                                    DAT_UnitsState::ptr)(unitIDOrX, shortValueA, shortValueB, 0);
                                if (DAT_BuildingsState::instance.buildings[targetID].buildingType
                                    == Map::Buildings::BT_OILSMELTER) {
                                    DAT_UnitsState::instance.units[unitIDOrX].state.generic
                                        = Map::Units::States::US_STATE_9Unk;
                                    DAT_UnitsState::instance.units[unitIDOrX].workplaceBuildingID_1 = shortID;
                                } else {
                                    DAT_UnitsState::instance.units[unitIDOrX].state.generic
                                        = Map::Units::States::US_STAND_UPUnk;
                                    DAT_UnitsState::instance.units[unitIDOrX].resourceToDeposit = 0;
                                    MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::deselectUnit, DAT_UnitsState::ptr)(
                                        unitIDOrX);
                                    MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::clearOrDeselectUnitFromSelection,
                                        DAT_UnitsState::ptr)(this->tribes[tribeID].owner, unitIDOrX, 0);
                                    --unitUID;
                                    memberUnitID = tribeMemberIndex;
                                    if (unitUID == 0) {
                                        return TRUE;
                                    }
                                }
                            }
                        }
                        tribeMemberIndex = memberUnitID;
                    } while (tribeMemberIndex < this->tribes[tribeID].size);
                    return TRUE;
                }
                break;
            }
            case Map::Units::UIT_MAN_SIEGE_EQUIPMENT:
                int siegeCrewIndex;
                /*
                  manning siege equipment?
                 */
                this->tribes[tribeID].isRallyingUnk = 0;
                if (DAT_UnitsState::instance.units[id].uid == unitUID
                    && (unitUID = MACRO_CALL_MEMBER(
                            Map::Units::UnitsState_Func::getRemainingRequiredEngineers, DAT_UnitsState::ptr)(id),
                        unitUID != 0)
                    && (memberUnitID = 0, 0 < this->tribes[tribeID].size)) {
                    do {
                        unitIDOrX = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(
                            tribeID, memberUnitID);
                        siegeCrewIndex = memberUnitID + 1;
                        if (DAT_UnitsState::instance.units[unitIDOrX].logicalState == Map::Units::ULS_NORMAL
                            && DAT_UnitsState::instance.units[unitIDOrX].dying == 0
                            && DAT_UnitsState::instance.units[unitIDOrX].unitType == Map::Units::UT_E_ENGINEER) {
                            DAT_UnitsState::instance.units[targetID]._someX_2 = 0;
                            DAT_UnitsState::instance.units[targetID]._someY_2 = 0;
                            param_5 = (int)(short)DAT_TileMapState::instance
                                          .PathConnectionLayer[DAT_UnitsState::instance.units[unitIDOrX].tile];
                            unitInstructionType = Map::Units::UIT_NONE;
                            do {
                                siegeCrewIndex = (int)DAT_UnitsState::instance.units[targetID]
                                                     .digTileY__OR__countLifeCycleEngineersSentToManSiegeEngine;
                                crewX = (int)DAT_AttackInfoDefinedData::instance
                                            .SiegeCrewPositionOffsets[siegeCrewIndex][0]
                                    + (int)DAT_UnitsState::instance.units[targetID].x;
                                crewY = (int)DAT_AttackInfoDefinedData::instance
                                            .SiegeCrewPositionOffsets[siegeCrewIndex][1]
                                    + (int)DAT_UnitsState::instance.units[targetID].y;
                                tileOrHeight = (siegeCrewIndex + 1)
                                    % countof(DAT_AttackInfoDefinedData::instance.SiegeCrewPositionOffsets);
                                DAT_UnitsState::instance.units[targetID]
                                    .digTileY__OR__countLifeCycleEngineersSentToManSiegeEngine = (short)tileOrHeight;
                                succeeded = MACRO_CALL_MEMBER(Rendering::ViewportRenderState_Func::xyAreValid,
                                    DAT_ViewportRenderState::ptr)(crewX, crewY);
                                if (succeeded) {
                                    siegeCrewIndex
                                        = DAT_ViewportRenderState::instance.translationMatrix[crewY].addXgetTile
                                        + crewX;
                                    unitUIDCopy
                                        = (dword)(short)DAT_TileMapState::instance.PathConnectionLayer[siegeCrewIndex];
                                    tileOrHeight = MACRO_CALL_MEMBER(Map::TileMapState_Func::getTotalHeightAtTile,
                                        DAT_TileMapState::ptr)(siegeCrewIndex);
                                    tileOrHeight
                                        = ((int)DAT_UnitsState::instance.units[targetID].buildingHeight
                                              + (int)DAT_UnitsState::instance.units[targetID].terrainOrClimbHeight)
                                        - tileOrHeight;
                                    uint const heightSign = (int)tileOrHeight >> 0x1f;
                                    if ((int)((tileOrHeight ^ heightSign) - heightSign) < 17
                                        && (siegeCrewIndex
                                            = MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::
                                                                    calculateCanPlayerUnitsNavigateToAreaFromArea,
                                                DAT_PathFindingState::ptr)(
                                                (int)DAT_UnitsState::instance.units[targetID].owner, param_5,
                                                unitUIDCopy, 0),
                                            siegeCrewIndex != 0))
                                        break;
                                }
                                unitInstructionType = (UnitInstructionType)(unitInstructionType + 1);
                            } while ((int)unitInstructionType
                                < countof(DAT_AttackInfoDefinedData::instance.SiegeCrewPositionOffsets));
                            MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::setDestinationForUnit, DAT_UnitsState::ptr)(
                                unitIDOrX, crewX, crewY, 0);
                            DAT_UnitsState::instance.units[unitIDOrX].state.generic
                                = Map::Units::States::US_MOVE_TO_DESTINATION;
                            DAT_UnitsState::instance.units[unitIDOrX].targetingType
                                = Map::Units::UIT_MAN_SIEGE_EQUIPMENT;
                            DAT_UnitsState::instance.units[unitIDOrX].targetedUnitID__OR__engineerMannedSiegeEngineRef
                                = (short)id;
                            DAT_UnitsState::instance.units[unitIDOrX].resourceToDeposit = 0;
                            MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::deselectUnit, DAT_UnitsState::ptr)(
                                unitIDOrX);
                            MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::clearOrDeselectUnitFromSelection,
                                DAT_UnitsState::ptr)(this->tribes[tribeID].owner, unitIDOrX, 0);
                            --unitUID;
                            siegeCrewIndex = memberUnitID;
                            if (unitUID == 0) {
                                return TRUE;
                            }
                        }
                        memberUnitID = siegeCrewIndex;
                    } while (siegeCrewIndex < this->tribes[tribeID].size);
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
                int spawnX;
                int spawnY;
                /*
                  disband siege engines?
                 */
                if (param_5 != 0) {
                    unitUIDCopy = 16;
                } else {
                    unitUIDCopy = 0;
                }

                param_5 = SEC_RNG::instance.currentNumber2
                    % countof(DAT_AttackInfoDefinedData::instance.SiegeCrewPositionOffsets);
                MACRO_CALL_MEMBER(Random::RNG_Func::nextRandomNumber2, SEC_RNG::ptr)();
                if (DAT_UnitsState::instance.units[targetID].uid == unitUID) {
                    DAT_UnitsState::instance.units[targetID].state.generic = Map::Units::States::US_FIRE_WEAPONUnk;
                    for (int crewIndex = 0; crewIndex < DAT_UnitsState::instance.units[targetID]
                                                .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300;
                        ++crewIndex) {
                        int const engineerID = DAT_UnitsState::instance.units[targetID].manningEngineerRef[crewIndex];
                        DAT_UnitsState::instance.units[targetID].manningEngineerRef[crewIndex] = 0;
                        DAT_UnitsState::instance.units[engineerID].field_0x3c0 = 0;
                        DAT_UnitsState::instance.units[engineerID].field_0x3bc = 0;
                        DAT_UnitsState::instance.units[engineerID].animationCycleNumber = 0;
                        DAT_UnitsState::instance.units[engineerID].state.generic
                            = Map::Units::States::US_JESTER_ROAM_TO;
                        DAT_UnitsState::instance.units[engineerID].disappearFadeAlphaCountdown = 32;
                        DAT_UnitsState::instance.units[engineerID].engineerManningSiegeStateRef_checkType = 254;
                        DAT_UnitsState::instance.units[engineerID].cachedState = (UnitStateShort)unitUIDCopy;
                        memberUnitType = DAT_UnitsState::instance.units[targetID].unitType;
                        if ((memberUnitType == Map::Units::UT_S_MANGONEL)
                            || (memberUnitType == Map::Units::UT_S_BALLISTA)) {
                            DAT_UnitsState::instance.units[engineerID].goToRallyPoint = 1;
                        }
                        DAT_UnitsState::instance.units[engineerID].updateTickTracker = 0;
                        DAT_UnitsState::instance.units[engineerID].field_0x58 = 1;
                        unitUID = 0;
                    tryNextSpawnOffset:
                        do {
                            tileOrHeight = (int)DAT_AttackInfoDefinedData::instance.SiegeCrewPositionOffsets[param_5][0]
                                + (int)DAT_UnitsState::instance.units[targetID].x;
                            unitIDOrX = (int)DAT_AttackInfoDefinedData::instance.SiegeCrewPositionOffsets[param_5][1]
                                + (int)DAT_UnitsState::instance.units[targetID].y;
                            // (param_5 + 1) % 16 in its masked form: three ways of writing `% 16` cost 0.3 to 1.0
                            param_5 = param_5 + 1U & 0x8000000f;
                            if (param_5 < 0) {
                                param_5 = (param_5 - 1U | 0xfffffff0) + 1;
                            }
                            MACRO_CALL_MEMBER(
                                Map::Navigation::PathFindingState_Func::findWalkableTileThatDoesNotContainUnit,
                                DAT_PathFindingState::ptr)(id, tileOrHeight, unitIDOrX, 1);
                            if (DAT_PathFindingState::instance.ALG_ResultTile == 0) {
                                MACRO_CALL_MEMBER(
                                    Map::Navigation::PathFindingState_Func::findWalkableTileThatDoesNotContainUnit,
                                    DAT_PathFindingState::ptr)(id, tileOrHeight, unitIDOrX, 0);
                                spawnX = DAT_PathFindingState::instance.ALG_ResultX;
                                spawnY = DAT_PathFindingState::instance.ALG_ResultY;
                                memberUnitID = DAT_PathFindingState::instance.ALG_ResultTile;
                                if (DAT_PathFindingState::instance.ALG_ResultTile != 0)
                                    break;
                                ++unitUID;
                                /*
                                  `unitUID | unitUID != 0x10` is always true - it
                                  parses as `unitUID | (unitUID != 0x10)`, which is
                                  0x10 when the counter reaches 16 and 1 when it is 0.
                                  So the goto was unconditional and the three lines
                                  below it were dead, leaving this retry loop to walk
                                  off the end of the 16-entry table at 0xb4c7f0 that
                                  tryNextSpawnOffset indexes with it (`movsx edi, word ptr
                                  [eax*4 + 0xb4c7f0]`) until the path search happened
                                  to succeed. The counter test is what was meant.
                                 */
                                if (unitUID != countof(DAT_AttackInfoDefinedData::instance.SiegeCrewPositionOffsets))
                                    // the original jumps back to the loop head; `continue` there costs 0.19
                                    goto tryNextSpawnOffset;
                                spawnX = DAT_UnitsState::instance.units[targetID].x;
                                spawnY = DAT_UnitsState::instance.units[targetID].y;
                                memberUnitID = DAT_UnitsState::instance.units[targetID].tile;
                            } else {
                                spawnX = DAT_PathFindingState::instance.ALG_ResultX;
                                spawnY = DAT_PathFindingState::instance.ALG_ResultY;
                                memberUnitID = DAT_PathFindingState::instance.ALG_ResultTile;
                            }
                        } while (memberUnitID == 0);
                        byte const spawnTileHeight = DAT_TileMapState::instance.HeightLayer[memberUnitID];
                        DAT_UnitsState::instance.units[engineerID].totalSizeOfPathPlan = 0;
                        DAT_UnitsState::instance.units[engineerID].x = (short)spawnX;
                        DAT_UnitsState::instance.units[engineerID].mimicCurrentXPosition = (short)spawnX;
                        DAT_UnitsState::instance.units[engineerID].y = (short)spawnY;
                        DAT_UnitsState::instance.units[engineerID].mimicCurrentYPosition = (short)spawnY;
                        DAT_UnitsState::instance.units[engineerID].terrainOrClimbHeight = (ushort)spawnTileHeight;
                        DAT_UnitsState::instance.units[engineerID].tile = memberUnitID;
                        DAT_UnitsState::instance.units[engineerID].nextTileUnk = memberUnitID;
                        DAT_UnitsState::instance.units[engineerID].microXPosition = (short)(spawnX * 8 + 4);
                        DAT_UnitsState::instance.units[engineerID].microYPosition = (short)(spawnY * 8 + 4);
                        MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::updateMicroPosition, DAT_UnitsState::ptr)(
                            engineerID);
                        MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::resetUnitMovementState, DAT_UnitsState::ptr)(
                            engineerID);
                        DAT_UnitsState::instance.units[engineerID].animationSheetFrameOffset = 1;
                        DAT_UnitsState::instance.units[engineerID].field_0x30_animRelated = 16;
                    }
                    DAT_UnitsState::instance.units[targetID]
                        .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300 = 0;
                    MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::makeUnitStopWalkingByClearingPathProgressState,
                        DAT_UnitsState::ptr)(id);
                    return TRUE;
                }
                break;
            case Map::Units::UIT_DISBAND: {
                /*
                  disband?
                 */
                /*
                  The siege-engine price below is written into tribeID's own home
                  (`lea eax, [esp + 0x30]` at 0x529fd8), as in the original. The loop
                  bound and the final owner still read the tribe the function was called
                  for, through the base the original took at entry ([ebp + 0x5c], [ebp + 0x2c]),
                  so they use a copy of the index taken before the loop. Only the
                  getUnitIDForIndexInTribe argument sees the overwritten value.
                 */
                int const disbandTribeID = tribeID;
                this->tribes[disbandTribeID].isRallyingUnk = 0;
                tribeMemberIndex = 0;
                if (0 < tribeSize) {
                    do {
                        int const disbandUnitID = MACRO_CALL_MEMBER(
                            Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(tribeID, tribeMemberIndex);
                        ++tribeMemberIndex;
                        if ((DAT_UnitsState::instance.units[disbandUnitID].logicalState == Map::Units::ULS_NORMAL)
                            && (DAT_UnitsState::instance.units[disbandUnitID].dying == 0)) {
                            switch (DAT_UnitsState::instance.units[disbandUnitID].unitType) {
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
                                    disbandUnitID);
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
                                    Map::Units::UIT_EXIT_SIEGE_EQUIPMENT, disbandUnitID,
                                    DAT_UnitsState::instance.units[disbandUnitID].uid, 1);
                                BOOLEnum const isSiegeThatMode
                                    = DAT_GameCore::instance.gameMode_2 == Game::GM_SIEGE_THAT;
                                DAT_UnitsState::instance.units[disbandUnitID].state.generic
                                    = Map::Units::States::US_DISAPPEAR;
                                if (isSiegeThatMode) {
                                    MACRO_CALL_MEMBER(Map::Buildings::BuildingsState_Func::getPriceForDisbandedUnitType,
                                        DAT_BuildingsState::ptr)(
                                        (Map::Units::UnitType)(DAT_UnitsState::instance.units[disbandUnitID].unitType),
                                        &tribeID);
                                    DAT_GameState::instance
                                        .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                        .startResources[Game::Resources::RT_GOLD] += tribeID;
                                }
                            }
                        }
                    } while (tribeMemberIndex < this->tribes[disbandTribeID].size);
                }
                MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::deselectAllUnitsOneByOne, DAT_UnitsState::ptr)();
                MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::clearOrDeselectUnitFromSelection, DAT_UnitsState::ptr)(
                    this->tribes[disbandTribeID].owner, 0, 0);
                return TRUE;
            }
            case Map::Units::UIT_DIG_TUNNEL:
                this->tribes[tribeID].isRallyingUnk = 0;
                unitIDOrX = (uint)DAT_BuildingsState::instance.buildings[id].buildingEntryY;
                tribeMemberIndex = 0;
                succeeded
                    = MACRO_CALL_MEMBER(Rendering::ViewportRenderState_Func::xyAreValid, DAT_ViewportRenderState::ptr)(
                        (int)DAT_BuildingsState::instance.buildings[id].buildingEntryX, unitIDOrX);
                if (!succeeded) {
                    return FALSE;
                }
                param_5 = (int)(short)DAT_TileMapState::instance.PathConnectionLayer
                              [DAT_ViewportRenderState::instance.translationMatrix[unitIDOrX].addXgetTile
                                  + (int)DAT_BuildingsState::instance.buildings[targetID].buildingEntryX];
                if (0 < tribeSize) {
                    do {
                        unitIDOrX = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getUnitIDForIndexInTribe, this)(
                            tribeID, tribeMemberIndex);
                        ++tribeMemberIndex;
                        if (DAT_UnitsState::instance.units[unitIDOrX].logicalState == Map::Units::ULS_NORMAL
                            && DAT_UnitsState::instance.units[unitIDOrX].dying == 0
                            && DAT_UnitsState::instance.units[unitIDOrX].unitType == Map::Units::UT_TUNNELER) {
                            DAT_UnitsState::instance.units[unitIDOrX]._someX_2 = 0;
                            DAT_UnitsState::instance.units[unitIDOrX]._someY_2 = 0;
                            memberUnitID = MACRO_CALL_MEMBER(Map::Buildings::BuildingsState_Func::buildingIsAccessible,
                                DAT_BuildingsState::ptr)(targetID, 1);
                            if (memberUnitID != 0
                                && (memberUnitID = MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::
                                                                         calculateCanPlayerUnitsNavigateToAreaFromArea,
                                        DAT_PathFindingState::ptr)((int)DAT_UnitsState::instance.units[unitIDOrX].owner,
                                        param_5,
                                        (short)DAT_TileMapState::instance
                                            .PathConnectionLayer[DAT_UnitsState::instance.units[unitIDOrX].tile],
                                        0),
                                    memberUnitID != 0)) {
                                shortValueB = DAT_BuildingsState::instance.buildings[targetID].buildingEntryY;
                                shortValueA = DAT_BuildingsState::instance.buildings[targetID].buildingEntryX;
                                targetID = DAT_BuildingsState::instance.buildings[targetID].uid;
                                DAT_UnitsState::instance.units[unitIDOrX].workplaceBuildingID_1 = shortID;
                                DAT_UnitsState::instance.units[unitIDOrX].targetID_OR_targetBuildingID = shortID;
                                DAT_UnitsState::instance.units[unitIDOrX].targetUID = targetID;
                                MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::setDestinationForUnit,
                                    DAT_UnitsState::ptr)(unitIDOrX, shortValueA, shortValueB, 0);
                                DAT_UnitsState::instance.units[unitIDOrX].state.generic
                                    = Map::Units::States::US_LOOK_AROUNDUnk;
                                DAT_UnitsState::instance.units[unitIDOrX].targetingType = Map::Units::UIT_DIG_TUNNEL;
                                MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::deselectUnit, DAT_UnitsState::ptr)(
                                    unitIDOrX);
                                MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::clearOrDeselectUnitFromSelection,
                                    DAT_UnitsState::ptr)(this->tribes[tribeID].owner, unitIDOrX, 0);
                                return TRUE;
                            }
                        }
                    } while (tribeMemberIndex < this->tribes[tribeID].size);
                }
                DAT_TileMapState::instance.showNoRubbleWhenDestroyingBuilding = 1;
                MACRO_CALL_MEMBER(Map::Buildings::BuildingsState_Func::destroyBuilding, DAT_BuildingsState::ptr)(
                    targetID);
                break;
            }
            return TRUE;
        }

    }
}
}
