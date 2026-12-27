#include "../TextEditorState.func.hpp"

#include "OpenSHC/OS.func.hpp"

namespace OpenSHC {
namespace Text {

    // The original linker folds this into AlphaAndButtonSurface::~AlphaAndButtonSurface (0x0045D0B0), whose code is
    // identical: both free the buffer at offset 0. The linker keeps this copy (/OPT:ICF), so it goes there.
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004631F0 FOLDED
    // FUNCTION: STRONGHOLDCRUSADER 0x0045D0B0 FOLDED
    TextEditorState::~TextEditorState()
    {
        if (this->helpTextBuffer != NULL) {
            OpenSHC::OS::_free_base(this->helpTextBuffer);
        }
    }

}
}
