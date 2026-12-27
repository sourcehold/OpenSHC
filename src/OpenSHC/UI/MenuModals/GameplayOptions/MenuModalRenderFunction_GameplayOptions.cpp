#include "../GameplayOptions.func.hpp"

#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"

#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {
        namespace GameplayOptions {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00491FE0
            // FUNCTION: STRONGHOLDCRUSADER 0x00491E80
            void MenuModalRenderFunction_GameplayOptions(int x, int y, int width, int height)
            {
                // "Game Play Options"
                DAT_PencilRenderCore.drawHeaderTextBanner(
                    OpenSHC::DE::SHCDE::TEXT_GAME_OPTIONS, 25, x, y, width, height);
            }

        }
    }
}
}
