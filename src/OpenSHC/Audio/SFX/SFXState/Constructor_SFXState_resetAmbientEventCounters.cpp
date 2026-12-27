#include "../SFXState.func.hpp"

namespace OpenSHC {
namespace Audio {
    namespace SFX {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0044A280
        // FUNCTION: STRONGHOLDCRUSADER 0x0044A050
        void SFXState::Constructor_SFXState_resetAmbientEventCounters()
        {
            for (int i = 0; i < 10; ++i) {
                this->ambientEventCounters[i][1] = 0;
                this->ambientEventCounters[i][0] = 0;
            }
        }

    }
}
}
