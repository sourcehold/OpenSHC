#include "../MapPropertiesState.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"

#ifdef UNICODE
#include "OpenSHC/Global.func.hpp"
#endif

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004BEC90
    // FUNCTION: STRONGHOLDCRUSADER 0x004BEB20
    void MapPropertiesState::updateEventYearsAndCommitBuildingAvailability()
    {
        if (DAT_MapPropertiesState.SEC_StartingYear < 1000) {
            DAT_MapPropertiesState.SEC_StartingYear = 1181;
        }
        DAT_UserTextHandlerState.resetToTextIndex(10);
        TCHAR yearText[OPENSHC_YEAR_TEXT_LENGTH];
        // "%d"
#ifdef UNICODE
        OpenSHC::Global::PrintToDestination(yearText, TEXT(S__D_005AA7F0), this->SEC_StartingYear);
#else
        OS::_sprintf(yearText, s__d_005aa7f0, this->SEC_StartingYear);
#endif
        DAT_UserTextHandlerState.copyIntoTextArray(yearText);
        DAT_MapPropertiesState.eventListSelection = -1;
        DAT_MapPropertiesState.eventListScrollOffset = 0;
        this->year_copy = this->SEC_StartingYear;
        for (int i = 0; i < this->eventsCount; ++i) {
            if (DAT_GameState.mapAndTime.year < this->scenarioEvents[i].header.year) {
                continue;
            }
            if (DAT_GameState.mapAndTime.year == this->scenarioEvents[i].header.year
                && DAT_GameState.mapAndTime.month >= this->scenarioEvents[i].header.month) {
                continue;
            }
            if (this->scenarioEvents[i].header.tl_type == 1
                && this->scenarioEvents[i].data.invasion.repeatMonths != 0) {
                if (this->scenarioEvents[i].data.invasion.messageYear != 0) {
                    this->scenarioEvents[i].header.year = this->scenarioEvents[i].data.invasion.messageYear;
                } else {
                    this->scenarioEvents[i].data.invasion.messageYear = this->scenarioEvents[i].header.year;
                }
            }
        }
        this->commitBuildingAvailability();
    }

}
}
