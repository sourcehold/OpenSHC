#include "../PencilRenderCore.func.hpp"

#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"

#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        using OpenSHC::Rendering::Enums::RenderTarget;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00468E80
        // FUNCTION: STRONGHOLDCRUSADER 0x00468C50
        void PencilRenderCore::setupPencilSurface()
        {
            ushort* surface = DAT_WindowAndDirectDraw.surfacePointer_mapGame;
            if (this->surfaceTarget == OpenSHC::Rendering::Enums::RT_SCREEN_MENU) {
                surface = DAT_WindowAndDirectDraw.surfacePointer_screenMenu;
            }
            this->surfacePtr = surface;
            if (this->surfaceTarget != OpenSHC::Rendering::Enums::RT_SCREEN_MENU) {
                this->horizontalByteSize = 8112;
                return;
            }
            this->horizontalByteSize = DAT_WindowAndDirectDraw.byteSizeOfOneHorizontalLine;
        }

    }
}
}
