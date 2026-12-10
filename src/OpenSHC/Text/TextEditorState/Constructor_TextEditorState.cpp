#include "../TextEditorState.func.hpp"

#include "OpenSHC/OS.func.hpp"

#include "OpenSHC/Globals/DAT_UserHelpDefinedData.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADER 0x0045F130
    TextEditorState::TextEditorState()
    {
        this->isDialogStateInitialized = 0;
        this->helpDialogVariant = 0;
        this->field_0x23960 = 0;
        this->helpDialogSubMode = 0;
        this->useAlternateHelpTab = 0;
        this->customHelpTextLength = 0;
        this->pendingTokenTypeToSkip = 0;
        this->useWideHelpLayout = 0;

        MACRO_CALL_MEMBER(TextEditorState_Func::resetHelpStateFields, this)();

        this->DAT_PointerToTemporaryTextMemory = (LPWSTR)MACRO_CALL(OS_Func::_malloc)(40000);
        this->customTextMaxLength = -1;

        // FIXME:: Requires a finishing zero case, or it will not set the counter
        for (int counter = 0; counter < 500; ++counter) {
            if (strlen(DAT_UserHelpDefinedData::instance.HelpSections[counter])) {
                continue;
            }
            this->counter = counter;
            break;
        }

        for (int i = 0; i < 20; ++i) {
            this->intArray1[i] = 0;
        }
    }

    // The original linker folds this into AlphaAndButtonSurface::~AlphaAndButtonSurface (0x0045D0B0), whose code is
    // identical: both free the buffer at offset 0.
    // FUNCTION: STRONGHOLDCRUSADER 0x0045D0B0 FOLDED
    TextEditorState::~TextEditorState()
    {
        if (this->DAT_PointerToTemporaryTextMemory != NULL) {
            MACRO_CALL(OpenSHC::OS_Func::_free_base)(this->DAT_PointerToTemporaryTextMemory);
        }
    }

}
}
