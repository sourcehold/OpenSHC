#include "../DisplayAiLordMessage.func.hpp"

#include "OpenSHC/Rendering/Bink/AIMessageQueue.func.hpp"

#include "OpenSHC/Globals/DAT_VideoBikQueue.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {
        namespace DisplayAiLordMessage {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AB5B0
            // FUNCTION: STRONGHOLDCRUSADER 0x004AB440
            void MenuModalRenderFunction_DisplayAiLordMessage(int x, int y, int width, int height)
            {
                DAT_VideoBikQueue.playAiLordMessage(x, y);
            }

        }
    }
}
}
