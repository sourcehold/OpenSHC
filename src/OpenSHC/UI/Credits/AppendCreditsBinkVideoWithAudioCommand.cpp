#include "../Credits.func.hpp"

#include "OpenSHC/Globals/DAT_ARRAY_00eb9b68.hpp"
#include "OpenSHC/Globals/DAT_UnknownBinkCount.hpp"

namespace OpenSHC {
namespace UI {
    namespace Credits {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DAF10
        // FUNCTION: STRONGHOLDCRUSADER 0x004DAB80
        void AppendCreditsBinkVideoWithAudioCommand(char* fileName, int binkObjIndex, int noLoop, int volume)
        {
            if (DAT_UnknownBinkCount < countof(DAT_ARRAY_00eb9b68)) {
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].commandType = 13;
                strcpy(DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].binkFileName, fileName);
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].binkObjIndex = binkObjIndex;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].flagLoopCount = (SoundFlagsAndLoopCount)(1 - noLoop);
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].volume = volume;
                DAT_UnknownBinkCount += 1;
            }
        }

    }
}
}
