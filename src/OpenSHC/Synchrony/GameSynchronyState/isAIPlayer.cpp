#include "../GameSynchronyState.func.hpp"

#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

namespace OpenSHC {
namespace Synchrony {

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004010B0
    // FUNCTION: STRONGHOLDCRUSADER 0x004010B0
    HEADER_INLINE BOOLEnum GameSynchronyState::isAIPlayer(int playerID)
    {
        if (this->currentPlayerFullIDArray[playerID] != -1) {
            return FALSE;
        }
        // An explicit TRUE: `return this->currentAIArray[playerID] != 0;` compiles to the same function, but where
        // it is inlined into a condition the result is materialized with setne and tested again.
        if (this->currentAIArray[playerID] != 0) {
            return TRUE;
        }
        return FALSE;
    }

}
}
