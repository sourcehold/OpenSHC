#include "../OnlineQuitGame.func.hpp"

#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"

#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {
        namespace OnlineQuitGame {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00493910
            // FUNCTION: STRONGHOLDCRUSADER 0x004937B0
            void MenuModalRenderFunction_OnlineQuitGame(int x, int y, int width, int height)
            {
                // "Quit Mission"
                DAT_PencilRenderCore.drawHeaderTextBanner(
                    OpenSHC::DE::SHCDE::TEXT_GAME_OPTIONS, 7, x, y, width, height);
            }

        }
    }
}
}
