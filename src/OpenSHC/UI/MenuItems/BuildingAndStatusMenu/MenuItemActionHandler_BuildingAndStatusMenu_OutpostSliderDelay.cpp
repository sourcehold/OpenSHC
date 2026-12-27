#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00466A20
        // FUNCTION: STRONGHOLDCRUSADER 0x00466810
        void BuildingAndStatusMenu::MenuItemActionHandler_BuildingAndStatusMenu_OutpostSliderDelay(
            int unused, int scrollbarEvent, int* minValue, int* maxValue, int* currentValue)
        {
            int const buildingID = DAT_BuildingsState.menuSelectedBuildingID;
            switch (scrollbarEvent) {
            case 1:
                *minValue = 0;
                *maxValue = 24000;
                *currentValue = DAT_BuildingsState.buildings[buildingID].delaySetting;
                return;
            case 2:
            case 3:
                DAT_BuildingsState.buildings[DAT_BuildingsState.menuSelectedBuildingID].delaySetting
                    = (short)*currentValue;
                return;
            case 4:
                *currentValue = DAT_BuildingsState.buildings[DAT_BuildingsState.menuSelectedBuildingID].delaySetting;
                return;
            case 5: {
                // through a pointer, as the original does (direct field writes: quick_diff 0.8723 -> 0.4719)
                short const delay
                    = DAT_BuildingsState.buildings[DAT_BuildingsState.menuSelectedBuildingID].delaySetting;
                short* const delayField
                    = &DAT_BuildingsState.buildings[DAT_BuildingsState.menuSelectedBuildingID].delaySetting;
                if (delay > 0) {
                    *delayField = delay - 1;
                }
                *currentValue = *delayField;
                return;
            }
            case 6: {
                short const delay
                    = DAT_BuildingsState.buildings[DAT_BuildingsState.menuSelectedBuildingID].delaySetting;
                short* const delayField
                    = &DAT_BuildingsState.buildings[DAT_BuildingsState.menuSelectedBuildingID].delaySetting;
                if (delay < 24000) {
                    *delayField = delay + 1;
                }
                *currentValue = *delayField;
            }
            }
        }

    }
}
}
