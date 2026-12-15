#include "../Tutorial.func.hpp"

#include "OpenSHC/Globals/DAT_TutorialCurrentStep.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADER 0x004BC620
    undefined4 __cdecl Tutorial::GetCurrentTutorialStep() { return DAT_TutorialCurrentStep::instance; }

}
}
