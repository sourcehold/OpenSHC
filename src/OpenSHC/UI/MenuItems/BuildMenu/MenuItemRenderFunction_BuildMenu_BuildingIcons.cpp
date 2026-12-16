#include "../BuildMenu.func.hpp"

#include "OpenSHC/Map/MapPropertiesState.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_ButtonUnknownZero.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace BuildMenu {

            using OpenSHC::Map::MappersEnum;
            using OpenSHC::WindowsHelper::Enums::BOOLEnum;

            // FUNCTION: STRONGHOLDCRUSADER 0x004668F0
            void MenuItemRenderFunction_BuildMenu_BuildingIcons(int mapper, ...)
            {
                if (DAT_MapPropertiesState.isMapperAvailable((MappersEnum)mapper) != FALSE) {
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
