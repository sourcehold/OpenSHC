#include "../EntityState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

#include "math.h"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00406660
        // FUNCTION: STRONGHOLDCRUSADER 0x00406650
        int EntityState::createSeagull(int x, int y)
        {
            int seagullID = 1;
            for (; seagullID < countof(this->seagullArray); ++seagullID) {
                if (this->seagullArray[seagullID].slotState == 0) {
                    break;
                }
                if (this->seagullArray[seagullID].entityUID
                    != this->entityArray[this->seagullArray[seagullID].entityID].uid) {
                    DAT_LowLevelMemory.fillMemory_ByteValue(
                        sizeof(this->seagullArray[seagullID]), 0, &this->seagullArray[seagullID]);
                }
                if (seagullID >= countof(this->seagullArray) - 1) {
                    return 0;
                }
            }
            this->seagullArray[seagullID].slotState = 2;
            this->seagullArray[seagullID].field_0xa = 0;
            this->seagullArray[seagullID].diveCountdown = 0;
            this->seagullArray[seagullID].x = x;
            this->seagullArray[seagullID].x_2 = x;
            this->seagullArray[seagullID].y = y;
            this->seagullArray[seagullID].y_2 = y;
            this->seagullArray[seagullID].angle = SEC_RNG.currentNumber2 % 360;
            this->seagullArray[seagullID].angle_2 = (char)(SEC_RNG.currentNumber2 >> 8) % 360;
            SEC_RNG.nextRandomNumber2();
            this->seagullArray[seagullID].circleRadius = SEC_RNG.currentNumber2 % 16 + 24;
            this->seagullArray[seagullID].orbitRadius = (char)(SEC_RNG.currentNumber2 >> 8) % 40 + 60;
            SEC_RNG.nextRandomNumber2();
            if (SEC_RNG.currentNumber2 & 1) {
                this->seagullArray[seagullID].circleDirection = 1;
            } else {
                this->seagullArray[seagullID].circleDirection = -1;
            }
            if (SEC_RNG.currentNumber2 & 2) {
                this->seagullArray[seagullID].angleStep = 1;
            } else {
                this->seagullArray[seagullID].angleStep = -1;
            }
            double const angle = (this->seagullArray[seagullID].angle - 180) * 3.1415926535 / 180.0;
            this->seagullArray[seagullID].angle += this->seagullArray[seagullID].circleDirection * 20;
            // fixme: the original adds 360 when the angle is too big and subtracts it when it is negative
            if (this->seagullArray[seagullID].angle >= 360) {
                this->seagullArray[seagullID].angle += 360;
            }
            if (this->seagullArray[seagullID].angle < 0) {
                this->seagullArray[seagullID].angle -= 360;
            }
            this->seagullArray[seagullID].radiusCyclePhase = -20;
            int const offsetX = (int)(sin(angle) * this->seagullArray[seagullID].circleRadius);
            int const offsetY = (int)(cos(angle) * this->seagullArray[seagullID].circleRadius);
            this->seagullArray[seagullID].newDestinationCountdown = 400;
            this->seagullArray[seagullID].x_3 = x;
            this->seagullArray[seagullID].y_3 = y;
            this->initializeSeagullMovementVector(seagullID, this->seagullArray[seagullID].x,
                this->seagullArray[seagullID].y, this->seagullArray[seagullID].x_3, this->seagullArray[seagullID].y_3);
            this->seagullArray[seagullID].pathStepDelay = 5;
            this->seagullArray[seagullID].entityID
                = this->spawnProjectileEntity(seagullID, 0, 0, x, y, 250, x + offsetX, y + offsetY, 250, ET_SEAGULL, 0);
            this->seagullArray[seagullID].entityUID = this->entityArray[this->seagullArray[seagullID].entityID].uid;
            this->seagullArray[seagullID].randomNumber = SEC_RNG.currentNumber2;
            SEC_RNG.nextRandomNumber2();
            return seagullID;
        }

    }
}
}
