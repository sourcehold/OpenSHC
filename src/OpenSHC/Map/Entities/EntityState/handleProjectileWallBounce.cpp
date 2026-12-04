#include "../EntityState.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Map/Entities/Enums/PathAxisCase.hpp"
#include "OpenSHC/Map/Enums/NeighbourMask.hpp"

#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

#include "math.h"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        // FUNCTION: STRONGHOLDCRUSADER 0x00403FF0
        void EntityState::handleProjectileWallBounce(int entityID)
        {
            int const microY = this->entityArray[entityID].microY;
            int const microX = this->entityArray[entityID].microX;
            int subX = microX & 7;
            int targetX = 0;
            int targetY = 0;
            int subY = microY & 7;
            uint const wallFlags = MACRO_CALL_MEMBER(Map::TileMapState_Func::setBitFlagBasedOnWallTowerGatehouseOrKeep,
                DAT_TileMapState::ptr)(microX / 8, microY / 8);
            // orientation - 60 is one of sixteen directions; 60, 64, 68 and 72 run along an axis and keep
            // their target, the others bounce off the wall side the sub-tile position is closer to.
            switch (this->entityArray[entityID].orientation) {
            case 60:
            case 64:
            case 68:
            case 72:
            straight:
                targetX = this->entityArray[entityID].x_2;
                targetY = this->entityArray[entityID].y_2;
                break;
            case 61:
                subY = 7 - subY;
                if (subX == subY) {
                    switch (wallFlags & (Map::Enums::NM_WEST | Map::Enums::NM_SOUTH)) {
                    case Map::Enums::NM_WEST:
                        subX = 100;
                        break;
                    case Map::Enums::NM_NONE:
                    case Map::Enums::NM_SOUTH:
                        subY = 100;
                        break;
                    case (Map::Enums::NM_WEST | Map::Enums::NM_SOUTH):
                        goto straight;
                    }
                }
                if (subX > subY) {
                    targetX = this->entityArray[entityID].microX * 2 - this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].y_2;
                } else {
                    targetX = this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].microY * 2 - this->entityArray[entityID].y_2;
                }
                break;
            case 62:
                subY = 7 - subY;
                if (subX == subY) {
                    switch (wallFlags & (Map::Enums::NM_WEST | Map::Enums::NM_SOUTH)) {
                    case Map::Enums::NM_WEST:
                        subX = 100;
                        break;
                    case Map::Enums::NM_NONE:
                    case Map::Enums::NM_SOUTH:
                        subY = 100;
                        break;
                    case (Map::Enums::NM_WEST | Map::Enums::NM_SOUTH):
                        goto straight;
                    }
                }
                if (subX > subY) {
                    targetX = this->entityArray[entityID].microX * 2 - this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].y_2;
                } else {
                    targetX = this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].microY * 2 - this->entityArray[entityID].y_2;
                }
                break;
            case 63:
                subY = 7 - subY;
                if (subX == subY) {
                    switch (wallFlags & (Map::Enums::NM_WEST | Map::Enums::NM_SOUTH)) {
                    case Map::Enums::NM_SOUTH:
                        subY = 100;
                        break;
                    case Map::Enums::NM_NONE:
                    case Map::Enums::NM_WEST:
                        subX = 100;
                        break;
                    case (Map::Enums::NM_WEST | Map::Enums::NM_SOUTH):
                        goto straight;
                    }
                }
                if (subX > subY) {
                    targetX = this->entityArray[entityID].microX * 2 - this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].y_2;
                } else {
                    targetX = this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].microY * 2 - this->entityArray[entityID].y_2;
                }
                break;
            case 65:
                if (subX == subY) {
                    switch (wallFlags & (Map::Enums::NM_NORTH | Map::Enums::NM_WEST)) {
                    case Map::Enums::NM_NORTH:
                        subX = 100;
                        break;
                    case Map::Enums::NM_NONE:
                    case Map::Enums::NM_WEST:
                        subY = 100;
                        break;
                    case (Map::Enums::NM_NORTH | Map::Enums::NM_WEST):
                        goto straight;
                    }
                }
                if (subX > subY) {
                    targetX = this->entityArray[entityID].microX * 2 - this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].y_2;
                } else {
                    targetX = this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].microY * 2 - this->entityArray[entityID].y_2;
                }
                break;
            case 66:
                if (subX == subY) {
                    switch (wallFlags & (Map::Enums::NM_NORTH | Map::Enums::NM_WEST)) {
                    case Map::Enums::NM_NORTH:
                        subX = 100;
                        break;
                    case Map::Enums::NM_NONE:
                    case Map::Enums::NM_WEST:
                        subY = 100;
                        break;
                    case (Map::Enums::NM_NORTH | Map::Enums::NM_WEST):
                        goto straight;
                    }
                }
                if (subX > subY) {
                    targetX = this->entityArray[entityID].microX * 2 - this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].y_2;
                } else {
                    targetX = this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].microY * 2 - this->entityArray[entityID].y_2;
                }
                break;
            case 67:
                if (subX == subY) {
                    switch (wallFlags & (Map::Enums::NM_NORTH | Map::Enums::NM_WEST)) {
                    case Map::Enums::NM_WEST:
                        subY = 100;
                        break;
                    case Map::Enums::NM_NONE:
                    case Map::Enums::NM_NORTH:
                        subX = 100;
                        break;
                    case (Map::Enums::NM_NORTH | Map::Enums::NM_WEST):
                        goto straight;
                    }
                }
                if (subX > subY) {
                    targetX = this->entityArray[entityID].microX * 2 - this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].y_2;
                } else {
                    targetX = this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].microY * 2 - this->entityArray[entityID].y_2;
                }
                break;
            case 69:
                subX = 7 - subX;
                if (subX == subY) {
                    switch (wallFlags & (Map::Enums::NM_NORTH | Map::Enums::NM_EAST)) {
                    case Map::Enums::NM_EAST:
                        subX = 100;
                        break;
                    case Map::Enums::NM_NONE:
                    case Map::Enums::NM_NORTH:
                        subY = 100;
                        break;
                    case (Map::Enums::NM_NORTH | Map::Enums::NM_EAST):
                        goto straight;
                    }
                }
                if (subX > subY) {
                    targetX = this->entityArray[entityID].microX * 2 - this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].y_2;
                } else {
                    targetX = this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].microY * 2 - this->entityArray[entityID].y_2;
                }
                break;
            case 70:
                subX = 7 - subX;
                if (subX == subY) {
                    switch (wallFlags & (Map::Enums::NM_NORTH | Map::Enums::NM_EAST)) {
                    case Map::Enums::NM_EAST:
                        subX = 100;
                        break;
                    case Map::Enums::NM_NONE:
                    case Map::Enums::NM_NORTH:
                        subY = 100;
                        break;
                    case (Map::Enums::NM_NORTH | Map::Enums::NM_EAST):
                        goto straight;
                    }
                }
                if (subX > subY) {
                    targetX = this->entityArray[entityID].microX * 2 - this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].y_2;
                } else {
                    targetX = this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].microY * 2 - this->entityArray[entityID].y_2;
                }
                break;
            case 71:
                subX = 7 - subX;
                if (subX == subY) {
                    switch (wallFlags & (Map::Enums::NM_NORTH | Map::Enums::NM_EAST)) {
                    case Map::Enums::NM_NORTH:
                        subY = 100;
                        break;
                    case Map::Enums::NM_NONE:
                    case Map::Enums::NM_EAST:
                        subX = 100;
                        break;
                    case (Map::Enums::NM_NORTH | Map::Enums::NM_EAST):
                        goto straight;
                    }
                }
                if (subX > subY) {
                    targetX = this->entityArray[entityID].microX * 2 - this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].y_2;
                } else {
                    targetX = this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].microY * 2 - this->entityArray[entityID].y_2;
                }
                break;
            case 73:
                subX = 7 - subX;
                subY = 7 - subY;
                if (subX == subY) {
                    switch (wallFlags & (Map::Enums::NM_EAST | Map::Enums::NM_SOUTH)) {
                    case Map::Enums::NM_SOUTH:
                        subY = 100;
                        break;
                    case Map::Enums::NM_NONE:
                    case Map::Enums::NM_EAST:
                        subX = 100;
                        break;
                    case (Map::Enums::NM_EAST | Map::Enums::NM_SOUTH):
                        goto straight;
                    }
                }
                if (subX > subY) {
                    targetX = this->entityArray[entityID].microX * 2 - this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].y_2;
                } else {
                    targetX = this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].microY * 2 - this->entityArray[entityID].y_2;
                }
                break;
            case 74:
                subX = 7 - subX;
                subY = 7 - subY;
                if (subX == subY) {
                    switch (wallFlags & (Map::Enums::NM_EAST | Map::Enums::NM_SOUTH)) {
                    case Map::Enums::NM_EAST:
                        subX = 100;
                        break;
                    case Map::Enums::NM_NONE:
                    case Map::Enums::NM_SOUTH:
                        subY = 100;
                        break;
                    case (Map::Enums::NM_EAST | Map::Enums::NM_SOUTH):
                        goto straight;
                    }
                }
                if (subX > subY) {
                    targetX = this->entityArray[entityID].microX * 2 - this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].y_2;
                } else {
                    targetX = this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].microY * 2 - this->entityArray[entityID].y_2;
                }
                break;
            case 75:
                subX = 7 - subX;
                subY = 7 - subY;
                if (subX == subY) {
                    switch (wallFlags & (Map::Enums::NM_EAST | Map::Enums::NM_SOUTH)) {
                    case Map::Enums::NM_EAST:
                        subX = 100;
                        break;
                    case Map::Enums::NM_NONE:
                    case Map::Enums::NM_SOUTH:
                        subY = 100;
                        break;
                    case (Map::Enums::NM_EAST | Map::Enums::NM_SOUTH):
                        goto straight;
                    }
                }
                if (subX > subY) {
                    targetX = this->entityArray[entityID].microX * 2 - this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].y_2;
                } else {
                    targetX = this->entityArray[entityID].x_2;
                    targetY = this->entityArray[entityID].microY * 2 - this->entityArray[entityID].y_2;
                }
                break;
            }
            MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::somethingWithProjectileDistance,
                DAT_DirectionAlgorithmState::ptr)(microX, microY, targetX, targetY);
            this->entityArray[entityID].orientation = DAT_DirectionAlgorithmState::instance.orientation;
            if (microY > targetY) {
                this->entityArray[entityID].pathDeltaY = microY - targetY;
            } else {
                this->entityArray[entityID].pathDeltaY = targetY - microY;
            }
            if (microX > targetX) {
                this->entityArray[entityID].pathDeltaX = microX - targetX;
            } else {
                this->entityArray[entityID].pathDeltaX = targetX - microX;
            }
            this->entityArray[entityID].pathTargetX = targetX;
            this->entityArray[entityID].someMicroX = microX <= targetX ? 1 : -1;
            this->entityArray[entityID].pathTargetY = targetY;
            this->entityArray[entityID].someMicroY = microY <= targetY ? 1 : -1;
            if (this->entityArray[entityID].pathDeltaX == 0 && this->entityArray[entityID].pathDeltaY == 0) {
                this->entityArray[entityID].pathAxisCase = Enums::PAC_NONE;
            } else if (this->entityArray[entityID].pathDeltaX == 0) {
                this->entityArray[entityID].pathAxisCase = Enums::PAC_VERTICAL;
            } else if (this->entityArray[entityID].pathDeltaY == 0) {
                this->entityArray[entityID].pathAxisCase = Enums::PAC_HORIZONTAL;
            } else if (this->entityArray[entityID].pathDeltaY > this->entityArray[entityID].pathDeltaX) {
                this->entityArray[entityID].pathAxisCase = Enums::PAC_Y_MAJOR;
            } else {
                this->entityArray[entityID].pathAxisCase = Enums::PAC_X_MAJOR;
            }
            if (this->entityArray[entityID].pathAxisCase == Enums::PAC_Y_MAJOR) {
                this->entityArray[entityID].pathErrorStepStraight = this->entityArray[entityID].pathDeltaX * 2;
                this->entityArray[entityID].pathErrorStepDiagonal
                    = this->entityArray[entityID].pathErrorStepStraight - this->entityArray[entityID].pathDeltaY * 2;
                this->entityArray[entityID].pathError
                    = this->entityArray[entityID].pathErrorStepStraight - this->entityArray[entityID].pathDeltaY;
            } else if (this->entityArray[entityID].pathAxisCase == Enums::PAC_X_MAJOR) {
                this->entityArray[entityID].pathErrorStepStraight = this->entityArray[entityID].pathDeltaY * 2;
                this->entityArray[entityID].pathErrorStepDiagonal
                    = this->entityArray[entityID].pathErrorStepStraight - this->entityArray[entityID].pathDeltaX * 2;
                this->entityArray[entityID].pathError
                    = this->entityArray[entityID].pathErrorStepStraight - this->entityArray[entityID].pathDeltaX;
            }
            short const rotation = this->entityArray[entityID].graphicRotationUnk;
            this->entityArray[entityID].startingAngle = rotation;
            if (rotation < -80) {
                this->entityArray[entityID].startingAngle = -80;
            }
            int const angle = this->entityArray[entityID].startingAngle;
            this->entityArray[entityID].speedUnk = 0;
            double const radians = angle * 3.1415926535 / 180.0;
            short const velocity = (this->entityArray[entityID].velocityUnk / 8);
            this->entityArray[entityID].velocityUnk = velocity;
            this->entityArray[entityID].startingHeight = this->entityArray[entityID].height;
            this->entityArray[entityID].travelledDistance = 0;
            this->entityArray[entityID].vCos = (float)(this->entityArray[entityID].velocityUnk * cos(radians));
            this->entityArray[entityID].vSin = (float)(this->entityArray[entityID].velocityUnk * sin(radians));
            this->entityArray[entityID].rotationFrameIndex
                = MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::angleToRotationFrameIndex, this)(angle);
            this->entityArray[entityID].gmLookupValue = 0;
            MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                this->entityArray[entityID].xPosition, this->entityArray[entityID].yPosition,
                DE::SHCDE::FX_ARROW_BOUNCE);
        }

    }
}
}
