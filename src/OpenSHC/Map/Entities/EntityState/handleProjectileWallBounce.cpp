#include "../../../Map.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"

#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

#include "math.h"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        using DE::SHCDE::eSFX;

        // FUNCTION: STRONGHOLDCRUSADER 0x00403FF0
        void EntityState::handleProjectileWallBounce(int param_1)
        {
            int const microY = this->entityArray[param_1].microY;
            int const microX = this->entityArray[param_1].microX;
            int subX = microX & 7;
            int targetX = 0;
            int targetY = 0;
            int subY = microY & 7;
            uint const wallFlags = MACRO_CALL_MEMBER(Map::TileMapState_Func::setBitFlagBasedOnWallTowerGatehouseOrKeep,
                DAT_TileMapState::ptr)(microX / 8, microY / 8);
            switch (this->entityArray[param_1].orientation) {
            case 0x3c:
            case 0x40:
            case 0x44:
            case 0x48:
            straight:
                targetX = this->entityArray[param_1].x_2;
                targetY = this->entityArray[param_1].y_2;
                break;
            case 0x3d:
                subY = 7 - subY;
                if (subX == subY) {
                    switch (wallFlags & 0xa) {
                    case 2:
                        subX = 100;
                        break;
                    case 0:
                    case 8:
                        subY = 100;
                        break;
                    case 0xa:
                        goto straight;
                    }
                }
                if (subX > subY) {
                    targetX = this->entityArray[param_1].microX * 2 - this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].y_2;
                } else {
                    targetX = this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].microY * 2 - this->entityArray[param_1].y_2;
                }
                break;
            case 0x3e:
                subY = 7 - subY;
                if (subX == subY) {
                    switch (wallFlags & 0xa) {
                    case 2:
                        subX = 100;
                        break;
                    case 0:
                    case 8:
                        subY = 100;
                        break;
                    case 0xa:
                        goto straight;
                    }
                }
                if (subX > subY) {
                    targetX = this->entityArray[param_1].microX * 2 - this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].y_2;
                } else {
                    targetX = this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].microY * 2 - this->entityArray[param_1].y_2;
                }
                break;
            case 0x3f:
                subY = 7 - subY;
                if (subX == subY) {
                    switch (wallFlags & 0xa) {
                    case 8:
                        subY = 100;
                        break;
                    case 0:
                    case 2:
                        subX = 100;
                        break;
                    case 0xa:
                        goto straight;
                    }
                }
                if (subX > subY) {
                    targetX = this->entityArray[param_1].microX * 2 - this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].y_2;
                } else {
                    targetX = this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].microY * 2 - this->entityArray[param_1].y_2;
                }
                break;
            case 0x41:
                if (subX == subY) {
                    switch (wallFlags & 0x82) {
                    case 0x80:
                        subX = 100;
                        break;
                    case 0:
                    case 2:
                        subY = 100;
                        break;
                    case 0x82:
                        goto straight;
                    }
                }
                if (subX > subY) {
                    targetX = this->entityArray[param_1].microX * 2 - this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].y_2;
                } else {
                    targetX = this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].microY * 2 - this->entityArray[param_1].y_2;
                }
                break;
            case 0x42:
                if (subX == subY) {
                    switch (wallFlags & 0x82) {
                    case 0x80:
                        subX = 100;
                        break;
                    case 0:
                    case 2:
                        subY = 100;
                        break;
                    case 0x82:
                        goto straight;
                    }
                }
                if (subX > subY) {
                    targetX = this->entityArray[param_1].microX * 2 - this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].y_2;
                } else {
                    targetX = this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].microY * 2 - this->entityArray[param_1].y_2;
                }
                break;
            case 0x43:
                if (subX == subY) {
                    switch (wallFlags & 0x82) {
                    case 2:
                        subY = 100;
                        break;
                    case 0:
                    case 0x80:
                        subX = 100;
                        break;
                    case 0x82:
                        goto straight;
                    }
                }
                if (subX > subY) {
                    targetX = this->entityArray[param_1].microX * 2 - this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].y_2;
                } else {
                    targetX = this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].microY * 2 - this->entityArray[param_1].y_2;
                }
                break;
            case 0x45:
                subX = 7 - subX;
                if (subX == subY) {
                    switch (wallFlags & 0xa0) {
                    case 0x20:
                        subX = 100;
                        break;
                    case 0:
                    case 0x80:
                        subY = 100;
                        break;
                    case 0xa0:
                        goto straight;
                    }
                }
                if (subX > subY) {
                    targetX = this->entityArray[param_1].microX * 2 - this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].y_2;
                } else {
                    targetX = this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].microY * 2 - this->entityArray[param_1].y_2;
                }
                break;
            case 0x46:
                subX = 7 - subX;
                if (subX == subY) {
                    switch (wallFlags & 0xa0) {
                    case 0x20:
                        subX = 100;
                        break;
                    case 0:
                    case 0x80:
                        subY = 100;
                        break;
                    case 0xa0:
                        goto straight;
                    }
                }
                if (subX > subY) {
                    targetX = this->entityArray[param_1].microX * 2 - this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].y_2;
                } else {
                    targetX = this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].microY * 2 - this->entityArray[param_1].y_2;
                }
                break;
            case 0x47:
                subX = 7 - subX;
                if (subX == subY) {
                    switch (wallFlags & 0xa0) {
                    case 0x80:
                        subY = 100;
                        break;
                    case 0:
                    case 0x20:
                        subX = 100;
                        break;
                    case 0xa0:
                        goto straight;
                    }
                }
                if (subX > subY) {
                    targetX = this->entityArray[param_1].microX * 2 - this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].y_2;
                } else {
                    targetX = this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].microY * 2 - this->entityArray[param_1].y_2;
                }
                break;
            case 0x49:
                subX = 7 - subX;
                subY = 7 - subY;
                if (subX == subY) {
                    switch (wallFlags & 0x28) {
                    case 8:
                        subY = 100;
                        break;
                    case 0:
                    case 0x20:
                        subX = 100;
                        break;
                    case 0x28:
                        goto straight;
                    }
                }
                if (subX > subY) {
                    targetX = this->entityArray[param_1].microX * 2 - this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].y_2;
                } else {
                    targetX = this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].microY * 2 - this->entityArray[param_1].y_2;
                }
                break;
            case 0x4a:
                subX = 7 - subX;
                subY = 7 - subY;
                if (subX == subY) {
                    switch (wallFlags & 0x28) {
                    case 0x20:
                        subX = 100;
                        break;
                    case 0:
                    case 8:
                        subY = 100;
                        break;
                    case 0x28:
                        goto straight;
                    }
                }
                if (subX > subY) {
                    targetX = this->entityArray[param_1].microX * 2 - this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].y_2;
                } else {
                    targetX = this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].microY * 2 - this->entityArray[param_1].y_2;
                }
                break;
            case 0x4b:
                subX = 7 - subX;
                subY = 7 - subY;
                if (subX == subY) {
                    switch (wallFlags & 0x28) {
                    case 0x20:
                        subX = 100;
                        break;
                    case 0:
                    case 8:
                        subY = 100;
                        break;
                    case 0x28:
                        goto straight;
                    }
                }
                if (subX > subY) {
                    targetX = this->entityArray[param_1].microX * 2 - this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].y_2;
                } else {
                    targetX = this->entityArray[param_1].x_2;
                    targetY = this->entityArray[param_1].microY * 2 - this->entityArray[param_1].y_2;
                }
                break;
            }
            MACRO_CALL_MEMBER(Map::Navigation::DirectionAlgorithmState_Func::somethingWithProjectileDistance,
                DAT_DirectionAlgorithmState::ptr)(microX, microY, targetX, targetY);
            this->entityArray[param_1].orientation = DAT_DirectionAlgorithmState::instance.orientation;
            if (microY > targetY) {
                this->entityArray[param_1].pathDeltaY = (short)(microY - targetY);
            } else {
                this->entityArray[param_1].pathDeltaY = (short)(targetY - microY);
            }
            if (microX > targetX) {
                this->entityArray[param_1].pathDeltaX = (short)(microX - targetX);
            } else {
                this->entityArray[param_1].pathDeltaX = (short)(targetX - microX);
            }
            this->entityArray[param_1].pathTargetX = (short)targetX;
            this->entityArray[param_1].someMicroX = microX <= targetX ? 1 : -1;
            this->entityArray[param_1].pathTargetY = (short)targetY;
            this->entityArray[param_1].someMicroY = microY <= targetY ? 1 : -1;
            if (this->entityArray[param_1].pathDeltaX == 0 && this->entityArray[param_1].pathDeltaY == 0) {
                this->entityArray[param_1].pathAxisCase = 0;
            } else if (this->entityArray[param_1].pathDeltaX == 0) {
                this->entityArray[param_1].pathAxisCase = 1;
            } else if (this->entityArray[param_1].pathDeltaY == 0) {
                this->entityArray[param_1].pathAxisCase = 2;
            } else if (this->entityArray[param_1].pathDeltaY > this->entityArray[param_1].pathDeltaX) {
                this->entityArray[param_1].pathAxisCase = 3;
            } else {
                this->entityArray[param_1].pathAxisCase = 4;
            }
            if (this->entityArray[param_1].pathAxisCase == 3) {
                this->entityArray[param_1].pathErrorStepStraight = this->entityArray[param_1].pathDeltaX * 2;
                this->entityArray[param_1].pathErrorStepDiagonal
                    = this->entityArray[param_1].pathErrorStepStraight - this->entityArray[param_1].pathDeltaY * 2;
                this->entityArray[param_1].pathError
                    = this->entityArray[param_1].pathErrorStepStraight - this->entityArray[param_1].pathDeltaY;
            } else if (this->entityArray[param_1].pathAxisCase == 4) {
                this->entityArray[param_1].pathErrorStepStraight = this->entityArray[param_1].pathDeltaY * 2;
                this->entityArray[param_1].pathErrorStepDiagonal
                    = this->entityArray[param_1].pathErrorStepStraight - this->entityArray[param_1].pathDeltaX * 2;
                this->entityArray[param_1].pathError
                    = this->entityArray[param_1].pathErrorStepStraight - this->entityArray[param_1].pathDeltaX;
            }
            word const rotation = this->entityArray[param_1].graphicRotationUnk;
            this->entityArray[param_1].startingAngle = rotation;
            if ((short)rotation < -80) {
                this->entityArray[param_1].startingAngle = -80;
            }
            int const angle = this->entityArray[param_1].startingAngle;
            this->entityArray[param_1].speedUnk = 0;
            double const radians = angle * 3.1415926535 / 180.0;
            short const velocity = (short)(this->entityArray[param_1].velocityUnk / 8);
            this->entityArray[param_1].velocityUnk = velocity;
            this->entityArray[param_1].startingHeight = this->entityArray[param_1].height;
            this->entityArray[param_1].travelledDistance = 0;
            this->entityArray[param_1].vCos = (float)(this->entityArray[param_1].velocityUnk * cos(radians));
            this->entityArray[param_1].vSin = (float)(this->entityArray[param_1].velocityUnk * sin(radians));
            this->entityArray[param_1].rotationFrameIndex
                = (short)MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::angleToRotationFrameIndex, this)(angle);
            this->entityArray[param_1].gmLookupValue = 0;
            MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                this->entityArray[param_1].xPosition, this->entityArray[param_1].yPosition, DE::SHCDE::FX_ARROW_BOUNCE);
        }

    }
}
}
