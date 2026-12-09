#include "../MapPropertiesState.func.hpp"

#include "OpenSHC/Game/ScenarioEvents/Enums/ScenarioEventType.hpp"

#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"

namespace OpenSHC {
namespace Map {

    using Game::ScenarioEvents::Enums::SET_LOSE;
    using Game::ScenarioEvents::Enums::SET_LOSE_AND_MESSAGE;
    using Game::ScenarioEvents::Enums::SET_WIN;
    using Game::ScenarioEvents::Enums::SET_WIN_AND_MESSAGE;

    // FUNCTION: STRONGHOLDCRUSADER 0x004B7930
    void MapPropertiesState::activateScenarioTypeEvents()
    {
        for (int i = 0; i < DAT_MapPropertiesState::instance.eventsCount; ++i) {
            if (DAT_MapPropertiesState::instance.scenarioEvents[i].header.tl_type == 3) {
                int const eventType
                    = DAT_MapPropertiesState::instance.scenarioEvents[i].data.scenario.scenarioEventType;
                if (eventType == SET_LOSE || eventType == SET_LOSE_AND_MESSAGE || eventType == SET_WIN
                    || eventType == SET_WIN_AND_MESSAGE) {
                    DAT_MapPropertiesState::instance.scenarioEvents[i].header.done = 1;
                }
            }
        }
    }

}
}
