#include "../Credits.func.hpp"

#include "OpenSHC/Globals/DAT_ARRAY_00eb9b68.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UnknownBinkCount.hpp"

namespace OpenSHC {
namespace UI {
    namespace Credits {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DAE90
        // FUNCTION: STRONGHOLDCRUSADER 0x004DAB00
        void AppendCreditsFixedImageCommand(int gfxIndex, int x, int y)
        {
            if (DAT_UnknownBinkCount < countof(DAT_ARRAY_00eb9b68)) {
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].commandType = 21;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].soundStream = gfxIndex;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].x = x;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].y = y;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].layer = 7;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].fadeMode = 0;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].width
                    = DAT_TextureRenderCoreObject.loadedGfxArray[gfxIndex].width;
                DAT_ARRAY_00eb9b68[DAT_UnknownBinkCount].height
                    = DAT_TextureRenderCoreObject.loadedGfxArray[gfxIndex].height;
                DAT_UnknownBinkCount += 1;
            }
        }

    }
}
}
