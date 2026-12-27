#include "../MapPropertiesState.func.hpp"

#include "OpenSHC/Game/ScenarioEvents/Enums/ScenarioEventType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"

namespace OpenSHC {
namespace Map {

    using Game::ScenarioEvents::Enums::SET_LOSE;
    using Game::ScenarioEvents::Enums::SET_LOSE_AND_MESSAGE;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004B7A40
    // FUNCTION: STRONGHOLDCRUSADER 0x004B78D0
    int MapPropertiesState::getEventIDForTimeUntilDefeatEventType()
    {
        if (DAT_GameCore.gameMode_2 != 0 && DAT_GameCore.gameMode_2 != 5 && DAT_GameCore.gameMode_2 != 2) {
            return -1;
        }
        for (int i = 0; i < DAT_MapPropertiesState.eventsCount; ++i) {
            if (DAT_MapPropertiesState.scenarioEvents[i].header.tl_type == 3
                && (DAT_MapPropertiesState.scenarioEvents[i].data.scenario.scenarioEventType == SET_LOSE
                    || DAT_MapPropertiesState.scenarioEvents[i].data.scenario.scenarioEventType == SET_LOSE_AND_MESSAGE)
                && DAT_MapPropertiesState.scenarioEvents[i].data.scenario.conditions[0].enabled != 0) {
                return i;
            }
        }
        return -1;
    }

}
}
