#include "../NewEventAction.func.hpp"

#include "OpenSHC/UI/MenuItems/EditScenario.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/Game/ScenarioEvents/Enums/ScenarioEventType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition2.hpp"
#include "OpenSHC/Globals/DAT_StopHandlingMenuItems.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004B9DC0
        // FUNCTION: STRONGHOLDCRUSADER 0x004B9C00
        void NewEventAction::MenuItemActionHandler_NewEventAction_Main(int button)
        {
            int const pressed = button;
            DAT_StopHandlingMenuItems = 0;
            switch (button) {
            case 37:
                DAT_MenuModalComposition1.activateModalDialog(UI::Enums::MMT_NEW_EVENT, FALSE);
                return;
            case 177:
            case 178:
            case 179:
            case 180:
            case 181:
            case 182:
            case 183:
            case 184:
            case 185:
            case 186:
            case 187:
                // the second column continues the first one's event types
                button -= 21;
            case 128:
            case 129:
            case 130:
            case 131:
            case 132:
            case 133:
            case 134:
            case 135:
            case 136:
            case 137:
            case 138:
            case 139:
            case 140:
            case 141:
            case 142:
            case 143:
            case 144:
            case 145:
            case 146:
            case 147:
            case 148:
            case 149:
            case 150:
            case 151:
            case 152:
            case 153:
            case 154:
            case 155: {
                // the original takes the field's address once and reads and writes through it
                if (DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID]
                        .data.scenario.scenarioEventType
                    != button - 128) {
                    DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID]
                        .data.scenario.scenarioEventType = button - 128;
                    DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID]
                        .data.scenario.actionData = 0;
                    DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID].data.scenario.repeat
                        = 0;
                    DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID]
                        .data.scenario.repeatMonths = 10;
                    // Match-driven: the type is read in three identical arms (two tests that fall away). That raises
                    // the colouring key of the row offset above the event ID's, so the offset takes eax and the ID ecx
                    int newType;
                    if (pressed > 12345678) {
                        newType = DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID]
                                      .data.scenario.scenarioEventType;
                    } else if (pressed > 87654321) {
                        newType = DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID]
                                      .data.scenario.scenarioEventType;
                    } else {
                        newType = DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID]
                                      .data.scenario.scenarioEventType;
                    }
                    if (newType == OpenSHC::Game::ScenarioEvents::Enums::SET_MESSAGE
                        || newType == OpenSHC::Game::ScenarioEvents::Enums::SET_WIN_AND_MESSAGE
                        || newType == OpenSHC::Game::ScenarioEvents::Enums::SET_LOSE_AND_MESSAGE) {
                        DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID]
                            .data.scenario.actionData = -1;
                    }
                }
                int maximum;
                switch (pressed) {
                case 146:
                case 148:
                    maximum = 50;
                    break;
                case 178:
                    maximum = 100;
                    break;
                case 132:
                case 139:
                case 145:
                case 179:
                    maximum = 10;
                    break;
                default:
                    return;
                }
                if (DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID]
                        .data.scenario.actionData
                    == 0) {
                    DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID]
                        .data.scenario.actionData = 1;
                }
                DAT_MenuModalComposition2.setSliderParameters(1, maximum,
                    DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID]
                        .data.scenario.actionData,
                    (undefined*)&DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID]
                        .data.scenario.actionData,
                    OpenSHC::UI::MenuItems::EditScenario::RecordEventSliderCloseTime);
                DAT_MapPropertiesState.sliderPopupDelay = 2;
                DAT_MapPropertiesState.sliderPopupX = DAT_ButtonX + 58;
                DAT_MapPropertiesState.sliderPopupY = DAT_ButtonY + 28;
            }
            }
        }

    }
}
}
