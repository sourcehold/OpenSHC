#include "../PencilRenderCore.func.hpp"

#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00469150
        // FUNCTION: STRONGHOLDCRUSADER 0x00468F20
        void PencilRenderCore::drawCurrentPixel()
        {
            int const x = this->currentX;
            int const y = this->currentY;
            int const color = this->drawColor;
            // Sets the pixel at (currentX, currentY) to the colour, on the global pencil's surface, not on this one's.
            // Handwritten assembly in the original, transcribed from the binary.
            __asm {
                mov edi, DAT_PencilRenderCore.surfacePtr
                mov eax, x
                add eax, eax
                add edi, eax
                mov eax, y
                mov edx, DAT_PencilRenderCore.horizontalByteSize
                mul edx
                add edi, eax
                mov cx, word ptr color
                mov word ptr [edi], cx
            }
        }

    }
}
}
