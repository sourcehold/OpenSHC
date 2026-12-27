#include "../SFXState.func.hpp"

#include "OpenSHC/OS.func.hpp"

namespace OpenSHC {
namespace Audio {
    namespace SFX {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00449D50
        // FUNCTION: STRONGHOLDCRUSADER 0x00449B20
        SFXState::~SFXState()
        {
            if (!this->DAT_SoundFileNameArrayMemoryPointer) {
                return;
            }
            OS::_free_base(this->DAT_SoundFileNameArrayMemoryPointer);
        }

    }
}
}
