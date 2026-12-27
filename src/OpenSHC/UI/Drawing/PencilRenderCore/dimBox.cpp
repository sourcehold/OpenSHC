#include "../PencilRenderCore.func.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00471270
        // FUNCTION: STRONGHOLDCRUSADER 0x00471050
        void PencilRenderCore::dimBox(int left, int top, int right, int bottom)
        {
            this->setupPencilSurface();
            if (!this->setupPencil(left, top, right, bottom, 0)) {
                return;
            }
            for (; this->currentHeight_0x2c >= 0; --this->currentHeight_0x2c, ++this->drawStartY) {
                this->dimHorizontalLine();
            }
        }

    }
}
}
