#include "../Meta.func.hpp"

#include "OpenSHC/UI/Drawing/AlphaAndButtonSurface.func.hpp"

#include "OpenSHC/Globals/DAT_TextEditorState.hpp"

namespace OpenSHC {

// FUNCTION: STRONGHOLDCRUSADER 0x0059D780
void Meta::Destructor_TextEditorState()
{
    MACRO_CALL_MEMBER(UI::Drawing::AlphaAndButtonSurface_Func::freeMemory,
        (UI::Drawing::AlphaAndButtonSurface*)DAT_TextEditorState::ptr)();
}

}
