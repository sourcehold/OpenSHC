#include "../TutorialBox.func.hpp"

#include "OpenSHC/UI/Tutorial.func.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {

        // FUNCTION: STRONGHOLDCRUSADER 0x004abd10
        void TutorialBox::MenuModalRenderFunction_TutorialBox_Thunk(int x, int y, int width, int height)
        {
            MACRO_CALL(OpenSHC::UI::Tutorial_Func::MenuModalRenderFunction_TutorialBox)(x, y, width, height);
        }

    }
}
}
