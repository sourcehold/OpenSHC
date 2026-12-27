#include "../MenuViews.func.hpp"

#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MenuViewStackTop.hpp"
#include "OpenSHC/Globals/DAT_MenuView_TriggerPrepare.hpp"
#include "OpenSHC/Globals/DAT_UIDragDropDefinedData.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F65A0
    // FUNCTION: STRONGHOLDCRUSADER 0x004F6210
    void MenuViews::RenderCurrentMenuView()
    {
        for (MenuView* menuView = DAT_MenuViewStackTop; menuView != NULL; menuView = menuView->nextMenuViewPtr) {
            if (DAT_GameCore.currentMenuViewType != menuView->menuID) {
                continue;
            }
            if (menuView->menuID == UI::Enums::MVT_NO_VIEW) {
                if (DAT_UIDragDropDefinedData.MenuView_TriggerInitial) {
                    OpenSHC::UI::MenuViews::RenderNoViewsFoundWarning();
                }
            } else {
                if (DAT_MenuView_TriggerPrepare) {
                    menuView->prepare();
                }
                if (DAT_UIDragDropDefinedData.MenuView_TriggerInitial || DAT_MenuView_TriggerPrepare) {
                    menuView->doInitial();
                }
                menuView->doEveryFrame();
            }
        }
        DAT_UIDragDropDefinedData.MenuView_TriggerInitial = FALSE;
        DAT_MenuView_TriggerPrepare = FALSE;
    }

}
}
