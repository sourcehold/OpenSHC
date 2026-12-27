#include "../SelectCrusade.func.hpp"

#include "OpenSHC/UI/MenuItems/ButtonRenderers.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_HighlightedSkirmishType.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace SelectCrusade {

            using OpenSHC::WindowsHelper::Enums::BOOLEnum;

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0042C090
            // FUNCTION: STRONGHOLDCRUSADER 0x0042C060
            void MenuItemRenderFunction_SelectCrusade_Main(int skirmishType)
            {
                if (skirmishType == -1) {
                    DAT_HighlightedSkirmishType = 0;
                }
                if (DAT_ButtonCurrentlyInteracting != FALSE) {
                    DAT_HighlightedSkirmishType = skirmishType;
                }
                OpenSHC::UI::MenuItems::ButtonRenderers::
                    MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface();
            }

        }
    }
}
}
