#include "../TextEditorState.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuView_TriggerPrepare.hpp"
#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0045F440
    // FUNCTION: STRONGHOLDCRUSADER 0x0045F240
    void TextEditorState::closeHelpDialogAndReturnToMenu()
    {
        if (!this->isDialogStateInitialized) {
            return;
        }
        this->resetHelpStateFields();
        this->isDialogStateInitialized = 0;

        if (this->isCustomTextMode) {
            DAT_MenuModalComposition1.activateModalDialog(UI::Enums::MMT_NONE, FALSE);
            for (int i = 0; i < 20; ++i) {
                this->intArray1[i] = 0;
            }
            if (this->customHelpTextPointer) {
                if (!this->isCustomHelpTextWide) {
                    DAT_WideCharMultiByteState.wideCharToMultiByteWithSize(
                        this->customHelpTextPointer, this->helpTextBuffer, this->customHelpTextBufferSize);
                } else {
                    OS::_wcsncpy(
                        (wchar_t*)this->customHelpTextPointer, this->helpTextBuffer, this->customHelpTextBufferSize);
                }
            }
            DAT_MenuView_TriggerPrepare = TRUE;

        } else if (this->helpDialogVariant == 0) {

            if (this->savedMenuViewType == UI::Enums::MVT_BUILD_MENU) {
                DAT_GameCore.buildmenuMenuTabToSwitchTo.tabType = this->savedActiveMenuTab;
                DAT_GameCore.switchToMenuView((UI::Enums::MenuViewType)this->savedMenuViewType, 0);

            } else if (this->savedMenuViewType == UI::Enums::MVT_MAP_EDITOR_LANDSCAPING) {
                DAT_GameCore.landscapingmenuMenuTabToSwitchTo.buildMenuTab = this->savedActiveMenuTab;
                DAT_GameCore.switchToMenuView((UI::Enums::MenuViewType)this->savedMenuViewType, 0);

            } else if (this->savedMenuViewType == UI::Enums::MVT_BUILDING_AND_STATUS_MENU) {
                DAT_GameCore.buildingandstatusmenuMenuTabToSwitchTo = this->savedActiveMenuTab;
                DAT_GameCore.switchToMenuView((UI::Enums::MenuViewType)this->savedMenuViewType, 0);

            } else {
                DAT_GameCore.menuTabToSwitchTo.tabType = this->savedActiveMenuTab;
                DAT_GameCore.switchToMenuView((UI::Enums::MenuViewType)this->savedMenuViewType, 0);
            }

        } else {
            DAT_MenuModalComposition1.activateModalDialog(UI::Enums::MMT_NONE, FALSE);
            for (int i = 0; i < 20; ++i) {
                this->intArray1[i] = 0;
            }
        }

        this->helpDialogVariant = 0;
    }

}
}
