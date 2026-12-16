#include "../General.func.hpp"

#include "OpenSHC/UI/Menu.hpp"

#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {
        namespace General {

            using OpenSHC::UI::Menu;

            // FUNCTION: STRONGHOLDCRUSADER 0x004B8050
            void MenuView_General_DoInitial_OnlySetMenuXY()
            {
                int const y = DAT_WindowAndDirectDraw.mainMenuBorderHeight;
                int const x = DAT_WindowAndDirectDraw.mainMenuBorderWidth;
                Menu* const menu = DAT_MenuHandlerState.currentMenu;
                menu->xPosition = x;
                menu->yPosition = y;
                DAT_MenuHandlerState.x = x;
                DAT_MenuHandlerState.y = y;
            }

        }
    }
}
}
