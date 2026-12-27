#include "../Credits.func.hpp"

#include "OpenSHC/Globals/DAT_ARRAY_00eb9b68.hpp"
#include "OpenSHC/Globals/DAT_UnknownBinkCount.hpp"

namespace OpenSHC {
namespace UI {
    namespace Credits {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DAF80
        // FUNCTION: STRONGHOLDCRUSADER 0x004DABF0
        void AppendCreditsSoundStreamCommand(int command, int value)
        {
            int const maxCommands = sizeof(DAT_ARRAY_00eb9b68) / sizeof(DAT_ARRAY_00eb9b68[0]);
            if (DAT_UnknownBinkCount < maxCommands) {
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].commandType = command;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].soundStream = value;
                ++DAT_UnknownBinkCount;
            }
        }

    }
}
}
