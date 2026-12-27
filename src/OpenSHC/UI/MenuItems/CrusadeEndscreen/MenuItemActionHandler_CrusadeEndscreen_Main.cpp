#include "../CrusadeEndscreen.func.hpp"

#include "OpenSHC/UI/MenuItems/SelectCrusade.func.hpp"
#include "OpenSHC/Game/TrailType.hpp"
#include "OpenSHC/Game/TrailTypeInt.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        using Game::TrailTypeInt;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D95C0
        // FUNCTION: STRONGHOLDCRUSADER 0x004D9230
        void CrusadeEndscreen::MenuItemActionHandler_CrusadeEndscreen_Main(int button)
        {
            if (button != 10) {
                return;
            }

            TrailTypeInt const trailType = DAT_GameCore.currentTrailType;
            if (trailType == Game::TT_EXTREME) {
                UI::MenuItems::SelectCrusade::MenuItemActionHandler_SelectCrusade_Main(4);
                return;
            }
            if (trailType == Game::TT_WARCHEST) {
                UI::MenuItems::SelectCrusade::MenuItemActionHandler_SelectCrusade_Main(3);
                return;
            }
            UI::MenuItems::SelectCrusade::MenuItemActionHandler_SelectCrusade_Main(1);
        }

    }
}
}
