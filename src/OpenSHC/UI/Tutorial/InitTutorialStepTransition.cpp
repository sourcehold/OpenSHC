#include "../Tutorial.func.hpp"

#include "OpenSHC/Globals/DAT_00df5540.hpp"
#include "OpenSHC/Globals/DAT_00df5544.hpp"
#include "OpenSHC/Globals/DWORD_00df5548.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004BC760
    // FUNCTION: STRONGHOLDCRUSADER 0x004BC5F0
    void Tutorial::InitTutorialStepTransition(int transition)
    {
        DWORD_00df5548 = timeGetTime();
        DAT_00df5540 = transition;
        DAT_00df5544 = 1;
        if (transition == 1) {
            DAT_00df5544 = 31;
        }
    }

}
}
