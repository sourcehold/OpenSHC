#include "../SaveLoadMap.func.hpp"

#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_ButtonH.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace SaveLoadMap {

            using OpenSHC::WindowsHelper::Enums::BOOLEnum;

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00492DC0
            // FUNCTION: STRONGHOLDCRUSADER 0x00492C60
            void MenuItemRenderFunction_SaveLoadMap_Scrollbar(
                int param_1, int thumbYPos, int param_3, int thumbHeight, BOOLEnum isDragged)
            {
                DAT_PencilRenderCore.drawScrollbar(
                    DAT_ButtonX, DAT_ButtonY, DAT_ButtonH, thumbYPos, isDragged, thumbHeight, 0);
            }

        }
    }
}
}
