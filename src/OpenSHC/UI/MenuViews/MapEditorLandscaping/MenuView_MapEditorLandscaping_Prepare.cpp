#include "../MapEditorLandscaping.func.hpp"

#include "OpenSHC/UI/DisplayElements.func.hpp"
#include "OpenSHC/UI/Enums/DisplayElementID.hpp"

#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {
        namespace MapEditorLandscaping {

            using OpenSHC::UI::Enums::DisplayElementID;

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00430D70
            // FUNCTION: STRONGHOLDCRUSADER 0x00430CC0
            void MenuView_MapEditorLandscaping_Prepare()
            {
                DAT_WindowAndDirectDraw.pendingMenuRedraw = 1;
                OpenSHC::UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                    OpenSHC::UI::Enums::DEID_PEOPLE_LEFT_TO_PLACE, 0);
                OpenSHC::UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                    OpenSHC::UI::Enums::DEID_PLAYER_INFO_ON_HOVER, 1);
            }

        }
    }
}
}
