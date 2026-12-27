#include "../PencilRenderCore.func.hpp"

#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004713D0
        // FUNCTION: STRONGHOLDCRUSADER 0x004711B0
        void PencilRenderCore::drawBorderBox(int left, int top, int right, int bottom, short color)
        {
            this->setupPencilSurface();
            BOOLEnum const _drawReady = this->setupPencil(left, top, right, bottom, color);
            if (!_drawReady) {
                return;
            }
            this->drawHorizontalLine();
            dword const _savedStartY = this->drawStartY;
            this->drawStartY = this->drawEndY;
            this->drawHorizontalLine();
            this->drawStartY = _savedStartY;
            this->drawVerticalLine();
            dword const _savedStartX = this->drawStartX;
            this->drawStartX = this->drawEndX;
            this->drawVerticalLine();
            this->drawStartX = _savedStartX;
        }

    }
}
}
