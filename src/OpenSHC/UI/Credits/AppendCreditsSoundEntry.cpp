#include "../Credits.func.hpp"

#include "OpenSHC/Globals/DAT_ARRAY_00eb9b68.hpp"
#include "OpenSHC/Globals/DAT_UnknownBinkCount.hpp"

namespace OpenSHC {
namespace UI {
    namespace Credits {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DAB30
        // FUNCTION: STRONGHOLDCRUSADER 0x004DA7A0
        void AppendCreditsSoundEntry(SHC_SoundStreamInt soundStream, int x)
        {
            if (DAT_UnknownBinkCount < countof(DAT_ARRAY_00eb9b68)) {
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].commandType = 17;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].soundStream = soundStream;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].x = x;
                DAT_UnknownBinkCount += 1;
            }
        }

    }
}
}
