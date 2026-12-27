#include "../Tutorial.func.hpp"

#include "OpenSHC/Globals/DAT_00df5588.hpp"
#include "OpenSHC/Globals/DAT_00df558c.hpp"
#include "OpenSHC/Globals/INT_00df5574.hpp"
#include "OpenSHC/Globals/INT_00df557c.hpp"
#include "OpenSHC/Globals/INT_00df5580.hpp"
#include "OpenSHC/Globals/INT_00df5584.hpp"
#include "OpenSHC/Globals/INT_00df5590.hpp"
#include "OpenSHC/Globals/TUT_RotateMapHappened.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004BC830
    // FUNCTION: STRONGHOLDCRUSADER 0x004BC6C0
    void Tutorial::ResetTutorialActionTrackers()
    {
        INT_00df5574 = 0;
        TUT_RotateMapHappened = 0;
        INT_00df557c = 0;
        INT_00df5580 = 0;
        INT_00df5584 = 0;
        DAT_00df5588 = 0;
        DAT_00df558c = 0;
        INT_00df5590 = 0;
    }

}
}
