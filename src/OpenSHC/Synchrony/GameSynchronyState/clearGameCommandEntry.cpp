#include "../GameSynchronyState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00480280
    // FUNCTION: STRONGHOLDCRUSADER 0x004800B0
    void GameSynchronyState::clearGameCommandEntry(int gameCommandID)
    {
        if (gameCommandID < 200) {
            DAT_LowLevelMemory.fillMemory_ByteValue(
                sizeof(this->DAT_GameCommandArray[gameCommandID]), 0, &this->DAT_GameCommandArray[gameCommandID]);
        }
    }

}
}
