#include "../EntityState.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map.func.hpp"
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

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00404000
        // FUNCTION: STRONGHOLDCRUSADER 0x00403FF0
        void EntityState::handleProjectileWallBounce(int param_1)
        {
            int const microY = this->entityArray[param_1].microY;
            int const microX = this->entityArray[param_1].microX;
            int subX = microX & 7;
            int targetX = 0;
            int targetY = 0;
            int subY = microY & 7;
            uint const wallFlags = DAT_TileMapState.setBitFlagBasedOnWallTowerGatehouseOrKeep(microX / 8, microY / 8);
            switch (this->entityArray[param_1].orientation) {
            case 60:
            case 64:
            case 68:
            case 72:
            // a diagonal blocked on both sides jumps here; a flag tested in each diagonal case: 99.1% -> 95.7%
            straight:
                targetX = this->entityArray[param_1].x_2;
                targetY = this->entityArray[param_1].y_2;
                break;
            case 61:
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
                    case 10:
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
            case 62:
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
                    case 10:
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
            case 63:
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
                    case 10:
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
            case 65:
                if (subX == subY) {
                    switch (wallFlags & 0x82) {
                    case 128:
                        subX = 100;
                        break;
                    case 0:
                    case 2:
                        subY = 100;
                        break;
                    case 130:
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
            case 66:
                if (subX == subY) {
                    switch (wallFlags & 0x82) {
                    case 128:
                        subX = 100;
                        break;
                    case 0:
                    case 2:
                        subY = 100;
                        break;
                    case 130:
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
            case 67:
                if (subX == subY) {
                    switch (wallFlags & 0x82) {
                    case 2:
                        subY = 100;
                        break;
                    case 0:
                    case 128:
                        subX = 100;
                        break;
                    case 130:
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
            case 69:
                subX = 7 - subX;
                if (subX == subY) {
                    switch (wallFlags & 0xa0) {
                    case 32:
                        subX = 100;
                        break;
                    case 0:
                    case 128:
                        subY = 100;
                        break;
                    case 160:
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
            case 70:
                subX = 7 - subX;
                if (subX == subY) {
                    switch (wallFlags & 0xa0) {
                    case 32:
                        subX = 100;
                        break;
                    case 0:
                    case 128:
                        subY = 100;
                        break;
                    case 160:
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
            case 71:
                subX = 7 - subX;
                if (subX == subY) {
                    switch (wallFlags & 0xa0) {
                    case 128:
                        subY = 100;
                        break;
                    case 0:
                    case 32:
                        subX = 100;
                        break;
                    case 160:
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
            case 73:
                subX = 7 - subX;
                subY = 7 - subY;
                if (subX == subY) {
                    switch (wallFlags & 0x28) {
                    case 8:
                        subY = 100;
                        break;
                    case 0:
                    case 32:
                        subX = 100;
                        break;
                    case 40:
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
            case 74:
                subX = 7 - subX;
                subY = 7 - subY;
                if (subX == subY) {
                    switch (wallFlags & 0x28) {
                    case 32:
                        subX = 100;
                        break;
                    case 0:
                    case 8:
                        subY = 100;
                        break;
                    case 40:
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
            case 75:
                subX = 7 - subX;
                subY = 7 - subY;
                if (subX == subY) {
                    switch (wallFlags & 0x28) {
                    case 32:
                        subX = 100;
                        break;
                    case 0:
                    case 8:
                        subY = 100;
                        break;
                    case 40:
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
            DAT_DirectionAlgorithmState.calculateProjectileOrientation(microX, microY, targetX, targetY);
            this->entityArray[param_1].orientation = DAT_DirectionAlgorithmState.orientation;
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
            this->entityArray[param_1].microStepX = microX <= targetX ? 1 : -1;
            this->entityArray[param_1].pathTargetY = (short)targetY;
            this->entityArray[param_1].microStepY = microY <= targetY ? 1 : -1;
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
            word const rotation = this->entityArray[param_1].currentAngle;
            this->entityArray[param_1].startingAngle = rotation;
            if ((short)rotation < -80) {
                this->entityArray[param_1].startingAngle = -80;
            }
            int const angle = this->entityArray[param_1].startingAngle;
            this->entityArray[param_1].flightTime = 0;
            double const radians = angle * 3.1415926535 / 180.0;
            short const velocity = (short)(this->entityArray[param_1].launchVelocity / 8);
            this->entityArray[param_1].launchVelocity = velocity;
            this->entityArray[param_1].startingHeight = this->entityArray[param_1].height;
            this->entityArray[param_1].travelledDistance = 0;
            this->entityArray[param_1].vCos = (float)(this->entityArray[param_1].launchVelocity * cos(radians));
            this->entityArray[param_1].vSin = (float)(this->entityArray[param_1].launchVelocity * sin(radians));
            this->entityArray[param_1].rotationFrameIndex = (short)this->angleToRotationFrameIndex(angle);
            this->entityArray[param_1].gmLookupValue = 0;
            DAT_SFXState.playSFXAtLocation(
                this->entityArray[param_1].xPosition, this->entityArray[param_1].yPosition, DE::SHCDE::FX_ARROW_BOUNCE);
        }

    }
}
}
