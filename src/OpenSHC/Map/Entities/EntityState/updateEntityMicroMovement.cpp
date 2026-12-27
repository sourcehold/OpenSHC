#include "../EntityState.func.hpp"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00402AF0
        // FUNCTION: STRONGHOLDCRUSADER 0x00402AE0
        void EntityState::updateEntityMicroMovement(int entityID)
        {
            if (this->entityArray[entityID].entityType == 29 && this->entityArray[entityID].targetZ == 0
                && this->entityArray[entityID].microX == this->entityArray[entityID].targetX
                && this->entityArray[entityID].microY == this->entityArray[entityID].targetY) {
                return;
            }
            switch (this->entityArray[entityID].pathAxisCase) {
            case 0:
                return;
            case 2:
                this->entityArray[entityID].microX += this->entityArray[entityID].microStepX;
                break;
            case 1:
                this->entityArray[entityID].microY += this->entityArray[entityID].microStepY;
                break;
            case 4:
                if (this->entityArray[entityID].pathError > 0) {
                    this->entityArray[entityID].microX += this->entityArray[entityID].microStepX;
                    this->entityArray[entityID].microY += this->entityArray[entityID].microStepY;
                    this->entityArray[entityID].pathError += this->entityArray[entityID].pathErrorStepDiagonal;
                } else {
                    this->entityArray[entityID].microX += this->entityArray[entityID].microStepX;
                    this->entityArray[entityID].pathError += this->entityArray[entityID].pathErrorStepStraight;
                }
                break;
            case 3:
                if (this->entityArray[entityID].pathError > 0) {
                    this->entityArray[entityID].microX += this->entityArray[entityID].microStepX;
                    this->entityArray[entityID].microY += this->entityArray[entityID].microStepY;
                    this->entityArray[entityID].pathError += this->entityArray[entityID].pathErrorStepDiagonal;
                } else {
                    this->entityArray[entityID].microY += this->entityArray[entityID].microStepY;
                    this->entityArray[entityID].pathError += this->entityArray[entityID].pathErrorStepStraight;
                }
                break;
            }
        }

    }
}
}
