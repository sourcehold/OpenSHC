#include "../PencilRenderCore.func.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004710B0
        // FUNCTION: STRONGHOLDCRUSADER 0x00470E90
        void PencilRenderCore::drawColorBox(int left, int top, int right, int bottom, ushort color)
        {
            this->setupPencilSurface();
            if (!this->setupPencil(left, top, right, bottom, color)) {
                return;
            }
            for (; this->currentHeight_0x2c >= 0; --this->currentHeight_0x2c, ++this->drawStartY) {
                this->drawHorizontalLine();
            }
        }

    }
}
}
