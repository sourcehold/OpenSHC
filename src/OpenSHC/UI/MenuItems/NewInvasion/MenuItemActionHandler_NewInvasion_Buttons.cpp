#include "../NewInvasion.func.hpp"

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

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004BF8D0
        // FUNCTION: STRONGHOLDCRUSADER 0x004BF760
        void NewInvasion::MenuItemActionHandler_NewInvasion_Buttons(int button)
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
                // OK: take the year typed in, also for the message, count the units, close the dialog and keep the
                // events in date order.
                DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID].header.year
                    = _ttoi(DAT_UserTextHandlerState.getTextArrayPointer(OpenSHC::Text::TAIT_SCENARIO_EVENT_YEAR));
                DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID].data.invasion.messageYear
                    = DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID].header.year;
                DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID]
                    .data.invasion.totalUnitCount = 0;
                // fixme: 25 is one past unitCountsPerUnitType (24), so the sum also adds invasionPoint
                for (int i = 0; i < 25; ++i) {
                    DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID]
                        .data.invasion.totalUnitCount
                        += DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID]
                               .data.invasion.unitCountsPerUnitType[i];
                }
                DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_NONE, FALSE);
                DAT_MapPropertiesState.sortEventsByDate();
                DAT_UserTextHandlerState.resetToTextIndex(OpenSHC::Text::TAIT_UNKNOWN_15);
                return;
            case -1:
                // The month button, from December back to January.
                ++DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID].header.month;
                if (DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID].header.month >= 12) {
                    DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID].header.month = 0;
                }
                return;
            case 221:
                // "Crusader."
                DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID]
                    .data.invasion.crusaderArabian = 0;
                return;
            case 222:
                // "Arabian."
                DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID]
                    .data.invasion.crusaderArabian = 1;
                return;
            case 87:
                // "Other"
                DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID]
                    .data.invasion.crusaderArabian = 4;
                return;
            }
        }

    }
}
}
