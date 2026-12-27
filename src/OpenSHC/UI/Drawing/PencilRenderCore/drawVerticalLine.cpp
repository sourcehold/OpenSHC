#include "../PencilRenderCore.func.hpp"

#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00469070
        // FUNCTION: STRONGHOLDCRUSADER 0x00468E40
        void PencilRenderCore::drawVerticalLine()
        {
            int const startX = this->drawStartX;
            int const startY = this->drawStartY;
            int const endY = this->drawEndY;
            int const color = this->drawColor;
            // Fills column startX from startY to endY with the colour, on the global pencil's surface, not on this
            // one's. Handwritten assembly in the original, transcribed from the binary.
            __asm {
                mov edi, DAT_PencilRenderCore.surfacePtr
                mov eax, startX
                add eax, eax
                add edi, eax
                mov eax, startY
                mov edx, DAT_PencilRenderCore.horizontalByteSize
                mul edx
                add edi, eax
                mov eax, startY
                mov ebx, endY
                mov cx, word ptr color
                mov edx, DAT_PencilRenderCore.horizontalByteSize
            next_pixel:
                cmp eax, ebx
                jg done
                mov word ptr [edi], cx
                add edi, edx
                add eax, 1
                jmp next_pixel
            done:
            }
        }

    }
}
}
