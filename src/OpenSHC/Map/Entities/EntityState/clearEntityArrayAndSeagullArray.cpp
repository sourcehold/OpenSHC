#include "../EntityState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Entities/Enums/EntityConstants.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004010E0
        // FUNCTION: STRONGHOLDCRUSADER 0x004010E0
        void EntityState::clearEntityArrayAndSeagullArray()
        {
            this->totalEntityCount = 0;
            for (int entityID = 0; entityID < countof(this->entityArray); ++entityID) {
                DAT_LowLevelMemory.fillMemory_ByteValue(
                    sizeof(this->entityArray[entityID]), 0, &this->entityArray[entityID]);
            }
            for (int seagullID = 0; seagullID < countof(this->seagullArray); ++seagullID) {
                DAT_LowLevelMemory.fillMemory_ByteValue(
                    sizeof(this->seagullArray[seagullID]), 0, &this->seagullArray[seagullID]);
            }
            this->maxEntityCount = OPENSHC_MAX_ENTITIES;
            this->everyTenTicks = OpenSHC::Map::Entities::Enums::EC_POPUP_RESERVED;
        }

    }
}
}
