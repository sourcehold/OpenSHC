#include "../SoundOptions.func.hpp"

#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"

#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {
        namespace SoundOptions {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004927C0
            // FUNCTION: STRONGHOLDCRUSADER 0x00492660
            void MenuModalRenderFunction_SoundOptions(int x, int y, int width, int height)
            {
                // "Sound Options"
                DAT_PencilRenderCore.drawHeaderTextBanner(
                    OpenSHC::DE::SHCDE::TEXT_GAME_OPTIONS, 5, x, y, width, height);
            }

        }
    }
}
}
