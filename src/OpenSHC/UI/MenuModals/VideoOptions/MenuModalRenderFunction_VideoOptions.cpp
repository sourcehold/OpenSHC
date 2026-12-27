#include "../VideoOptions.func.hpp"

#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"

#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00492280
        // FUNCTION: STRONGHOLDCRUSADER 0x00492120
        void VideoOptions::MenuModalRenderFunction_VideoOptions(int x, int y, int width, int height)
        {
            // "Video Options"
            DAT_PencilRenderCore.drawHeaderTextBanner(OpenSHC::DE::SHCDE::TEXT_GAME_OPTIONS, 4, x, y, width, height);
            DAT_PencilRenderCore.drawBlendedBlackBox(x + 102, y + 213, x + 178, y + 252, 16);
        }

    }
}
}
