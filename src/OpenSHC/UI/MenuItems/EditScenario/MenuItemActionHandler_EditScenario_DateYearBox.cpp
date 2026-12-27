#include "../EditScenario.func.hpp"

#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/Text/TextArrayIndexType.hpp"

#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004B8B00
        // FUNCTION: STRONGHOLDCRUSADER 0x004B8990
        void EditScenario::MenuItemActionHandler_EditScenario_DateYearBox(int box)
        {
            switch (box) {
            case 0:
                if (DAT_UserTextHandlerState.textArrayIndex != Text::TAIT_UNKNOWN_15) {
                    DAT_UserTextHandlerState.resetToTextIndex(Text::TAIT_UNKNOWN_15);
                }
                break;
            case 1:
                if (DAT_UserTextHandlerState.textArrayIndex != Text::TAIT_SCENARIO_START_YEAR) {
                    DAT_UserTextHandlerState.resetToTextIndex(Text::TAIT_SCENARIO_START_YEAR);
                }
                break;
            case 2:
                if (DAT_UserTextHandlerState.textArrayIndex != Text::TAIT_SCENARIO_EVENT_YEAR) {
                    DAT_UserTextHandlerState.resetToTextIndex(Text::TAIT_SCENARIO_EVENT_YEAR);
                }
                break;
            case 3:
            case 4:
            case 7:
                if (DAT_UserTextHandlerState.textArrayIndex != Text::TAIT_SCENARIO_VALUE) {
                    DAT_UserTextHandlerState.resetToTextIndex(Text::TAIT_SCENARIO_VALUE);
                }
                break;
            case 5:
                if (DAT_UserTextHandlerState.textArrayIndex != Text::TAIT_UNKNOWN_13) {
                    DAT_UserTextHandlerState.resetToTextIndex(Text::TAIT_UNKNOWN_13);
                }
                break;
            case 6:
                if (DAT_UserTextHandlerState.textArrayIndex != Text::TAIT_UNKNOWN_14) {
                    DAT_UserTextHandlerState.resetToTextIndex(Text::TAIT_UNKNOWN_14);
                }
            }
        }

    }
}
}
