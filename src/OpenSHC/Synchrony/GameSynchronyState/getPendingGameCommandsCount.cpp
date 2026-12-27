#include "../GameSynchronyState.func.hpp"

#include "OpenSHC/Synchrony/GameCommandState.hpp"
#include "OpenSHC/Synchrony/GameCommandStateByte.hpp"

namespace OpenSHC {
namespace Synchrony {

    using Synchrony::GameCommandState;
    using Synchrony::GameCommandStateByte;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00480750
    // FUNCTION: STRONGHOLDCRUSADER 0x00480580
    int GameSynchronyState::getPendingGameCommandsCount()
    {
        int _pending = 0;
        for (int _command = this->gameCommandID; _command < 200; ++_command) {
            GameCommandStateByte _state = this->DAT_GameCommandArray[_command].processingState;
            if (_state != 0 && _state < Synchrony::GCS_PROCESSED) {
                ++_pending;
            }
        }
        return _pending;
    }

}
}
