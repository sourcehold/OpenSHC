#include "../../../Map.func.hpp"

#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using IO::Graphics::GmID;
        using Map::Units::UnitInstructionType;
        using Map::Units::UnitLogicState;

        /*
          The `short` local stays narrow: widening it costs 3.9 points
          (41.8% -> 37.9%). Splitting it so that only the three target-ID uses get an `int`
          - which is where our `movzx` plus `movsx` pairs are against the original's single
          `movsx` - costs 1.3 points too (47.0% -> 45.7%).
         */
        // FUNCTION: STRONGHOLDCRUSADER 0x00523A30
        void TribesState::drawFlagsAndUnitDestinations(int tribeID)
        {
            UnitInstructionTypeShort targetingType;
            int unitID;
            int cursorValue;
            short (*rallyPoint)[2];
            int tile;
            short isRallying;
            isRallying = this->tribes[tribeID].isRallyingUnk;
            /*
              Three nested tests, not one chain: the original has three separate forward
              jumps (0x523a53, 0x523a62, 0x523a7d). The player ID is loaded first and the
              tribe's owner compared to it (`mov esi, [..]`, `cmp [ebp + 0x2c], esi`), and
              the starting index is a branch rather than a `setl`
              (`test ax, ax`, `jge`, `mov esi, 1`).
             */
            if (isRallying && DAT_GameSynchronyState::instance.currentPlayerSlotID == this->tribes[tribeID].owner) {
                int rallyIndex = 0;
                if (isRallying < 0) {
                    rallyIndex = 1;
                }
                if (rallyIndex < this->tribes[tribeID].rallyPointCount) {
                    rallyPoint = this->tribes[tribeID].rallyPointArray + rallyIndex;
                    do {
                        int const y = (*rallyPoint)[1];
                        int const x = (*rallyPoint)[0];
                        // spawn the rally point flag
                        MACRO_CALL_MEMBER(Rendering::ViewportRenderState_Func::createFloatingLayerElement,
                            DAT_ViewportRenderState::ptr)(IO::Graphics::GID_FLOATS_NEW,
                            (x + (int)DAT_TileMapState::instance.flagAnimationFrame + rallyIndex + y) % 10 + 0x61, 0x12,
                            -1, DAT_ViewportRenderState::instance.translationMatrix[y].addXgetTile + x, 0xa0022);
                        rallyIndex++;
                        rallyPoint++;
                    } while (rallyIndex < this->tribes[tribeID].rallyPointCount);
                }
            }
            int index = 0;
            if (0 < this->tribes[tribeID].size) {
                do {
                    /*
                      Structurally closer form (commit rule: kept out because the raw score drops): the original
                      makes this call through `this`, saved in its stack slot at entry (`mov [esp+0xc], ecx`) and
                      reloaded before the call. Writing `MACRO_CALL_MEMBER(..., this)` gives that save and reload:
                      kind 0.976 -> 0.980, delta 6 -> 2, but reccmp 89.7% -> 82.5%. What still differs then is
                      allocation: the original keeps `index` in its stack slot (loaded into esi for the call,
                      `add esi, edi`, stored back, latch `cmp [esp+0x14], eax`) and holds the constant 1 in edi
                      for that add and the three `= 1` marker stores (`mov word ptr [..], di`), re-materialising
                      it after the speed-cursor calls. Ours colours the `index` piece edi and leaves the constant
                      1 an immediate (benefit -1 in Spillcosts round 1, never served).
                     */
                    unitID = MACRO_CALL_MEMBER(
                        Map::Units::TribesState_Func::getSpecificUnitFromTribe, DAT_TribesState::ptr)(tribeID, index);
                    index++;
                    if (DAT_UnitsState::instance.units[unitID].logicalState == Map::Units::ULS_NORMAL
                        && DAT_UnitsState::instance.units[unitID].dying == 0
                        && DAT_UnitsState::instance.units[unitID].unknownTestAgainst0_2 == 0
                        && DAT_UnitsState::instance.units[unitID].owner
                            == DAT_GameSynchronyState::instance.currentPlayerSlotID) {
                        short speedMatching = DAT_UnitsState::instance.units[unitID].unitSpeedMatchingRelatedUnk;
                        /*
                          The speed-matching arm is the fall-through. The original reads
                          the field and tests it sixteen bits wide, then jumps 0x91 forward
                          when it is zero (`test dx, dx; je 0x91`), so the arm that draws
                          the speed cursor follows the test and the planned-destination arm
                          goes in the far block.
                         */
                        if (speedMatching) {
                            /*
                              The zero is the fall-through. The original has
                              `cmp dx, 8; jl 0x4` - jumping over `xor eax, eax` into the
                              scaling - so `cursorValue = 0` sits under the test and the
                              `(8 - speed) * 4` arm comes after it. Written `speedMatching < 8`
                              first they swap and the test inverts to `jge`.
                             */
                            if (speedMatching >= 8) {
                                cursorValue = 0;
                            } else {
                                cursorValue = (8 - speedMatching) * 4;
                            }
                            tile = DAT_UnitsState::instance.units[unitID].plannedDestinationX
                                + DAT_ViewportRenderState::instance
                                      .translationMatrix[DAT_UnitsState::instance.units[unitID].plannedDestinationY]
                                      .addXgetTile;
                            MACRO_CALL_MEMBER(Rendering::ViewportRenderState_Func::createFloatingLayerElement,
                                DAT_ViewportRenderState::ptr)(
                                IO::Graphics::GID_CURSORS, 0x6a - speedMatching, 10, 6, tile, cursorValue << 0x10 | 2);
                            cursorValue = DAT_TileMapState::instance.cursorOverlayAnimationFrame + -1;
                            /*
                              Negated rather than written `7 < cursorValue`: the original has
                              `cmp eax, 8` with a `jl` jumping over the subtraction, and
                              MSVC emits the constant it is handed, so the greater-than
                              spelling gives `cmp eax, 7; jle` instead. Same test, and
                              writing it this way is worth 1.7% here (55.9 -> 57.6).
                             */
                            if (!(cursorValue < 8)) {
                                cursorValue = 0xf - cursorValue;
                            }
                            MACRO_CALL_MEMBER(Rendering::ViewportRenderState_Func::createFloatingLayerElement,
                                DAT_ViewportRenderState::ptr)(IO::Graphics::GID_CURSORS, cursorValue + 0x52, 0xc, 6,
                                tile, DAT_UnitsState::instance.units[unitID].unitSpeedMatchingRelatedUnk << 0x11 | 2);
                        } else {
                            if (DAT_UnitsState::instance.units[unitID].currentIndexInPathPlan
                                    < DAT_UnitsState::instance.units[unitID].totalSizeOfPathPlan
                                && (targetingType = DAT_UnitsState::instance.units[unitID].targetingType,
                                    targetingType != Map::Units::UIT_UNIT_ATTACK_UNIT)
                                && targetingType != Map::Units::UIT_ATTACK_LAND
                                && targetingType != Map::Units::UIT_MAN_SIEGE_EQUIPMENT) {
                                tile = DAT_UnitsState::instance.units[unitID].plannedDestinationX
                                    + DAT_ViewportRenderState::instance
                                          .translationMatrix[DAT_UnitsState::instance.units[unitID].plannedDestinationY]
                                          .addXgetTile;
                                cursorValue = DAT_TileMapState::instance.cursorOverlayAnimationFrame + -1;
                                if (!(cursorValue < 8)) {
                                    cursorValue = 0xf - cursorValue;
                                }
                                MACRO_CALL_MEMBER(Rendering::ViewportRenderState_Func::createFloatingLayerElement,
                                    DAT_ViewportRenderState::ptr)(
                                    IO::Graphics::GID_CURSORS, cursorValue + 0x52, 0xc, 6, tile, 2);
                            }
                        }
                        targetingType = DAT_UnitsState::instance.units[unitID].targetingType;
                        if (targetingType == Map::Units::UIT_ATTACK_LAND
                            || targetingType == Map::Units::UIT_THROW_COW) {
                            MACRO_CALL_MEMBER(Map::TileMapState_Func::spawnFloatingNumberAroundTile,
                                DAT_TileMapState::ptr)(DAT_UnitsState::instance.units[unitID].attackAtTileX,
                                DAT_UnitsState::instance.units[unitID].attackAtTileY,
                                DAT_UnitsState::instance.units[unitID].unkAttackRelated);
                        } else if (targetingType == Map::Units::UIT_FILL_MOAT) {
                            MACRO_CALL_MEMBER(Rendering::ViewportRenderState_Func::createFloatingTextElement,
                                DAT_ViewportRenderState::ptr)(0x4e, 6, -0x20,
                                DAT_UnitsState::instance.units[unitID].targetX
                                    + DAT_ViewportRenderState::instance
                                        .translationMatrix[DAT_UnitsState::instance.units[unitID].targetY]
                                        .addXgetTile,
                                2);
                        } else if (targetingType == Map::Units::UIT_DIG_MOAT) {
                            MACRO_CALL_MEMBER(Rendering::ViewportRenderState_Func::createFloatingTextElement,
                                DAT_ViewportRenderState::ptr)(0x4e, 6, -0x20,
                                DAT_UnitsState::instance.units[unitID].targetX
                                    + DAT_ViewportRenderState::instance
                                        .translationMatrix[DAT_UnitsState::instance.units[unitID].targetY]
                                        .addXgetTile,
                                2);
                        } else if (targetingType == Map::Units::UIT_UNIT_ATTACK_UNIT) {
                            int const targetUnitID = DAT_UnitsState::instance.units[unitID]
                                                         .targetedUnitID__OR__engineerMannedSiegeEngineRef;
                            if ((DAT_UnitsState::instance.units[targetUnitID].uid
                                    == DAT_UnitsState::instance.units[unitID]
                                        .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID)
                                && (DAT_UnitsState::instance.units[targetUnitID].logicalState
                                    == Map::Units::ULS_NORMAL)) {
                                DAT_UnitsState::instance.units[targetUnitID].field_0x6c = 1;
                            }
                        } else if (targetingType == Map::Units::UIT_ATTACK_BUILDING) {
                            short const buildingID
                                = DAT_UnitsState::instance.units[unitID].targetID_OR_targetBuildingID;
                            if ((buildingID)
                                && (DAT_BuildingsState::instance.buildings[buildingID].uid
                                    == DAT_UnitsState::instance.units[unitID]
                                        .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID)) {
                                DAT_BuildingsState::instance.buildings[buildingID].targetMarker = 1;
                            }
                        } else if (targetingType == Map::Units::UIT_LIGHT_PITCH) {
                            short const pitchDitchID
                                = DAT_UnitsState::instance.units[unitID].targetID_OR_targetBuildingID;
                            if ((pitchDitchID)
                                && (DAT_TileMapState::instance.pitchDitches[pitchDitchID].uid
                                    == DAT_UnitsState::instance.units[unitID]
                                        .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID)) {
                                DAT_TileMapState::instance
                                    .MiscDisplayLayer[DAT_TileMapState::instance.pitchDitches[pitchDitchID].tile]
                                    = DAT_TileMapState::instance
                                          .MiscDisplayLayer[DAT_TileMapState::instance.pitchDitches[pitchDitchID].tile]
                                    | 0x4000;
                            }
                        } else {
                            uint buildingTile = DAT_UnitsState::instance.units[unitID].targetedBuildingTile;
                            if ((buildingTile) && (DAT_TileMapState::instance.BuildingLayer[buildingTile] != 0)) {
                                DAT_BuildingsState::instance
                                    .buildings[DAT_TileMapState::instance.BuildingLayer[buildingTile]]
                                    .targetMarker = 1;
                            }
                        }
                    }
                } while (index < this->tribes[tribeID].size);
            }
            return;
        }

    }
}
}
