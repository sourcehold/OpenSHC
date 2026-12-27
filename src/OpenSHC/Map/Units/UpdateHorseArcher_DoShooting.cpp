#include "../Units.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/UnitsConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Entities::EntityType;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00575C40
    // FUNCTION: STRONGHOLDCRUSADER 0x00575820
    void Units::UpdateHorseArcher_DoShooting(int unitID)
    {
        short variation = DAT_UnitsState.units[unitID].horseArcherShootingVariation;
        if (variation == 0) {
            return;
        }
        DAT_UnitsState.units[unitID].animationSpeed = 1;
        DAT_UnitsState.units[unitID].faceViewer = 0;
        if (variation == 4) {
            // both as int locals before the test: the original loads them before it branches
            int savedFacingDirection = DAT_UnitsState.units[unitID].facingDirection;
            int targetBuildingID = DAT_UnitsState.units[unitID].targetID_OR_targetBuildingID;
            if (DAT_UnitsState.units[unitID].targetingType == OpenSHC::Map::Units::UIT_ATTACK_BUILDING) {
                DAT_UnitsState.setFacingDirectionTowardCoords(DAT_CurrentUnitSlotID,
                    DAT_BuildingsState.buildings[targetBuildingID].x, DAT_BuildingsState.buildings[targetBuildingID].y);
            } else if (DAT_UnitsState.units[unitID].targetingType == OpenSHC::Map::Units::UIT_ATTACK_LAND
                || DAT_UnitsState.units[unitID].shootTargetedUnit == -2) {
                DAT_UnitsState.setFacingDirectionTowardCoords(DAT_CurrentUnitSlotID,
                    DAT_UnitsState.units[unitID].shootTargetMicroX / 8,
                    DAT_UnitsState.units[unitID].shootTargetMicroY / 8);
            } else {
                DAT_UnitsState.setFacingDirectionTowardUnit(
                    DAT_CurrentUnitSlotID, DAT_UnitsState.units[unitID].shootTargetedUnit);
            }
            DAT_UnitsState.units[unitID].climbingUp_OR_shootFacingDirection
                = DAT_UnitsState.units[unitID].facingDirection;
            DAT_UnitsState.units[unitID].facingDirection = savedFacingDirection;
        }
        int direction
            = (DAT_UnitsState.units[unitID].climbingUp_OR_shootFacingDirection - DAT_TileMapState.mapOrientation + 2)
            % 8;
        if (DAT_UnitsState.units[unitID].animationCycleNumber >= 100) {
            DAT_UnitsState.units[unitID].animationCycleNumber = 0;
        }
        variation = DAT_UnitsState.units[unitID].horseArcherShootingVariation;
        if (variation == 4) {
            DAT_UnitsState.units[unitID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .horseArcherShootDraw[DAT_UnitsState.units[unitID].animationCycleNumber];
        } else if (variation == 5) {
            DAT_UnitsState.units[unitID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .horseArcherShootHold[DAT_UnitsState.units[unitID].animationCycleNumber];
        } else if (variation == 6) {
            DAT_UnitsState.units[unitID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .horseArcherShootRelease[DAT_UnitsState.units[unitID].animationCycleNumber];
        }
        if (DAT_UnitsState.units[unitID].animationFrame > 0) {
            if (DAT_UnitsState.units[unitID].state.horseArcher == OpenSHC::Map::Units::States::USHA_SHOOTING_STANDING) {
                DAT_UnitsState.units[unitID].gfxNumber
                    = DAT_UnitsState.units[unitID].facingDirectionMapOrientationCorrected + 337;
            }
            DAT_UnitsState.units[unitID].overlayImageID
                = direction + 329 + DAT_UnitsState.units[unitID].animationFrame * 8;
        }
        if (variation == 4) {
            if (DAT_UnitsState.units[unitID].animationFrame > 0) {
                return;
            }
            DAT_UnitsState.units[unitID].animationCycleNumber = 0;
            DAT_UnitsState.units[unitID].horseArcherShootingVariation = 5;
            return;
        }
        if (variation == 5) {
            if (DAT_UnitsState.units[unitID].animationFrame > 0) {
                return;
            }
            int target = DAT_UnitsState.units[unitID].shootTargetedUnit;
            DAT_UnitsState.units[unitID].animationCycleNumber = 0;
            if (target >= 0) {
                if (DAT_UnitsState.units[target].logicalState != OpenSHC::Map::Units::ULS_NORMAL
                    || DAT_UnitsState.units[unitID].targetUID != DAT_UnitsState.units[target].uid
                    || DAT_UnitsState.units[target].dying) {
                    if (DAT_UnitsState.acquireShootTarget(DAT_CurrentUnitSlotID)) {
                        return;
                    }
                    // shares the reset at the end, as the original does: written out, 4 takes a register
                    goto resetShooting;
                }
                DAT_UnitsState.units[unitID].shootTargetMicroX = DAT_UnitsState.units[target].microXPosition;
                DAT_UnitsState.units[unitID].shootTargetMicroY = DAT_UnitsState.units[target].microYPosition;
                DAT_UnitsState.units[unitID].shootTargetZ
                    = DAT_UnitsState.units[target].terrainOrClimbHeight + DAT_UnitsState.units[target].buildingHeight;
                // stored on both paths: with one store behind the if, the 6 loses its register
                DAT_UnitsState.units[unitID].horseArcherShootingVariation = 6;
                return;
            }
            DAT_UnitsState.units[unitID].horseArcherShootingVariation = 6;
            return;
        }
        if (variation != 6) {
            return;
        }
        if (DAT_UnitsState.units[unitID].animationFrame == 27
            && DAT_UnitsState.units[unitID].animationCycleNumberHasJustIncremented) {
            int target = DAT_UnitsState.units[unitID].shootTargetedUnit;
            DAT_UnitsState.units[unitID].forceShotPending = false;
            // `> -1`, not `>= 0`: the original compares with -1
            if (target > -1) {
                int distance = DAT_EntityState.computeLineOfSightDistanceEitherDirection(
                    DAT_UnitsState.units[unitID].microXPosition, DAT_UnitsState.units[unitID].microYPosition,
                    DAT_UnitsState.units[unitID].terrainOrClimbHeight
                        + OpenSHC::Map::Units::PAIM_HORSE_ARCHER_SHOOTER_HEIGHT
                        + DAT_UnitsState.units[unitID].buildingHeight,
                    DAT_UnitsState.units[target].microXPosition, DAT_UnitsState.units[target].microYPosition,
                    DAT_UnitsState.units[target].terrainOrClimbHeight + OpenSHC::Map::Units::PAIM_TARGET_UNIT_HEIGHT
                        + DAT_UnitsState.units[target].buildingHeight);
                if (distance <= 0 || DAT_UnitsState.units[target].uid != DAT_UnitsState.units[unitID].targetUID
                    || DAT_UnitsState.units[target].logicalState != OpenSHC::Map::Units::ULS_NORMAL
                    || DAT_UnitsState.units[target].dying) {
                    // the failure arm first: the original falls through into it
                    if (!DAT_UnitsState.acquireShootTarget(unitID)) {
                        if (DAT_UnitsState.units[unitID].state.horseArcher
                            == OpenSHC::Map::Units::States::USHA_SHOOTING_STANDING) {
                            DAT_UnitsState.units[unitID].state.generic
                                = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                        }
                        DAT_UnitsState.units[unitID].horseArcherShootingVariation = 0;
                    } else {
                        DAT_UnitsState.units[unitID].horseArcherShootingVariation = 5;
                    }
                } else {
                    DAT_UnitsState.prepareProjectileTarget(unitID, target, distance);
                    DAT_UnitsState.shootProjectile(unitID, OpenSHC::Map::Entities::ET_ARROW_AND_DEFAULT,
                        DAT_UnitsState.units[unitID].shootTargetMicroX, DAT_UnitsState.units[unitID].shootTargetMicroY,
                        DAT_UnitsState.units[unitID].shootTargetZ + OpenSHC::Map::Units::PAIM_TARGET_POINT_HEIGHT);
                    DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[unitID].x, DAT_UnitsState.units[unitID].y,
                        OpenSHC::DE::SHCDE::FX_ARROW_FIRE);
                    DAT_UnitsState.units[unitID].field_0x3f8 = 0;
                }
            } else {
                DAT_UnitsState.prepareProjectileTarget(
                    DAT_CurrentUnitSlotID, -1, OpenSHC::Map::Units::PAIM_DEFAULT_FLIGHT_TIME);
                DAT_UnitsState.shootProjectile(DAT_CurrentUnitSlotID, OpenSHC::Map::Entities::ET_ARROW_UNTARGETED,
                    DAT_UnitsState.units[unitID].shootTargetMicroX, DAT_UnitsState.units[unitID].shootTargetMicroY,
                    DAT_UnitsState.units[unitID].shootTargetZ + OpenSHC::Map::Units::PAIM_TARGET_POINT_HEIGHT);
                DAT_SFXState.playSFXAtLocation(
                    DAT_UnitsState.units[unitID].x, DAT_UnitsState.units[unitID].y, OpenSHC::DE::SHCDE::FX_ARROW_FIRE);
                DAT_UnitsState.units[unitID].field_0x3f8 = 0;
            }
        }
        if (DAT_UnitsState.units[unitID].animationFrame > 0) {
            return;
        }
        DAT_UnitsState.units[unitID].animationCycleNumber = 0;
    resetShooting:
        if (DAT_UnitsState.units[unitID].state.horseArcher == OpenSHC::Map::Units::States::USHA_SHOOTING_STANDING) {
            DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
        }
        DAT_UnitsState.units[unitID].horseArcherShootingVariation = 0;
    }

}
}
