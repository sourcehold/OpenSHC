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

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004BE700
    // FUNCTION: STRONGHOLDCRUSADER 0x004BE590
    void MapPropertiesState::setStartingYearAndStartingResources()
    {
        DAT_MapPropertiesState.SEC_StartingYear = 1181;
        DAT_GameState.mapAndTime.year = 1181;
        for (int i = 0; i < countof(DAT_MapPropertiesState.SEC_StartingResources); ++i) {
            DAT_MapPropertiesState.SEC_StartingResources[i] = 0;
        }
        for (int i = 0; i < countof(DAT_MapPropertiesState.SEC_Section1065.tradeabilityArray); ++i) {
            DAT_MapPropertiesState.SEC_Section1065.tradeabilityArray[i] = 1;
        }
        DAT_MapPropertiesState.SEC_StartingMonth = 0;
        DAT_GameState.mapAndTime.month = 0;
        DAT_MapPropertiesState.eventsCount = 0;
        // the siege information is a block of 20 unit counts
        for (int i = 0; i < countof(DAT_MapPropertiesState.SEC_SiegeInformation); ++i) {
            DAT_MapPropertiesState.SEC_SiegeInformation[i] = 0;
        }
        for (int i = 0; i < countof(DAT_MapPropertiesState.SEC_Section1067.siegeEngineCounts); ++i) {
            DAT_MapPropertiesState.SEC_Section1067.siegeEngineCounts[i] = 0;
        }
        DAT_MapPropertiesState.SEC_StartingPopularity = 100;
        DAT_UserTextHandlerState.resetToTextIndex(10);
        TCHAR yearText[OPENSHC_YEAR_TEXT_LENGTH];
        // "%d"
#ifdef UNICODE
        Global::PrintToDestination(yearText, TEXT(S__D_005AA7F0), DAT_MapPropertiesState.SEC_StartingYear);
#else
        OS::_sprintf(yearText, s__d_005aa7f0, DAT_MapPropertiesState.SEC_StartingYear);
#endif
        DAT_UserTextHandlerState.copyIntoTextArray(yearText);
        DAT_MapPropertiesState.eventListSelection = -1;
        DAT_MapPropertiesState.eventListScrollOffset = 0;
        for (int i = 0; i < countof(this->buildingAvailability); ++i) {
            this->buildingAvailability[i] = 1;
        }
        this->commitBuildingAvailability();
        DAT_UserTextHandlerState.resetToTextIndex(9);
    }

}
}
