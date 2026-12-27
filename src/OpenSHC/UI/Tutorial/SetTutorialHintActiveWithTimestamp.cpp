#include "../Tutorial.func.hpp"

#include "OpenSHC/Globals/DWORD_00df5568.hpp"
#include "OpenSHC/Globals/INT_00df5564.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004BC8E0
    // FUNCTION: STRONGHOLDCRUSADER 0x004BC770
    void Tutorial::SetTutorialHintActiveWithTimestamp()
    {
        INT_00df5564 = 1;
        DWORD_00df5568 = timeGetTime();
    }

}
}
