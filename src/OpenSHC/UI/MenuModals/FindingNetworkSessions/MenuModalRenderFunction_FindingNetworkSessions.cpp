#include "../FindingNetworkSessions.func.hpp"

#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"

#include "OpenSHC/Globals/COL_VERY_SOFT_YELLOW.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_ProtocolDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/UI_NetworkSessionsShadeLogic.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047D360
        // FUNCTION: STRONGHOLDCRUSADER 0x0047D190
        void FindingNetworkSessions::MenuModalRenderFunction_FindingNetworkSessions(int x, int y, int width, int height)
        {
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            // "Finding Sessions"
            DAT_PencilRenderCore.drawHeaderTextBanner(
                OpenSHC::DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, 11, x, y, width, height);
            // the session list: box, outline, scroll column and squares, all from the four edges in a block. In 21 of
            // the other 23 orders, or with top, bottom, right, right + 1 and left - 1 as locals, the listing differs
            {
                int const left = x + 40;
                int const top = y + 85;
                int const right = x + 460;
                int const bottom = y + 285;
                DAT_PencilRenderCore.dimBox(left, top, right - 20, bottom);
                DAT_PencilRenderCore.drawLine(left - 1, top - 1, right + 1, top - 1, COL_VERY_SOFT_YELLOW.shortValue);
                DAT_PencilRenderCore.drawLine(
                    left - 1, bottom + 1, right + 1, bottom + 1, COL_VERY_SOFT_YELLOW.shortValue);
                DAT_PencilRenderCore.drawLine(
                    right - 20, top + 20, right + 1, top + 20, COL_VERY_SOFT_YELLOW.shortValue);
                DAT_PencilRenderCore.drawLine(left - 1, top, left - 1, bottom, COL_VERY_SOFT_YELLOW.shortValue);
                DAT_PencilRenderCore.drawLine(right + 1, top, right + 1, bottom, COL_VERY_SOFT_YELLOW.shortValue);
                DAT_PencilRenderCore.drawLine(right - 20, top, right - 20, bottom, COL_VERY_SOFT_YELLOW.shortValue);
                DAT_PencilRenderCore.drawLine(
                    right - 19, bottom - 20, right, bottom - 20, COL_VERY_SOFT_YELLOW.shortValue);
            }
            // The searching animation, a frame every second call
            int const shadeTick = UI_NetworkSessionsShadeLogic + 1;
            UI_NetworkSessionsShadeLogic = shadeTick;
            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2,
                DAT_ProtocolDefinedData.searchingAnimationFrames[shadeTick / 2 % 32] + 398, width / 2 - 14 + x,
                y + 312);
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            if (DAT_GameSynchronyState.scrollBarIndex == -1 && DAT_GameSynchronyState.DPLAY_SessionsCount != 0) {
                DAT_GameSynchronyState.scrollBarIndex = 0;
            }
        }

    }
}
}
