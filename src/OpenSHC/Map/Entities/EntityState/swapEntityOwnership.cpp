#include "../EntityState.func.hpp"

#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00401B20
        // FUNCTION: STRONGHOLDCRUSADER 0x00401B20
        void EntityState::swapEntityOwnership(int playerA, int playerB)
        {
            for (int entityID = 1; entityID < countof(this->entityArray); ++entityID) {
                if (this->entityArray[entityID].logicalState == OpenSHC::Map::Entities::Enums::ELS_ACTIVE) {
                    if (this->entityArray[entityID].owner == playerA) {
                        this->entityArray[entityID].owner = playerB;
                    } else if (this->entityArray[entityID].owner == playerB) {
                        this->entityArray[entityID].owner = playerA;
                    }
                }
            }
        }

    }
}
}
