#include "../MapPropertiesState.func.hpp"

#include "OpenSHC/Game/ScenarioEvents/Enums/ScenarioEventType.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    using Game::ScenarioEvents::Enums::SET_LOSE;
    using Game::ScenarioEvents::Enums::SET_WIN;
    using Game::ScenarioEvents::Enums::SET_WIN_AND_MESSAGE;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004B7AF0
    // FUNCTION: STRONGHOLDCRUSADER 0x004B7980
    void MapPropertiesState::determineScenarioMissionTypeAndResetEvents()
    {
        BOOLEnum hasAttackers = FALSE;
        BOOLEnum hasScenarioGoal = FALSE;
        for (int i = 0; i < this->eventsCount; ++i) {
            switch (this->scenarioEvents[i].header.tl_type) {
            case 1:
                hasAttackers = TRUE;
                break;
            case 3: {
                int const scenarioEventType = this->scenarioEvents[i].data.scenario.scenarioEventType;
                if (scenarioEventType >= SET_WIN
                    && (scenarioEventType <= SET_LOSE || scenarioEventType == SET_WIN_AND_MESSAGE)) {
                    hasScenarioGoal = TRUE;
                }
                break;
            }
            }
        }
        for (int i = 1; i < OPENSHC_MAX_UNITS; ++i) {
            if (DAT_UnitsState.units[i].logicalState != 0 && DAT_UnitsState.units[i].owner > 1) {
                hasAttackers = TRUE;
                break;
            }
        }
        if (this->SEC_U3_MapType2_1 == 0) {
            for (int i = 0; i < 20; ++i) {
                if (this->SEC_SiegeInformation[i] != 0) {
                    hasAttackers = TRUE;
                    break;
                }
            }
            for (int i = 0; i < 6; ++i) {
                if (this->SEC_Section1067.siegeEngineCounts[i] != 0) {
                    hasAttackers = TRUE;
                    break;
                }
            }
        }
        if (hasAttackers) {
            this->scenarionMissionType = (this->SEC_U3_MapType2_1 != 0) + 2;
        } else {
            this->scenarionMissionType = hasScenarioGoal != FALSE;
        }
        DAT_GameState.mapAndTime.month = this->SEC_StartingMonth;
        DAT_GameState.mapAndTime.year = this->SEC_StartingYear;
        for (int i = 0; i < this->eventsCount; ++i) {
            this->scenarioEvents[i].header.done = 0;
            this->scenarioEvents[i].header.pre_done = 0;
        }
    }

}
}
