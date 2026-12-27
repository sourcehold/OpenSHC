#include "../DisplayElements.func.hpp"

#include "OpenSHC/Audio/MissingResourceState.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"

#include "OpenSHC/Globals/DAT_MissingResourceState.hpp"

namespace OpenSHC {
namespace UI {
    namespace DisplayElements {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AF9B0
        // FUNCTION: STRONGHOLDCRUSADER 0x004AF840
        void RenderResourceMissing2DisplayElement(int posX, int posY, DWORD elementState)
        {
            DAT_MissingResourceState.renderResourceMissingText(posX, posY, elementState, 2);
        }

    }
}
}
