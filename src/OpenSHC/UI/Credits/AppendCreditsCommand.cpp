#include "../Credits.func.hpp"

#include "OpenSHC/Globals/DAT_ARRAY_00eb9b68.hpp"
#include "OpenSHC/Globals/DAT_UnknownBinkCount.hpp"

namespace OpenSHC {
namespace UI {
    namespace Credits {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DAB70
        // FUNCTION: STRONGHOLDCRUSADER 0x004DA7E0
        void AppendCreditsCommand(int command)
        {
            if ((int)DAT_UnknownBinkCount < 288) {
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].commandType = command;
                DAT_UnknownBinkCount += 1;
            }
        }

    }
}
}
