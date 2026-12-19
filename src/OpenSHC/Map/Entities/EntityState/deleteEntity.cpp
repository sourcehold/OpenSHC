#include "../EntityState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        // FUNCTION: STRONGHOLDCRUSADER 0x004039F0
        void EntityState::deleteEntity(uint entityID)
        {
            this->doSomethingWithOtherEntitiesOnTile(entityID);
            DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(Entity), 0, &this->entityArray[entityID]);
        }

    }
}
}
