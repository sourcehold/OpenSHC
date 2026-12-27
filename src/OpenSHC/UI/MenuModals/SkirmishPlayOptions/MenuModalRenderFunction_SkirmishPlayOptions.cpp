#include "../SkirmishPlayOptions.func.hpp"

#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"

#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {
        namespace SkirmishPlayOptions {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004ABFF0
            // FUNCTION: STRONGHOLDCRUSADER 0x004ABE80
            void MenuModalRenderFunction_SkirmishPlayOptions(int x, int y, int width, int height)
            {
                // "Play Options"
                DAT_PencilRenderCore.drawHeaderTextBanner(
                    OpenSHC::DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 103, x, y, width, height);
            }

        }
    }
}
}
