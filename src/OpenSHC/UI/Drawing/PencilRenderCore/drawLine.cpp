#include "../PencilRenderCore.func.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00472D50
        // FUNCTION: STRONGHOLDCRUSADER 0x00472B20
        void PencilRenderCore::drawLine(int x1, int y1, int x2, int y2, ushort color)
        {
            this->setupPencilSurface();
            if (!this->setupPencil(x1, y1, x2, y2, color)) {
                return;
            }
            if (this->currentWidth_0x28 == 0) {
                this->drawVerticalLine();
                return;
            }
            if (this->currentHeight_0x2c == 0) {
                this->drawHorizontalLine();
                return;
            }
            if (this->currentHeight_0x2c > this->currentWidth_0x28) {
                this->drawSteepLine();
                return;
            }
            this->drawShallowLine();
        }

    }
}
}
