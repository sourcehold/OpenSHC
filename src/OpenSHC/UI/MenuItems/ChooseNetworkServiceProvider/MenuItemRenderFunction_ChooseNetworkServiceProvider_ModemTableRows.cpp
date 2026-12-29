#include "../ChooseNetworkServiceProvider.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"

#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x0047DBA0
        // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x0047DBA0
        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047D2D0
        // FUNCTION: STRONGHOLDCRUSADER 0x0047D100
        void ChooseNetworkServiceProvider::MenuItemRenderFunction_ChooseNetworkServiceProvider_ModemTableRows(int row)
        {
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            DAT_PencilRenderCore.drawTableCellBackground(row == DAT_GameSynchronyState.modemScrollbarIndex, row, 0);
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            if (DAT_GameSynchronyState.modemScrollBarOffset + row >= DAT_GameSynchronyState.modemScrollbarCount) {
                return;
            }
            // set in both branches: a preset colour overridden in one costs two instructions
            uint color;
            if (row == DAT_GameSynchronyState.modemScrollbarIndex || DAT_ButtonCurrentlyInteracting) {
                color = OpenSHC::Rendering::Colors::COL_CCFAFF;
            } else {
                color = OpenSHC::Rendering::Colors::COL_C2F0EB;
            }
#ifdef OPENSHC_CJK
            // the CJK versions write the row one pixel higher, and keep the button's y so
            DAT_ButtonY -= 1;
#endif
            DAT_TextManagerObject.renderTextToScreen(
                DAT_GameSynchronyState.stringPointerArray[DAT_GameSynchronyState.modemScrollBarOffset + row],
                DAT_ButtonX + 8, DAT_ButtonY + 4, OpenSHC::Text::TTA_LEFT, color, 18, FALSE, 0);
        }

    }
}
}
