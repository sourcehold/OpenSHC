#include "../TextEditorState.func.hpp"

#include "OpenSHC/Text/TextEditorState.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"

#include "OpenSHC/Globals/DAT_00df2964.hpp"
#include "OpenSHC/Globals/DAT_00df296c.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"
#include "OpenSHC/Globals/INT_00df2968.hpp"
#include "OpenSHC/Globals/INT_00df2970.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00461C20
    // FUNCTION: STRONGHOLDCRUSADER 0x00461A20
    void TextEditorState::openBuildingHelpDialog(int sectionId)
    {
        if (!this->isDialogStateInitialized) {
            this->isDialogStateInitialized = TRUE;
            this->helpDialogVariant = 1;
            this->useInGameHelpHandler = 0;
            this->helpDialogSubMode = 0;
            this->useAlternateHelpTab = 0;
            this->isCustomTextMode = 0;
            DAT_UserTextHandlerState.inputBufferIndex = 0;
            this->helpContentScrollX = 0;
            this->helpContentScrollY = 0;
        } else if (sectionId == this->currentHelpSectionID) {
            return;
        }

        this->activeHelpHotspotIndex = 0;
        if (sectionId == -1) {
            this->closeHelpDialogAndReturnToMenu();
            return;
        }

        this->isTextHelpDialogMode = 1;
        DAT_MenuModalComposition1.activateModalDialog(UI::Enums::MMT_BUILDING_HELP_TEXT, FALSE);

        int modalX;
        int modalY;
        int modalWidth;
        int modalHeight;
        DAT_MenuModalComposition1.fillWithMenuModalDimensions(&modalX, &modalY, &modalWidth, &modalHeight);
        // Likely also some rect structure
        DAT_00df2964 = 15;
        DAT_00df296c = 13;
        INT_00df2968 = 60;
        INT_00df2970 = 65;
        this->dialogX = modalX;
        this->dialogY = modalY;
        this->dialogWidth = modalWidth;
        this->dialogHeight = modalHeight;

        int const dialogContentX = this->dialogX + DAT_00df2964;
        int const dialogContentY = this->dialogY + DAT_00df296c;
        int const dialogContentHeight = this->dialogHeight - INT_00df2970;
        int const dialogContentWidth = this->dialogWidth - INT_00df2968;
        this->dialogContentX = dialogContentX;
        this->dialogContentY = dialogContentY;
        this->dialogContentWidth = dialogContentWidth;
        this->dialogContentHeight = dialogContentHeight;

        for (int i = 28; i >= 0; --i) {
            this->helpSectionHistoryStack[i + 1] = this->helpSectionHistoryStack[i];
        }
        this->helpSectionHistoryStack[0] = this->currentHelpSectionID;

        this->currentHelpSectionID = sectionId;
        this->helpContentScrollOffsetY = 0;
        this->loadAndLayoutHelpContent();
    }

}
}
