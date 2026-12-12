#include "../Meta.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"

#include "OpenSHC/Globals/DAT_SFXState.hpp"

namespace OpenSHC {

// FUNCTION: STRONGHOLDCRUSADER 0x0059D630
void Meta::Destructor_SFXState()
{
    MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::Destructor_SFXState, DAT_SFXState::ptr)();
}

}
