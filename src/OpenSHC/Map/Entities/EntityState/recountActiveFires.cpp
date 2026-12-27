#include "../EntityState.func.hpp"

#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"

#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00401620
        // FUNCTION: STRONGHOLDCRUSADER 0x00401620
        void EntityState::recountActiveFires()
        {
            DAT_EntityState.fireCount = 0;
            for (int entityID = 1; entityID < this->maxEntityCount; entityID++) {
                if (this->entityArray[entityID].logicalState != OpenSHC::Map::Entities::Enums::ELS_UNUSED
                    && this->entityArray[entityID].logicalState == OpenSHC::Map::Entities::Enums::ELS_ACTIVE
                    && this->entityArray[entityID].entityType == OpenSHC::Map::Entities::ET_FIRE) {
                    DAT_TileMapState.OccupancyLayer[this->entityArray[entityID].tile] |= 1
                        << (this->entityArray[entityID].owner - 1);
                    DAT_EntityState.fireCount++;
                }
            }
        }

    }
}
}
