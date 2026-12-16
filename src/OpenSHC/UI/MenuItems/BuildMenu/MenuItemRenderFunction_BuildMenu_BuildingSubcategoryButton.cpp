#include "../BuildMenu.func.hpp"

#include "OpenSHC/Map/MapPropertiesState.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"

#include "OpenSHC/Globals/DAT_ButtonUnknownZero.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace BuildMenu {

            // FUNCTION: STRONGHOLDCRUSADER 0x00466920
            void MenuItemRenderFunction_BuildMenu_BuildingSubcategoryButton(int buildingType, ...)
            {
                if (DAT_MapPropertiesState.isMercRecruitableForBuildingType(buildingType) != 0) {
                    OpenSHC::UI::MenuItems::General::
                        MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface();
                    DAT_ButtonUnknownZero = 0;
                    return;
                }
                DAT_ButtonUnknownZero = 1;
            }

        }
    }
}
}
