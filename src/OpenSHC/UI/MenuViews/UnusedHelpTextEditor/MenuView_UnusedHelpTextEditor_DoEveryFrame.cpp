#include "../UnusedHelpTextEditor.func.hpp"

#include "OpenSHC/Text/TextEditorState.func.hpp"

#include "OpenSHC/Globals/DAT_TextEditorState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {
        namespace UnusedHelpTextEditor {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00440640
            // FUNCTION: STRONGHOLDCRUSADER 0x00440400
            void MenuView_UnusedHelpTextEditor_DoEveryFrame() { DAT_TextEditorState.renderHelpDialogIfOpen(); }

        }
    }
}
}
