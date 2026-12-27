#include "../AIVState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004EF420
    // FUNCTION: STRONGHOLDCRUSADER 0x004EF090
    void AIVState::wipeAIVsAndHeatMaps()
    {
        this->aivCount = 0;
        for (int aivID = 0; aivID < 9; ++aivID) {
            DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->aivs[aivID]), 0, &this->aivs[aivID]);
        }
        this->clearTheHeatmaps();
    }

}
}
