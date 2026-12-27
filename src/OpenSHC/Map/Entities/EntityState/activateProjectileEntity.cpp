#include "../EntityState.func.hpp"

#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/Entities/EntityTypeShort.hpp"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        using OpenSHC::Map::Entities::EntityType;
        using OpenSHC::Map::Entities::EntityTypeShort;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004039C0
        // FUNCTION: STRONGHOLDCRUSADER 0x004039B0
        int EntityState::activateProjectileEntity(int entityID)
        {
            this->entityArray[entityID].logicalState = 2;
            this->entityArray[entityID].field_0xa8 = 1;
            this->setProjectileTypeParameters(entityID, (EntityType)this->entityArray[entityID].entityType2);
            return entityID;
        }

    }
}
}
