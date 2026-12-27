#include "../Credits.func.hpp"

#include "OpenSHC/Globals/DAT_00ed3124.hpp"
#include "OpenSHC/Globals/INT_00ed3120.hpp"

namespace OpenSHC {
namespace UI {
    namespace Credits {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D9600
        // FUNCTION: STRONGHOLDCRUSADER 0x004D9270
        void __cdecl SetActiveCreditsSequenceIndex(undefined4 sequenceIndex)
        {
            DAT_00ed3124 = sequenceIndex;
            INT_00ed3120 = 0;
        }

    }
}
}
