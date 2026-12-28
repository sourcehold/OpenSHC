#include "../EntityState.func.hpp"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00401B60
        // FUNCTION: STRONGHOLDCRUSADER 0x00401B60
        void EntityState::destroyEntitiesOfPlayer(int playerID)
        {
            for (int entityID = 1; entityID < OPENSHC_MAX_ENTITIES; ++entityID) {
                if (this->entityArray[entityID].logicalState == 2 && this->entityArray[entityID].owner == playerID) {
                    this->entityArray[entityID].logicalState = 3;
                }
            }
        }

    }
}
}
