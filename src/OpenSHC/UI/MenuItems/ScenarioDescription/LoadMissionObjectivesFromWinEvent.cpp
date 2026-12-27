#include "../ScenarioDescription.func.hpp"

#include "OpenSHC/Map/MapPropertiesState.func.hpp"
#include "OpenSHC/Game/ScenarioEvents/Enums/ScenarioEventType.hpp"
#include "OpenSHC/Game/ScenarioEvents/InGameEventUnionVersion.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/INT_00ec02e8.hpp"
#include "OpenSHC/Globals/INT_ARRAY_00eb1238.hpp"
#include "OpenSHC/Globals/INT_ARRAY_00ed2630.hpp"
#include "OpenSHC/Globals/INT_ARRAY_00ed2fc8.hpp"
#include "OpenSHC/Globals/INT_ARRAY_00ed3070.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        using Game::ScenarioEvents::InGameEventUnionVersion;
        using Game::ScenarioEvents::Enums::SET_LOSE;
        using Game::ScenarioEvents::Enums::SET_LOSE_AND_MESSAGE;
        using Game::ScenarioEvents::Enums::SET_WIN;
        using Game::ScenarioEvents::Enums::SET_WIN_AND_MESSAGE;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D7590
        // FUNCTION: STRONGHOLDCRUSADER 0x004D7200
        void ScenarioDescription::LoadMissionObjectivesFromWinEvent()
        {
            for (int condition = 0; condition < 40; ++condition) {
                INT_ARRAY_00eb1238[condition] = 0;
            }
            for (int condition = 0; condition < 40; ++condition) {
                INT_ARRAY_00ed2fc8[condition] = 0;
            }
            for (int condition = 0; condition < 40; ++condition) {
                INT_ARRAY_00ed3070[condition] = 0;
            }
            for (int condition = 0; condition < 40; ++condition) {
                INT_ARRAY_00ed2630[condition] = 0;
            }
            for (int event = 0; event < DAT_MapPropertiesState.eventsCount; ++event) {
                InGameEventUnionVersion const& scenarioEvent = DAT_MapPropertiesState.scenarioEvents[event];
                if (scenarioEvent.header.tl_type == 3
                    && (scenarioEvent.data.scenario.scenarioEventType == SET_LOSE
                        || scenarioEvent.data.scenario.scenarioEventType == SET_LOSE_AND_MESSAGE)
                    && scenarioEvent.data.scenario.conditions[0].enabled) {
                    INT_00ec02e8 = 1;
                }
            }
            // The original repeats the first loop's check here, then looks for the first event of type 0 or 26.
            for (int event = 0; event < DAT_MapPropertiesState.eventsCount; ++event) {
                InGameEventUnionVersion const& scenarioEvent = DAT_MapPropertiesState.scenarioEvents[event];
                if (scenarioEvent.header.tl_type == 3
                    && (scenarioEvent.data.scenario.scenarioEventType == SET_LOSE
                        || scenarioEvent.data.scenario.scenarioEventType == SET_LOSE_AND_MESSAGE)
                    && scenarioEvent.data.scenario.conditions[0].enabled) {
                    INT_00ec02e8 = 1;
                }
                if (scenarioEvent.header.tl_type != 3
                    || (scenarioEvent.data.scenario.scenarioEventType != SET_WIN
                        && scenarioEvent.data.scenario.scenarioEventType != SET_WIN_AND_MESSAGE)) {
                    continue;
                }
                // While the game is suspended, take the last such event that is not in the future.
                if (DAT_GameCore.gameSuspended == 1) {
                    int latest = event;
                    // The scan advances event itself: a separate index for it compiles differently.
                    for (++event; event < DAT_MapPropertiesState.eventsCount; ++event) {
                        InGameEventUnionVersion const& laterEvent = DAT_MapPropertiesState.scenarioEvents[event];
                        if (laterEvent.header.tl_type == 3
                            && (laterEvent.data.scenario.scenarioEventType == SET_WIN
                                || laterEvent.data.scenario.scenarioEventType == SET_WIN_AND_MESSAGE)) {
                            if (laterEvent.header.year > DAT_GameState.mapAndTime.year
                                || (laterEvent.header.year == DAT_GameState.mapAndTime.year
                                    && laterEvent.header.month > DAT_GameState.mapAndTime.month)) {
                                break;
                            }
                            latest = event;
                        }
                    }
                    event = latest;
                }
                for (int condition = 0; condition < 40; ++condition) {
                    INT_ARRAY_00ed2630[condition]
                        = DAT_MapPropertiesState.scenarioEvents[event].data.scenario.conditions[condition].enabled;
                    INT_ARRAY_00ed3070[condition]
                        = DAT_MapPropertiesState.SEC_EventsExtra[event].conditionIsTrue[condition];
                    INT_ARRAY_00ed2fc8[condition]
                        = DAT_MapPropertiesState.scenarioEvents[event].data.scenario.conditions[condition].value;
                    if (condition == 4 || condition == 5 || condition == 6 || condition == 17 || condition == 7
                        || condition == 1) {
                        INT_ARRAY_00ed2fc8[condition] = DAT_MapPropertiesState.getDifficultyMultipliedValue(
                            DAT_MapPropertiesState.scenarioEvents[event].data.scenario.conditions[condition].value);
                    }
                    INT_ARRAY_00eb1238[condition]
                        = DAT_MapPropertiesState.scenarioEvents[event].data.scenario.conditions[condition].subType;
                }
                return;
            }
        }

    }
}
}
