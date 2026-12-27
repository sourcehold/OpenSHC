#include "../TribesState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentTribeID.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00521530
        // FUNCTION: STRONGHOLDCRUSADER 0x005211B0
        void TribesState::clearAllTribes()
        {
            this->clans = 0;
            this->highestActiveTribeID = 1;
            this->field_0x24 = 0;
            for (OpenSHC::DAT_CurrentTribeID = 1; OpenSHC::DAT_CurrentTribeID < countof(this->tribes);
                ++OpenSHC::DAT_CurrentTribeID) {
                DAT_LowLevelMemory.fillMemory_ByteValue(
                    sizeof(Tribe), '\0', &this->tribes[OpenSHC::DAT_CurrentTribeID]);
            }
        }

    }
}
}
