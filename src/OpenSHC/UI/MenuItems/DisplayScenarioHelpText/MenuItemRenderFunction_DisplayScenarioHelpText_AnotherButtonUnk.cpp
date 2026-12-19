#include "../DisplayScenarioHelpText.func.hpp"

#include "OpenSHC/UI/MenuItems/ButtonRenderers.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"

#include "OpenSHC/Globals/DAT_TextEditorState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace DisplayScenarioHelpText {

            // FUNCTION: STRONGHOLDCRUSADER 0x0045F120
            void MenuItemRenderFunction_DisplayScenarioHelpText_AnotherButtonUnk(int param_1, ...)
            {
                if (DAT_TextEditorState.helpSectionHistoryStack[0] != -1) {
                    OpenSHC::UI::MenuItems::ButtonRenderers::
                        MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface();
                }
            }

        }
    }
}
}
