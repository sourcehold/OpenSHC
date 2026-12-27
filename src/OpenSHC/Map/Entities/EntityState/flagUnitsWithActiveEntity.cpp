#include "../EntityState.func.hpp"

#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"

#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00401690
        // FUNCTION: STRONGHOLDCRUSADER 0x00401690
        void EntityState::flagUnitsWithActiveEntity()
        {
            for (int entityID = 1; entityID < this->maxEntityCount; entityID++) {
                if (this->entityArray[entityID].logicalState == OpenSHC::Map::Entities::Enums::ELS_ACTIVE
                    && this->entityArray[entityID].unitID > 0) {
                    DAT_UnitsState.units[this->entityArray[entityID].unitID].isShotTarget = 1;
                }
            }
        }

    }
}
}
