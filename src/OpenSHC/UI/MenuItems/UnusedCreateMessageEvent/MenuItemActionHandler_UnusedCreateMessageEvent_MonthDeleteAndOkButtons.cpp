#include "../UnusedCreateMessageEvent.func.hpp"

#include "OpenSHC/Map/MapPropertiesState.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuView_TriggerPrepare.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"

#include "stdlib.h"

// The original keeps the delete button's own call sequence. MSVC merges it into the identical end of the OK
// button's arm unless its last call goes through another name for resetToTextIndex, which the linker resolves to it.
namespace MatchAlias {
namespace MenuItemActionHandler_UnusedCreateMessageEvent_MonthDeleteAndOkButtons {
    struct UserTextHandler {
        void resetToTextIndex(int index);
    };
}
}
#pragma comment(linker,                                                                                                \
    "/alternatename:?resetToTextIndex@UserTextHandler@MenuItemActionHandler_UnusedCreateMessageEvent_MonthDeleteAndOkButtons@MatchAlias@@QAEXH@Z=?resetToTextIndex@UserTextHandler@Text@OpenSHC@@QAEXH@Z")

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        using UI::Enums::MenuModalType;
        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004BFF90
        // FUNCTION: STRONGHOLDCRUSADER 0x004BFE20
        void UnusedCreateMessageEvent::MenuItemActionHandler_UnusedCreateMessageEvent_MonthDeleteAndOkButtons(
            int param_1)
        {
            switch (param_1) {
            case 37:
                if (!DAT_MapPropertiesState.flag) {
                    if (DAT_MapPropertiesState.value == 0xffffffff) {
                        DAT_MapPropertiesState.removeEventAtIndex(DAT_MapPropertiesState.currentEventID);
                    } else {
                        DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID].header.year
                            = _ttoi(DAT_UserTextHandlerState.getTextArrayPointer(11));
                    }
                    DAT_MenuModalComposition1.activateModalDialog(UI::Enums::MMT_NONE, FALSE);
                    DAT_MapPropertiesState.sortEventsByDate();
                    DAT_UserTextHandlerState.resetToTextIndex(15);
                    return;
                }
                if (DAT_MapPropertiesState.flag == 1) {
                    if (DAT_MapPropertiesState.value == 0xffffffff) {
                        DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID]
                            .data.scenario.actionData = -1;
                    }
                    DAT_MenuModalComposition1.activateModalDialog(UI::Enums::MMT_NEW_EVENT_ACTION, FALSE);
                    DAT_UserTextHandlerState.resetToTextIndex(15);
                    return;
                }
                DAT_GameCore.descriptionStringTableIndex = DAT_MapPropertiesState.value;
                DAT_MenuModalComposition1.activateModalDialog(UI::Enums::MMT_NONE, FALSE);
                DAT_MenuView_TriggerPrepare = TRUE;
                DAT_UserTextHandlerState.resetToTextIndex(15);
                return;
            case 19:
                if (DAT_MapPropertiesState.flag) {
                    return;
                }
                DAT_MapPropertiesState.removeEventAtIndex(DAT_MapPropertiesState.currentEventID);
                DAT_MenuModalComposition1.activateModalDialog(UI::Enums::MMT_NONE, FALSE);
                DAT_MapPropertiesState.sortEventsByDate();
                reinterpret_cast<MatchAlias::MenuItemActionHandler_UnusedCreateMessageEvent_MonthDeleteAndOkButtons::
                        UserTextHandler*>(&DAT_UserTextHandlerState)
                    ->resetToTextIndex(15);
                return;
            case -1:
                DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID].header.month
                    = DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID].header.month + 1;
                if (DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID].header.month >= 12) {
                    DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID].header.month = 0;
                }
                return;
            }
        }

    }
}
}
