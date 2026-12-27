#include "../AiLordSelect.func.hpp"

#include "OpenSHC/Globals/DAT_LobbyAddAICurrentlyHoveredAI.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AE930
        // FUNCTION: STRONGHOLDCRUSADER 0x004AE7C0
        void AiLordSelect::ClearLobbyHoveredAI() { DAT_LobbyAddAICurrentlyHoveredAI = 0; }

    }
}
}
