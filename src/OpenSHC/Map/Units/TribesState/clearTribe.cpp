#include "../TribesState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00522F40
        // FUNCTION: STRONGHOLDCRUSADER 0x00522BC0
        void TribesState::clearTribe(int tribeID)
        {
            DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->tribes[tribeID]), 0, &this->tribes[tribeID]);
        }

    }
}
}
