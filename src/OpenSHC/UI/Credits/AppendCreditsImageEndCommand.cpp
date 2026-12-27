#include "../Credits.func.hpp"

#include "OpenSHC/Globals/DAT_ARRAY_00eb9b68.hpp"
#include "OpenSHC/Globals/DAT_UnknownBinkCount.hpp"

namespace OpenSHC {
namespace UI {
    namespace Credits {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DAD30
        // FUNCTION: STRONGHOLDCRUSADER 0x004DA9A0
        void AppendCreditsImageEndCommand(int command, int gfxIndex)
        {
            if (DAT_UnknownBinkCount < countof(DAT_ARRAY_00eb9b68) && gfxIndex >= 0
                && (command == 7 || command == 42)) {
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].commandType = command;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].soundStream = gfxIndex;
                DAT_UnknownBinkCount += 1;
            }
        }

    }
}
}
