#include "../SkirmishConnectionOptions.func.hpp"

#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"

#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {
        namespace SkirmishConnectionOptions {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004ABFC0
            // FUNCTION: STRONGHOLDCRUSADER 0x004ABE50
            void MenuModalRenderFunction_SkirmishConnectionOptions(int x, int y, int width, int height)
            {
                // "Connection options"
                DAT_PencilRenderCore.drawHeaderTextBanner(
                    OpenSHC::DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 93, x, y, width, height);
            }

        }
    }
}
}
