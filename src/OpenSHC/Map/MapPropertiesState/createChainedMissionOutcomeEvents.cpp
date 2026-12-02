#include "../MapPropertiesState.func.hpp"

#include "OpenSHC/Game/ScenarioEvents/InGameEventUnionVersion.func.hpp"
#include "OpenSHC/Game/ScenarioEvents/Enums/IngameEventType.hpp"
#include "OpenSHC/Game/ScenarioEvents/Enums/ScenarioEventConditionIndex.hpp"
#include "OpenSHC/Game/ScenarioEvents/Enums/ScenarioEventType.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Game::ScenarioEvents::Enums::IET_SCENARIO_EVENT;
    using OpenSHC::Game::ScenarioEvents::Enums::SECI_ENEMY_LORD_KILLED;
    using OpenSHC::Game::ScenarioEvents::Enums::SECI_LORD_KILLED;
    using OpenSHC::Game::ScenarioEvents::Enums::SECI_NO_ENEMY_ON_MAP;
    using OpenSHC::Game::ScenarioEvents::Enums::SECI_NO_PEOPLE_LEFT;
    using OpenSHC::Game::ScenarioEvents::Enums::SET_LOSE;
    using OpenSHC::Game::ScenarioEvents::Enums::SET_WIN;

    // FUNCTION: STRONGHOLDCRUSADER 0x004BDA80
    void MapPropertiesState::createChainedMissionOutcomeEvents(int playerSlotID)
    {
        if (playerSlotID == 2) {
            this->currentEventID = this->eventsCount;
            ++this->eventsCount;
            this->editedEventType = IET_SCENARIO_EVENT;
            MACRO_CALL_MEMBER(OpenSHC::Game::ScenarioEvents::InGameEventUnionVersion_Func::initializeScenarioEvent,
                &this->scenarioEvents[this->currentEventID])();
            this->scenarioEvents[this->currentEventID].header.month = DAT_GameState::instance.mapAndTime.month + 1;
            this->scenarioEvents[this->currentEventID].header.year = DAT_GameState::instance.mapAndTime.year;
            if (this->scenarioEvents[this->currentEventID].header.month >= 12) {
                this->scenarioEvents[this->currentEventID].header.month -= 12;
                this->scenarioEvents[this->currentEventID].header.year += 1;
            }
            this->scenarioEvents[this->currentEventID].data.scenario.ScenarioEventType = SET_LOSE;
            this->scenarioEvents[this->currentEventID].data.scenario.conditions[SECI_NO_PEOPLE_LEFT].enabled = 1;

            this->currentEventID = this->eventsCount;
            ++this->eventsCount;
            this->editedEventType = IET_SCENARIO_EVENT;
            MACRO_CALL_MEMBER(OpenSHC::Game::ScenarioEvents::InGameEventUnionVersion_Func::initializeScenarioEvent,
                &this->scenarioEvents[this->currentEventID])();
            this->scenarioEvents[this->currentEventID].header.month = DAT_GameState::instance.mapAndTime.month + 1;
            this->scenarioEvents[this->currentEventID].header.year = DAT_GameState::instance.mapAndTime.year;
            if (this->scenarioEvents[this->currentEventID].header.month >= 12) {
                this->scenarioEvents[this->currentEventID].header.month -= 12;
                this->scenarioEvents[this->currentEventID].header.year += 1;
            }
            this->scenarioEvents[this->currentEventID].data.scenario.allOrAnyCondition = 0;
            this->scenarioEvents[this->currentEventID].data.scenario.ScenarioEventType = SET_WIN;
            this->scenarioEvents[this->currentEventID].data.scenario.conditions[SECI_ENEMY_LORD_KILLED].enabled = 1;
            this->scenarioEvents[this->currentEventID].data.scenario.conditions[SECI_NO_ENEMY_ON_MAP].enabled = 1;
        } else if (playerSlotID == 1) {
            this->currentEventID = this->eventsCount;
            ++this->eventsCount;
            this->editedEventType = IET_SCENARIO_EVENT;
            MACRO_CALL_MEMBER(OpenSHC::Game::ScenarioEvents::InGameEventUnionVersion_Func::initializeScenarioEvent,
                &this->scenarioEvents[this->currentEventID])();
            this->scenarioEvents[this->currentEventID].header.month = DAT_GameState::instance.mapAndTime.month + 1;
            this->scenarioEvents[this->currentEventID].header.year = DAT_GameState::instance.mapAndTime.year;
            if (this->scenarioEvents[this->currentEventID].header.month >= 12) {
                this->scenarioEvents[this->currentEventID].header.month -= 12;
                this->scenarioEvents[this->currentEventID].header.year += 1;
            }
            this->scenarioEvents[this->currentEventID].data.scenario.allOrAnyCondition = 0;
            this->scenarioEvents[this->currentEventID].data.scenario.ScenarioEventType = SET_LOSE;
            this->scenarioEvents[this->currentEventID].data.scenario.conditions[SECI_LORD_KILLED].enabled = 1;
            this->scenarioEvents[this->currentEventID].data.scenario.conditions[SECI_NO_PEOPLE_LEFT].enabled = 1;

            this->currentEventID = this->eventsCount;
            ++this->eventsCount;
            this->editedEventType = IET_SCENARIO_EVENT;
            MACRO_CALL_MEMBER(OpenSHC::Game::ScenarioEvents::InGameEventUnionVersion_Func::initializeScenarioEvent,
                &this->scenarioEvents[this->currentEventID])();
            this->scenarioEvents[this->currentEventID].header.month = DAT_GameState::instance.mapAndTime.month + 1;
            this->scenarioEvents[this->currentEventID].header.year = DAT_GameState::instance.mapAndTime.year;
            if (this->scenarioEvents[this->currentEventID].header.month >= 12) {
                this->scenarioEvents[this->currentEventID].header.month -= 12;
                this->scenarioEvents[this->currentEventID].header.year += 1;
            }
            this->scenarioEvents[this->currentEventID].data.scenario.allOrAnyCondition = 0;
            this->scenarioEvents[this->currentEventID].data.scenario.ScenarioEventType = SET_WIN;
            this->scenarioEvents[this->currentEventID].data.scenario.conditions[SECI_NO_ENEMY_ON_MAP].enabled = 1;
        }
        MACRO_CALL_MEMBER(MapPropertiesState_Func::sortEventsByDate, this)();
    }

}
}
