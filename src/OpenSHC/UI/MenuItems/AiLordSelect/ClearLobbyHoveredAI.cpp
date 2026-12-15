#include "../AiLordSelect.func.hpp"

#include "OpenSHC/Globals/DAT_LobbyAddAICurrentlyHoveredAI.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADER 0x004AE7C0
        void AiLordSelect::ClearLobbyHoveredAI() { DAT_LobbyAddAICurrentlyHoveredAI::instance = 0; }

    }
}
}
