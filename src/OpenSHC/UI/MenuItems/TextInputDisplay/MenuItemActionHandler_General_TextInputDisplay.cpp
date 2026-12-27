#include "../TextInputDisplay.func.hpp"

#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/Text/TextArrayIndexType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047CDE0
        // FUNCTION: STRONGHOLDCRUSADER 0x0047CC10
        void TextInputDisplay::MenuItemActionHandler_General_TextInputDisplay(int field)
        {
            switch (field) {
            case 0:
                if (DAT_UserTextHandlerState.textArrayIndex != Text::TAIT_FIVE__NUMERIC_DOT) {
                    DAT_UserTextHandlerState.resetToTextIndex(Text::TAIT_FIVE__NUMERIC_DOT);
                }
                break;
            case 1:
                if (DAT_UserTextHandlerState.textArrayIndex != Text::TAIT_SIX__NUMERIC_ONLY) {
                    DAT_UserTextHandlerState.resetToTextIndex(Text::TAIT_SIX__NUMERIC_ONLY);
                }
                break;
            case 2:
                if (DAT_UserTextHandlerState.textArrayIndex != Text::TAIT_SEVEN__NUMERIC_ONLY) {
                    DAT_UserTextHandlerState.resetToTextIndex(Text::TAIT_SEVEN__NUMERIC_ONLY);
                }
                break;
            case 3:
                // != TRUE: the original compares with 1
                if (DAT_GameCore.isNameEntryActive != TRUE
                    && DAT_UserTextHandlerState.textArrayIndex != Text::TAIT_ZERO) {
                    DAT_UserTextHandlerState.resetToTextIndex(Text::TAIT_ZERO);
                }
            }
        }

    }
}
}
