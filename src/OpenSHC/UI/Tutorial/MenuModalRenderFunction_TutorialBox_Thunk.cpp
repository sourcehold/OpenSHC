#include "../Tutorial.func.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADER 0x004abd10
    void Tutorial::MenuModalRenderFunction_TutorialBox_Thunk(int x, int y, int width, int height)
    {
        OpenSHC::UI::Tutorial::MenuModalRenderFunction_TutorialBox(x, y, width, height);
    }

}
}
