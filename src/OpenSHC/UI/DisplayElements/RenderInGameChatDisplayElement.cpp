#include "../DisplayElements.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace UI {
    namespace DisplayElements {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AF970
        // FUNCTION: STRONGHOLDCRUSADER 0x004AF800
        void RenderInGameChatDisplayElement(int posX, int posY, DWORD elementState)
        {
            DAT_GameSynchronyState.renderInGameChat(posX, posY, elementState);
        }

    }
}
}
