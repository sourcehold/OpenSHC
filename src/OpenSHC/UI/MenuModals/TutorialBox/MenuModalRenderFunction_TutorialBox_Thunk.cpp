#include "../TutorialBox.func.hpp"

#include "OpenSHC/UI/Tutorial.func.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004ABE80
        // FUNCTION: STRONGHOLDCRUSADER 0x004abd10
        void TutorialBox::MenuModalRenderFunction_TutorialBox_Thunk(int x, int y, int width, int height)
        {
            OpenSHC::UI::Tutorial::MenuModalRenderFunction_TutorialBox(x, y, width, height);
        }

    }
}
}
