#include "../ReceiveMapFrom.func.hpp"

#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"

#include "OpenSHC/Globals/COL_BLACK.hpp"
#include "OpenSHC/Globals/COL_DARK_LIME.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AC630
        // FUNCTION: STRONGHOLDCRUSADER 0x004AC4C0
        void ReceiveMapFrom::MenuModalRenderFunction_ReceiveMapFrom(int x, int y, int width, int height)
        {
            // "Receiving Map"
            DAT_PencilRenderCore.drawHeaderTextBanner(
                OpenSHC::DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 107, x, y, width, height);
            y += 10;
            int const left = x + width / 4;
            DAT_PencilRenderCore.drawBorderBox(left - 1, y + 80, width * 3 / 4 + 1 + x, y + 99, COL_BLACK.shortValue);
            DAT_PencilRenderCore.drawColorBox(left, y + 81,
                ((width / 2) * DAT_GameSynchronyState.mapSendingByteBufferAddress[0])
                        / DAT_GameSynchronyState.mapSendingFileSize
                    + width / 4 + x,
                y + 98, COL_DARK_LIME.shortValue);
        }

    }
}
}
