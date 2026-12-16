#include "../Units.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitHasBecomeIdle.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x00542630
    void Units::UpdateRabbit()
    {
        int const unitID = DAT_CurrentUnitSlotID;
        DAT_GameState.mapAndTime.wildlifeCount++;
        // read at the top: reading it where it is used loses the match
        int const tribe = DAT_UnitsState.units[DAT_CurrentUnitSlotID].tribeID;
        DAT_UnitsState.units[unitID].calculatedOwnerPlayerIndex = DAT_UnitsState.units[unitID].fixedRng & 0xf;
        if (DAT_UnitsState.units[unitID].calculatedOwnerPlayerIndex == 9) {
            DAT_UnitsState.units[unitID].calculatedOwnerPlayerIndex = 2;
        } else if (DAT_UnitsState.units[unitID].calculatedOwnerPlayerIndex == 10
            || DAT_UnitsState.units[unitID].calculatedOwnerPlayerIndex == 11) {
            DAT_UnitsState.units[unitID].calculatedOwnerPlayerIndex = 3;
        } else if (DAT_UnitsState.units[unitID].calculatedOwnerPlayerIndex == 12) {
            DAT_UnitsState.units[unitID].calculatedOwnerPlayerIndex = 4;
        } else if (DAT_UnitsState.units[unitID].calculatedOwnerPlayerIndex == 13) {
            DAT_UnitsState.units[unitID].calculatedOwnerPlayerIndex = 6;
        } else if (DAT_UnitsState.units[unitID].calculatedOwnerPlayerIndex == 14) {
            DAT_UnitsState.units[unitID].calculatedOwnerPlayerIndex = 8;
        } else if (DAT_UnitsState.units[unitID].calculatedOwnerPlayerIndex == 15) {
            DAT_UnitsState.units[unitID].calculatedOwnerPlayerIndex = 3;
        }
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
        if ((char)DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown > 0
            && DAT_UnitsState.units[unitID].state.generic != OpenSHC::Map::Units::States::US_DISAPPEAR) {
            DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown--;
        }
        // rabbits eat the crops on their tile and on the four neighbouring tiles
        int const tile = DAT_UnitsState.units[unitID].tile;
        if ((DAT_TileMapState.LogicLayer[tile]
                & (OpenSHC::Map::LogicHelpers::L_FARM_FIELD_WHEAT | OpenSHC::Map::LogicHelpers::L_FARM_FIELD_HOP))
            != 0) {
            DAT_TileMapState.DamageLayer[tile] = 0;
        }
        int neighbour = DAT_TileMapState.directionTranslationMatrix[DAT_UnitsState.units[unitID].y][0] + tile;
        if ((DAT_TileMapState.LogicLayer[neighbour]
                & (OpenSHC::Map::LogicHelpers::L_FARM_FIELD_WHEAT | OpenSHC::Map::LogicHelpers::L_FARM_FIELD_HOP))
            != 0) {
            DAT_TileMapState.DamageLayer[neighbour] = 0;
        }
        neighbour = DAT_TileMapState.directionTranslationMatrix[DAT_UnitsState.units[unitID].y][4] + tile;
        if ((DAT_TileMapState.LogicLayer[neighbour]
                & (OpenSHC::Map::LogicHelpers::L_FARM_FIELD_WHEAT | OpenSHC::Map::LogicHelpers::L_FARM_FIELD_HOP))
            != 0) {
            DAT_TileMapState.DamageLayer[neighbour] = 0;
        }
        neighbour = DAT_TileMapState.directionTranslationMatrix[DAT_UnitsState.units[unitID].y][2] + tile;
        if ((DAT_TileMapState.LogicLayer[neighbour]
                & (OpenSHC::Map::LogicHelpers::L_FARM_FIELD_WHEAT | OpenSHC::Map::LogicHelpers::L_FARM_FIELD_HOP))
            != 0) {
            DAT_TileMapState.DamageLayer[neighbour] = 0;
        }
        neighbour = DAT_TileMapState.directionTranslationMatrix[DAT_UnitsState.units[unitID].y][6] + tile;
        if ((DAT_TileMapState.LogicLayer[neighbour]
                & (OpenSHC::Map::LogicHelpers::L_FARM_FIELD_WHEAT | OpenSHC::Map::LogicHelpers::L_FARM_FIELD_HOP))
            != 0) {
            DAT_TileMapState.DamageLayer[neighbour] = 0;
        }
        switch (DAT_UnitsState.units[unitID].state.generic) {
        case OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATEUnk:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
            if (DAT_UnitsState.units[unitID].closestEnemyMicroDistance > 0) {
                if ((unitID & 1) != 0) {
                    DAT_UnitsState.setUnitFacingDirectionTowardsTarget(
                        unitID, DAT_TribesState.tribes[tribe].selectionTargetUnitID);
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_UNKNOWN_203;
                return;
            }
            DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_UNKNOWN_204;
            return;
        case OpenSHC::Map::Units::States::US_UNKNOWN_209:
            DAT_UnitsState.units[unitID].field_0x30_animRelated = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            if (((DAT_UnitsState.units[unitID].fixedRng ^ DAT_GameCore.mapTimeInTicks) & 0x7f) == 0) {
                DAT_UnitsState.setDestinationForUnit(
                    unitID, DAT_UnitsState.units[unitID].targetX, DAT_UnitsState.units[unitID].targetY, 0);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION;
            }
            return;
        case OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION:
        case OpenSHC::Map::Units::States::US_UNKNOWN_120:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 16;
            DAT_UnitsState.units[unitID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[unitID].moveInstructionSpeedDelayTracker = 0;
            DAT_UnitsState.units[unitID].moveDelay = 0;
            DAT_UnitsState.units[unitID].stateBasedSpeed = 0;
            DAT_UnitsState.units[unitID].field_0x32d = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 1;
            if (DAT_UnitsState.units[unitID].substate == 100) {
                DAT_UnitsState.units[unitID].movementSpeed = 40;
                DAT_UnitsState.units[unitID].field_0x30_animRelated = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 4;
                DAT_UnitsState.units[unitID].rabbitMovementSlowdown++;
                if (DAT_UnitsState.units[unitID].rabbitMovementSlowdown
                    > (DAT_UnitsState.units[unitID].fixedRng & 0xf)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 0;
                    DAT_UnitsState.units[unitID].movementSpeed = (DAT_UnitsState.units[unitID].fixedRng & 1) + 1;
                }
                DAT_UnitsState.units[unitID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                          .field_0x720c[DAT_UnitsState.units[unitID].animationCycleNumber];
                if (DAT_UnitsState.units[unitID].animationFrame <= 0) {
                    DAT_UnitsState.units[unitID].animationCycleNumber = 0;
                    DAT_UnitsState.units[unitID].seated = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 0;
                    DAT_UnitsState.units[unitID].movementSpeed = (DAT_UnitsState.units[unitID].fixedRng & 1) + 1;
                }
                DAT_UnitsState.units[unitID].gfxNumber
                    = DAT_UnitsState.units[unitID].facingDirectionMapOrientationCorrected + 249
                    + DAT_UnitsState.units[unitID].animationFrame * 8;
                return;
            }
            DAT_UnitsState.units[unitID].movementSpeed = (DAT_UnitsState.units[unitID].fixedRng & 1) + 1;
            if (DAT_UnitsState.hasUnitReachedDestination(unitID)) {
                // through a pointer, so these two stores stay ahead of the epilogue, as in the original
                Unit* const unit = &DAT_UnitsState.units[unitID];
                unit->animationCycleNumber = 0;
                unit->substate = 0;
                DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATEUnk;
            }
            return;
        case OpenSHC::Map::Units::States::US_UNKNOWN_203:
            DAT_UnitsState.units[unitID].field_0x30_animRelated = 0;
            DAT_UnitsState.units[unitID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x3c2 = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 1;
            if ((unitID & 3) == 0) {
                DAT_UnitsState.units[unitID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                          .field_0x7178[DAT_UnitsState.units[unitID].animationCycleNumber];
            } else if ((unitID & 3) == 1) {
                DAT_UnitsState.units[unitID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                          .field_0x71a0[DAT_UnitsState.units[unitID].animationCycleNumber];
            } else if ((unitID & 3) == 2) {
                DAT_UnitsState.units[unitID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                          .field_0x71d4[DAT_UnitsState.units[unitID].animationCycleNumber];
            } else {
                DAT_UnitsState.units[unitID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                          .field_0x7268[DAT_UnitsState.units[unitID].animationCycleNumber];
            }
            if (DAT_UnitsState.units[unitID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitHasBecomeIdle = 1;
                DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATEUnk;
                return;
            }
            if ((unitID & 3) == 3) {
                DAT_UnitsState.units[unitID].gfxNumber
                    = DAT_UnitsState.units[unitID].facingDirectionMapOrientationCorrected + 249
                    + DAT_UnitsState.units[unitID].animationFrame * 8;
            } else {
                DAT_UnitsState.units[unitID].gfxNumber
                    = DAT_UnitsState.units[unitID].facingDirectionMapOrientationCorrected + 121
                    + DAT_UnitsState.units[unitID].animationFrame * 8;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATEUnk;
            }
            return;
        case OpenSHC::Map::Units::States::US_UNKNOWN_204:
            DAT_UnitsState.units[unitID].field_0x30_animRelated = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 1;
            if (DAT_UnitsState.units[unitID].substate == 0) {
                DAT_UnitsState.units[unitID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                          .field_0x7268[DAT_UnitsState.units[unitID].animationCycleNumber];
            } else if (DAT_UnitsState.units[unitID].substate == 1) {
                DAT_UnitsState.units[unitID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                          .field_0x72a0[DAT_UnitsState.units[unitID].animationCycleNumber];
            }
            if (DAT_UnitsState.units[unitID].animationFrame <= 0) {
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[unitID].gfxNumber
                    = DAT_UnitsState.units[unitID].facingDirectionMapOrientationCorrected + 249
                    + DAT_UnitsState.units[unitID].animationFrame * 8;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[unitID].substate++;
                if (DAT_UnitsState.units[unitID].substate > 1) {
                    DAT_UnitsState.units[unitID].substate = 0;
                }
                DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATEUnk;
            }
            return;
        case OpenSHC::Map::Units::States::US_DEATH_01:
            DAT_UnitsState.units[unitID].facingDirection = 0;
            DAT_UnitsState.units[unitID].animationSpeed = 4;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
            DAT_UnitsState.units[unitID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                      .field_0x72e0[DAT_UnitsState.units[unitID].animationCycleNumber];
            if (DAT_UnitsState.units[unitID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_UNKNOWN_117;
                DAT_UnitsState.units[unitID].updateTickTracker = 0;
            } else {
                DAT_UnitsState.units[unitID].gfxNumber = DAT_UnitsState.units[unitID].animationFrame + 384;
            }
            if (DAT_UnitsState.units[unitID].animationCycleNumberHasJustIncremented
                && DAT_UnitsState.units[unitID].animationCycleNumber == 1) {
                DAT_SFXState.playSFXAtLocation(
                    DAT_UnitsState.units[unitID].x, DAT_UnitsState.units[unitID].y, OpenSHC::DE::SHCDE::FX_RABBIT_DIE);
            }
            return;
        case OpenSHC::Map::Units::States::US_DEATH_02:
        case OpenSHC::Map::Units::States::US_DEATH_03:
        case OpenSHC::Map::Units::States::US_STONE_DEATH_01:
        case OpenSHC::Map::Units::States::US_STONE_DEATH_02:
        case OpenSHC::Map::Units::States::US_STONE_DEATH_03:
            DAT_UnitsState.units[unitID].facingDirection = 0;
            DAT_UnitsState.units[unitID].animationSpeed = 4;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
            DAT_UnitsState.units[unitID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.Frames_Shared_UnitClimbingUp
                      .field_0x7310[DAT_UnitsState.units[unitID].animationCycleNumber];
            if (DAT_UnitsState.units[unitID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_UNKNOWN_117;
                DAT_UnitsState.units[unitID].updateTickTracker = 0;
            } else {
                DAT_UnitsState.units[unitID].gfxNumber = DAT_UnitsState.units[unitID].animationFrame + 408;
            }
            if (DAT_UnitsState.units[unitID].animationCycleNumberHasJustIncremented
                && DAT_UnitsState.units[unitID].animationCycleNumber == 1) {
                DAT_SFXState.playSFXAtLocation(
                    DAT_UnitsState.units[unitID].x, DAT_UnitsState.units[unitID].y, OpenSHC::DE::SHCDE::FX_RABBIT_DIE);
            }
            return;
        case OpenSHC::Map::Units::States::US_UNKNOWN_117:
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x30_animRelated = 0;
            DAT_UnitsState.units[unitID].updateTickTracker++;
            if (DAT_UnitsState.units[unitID].updateTickTracker > 5) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
                DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
            return;
        case OpenSHC::Map::Units::States::US_DISAPPEAR:
            DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown++;
            if ((char)DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown > 32) {
                DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown = 32;
            }
            DAT_UnitsState.units[unitID].updateTickTracker++;
            if (DAT_UnitsState.units[unitID].updateTickTracker > 32) {
                DAT_UnitsState.units[unitID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            }
            return;
        }
    }

}
}
