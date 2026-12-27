#include "../Credits.func.hpp"

#include "OpenSHC/Globals/DAT_ARRAY_00eb9b68.hpp"
#include "OpenSHC/Globals/DAT_UnknownBinkCount.hpp"

namespace OpenSHC {
namespace UI {
    namespace Credits {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DAC00
        // FUNCTION: STRONGHOLDCRUSADER 0x004DA870
        void AppendCreditsSegmentEndCommand()
        {
            if ((int)DAT_UnknownBinkCount < 288) {
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].commandType = 31;
                DAT_UnknownBinkCount += 1;
            }
        }

    }
}
}
