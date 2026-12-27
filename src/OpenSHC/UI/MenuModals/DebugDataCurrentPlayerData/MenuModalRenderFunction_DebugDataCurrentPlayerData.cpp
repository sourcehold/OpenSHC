#include "../DebugDataCurrentPlayerData.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {
        namespace DebugDataCurrentPlayerData {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AABB0
            // FUNCTION: STRONGHOLDCRUSADER 0x004AAA40
            void MenuModalRenderFunction_DebugDataCurrentPlayerData(int x, int y, int width, int height)
            {
                DAT_GameState.renderDebugDataCurrentPlayerData(x, y, width, height);
            }

        }
    }
}
}
