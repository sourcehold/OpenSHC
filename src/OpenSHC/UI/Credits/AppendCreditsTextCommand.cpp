#include "../Credits.func.hpp"

#include "OpenSHC/Globals/DAT_ARRAY_00eb9b68.hpp"
#include "OpenSHC/Globals/DAT_NumberOfStoredMenuStrings.hpp"
#include "OpenSHC/Globals/DAT_UnknownBinkCount.hpp"

namespace OpenSHC {
namespace UI {
    namespace Credits {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DAFC0
        // FUNCTION: STRONGHOLDCRUSADER 0x004DAC30
        void AppendCreditsTextCommand(
            int command, int textIndex, int field6, int field13, int x, int y, int width, int field12)
        {
            if (DAT_UnknownBinkCount < countof(DAT_ARRAY_00eb9b68) && textIndex >= 0
                && textIndex < DAT_NumberOfStoredMenuStrings) {
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].commandType = command;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].soundStream = textIndex;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].fontSize = field6;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].x = x;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].y = y;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].width = width;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].isSingleLine = field12;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].fadeMode = 0;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].textColorType = field13;
                if (command == 15) {
                    DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].fadeMode = 1;
                } else if (command == 16) {
                    DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].fadeMode = 2;
                }
                DAT_UnknownBinkCount += 1;
            }
        }

    }
}
}
