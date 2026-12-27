#include "../Credits.func.hpp"

#include "OpenSHC/Globals/DAT_ARRAY_00eb9b68.hpp"
#include "OpenSHC/Globals/DAT_UnknownBinkCount.hpp"

namespace OpenSHC {
namespace UI {
    namespace Credits {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DAC30
        // FUNCTION: STRONGHOLDCRUSADER 0x004DA8A0
        void AppendCreditsClearImageCommand()
        {
            if ((int)DAT_UnknownBinkCount < 288) {
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].commandType = 40;
                DAT_UnknownBinkCount += 1;
            }
        }

    }
}
}
