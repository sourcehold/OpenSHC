#include "../SendMapTo.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"

#include "OpenSHC/Globals/COL_BLACK.hpp"
#include "OpenSHC/Globals/COL_DARK_LIME.hpp"
#include "OpenSHC/Globals/DAT_BlendingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_RenderingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AC480
        // FUNCTION: STRONGHOLDCRUSADER 0x004AC310
        void SendMapTo::MenuModalRenderFunction_SendMapTo(int x, int y, int width, int height)
        {
            // "Send Map To"
            DAT_PencilRenderCore.drawHeaderTextBanner(
                OpenSHC::DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 106, x, y, width, height);
            int rowOffsetY = 0;
            for (int playerID = 1; playerID < countof(DAT_GameSynchronyState.mapTransferStatePerPlayer); ++playerID) {
                if (DAT_GameSynchronyState.mapTransferStatePerPlayer[playerID] != 1) {
                    continue;
                }
                DAT_TextManagerObject.renderTextToScreen(DAT_GameSynchronyState.DAT_PlayerNames[playerID], x + 20,
                    rowOffsetY + 80 + y, OpenSHC::Text::TTA_LEFT,
                    DAT_RenderingDefinedData.ColorArray[DAT_BlendingDefinedData.PlayerSlotUnitColor[playerID]], 17,
                    FALSE, 0);
                if (DAT_GameSynchronyState.DAT_MapFileReceivingState != 0) {
                    int barX = width / 2 + x;
                    DAT_PencilRenderCore.drawBorderBox(
                        barX - 1, rowOffsetY + 82 + y, width - 19 + x, rowOffsetY + 99 + y, COL_BLACK.shortValue);
                    DAT_PencilRenderCore.drawColorBox(barX, rowOffsetY + 83 + y,
                        ((width / 2 - 20) * DAT_GameSynchronyState.mapSendingByteBufferAddress[playerID])
                                / DAT_GameSynchronyState.mapSendingFileSize
                            + width / 2 + x,
                        rowOffsetY + 98 + y, COL_DARK_LIME.shortValue);
                }
                rowOffsetY += 30;
            }
        }

    }
}
}
