#include "../EditScenario.func.hpp"

#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004B8BC0
        // FUNCTION: STRONGHOLDCRUSADER 0x004B8A50
        void EditScenario::MenuItemActionHandler_EditScenario_Scrollbar(
            int unused, int scrollbarEvent, int* minValue, int* maxValue, int* currentValue)
        {
            // twenty events fit in the list
            switch (scrollbarEvent) {
            case 1:
                *minValue = 0;
                *maxValue = DAT_MapPropertiesState.eventsCount - 20;
                *currentValue = 0;
                return;
            case 2:
            case 3:
                if (*currentValue < 0) {
                    *currentValue = 0;
                }
                DAT_MapPropertiesState.eventListScrollOffset = *currentValue;
                return;
            case 4:
                *currentValue = DAT_MapPropertiesState.eventListScrollOffset;
                *maxValue = DAT_MapPropertiesState.eventsCount - 20;
                return;
            case 5:
                // Stores and returns here rather than through the shared store below, as the original does.
                if (DAT_MapPropertiesState.eventListScrollOffset > 0) {
                    --DAT_MapPropertiesState.eventListScrollOffset;
                    *currentValue = DAT_MapPropertiesState.eventListScrollOffset;
                    return;
                }
                break;
            case 6:
                if (DAT_MapPropertiesState.eventListScrollOffset < DAT_MapPropertiesState.eventsCount - 20) {
                    ++DAT_MapPropertiesState.eventListScrollOffset;
                }
                break;
            default:
                return;
            }
            *currentValue = DAT_MapPropertiesState.eventListScrollOffset;
        }

    }
}
}
