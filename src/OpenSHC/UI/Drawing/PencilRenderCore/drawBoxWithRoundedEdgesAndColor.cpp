#include "../PencilRenderCore.func.hpp"

#include "OpenSHC/Globals/DAT_TextInputDefinedData.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00471100
        // FUNCTION: STRONGHOLDCRUSADER 0x00470EE0
        void PencilRenderCore::drawBoxWithRoundedEdgesAndColor(
            int left, int top, int right, int bottom, ushort color, RoundedBoxEdgeRoundingLevel roundingLevel)
        {
            // How far each of the first roundingLevel rows is indented at both ends, outermost row first.
            int* rowIndents;
            switch (roundingLevel) {
            case OpenSHC::UI::Enums::RBERL_SLIGHT:
                rowIndents = DAT_TextInputDefinedData.slightRoundingRowIndents;
                break;
            case OpenSHC::UI::Enums::RBERL_STRONG:
                rowIndents = DAT_TextInputDefinedData.strongRoundingRowIndents;
                break;
            default:
                return;
            }
            this->setupPencilSurface();
            if (!this->setupPencil(left, top, right, bottom, color)) {
                return;
            }
            // Too low for both rounded ends
            if (this->drawEndY - this->drawStartY < roundingLevel * 2) {
                return;
            }
            int const startX = this->drawStartX;
            int const endX = this->drawEndX;
            for (int row = 0; row < roundingLevel && this->currentHeight_0x2c >= 0; ++row) {
                this->drawStartX = rowIndents[row] + startX;
                this->drawEndX = endX - rowIndents[row];
                this->drawHorizontalLine();
                --this->currentHeight_0x2c;
                ++this->drawStartY;
            }
            this->drawStartX = startX;
            this->drawEndX = endX;
            for (; this->currentHeight_0x2c >= roundingLevel; --this->currentHeight_0x2c, ++this->drawStartY) {
                this->drawHorizontalLine();
            }
            for (int row = roundingLevel - 1; row >= 0 && this->currentHeight_0x2c >= 0; --row) {
                this->drawStartX = rowIndents[row] + startX;
                this->drawEndX = endX - rowIndents[row];
                this->drawHorizontalLine();
                --this->currentHeight_0x2c;
                ++this->drawStartY;
            }
        }

    }
}
}
