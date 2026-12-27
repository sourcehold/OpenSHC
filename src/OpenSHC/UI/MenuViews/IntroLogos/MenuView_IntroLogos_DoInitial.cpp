#include "../IntroLogos.func.hpp"

#include "OpenSHC/UI/Menu.hpp"

#include "OpenSHC/Globals/DAT_IntroTimestamp.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {
        namespace IntroLogos {

            using OpenSHC::UI::Menu;

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00424780
            // FUNCTION: STRONGHOLDCRUSADER 0x00424770
            void MenuView_IntroLogos_DoInitial()
            {
                int const y = DAT_WindowAndDirectDraw.mainMenuBorderHeight;
                int const x = DAT_WindowAndDirectDraw.mainMenuBorderWidth;
                Menu* const menu = DAT_MenuHandlerState.currentMenu;
                menu->xPosition = x;
                menu->yPosition = y;
                DAT_MenuHandlerState.x = x;
                DAT_MenuHandlerState.y = y;
                DAT_IntroTimestamp = timeGetTime();
            }

        }
    }
}
}
