#include "../../../Map.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_EntityDefinedData.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"

#include "math.h"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        using DE::SHCDE::eSFX;
        using Map::Entities::EntityType;
        using WindowsHelper::Enums::BOOLEnum;

        /*
          decompilerscript: committed: 2025-01-30 21:57:43.216000      Note that Ghidra is bad at x87 extended precision
          instructions.   This function likely does:      float dx = vCos * speed * 0.25f;   float dy = vSin * speed *
          0.25f;      float t = vSin - gravityAccum;      float slope =       (height - (4.906f * t - t * t * velocity))
          /       (distance - dx * t);      float angle = atan(slope) * 180.0f / PI;
         */
        // FUNCTION: STRONGHOLDCRUSADER 0x004084A0
        BOOLEnum EntityState::moveProjectileEntity(int entityID)
        {
            double const speed = this->entityArray[entityID].speedUnk;
            double const vCos = this->entityArray[entityID].vCos;
            double const vSin = this->entityArray[entityID].vSin;
            int height = this->entityArray[entityID].height - this->entityArray[entityID].startingHeight;
            int heightStep = 0;
            if (this->entityArray[entityID].someCounter_OR_hitGround != 0) {
                return FALSE;
            }
            if (this->entityArray[entityID].pathAxisCase == 0) {
                this->entityArray[entityID].someCounter_OR_hitGround = 40;
            }
            double const distance = vCos * speed;
            double const rise = vSin * speed - speed * speed * 4.906;
            int const dx = (long)(distance * 0.25);
            int const targetHeight = (long)(rise + rise);
            double angle;
            if (speed != 0) {
                double const before = speed - this->entityArray[entityID]._elapsedTimeOrGravityAccumulator;
                angle = atan((rise - (vSin * before - before * before * 4.906)) / (distance - vCos * before) * 3.0)
                    * 180.0 / 3.1415926535;
            } else {
                angle = this->entityArray[entityID].startingAngle;
            }
            this->entityArray[entityID].graphicRotationUnk = (long)angle;
            this->entityArray[entityID].speedUnk
                = this->entityArray[entityID]._elapsedTimeOrGravityAccumulator + this->entityArray[entityID].speedUnk;
            int const remaining = dx - this->entityArray[entityID].travelledDistance;
            if (remaining != 0) {
                heightStep = (targetHeight - height) / remaining;
            }
            while (this->entityArray[entityID].travelledDistance < dx) {
                this->entityArray[entityID].travelledDistance = this->entityArray[entityID].travelledDistance + 1;
                this->entityArray[entityID].clearanceStepsRemaining
                    = this->entityArray[entityID].clearanceStepsRemaining - 1;
                if (entityID != 0) {
                    MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::doSomethingWithOtherEntitiesOnTile, this)(
                        entityID);
                }
                MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::updateEntityMicroMovement, this)(entityID);
                if (DAT_EntityDefinedData::instance
                            .EntityArrayCurveTypeForProjectileType[this->entityArray[entityID].entityType]
                        != 9
                    && DAT_EntityDefinedData::instance
                            .EntityArrayCurveTypeForProjectileType[this->entityArray[entityID].entityType]
                        != 10) {
                    height = height + heightStep;
                    MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::updateProjectileHeightAndCollision, this)(
                        entityID, height, (long)angle, 1);
                }
                if (!MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::processEntityHitBuildingOrUnit, this)(
                        entityID)) {
                    MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::calculateEntityDrawOffset, this)(entityID);
                    return TRUE;
                }
                MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::calculateEntityDrawOffset, this)(entityID);
                if (this->entityArray[entityID].someCounter_OR_hitGround != 0) {
                    break;
                }
            }
            this->entityArray[entityID].travelledDistance = dx;
            if (DAT_EntityDefinedData::instance
                    .EntityArrayCurveTypeForProjectileType[this->entityArray[entityID].entityType]
                == 9) {
                if (this->entityArray[entityID].height < this->entityArray[entityID].targetZ) {
                    this->entityArray[entityID].height = this->entityArray[entityID].height + 1;
                    return TRUE;
                }
                if (this->entityArray[entityID].height > this->entityArray[entityID].targetZ) {
                    this->entityArray[entityID].height = this->entityArray[entityID].height - 8;
                    if (this->entityArray[entityID].height <= 0) {
                        int const microY = this->entityArray[entityID].microY;
                        int const microX = this->entityArray[entityID].microX;
                        this->entityArray[entityID].someMicroY = 0;
                        this->entityArray[entityID].someMicroX = 0;
                        this->entityArray[entityID].height = 0;
                        MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::spawnProjectileEntity, this)(
                            0, 0, 0, microX, microY, 0, microX, microY, 0, ((EntityType)0x1f), 0);
                        MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                            this->entityArray[entityID].xPosition, this->entityArray[entityID].yPosition,
                            DE::SHCDE::FX_GULL_DIVE);
                    }
                }
                return TRUE;
            }
            if (DAT_EntityDefinedData::instance
                    .EntityArrayCurveTypeForProjectileType[this->entityArray[entityID].entityType]
                == 10) {
                this->entityArray[entityID].height = this->entityArray[entityID].height + 1;
                return TRUE;
            }
            MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::updateProjectileHeightAndCollision, this)(
                entityID, targetHeight, (long)angle, 0);
            return TRUE;
        }

    }
}
}
