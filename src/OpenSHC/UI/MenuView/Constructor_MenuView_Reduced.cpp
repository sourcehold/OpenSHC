#include "../MenuView.func.hpp"

#include "OpenSHC/Globals/DAT_MenuViewStackTop.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F43E0
    // FUNCTION: STRONGHOLDCRUSADER 0x004F4050
    MenuView::MenuView(MenuViewType menuType)
    {
        this->menuID = menuType;
        this->nextMenuViewPtr = DAT_MenuViewStackTop;
        DAT_MenuViewStackTop = this;
    }

}
}
