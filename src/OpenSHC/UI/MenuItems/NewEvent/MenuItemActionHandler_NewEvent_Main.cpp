#include "../NewEvent.func.hpp"

#include "OpenSHC/Map/MapPropertiesState.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/Text/TextArrayIndexType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"

#include <stdlib.h>

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace NewEvent {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004C01B0
            // FUNCTION: STRONGHOLDCRUSADER 0x004C0040
            void MenuItemActionHandler_NewEvent_Main(int button)
            {
                switch (button) {
                case 19:
                    // Delete the event, then close the dialog as OK does.
                    DAT_MapPropertiesState.removeEventAtIndex(DAT_MapPropertiesState.currentEventID);
                    DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_NONE, FALSE);
                    DAT_MapPropertiesState.sortEventsByDate();
                    DAT_UserTextHandlerState.resetToTextIndex(OpenSHC::Text::TAIT_UNKNOWN_15);
                    return;
                case 37:
                    // OK: take the year typed in, close the dialog and keep the events in date order.
                    DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID].header.year
                        = _ttoi(DAT_UserTextHandlerState.getTextArrayPointer(OpenSHC::Text::TAIT_SCENARIO_EVENT_YEAR));
                    DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_NONE, FALSE);
                    DAT_MapPropertiesState.sortEventsByDate();
                    DAT_UserTextHandlerState.resetToTextIndex(OpenSHC::Text::TAIT_UNKNOWN_15);
                    return;
                case -1:
                    // The month button, from December back to January.
                    ++DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID].header.month;
                    if (DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID].header.month
                        >= 12) {
                        DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID].header.month = 0;
                    }
                    return;
                case 100:
                    // "Edit Conditions"
                    DAT_MapPropertiesState.invasionTroopIndex = 0;
                    DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_NEW_EVENT_CONDITION, FALSE);
                    return;
                case 101:
                    // "Edit Actions"
                    DAT_MapPropertiesState.sliderPopupDelay = 0;
                    DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_NEW_EVENT_ACTION, FALSE);
                    return;
                }
            }

        }
    }
}
}
