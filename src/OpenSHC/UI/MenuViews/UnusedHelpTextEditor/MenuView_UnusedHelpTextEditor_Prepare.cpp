#include "../UnusedHelpTextEditor.func.hpp"

#include "OpenSHC/Text/TextEditorState.func.hpp"
#include "OpenSHC/UI/Menu.hpp"

#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_TextEditorState.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {
        namespace UnusedHelpTextEditor {

            using OpenSHC::UI::Menu;

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00440610
            // FUNCTION: STRONGHOLDCRUSADER 0x004403D0
            void MenuView_UnusedHelpTextEditor_Prepare()
            {
                int const y = DAT_WindowAndDirectDraw.mainMenuBorderHeight;
                int const x = DAT_WindowAndDirectDraw.mainMenuBorderWidth;
                Menu* const menu = DAT_MenuHandlerState.currentMenu;
                menu->xPosition = x;
                menu->yPosition = y;
                DAT_MenuHandlerState.y = y;
                DAT_MenuHandlerState.x = x;
                DAT_TextEditorState.bltTextToScreenIfNeedBe();
            }

        }
    }
}
}
