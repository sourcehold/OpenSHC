#include "../EnterTitleOnGameStart.func.hpp"

#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"

#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {
        namespace EnterTitleOnGameStart {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00491D50
            // FUNCTION: STRONGHOLDCRUSADER 0x00491BF0
            void MenuModalRenderFunction_EnterTitleOnGameStart(int x, int y, int width, int height)
            {
                // "Enter Your Title"
                DAT_PencilRenderCore.drawHeaderTextBanner(OpenSHC::DE::SHCDE::TEXT_MAINOPTIONS, 6, x, y, width, height);
            }

        }
    }
}
}
