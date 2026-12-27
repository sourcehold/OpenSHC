#include "../TextEditor.func.hpp"

#include "OpenSHC/Text/TextEditorState.func.hpp"

#include "OpenSHC/Globals/DAT_TextEditorState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {
        namespace TextEditor {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AACB0
            // FUNCTION: STRONGHOLDCRUSADER 0x004AAB40
            void MenuModalRenderFunction_TextEditor(int x, int y, int width, int height)
            {
                DAT_TextEditorState.setTextRenderingLogic();
            }

        }
    }
}
}
