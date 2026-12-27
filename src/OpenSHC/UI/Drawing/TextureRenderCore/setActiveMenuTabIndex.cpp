#include "../TextureRenderCore.func.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00455110
        // FUNCTION: STRONGHOLDCRUSADER 0x00454EE0
        void TextureRenderCore::setActiveMenuTabIndex(int indexToSetToMinusOne)
        {
            this->activeMenuTabIndex = indexToSetToMinusOne + 1;
        }

    }
}
}
