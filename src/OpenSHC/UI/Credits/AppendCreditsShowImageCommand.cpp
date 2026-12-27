#include "../Credits.func.hpp"

#include "OpenSHC/Globals/DAT_ARRAY_00eb9b68.hpp"
#include "OpenSHC/Globals/DAT_UnknownBinkCount.hpp"

namespace OpenSHC {
namespace UI {
    namespace Credits {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DAD80
        // FUNCTION: STRONGHOLDCRUSADER 0x004DA9F0
        void AppendCreditsShowImageCommand(
            int command, int gfxIndex, int x, int y, int width, int height, undefined4 unused, int field10)
        {
            if (DAT_UnknownBinkCount < countof(DAT_ARRAY_00eb9b68) && gfxIndex >= 0 && command == 41) {
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].commandType = 41;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].soundStream = gfxIndex;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].hoverGfxIndex = 0;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].x = x;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].y = y;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].layer = field10;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].fadeMode = 0;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].width = width;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].height = height;
                DAT_UnknownBinkCount += 1;
            }
        }

    }
}
}
