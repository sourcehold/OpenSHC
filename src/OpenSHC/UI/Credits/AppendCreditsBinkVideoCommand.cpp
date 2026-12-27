#include "../Credits.func.hpp"

#include "OpenSHC/Globals/DAT_ARRAY_00eb9b68.hpp"
#include "OpenSHC/Globals/DAT_UnknownBinkCount.hpp"

namespace OpenSHC {
namespace UI {
    namespace Credits {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DAE10
        // FUNCTION: STRONGHOLDCRUSADER 0x004DAA80
        void AppendCreditsBinkVideoCommand(
            undefined4 unused, char* fileName, int x, int y, int binkObjIndex, SoundFlagsAndLoopCount flagLoopCount)
        {
            if (DAT_UnknownBinkCount < countof(DAT_ARRAY_00eb9b68)) {
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].commandType = 12;
                strcpy(DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].binkFileName, fileName);
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].x = x;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].y = y;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].binkObjIndex = binkObjIndex;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].flagLoopCount = flagLoopCount;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].layer = 0;
                DAT_UnknownBinkCount += 1;
            }
        }

    }
}
}
