#include "../../../Map.func.hpp"

#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/Entities/Enums/ProjectileCurveType.hpp"

#include "OpenSHC/Globals/DAT_EntityDefinedData.hpp"

#include "math.h"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        using Map::Entities::EntityType;

        // FUNCTION: STRONGHOLDCRUSADER 0x00403A20
        void EntityState::initializeProjectileVelocities(
            int entityID, int x, int y, int height, int targetX, int targetY, int targetZ)
        {
            if (y > targetY) {
                this->entityArray[entityID].pathDeltaY = y - targetY;
            } else {
                this->entityArray[entityID].pathDeltaY = targetY - y;
            }
            if (x > targetX) {
                this->entityArray[entityID].pathDeltaX = x - targetX;
            } else {
                this->entityArray[entityID].pathDeltaX = targetX - x;
            }
            if (this->entityArray[entityID].height >= this->entityArray[entityID].targetZ) {
                this->entityArray[entityID].pathDeltaZ
                    = this->entityArray[entityID].height - this->entityArray[entityID].targetZ;
            } else {
                this->entityArray[entityID].pathDeltaZ
                    = this->entityArray[entityID].targetZ - this->entityArray[entityID].height;
            }
            this->entityArray[entityID].pathTargetX = (short)targetX;
            this->entityArray[entityID].pathTargetY = (short)targetY;
            this->entityArray[entityID].someMicroX = x <= targetX ? 1 : -1;
            this->entityArray[entityID].someMicroY = y <= targetY ? 1 : -1;
            // which axis the Bresenham walk steps along
            if (this->entityArray[entityID].pathDeltaX == 0 && this->entityArray[entityID].pathDeltaY == 0) {
                this->entityArray[entityID].pathAxisCase = 0;
            } else if (this->entityArray[entityID].pathDeltaX == 0) {
                this->entityArray[entityID].pathAxisCase = 1;
            } else if (this->entityArray[entityID].pathDeltaY == 0) {
                this->entityArray[entityID].pathAxisCase = 2;
            } else if (this->entityArray[entityID].pathDeltaY > this->entityArray[entityID].pathDeltaX) {
                this->entityArray[entityID].pathAxisCase = 3;
            } else {
                this->entityArray[entityID].pathAxisCase = 4;
            }
            if (this->entityArray[entityID].pathAxisCase == 3) {
                this->entityArray[entityID].pathErrorStepStraight = this->entityArray[entityID].pathDeltaX * 2;
                this->entityArray[entityID].pathErrorStepDiagonal
                    = this->entityArray[entityID].pathErrorStepStraight - this->entityArray[entityID].pathDeltaY * 2;
                this->entityArray[entityID].pathError
                    = this->entityArray[entityID].pathErrorStepStraight - this->entityArray[entityID].pathDeltaY;
            } else if (this->entityArray[entityID].pathAxisCase == 4) {
                this->entityArray[entityID].pathErrorStepStraight = this->entityArray[entityID].pathDeltaY * 2;
                this->entityArray[entityID].pathErrorStepDiagonal
                    = this->entityArray[entityID].pathErrorStepStraight - this->entityArray[entityID].pathDeltaX * 2;
                this->entityArray[entityID].pathError
                    = this->entityArray[entityID].pathErrorStepStraight - this->entityArray[entityID].pathDeltaX;
            }
            int const curveType
                = DAT_EntityDefinedData::instance
                      .EntityArrayCurveTypeForProjectileType[(short)this->entityArray[entityID].entityType];
            if (curveType == Enums::PCT_SOLVE_ANGLE) {
                int const distanceRaw = MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::computeLineOfSightDistance,
                    this)(x, y, height, targetX, targetY, targetZ, 1);
                this->entityArray[entityID].field_0x94 = (short)distanceRaw;
                this->entityArray[entityID].totalFlightDistance = (short)distanceRaw;
                this->entityArray[entityID].clearanceStepsRemaining = (short)this->lineOfSightClearanceSteps;
                short const distance = (short)distanceRaw;
                this->entityArray[entityID].startingAngle
                    = (short)MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::math_atan_1, this)(
                        (short)this->entityArray[entityID].entityType, (double)this->entityArray[entityID].velocityUnk,
                        distance, this->entityArray[entityID].heightDifference);
            } else if (curveType == Enums::PCT_SOLVE_VELOCITY) {
                int const distanceRaw = MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::computeLineOfSightDistance,
                    this)(x, y, height, targetX, targetY, targetZ, 1);
                this->entityArray[entityID].field_0x94 = (short)distanceRaw;
                this->entityArray[entityID].totalFlightDistance = (short)distanceRaw;
                this->entityArray[entityID].clearanceStepsRemaining = (short)this->lineOfSightClearanceSteps;
                short const distance = (short)distanceRaw;
                this->entityArray[entityID].velocityUnk = (short)MACRO_CALL_MEMBER(
                    Map::Entities::EntityState_Func::computeVelocity, this)(
                    (short)this->entityArray[entityID].entityType, (double)this->entityArray[entityID].startingAngle,
                    distance, this->entityArray[entityID].heightDifference);
            } else if (curveType == Enums::PCT_SOLVE_VELOCITY_LOW_ARC) {
                int const distanceRaw = MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::computeLineOfSightDistance,
                    this)(x, y, height, targetX, targetY, targetZ, 1);
                this->entityArray[entityID].field_0x94 = (short)distanceRaw;
                this->entityArray[entityID].totalFlightDistance = (short)distanceRaw;
                this->entityArray[entityID].clearanceStepsRemaining = (short)this->lineOfSightClearanceSteps;
                short const distance = (short)distanceRaw;
                // from above, aim low first
                if (this->entityArray[entityID].height > this->entityArray[entityID].targetZ) {
                    this->entityArray[entityID].startingAngle = 3;
                }
                int const heightDifference = this->entityArray[entityID].heightDifference;
                this->entityArray[entityID].velocityUnk
                    = (short)MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::computeVelocity, this)(
                        (short)this->entityArray[entityID].entityType,
                        (double)this->entityArray[entityID].startingAngle, distance, heightDifference);
                if (this->entityArray[entityID].velocityUnk <= 0) {
                    int const type = (short)this->entityArray[entityID].entityType;
                    this->entityArray[entityID].startingAngle = 15;
                    this->entityArray[entityID].velocityUnk = (short)MACRO_CALL_MEMBER(
                        Map::Entities::EntityState_Func::computeVelocity, this)(type, 15.0, distance, heightDifference);
                }
            } else if (curveType == Enums::PCT_RANDOM_ARC) {
                ushort const rng = (ushort)this->entityArray[entityID].rng_1;
                this->entityArray[entityID].startingAngle = (rng & 0xf) + 8;
                this->entityArray[entityID].velocityUnk = (rng & 7) + 0x15;
            } else if (curveType == Enums::PCT_RANDOM_SCATTER) {
                this->entityArray[entityID].startingAngle = (short)(this->entityArray[entityID].rng_1 % 20 + 16);
                if (this->entityArray[entityID].rng_1 & 0x80) {
                    this->entityArray[entityID].startingAngle = -this->entityArray[entityID].startingAngle;
                }
                this->entityArray[entityID].velocityUnk = (short)((this->entityArray[entityID].rng_1 >> 8) % 20 + 16);
                if (this->entityArray[entityID].rng_1 & 0x8000) {
                    this->entityArray[entityID].velocityUnk = -this->entityArray[entityID].velocityUnk;
                }
                return;
            } else if (curveType == Enums::PCT_DRIFT) {
                this->entityArray[entityID].velocityUnk = 0;
                this->entityArray[entityID].startingAngle = this->entityArray[entityID].rng_1 & 7;
                this->entityArray[entityID].graphicRotationUnk
                    = (short)((this->entityArray[entityID].rng_1 >> 8) & 0x3f);
                return;
            } else if (curveType == Enums::PCT_SOLVE_ANGLE_CAPPED) {
                int const distanceRaw = MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::computeLineOfSightDistance,
                    this)(x, y, height, targetX, targetY, targetZ, 1);
                this->entityArray[entityID].field_0x94 = (short)distanceRaw;
                this->entityArray[entityID].totalFlightDistance = (short)distanceRaw;
                this->entityArray[entityID].clearanceStepsRemaining = (short)this->lineOfSightClearanceSteps;
                short const distance = (short)distanceRaw;
                if (distance > 150) {
                    this->entityArray[entityID].velocityUnk = 125;
                }
                this->entityArray[entityID].startingAngle
                    = (short)MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::math_atan_1, this)(
                        (short)this->entityArray[entityID].entityType, (double)this->entityArray[entityID].velocityUnk,
                        distance, this->entityArray[entityID].heightDifference);
            } else if (curveType == Enums::PCT_NONE || curveType == Enums::PCT_RISING) {
                return;
            } else if (curveType == Enums::PCT_RANDOM_ARC_BY_SOURCE) {
                if (this->entityArray[entityID].unitID_OR_seaGullID == 0) {
                    this->entityArray[entityID].startingAngle = (short)(this->entityArray[entityID].rng_1 % 60) + 8;
                    this->entityArray[entityID].velocityUnk = (this->entityArray[entityID].rng_1 & 7) + 0x23;
                } else if (this->entityArray[entityID].unitID_OR_seaGullID == 4) {
                    this->entityArray[entityID].startingAngle = (short)(this->entityArray[entityID].rng_1 % 30) + 15;
                    this->entityArray[entityID].velocityUnk = (this->entityArray[entityID].rng_1 & 7) + 15;
                    this->entityArray[entityID]._elapsedTimeOrGravityAccumulator
                        = this->entityArray[entityID]._elapsedTimeOrGravityAccumulator * 0.75;
                } else if (this->entityArray[entityID].unitID_OR_seaGullID == 5) {
                    this->entityArray[entityID].startingAngle = (short)(this->entityArray[entityID].rng_1 % 30) + 45;
                    this->entityArray[entityID].velocityUnk = (this->entityArray[entityID].rng_1 & 7) + 0x23;
                } else {
                    this->entityArray[entityID].startingAngle = (short)(this->entityArray[entityID].rng_1 % 35) + 20;
                    this->entityArray[entityID].velocityUnk = (this->entityArray[entityID].rng_1 & 7) + 25;
                    this->entityArray[entityID]._elapsedTimeOrGravityAccumulator
                        = this->entityArray[entityID]._elapsedTimeOrGravityAccumulator * 0.75;
                }
            } else if (curveType == Enums::PCT_FLAT) {
                this->entityArray[entityID].startingAngle = 0;
            }
            if ((this->entityArray[entityID].entityType == Map::Entities::ET_ARROW_AND_DEFAULT
                    || this->entityArray[entityID].entityType == Map::Entities::ET_CROSSBOWARROW)
                && height + 0x36 < targetZ && this->entityArray[entityID].rng_1 % 10 == 5) {
                this->entityArray[entityID].hasDoneEffectUnk = 1;
            }
            int const angle = this->entityArray[entityID].startingAngle;
            this->entityArray[entityID].speedUnk = 0;
            this->entityArray[entityID].travelledDistance = 0;
            double const radians = (double)angle * 3.1415926535 / 180.0;
            this->entityArray[entityID].vCos = (float)(cos(radians) * (double)this->entityArray[entityID].velocityUnk);
            this->entityArray[entityID].vSin = (float)(sin(radians) * (double)this->entityArray[entityID].velocityUnk);
            this->entityArray[entityID].rotationFrameIndex
                = (short)MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::angleToRotationFrameIndex, this)(angle);
        }

    }
}
}
