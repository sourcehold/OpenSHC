#include "../ChooseNetworkServiceProvider.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"

#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x0047D600
        // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x0047D600
        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047CD00
        // FUNCTION: STRONGHOLDCRUSADER 0x0047CB30
        void ChooseNetworkServiceProvider::MenuItemRenderFunction_ChooseNetworkServiceProvider_ProviderTableRows(
            int row)
        {
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            DAT_PencilRenderCore.drawTableCellBackground(row == DAT_GameSynchronyState.selectedProviderIndex, row, 0);
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            // rows past the last provider only get their background
            if (DAT_GameSynchronyState.scrollBarItemOffset + row >= DAT_GameSynchronyState.scrollBarItemCount) {
                return;
            }
            // set in both branches: a preset colour overridden in one costs two instructions
            uint color;
            if (row == DAT_GameSynchronyState.selectedProviderIndex || DAT_ButtonCurrentlyInteracting) {
                color = OpenSHC::Rendering::Colors::COL_CCFAFF;
            } else {
                color = OpenSHC::Rendering::Colors::COL_C2F0EB;
            }
#ifdef OPENSHC_CJK
            // the CJK versions write the row one pixel higher, and keep the button's y so
            DAT_ButtonY -= 1;
#endif
#ifdef UNICODE
            // the provider's name is wide already
            DAT_TextManagerObject.isSingleLineMode = 1;
            DAT_TextManagerObject.renderMultilineText(
                (WCHAR*)DAT_GameSynchronyState.providerNames[DAT_GameSynchronyState.scrollBarItemOffset + row],
                DAT_ButtonX + 8,
                DAT_ButtonY + 4, 384, color, 18, 0);
#else
            char providerName[1000];
            DAT_WideCharMultiByteState.wideCharToMultiByteComplete(
                providerName, DAT_GameSynchronyState.providerNames[DAT_GameSynchronyState.scrollBarItemOffset + row]);
            DAT_TextManagerObject.isSingleLineMode = 1;
            DAT_TextManagerObject.renderMultilineText(
                providerName, DAT_ButtonX + 8, DAT_ButtonY + 4, 384, color, 18, 0);
#endif
        }

    }
}
}
