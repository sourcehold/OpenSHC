#include "../Credits.func.hpp"

#include "OpenSHC/Globals/DAT_ARRAY_00eb9b68.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UnknownBinkCount.hpp"

namespace OpenSHC {
namespace UI {
    namespace Credits {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DAC60
        // FUNCTION: STRONGHOLDCRUSADER 0x004DA8D0
        void AppendCreditsImageTransitionCommand(int command, int gfxIndex, int x, int y, int field10)
        {
            if (DAT_UnknownBinkCount < countof(DAT_ARRAY_00eb9b68) && gfxIndex >= 0
                && (command == 5 || command == 6 || command == 7)) {
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].commandType = command;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].soundStream = gfxIndex;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].hoverGfxIndex = -1;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].x = x;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].y = y;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].layer = field10;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].fadeMode = 0;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].width
                    = DAT_TextureRenderCoreObject.loadedGfxArray[gfxIndex].width;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].height
                    = DAT_TextureRenderCoreObject.loadedGfxArray[gfxIndex].height;
                if (command == 6) {
                    DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].fadeMode = 1;
                } else if (command == 7) {
                    DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].fadeMode = 2;
                }
                DAT_UnknownBinkCount += 1;
            }
        }

    }
}
}
