#include "../EntityState.func.hpp"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00401AE0
        // FUNCTION: STRONGHOLDCRUSADER 0x00401AE0
        void EntityState::reassignEntitiesOwner(int fromPlayerID, undefined4 toPlayerID)
        {
            for (int entityID = 1; entityID < OPENSHC_MAX_ENTITIES; ++entityID) {
                if (this->entityArray[entityID].logicalState == 2
                    && this->entityArray[entityID].owner == fromPlayerID) {
                    this->entityArray[entityID].owner = toPlayerID;
                }
            }
        }

    }
}
}
