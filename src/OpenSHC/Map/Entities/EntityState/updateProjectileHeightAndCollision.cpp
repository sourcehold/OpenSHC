#include "../EntityState.func.hpp"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        // FUNCTION: STRONGHOLDCRUSADER 0x004081E0
        void EntityState::updateProjectileHeightAndCollision(
            int entityID, int heightOffset, int angle, BOOLEnum skipCollision)
        {
            this->entityArray[entityID].height = this->entityArray[entityID].startingHeight + heightOffset;
            if (this->entityArray[entityID].height <= 2 && !skipCollision) {
                this->doSomethingWithOtherEntitiesOnTile(entityID);
                this->processEntityHitBuildingOrUnit(entityID);
            }
            short const currentHeight = this->entityArray[entityID].height;
            if (currentHeight > 10000) {
                this->markEntityDestroyed(entityID);
                return;
            }
            this->entityArray[entityID].rotationFrameIndex = this->angleToRotationFrameIndex(angle);
            this->entityArray[entityID].height_2 = currentHeight;
        }

    }
}
}
