#include "../AlphaAndButtonSurface.func.hpp"

#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        using OpenSHC::Rendering::Enums::RenderTarget;
        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004246F0
        // FUNCTION: STRONGHOLDCRUSADER 0x004246E0
        void AlphaAndButtonSurface::renderNonInteractingButtonBackground(int blendStrength)
        {
            DAT_ButtonCurrentlyInteracting = FALSE;
            this->renderBasicButton(blendStrength, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
        }

    }
}
}
