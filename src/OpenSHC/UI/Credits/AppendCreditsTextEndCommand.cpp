#include "../Credits.func.hpp"

#include "OpenSHC/Globals/DAT_ARRAY_00eb9b68.hpp"
#include "OpenSHC/Globals/DAT_NumberOfStoredMenuStrings.hpp"
#include "OpenSHC/Globals/DAT_UnknownBinkCount.hpp"

namespace OpenSHC {
namespace UI {
    namespace Credits {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DB080
        // FUNCTION: STRONGHOLDCRUSADER 0x004DACF0
        void AppendCreditsTextEndCommand(int command, int textIndex)
        {
            if (DAT_UnknownBinkCount < countof(DAT_ARRAY_00eb9b68) && textIndex >= 0
                && textIndex < DAT_NumberOfStoredMenuStrings && command == 16) {
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].commandType = 16;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].soundStream = textIndex;
                DAT_UnknownBinkCount += 1;
            }
        }

    }
}
}
