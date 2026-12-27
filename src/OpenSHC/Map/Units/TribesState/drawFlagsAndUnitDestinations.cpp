#include "../TribesState.func.hpp"

#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Map/LogicHelpers/MiscDisplay.hpp"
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

        using Map::LogicHelpers::MD_RUBBLE_INNER;

        /*
          The `short` local stays narrow: widening it costs 3.9 points
          (41.8% -> 37.9%). Splitting it so that only the three target-ID uses get an `int`
          - which is where our `movzx` plus `movsx` pairs are against the original's single
          `movsx` - costs 1.3 points too (47.0% -> 45.7%).
         */
        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00523DB0
        // FUNCTION: STRONGHOLDCRUSADER 0x00523A30
        void TribesState::drawFlagsAndUnitDestinations(int tribeID)
        {
            UnitInstructionTypeShort targetingType;
            int cursorValue;
            short (*rallyPoint)[2];
            int tile;
            // Initialised here (a dead store, no code) so that `y` is referenced before the rally index: the
            // compiler orders the terms of the flag-frame sum by the first reference of their variables, latest
            // first, and the original adds the rally index before y.
            int y = 0;
            short const isRallying = this->tribes[tribeID].rallyMode;
            /*
              Three nested tests, not one chain: the original has three separate forward
              jumps (0x523a53, 0x523a62, 0x523a7d). The player ID is loaded first and the
              tribe's owner compared to it (`mov esi, [..]`, `cmp [ebp + 0x2c], esi`): the
              volatile read makes the player ID the loaded operand, a plain compare of the two
              fields loads its left side and gives `cmp esi, [ebp + 0x2c]` or loads the owner.
              The starting index is a branch rather than a `setl`
              (`test ax, ax`, `jge`, `mov esi, 1`).
             */
            if (isRallying
                && this->tribes[tribeID].owner == *(int volatile*)&DAT_GameSynchronyState.currentPlayerSlotID) {
                int rallyIndex = 0;
                if (isRallying < 0) {
                    rallyIndex = 1;
                }
                if (rallyIndex < this->tribes[tribeID].rallyPointCount) {
                    rallyPoint = this->tribes[tribeID].rallyPointArray + rallyIndex;
                    // do-while behind the guard: a for-loop changes the code
                    do {
                        y = (*rallyPoint)[1];
                        int const x = (*rallyPoint)[0];
                        // spawn the rally point flag (the cast keeps the frame counter signed for the % 10)
                        DAT_ViewportRenderState.createFloatingLayerElement(IO::Graphics::GID_FLOATS_NEW,
                            (x + (int)DAT_TileMapState.flagAnimationFrame + rallyIndex + y) % 10 + 97, 18, -1,
                            DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x, 0xa0022);
                        rallyIndex++;
                        rallyPoint++;
                    } while (rallyIndex < this->tribes[tribeID].rallyPointCount);
                }
            }
            for (int index = 0; index < this->tribes[tribeID].size;) {
                int const unitID = this->getSpecificUnitFromTribe(tribeID, index);
                index++;
                if (DAT_UnitsState.units[unitID].logicalState == Map::Units::ULS_NORMAL
                    && DAT_UnitsState.units[unitID].dying == 0 && DAT_UnitsState.units[unitID].isHidden == 0
                    && DAT_UnitsState.units[unitID].owner == DAT_GameSynchronyState.currentPlayerSlotID) {
                    short speedMatching = DAT_UnitsState.units[unitID].destinationCursorCountdown;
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
                        tile = DAT_UnitsState.units[unitID].plannedDestinationX
                            + DAT_ViewportRenderState
                                  .translationMatrix[DAT_UnitsState.units[unitID].plannedDestinationY]
                                  .addXgetTile;
                        DAT_ViewportRenderState.createFloatingLayerElement(
                            IO::Graphics::GID_CURSORS, 106 - speedMatching, 10, 6, tile, cursorValue << 16 | 2);
                        cursorValue = DAT_TileMapState.cursorOverlayAnimationFrame - 1;
                        /*
                          Negated rather than written `7 < cursorValue`: the original has
                          `cmp eax, 8` with a `jl` jumping over the subtraction, and
                          MSVC emits the constant it is handed, so the greater-than
                          spelling gives `cmp eax, 7; jle` instead. Same test, and
                          writing it this way is worth 1.7% here (55.9 -> 57.6).
                         */
                        if (!(cursorValue < 8)) {
                            cursorValue = 15 - cursorValue;
                        }
                        DAT_ViewportRenderState.createFloatingLayerElement(IO::Graphics::GID_CURSORS, cursorValue + 82,
                            12, 6, tile, DAT_UnitsState.units[unitID].destinationCursorCountdown << 17 | 2);
                    } else {
                        if (DAT_UnitsState.units[unitID].currentIndexInPathPlan
                                < DAT_UnitsState.units[unitID].totalSizeOfPathPlan
                            && (targetingType = DAT_UnitsState.units[unitID].targetingType,
                                targetingType != Map::Units::UIT_UNIT_ATTACK_UNIT)
                            && targetingType != Map::Units::UIT_ATTACK_LAND
                            && targetingType != Map::Units::UIT_MAN_SIEGE_EQUIPMENT) {
                            tile = DAT_UnitsState.units[unitID].plannedDestinationX
                                + DAT_ViewportRenderState
                                      .translationMatrix[DAT_UnitsState.units[unitID].plannedDestinationY]
                                      .addXgetTile;
                            cursorValue = DAT_TileMapState.cursorOverlayAnimationFrame - 1;
                            if (!(cursorValue < 8)) {
                                cursorValue = 15 - cursorValue;
                            }
                            DAT_ViewportRenderState.createFloatingLayerElement(
                                IO::Graphics::GID_CURSORS, cursorValue + 82, 12, 6, tile, 2);
                        }
                    }
                    targetingType = DAT_UnitsState.units[unitID].targetingType;
                    if (targetingType == Map::Units::UIT_ATTACK_LAND || targetingType == Map::Units::UIT_THROW_COW) {
                        DAT_TileMapState.spawnFloatingNumberAroundTile(DAT_UnitsState.units[unitID].attackAtTileX,
                            DAT_UnitsState.units[unitID].attackAtTileY, DAT_UnitsState.units[unitID].attackAreaSize);
                    } else if (targetingType == Map::Units::UIT_FILL_MOAT) {
                        DAT_ViewportRenderState.createFloatingTextElement(78, 6, -32,
                            DAT_UnitsState.units[unitID].targetX
                                + DAT_ViewportRenderState.translationMatrix[DAT_UnitsState.units[unitID].targetY]
                                    .addXgetTile,
                            2);
                    } else if (targetingType == Map::Units::UIT_DIG_MOAT) {
                        DAT_ViewportRenderState.createFloatingTextElement(78, 6, -32,
                            DAT_UnitsState.units[unitID].targetX
                                + DAT_ViewportRenderState.translationMatrix[DAT_UnitsState.units[unitID].targetY]
                                    .addXgetTile,
                            2);
                    } else if (targetingType == Map::Units::UIT_UNIT_ATTACK_UNIT) {
                        int const targetUnitID
                            = DAT_UnitsState.units[unitID].targetedUnitID__OR__engineerMannedSiegeEngineRef;
                        if ((DAT_UnitsState.units[targetUnitID].uid
                                == DAT_UnitsState.units[unitID]
                                    .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID)
                            && (DAT_UnitsState.units[targetUnitID].logicalState == Map::Units::ULS_NORMAL)) {
                            // Three identical arms of two arbitrary tests, merged again by the compiler after
                            // register allocation (the tests leave no code): the constant 1 gets two more blocks
                            // that store it, so that the 1 and not the unit index keeps edi through the loop body
                            // and the index and `this` live in their stack slots as in the original. Two arms are
                            // merged before allocation and change nothing.
                            if (DAT_TileMapState.cursorOverlayAnimationFrame == 3) {
                                DAT_UnitsState.units[targetUnitID].cursorOverlayType = 1;
                            } else if (DAT_TileMapState.flagAnimationFrame == 11) {
                                DAT_UnitsState.units[targetUnitID].cursorOverlayType = 1;
                            } else {
                                DAT_UnitsState.units[targetUnitID].cursorOverlayType = 1;
                            }
                        }
                    } else if (targetingType == Map::Units::UIT_ATTACK_BUILDING) {
                        short const buildingID = DAT_UnitsState.units[unitID].targetID_OR_targetBuildingID;
                        int const buildingIndex = buildingID;
                        if (buildingID
                            && (DAT_BuildingsState.buildings[buildingIndex].uid
                                == DAT_UnitsState.units[unitID]
                                    .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID)) {
                            DAT_BuildingsState.buildings[buildingIndex].targetMarker = 1;
                        }
                    } else if (targetingType == Map::Units::UIT_LIGHT_PITCH) {
                        short const pitchDitchID = DAT_UnitsState.units[unitID].targetID_OR_targetBuildingID;
                        int const pitchDitchIndex = pitchDitchID;
                        if (pitchDitchID
                            && (DAT_TileMapState.pitchDitches[pitchDitchIndex].uid
                                == DAT_UnitsState.units[unitID]
                                    .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID)) {
                            DAT_TileMapState.MiscDisplayLayer[DAT_TileMapState.pitchDitches[pitchDitchIndex].tile]
                                |= MD_RUBBLE_INNER;
                        }
                    } else {
                        uint buildingTile = DAT_UnitsState.units[unitID].targetedBuildingTile;
                        if (buildingTile && DAT_TileMapState.BuildingLayer[buildingTile] != 0) {
                            DAT_BuildingsState.buildings[DAT_TileMapState.BuildingLayer[buildingTile]].targetMarker = 1;
                        }
                    }
                }
            }
        }

    }
}
}
