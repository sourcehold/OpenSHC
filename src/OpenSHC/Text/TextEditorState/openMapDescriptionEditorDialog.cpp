#include "../TextEditorState.func.hpp"

#include "OpenSHC/UI/MenuModalComposition.func.hpp"

#include "OpenSHC/Globals/DAT_00df2964.hpp"
#include "OpenSHC/Globals/DAT_00df296c.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"
#include "OpenSHC/Globals/INT_00df2968.hpp"
#include "OpenSHC/Globals/INT_00df2970.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x00462370
    // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x00462370
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00462190
    // FUNCTION: STRONGHOLDCRUSADER 0x00461F90
    void TextEditorState::openMapDescriptionEditorDialog(int sectionId)
    {
        if (!this->isDialogStateInitialized) {
            this->isDialogStateInitialized = TRUE;
            this->helpDialogVariant = 0;
            this->useInGameHelpHandler = FALSE;
            this->helpDialogSubMode = 0;
            this->useAlternateHelpTab = TRUE;
            this->isCustomTextMode = TRUE;
            DAT_UserTextHandlerState.inputBufferIndex = 0;
            this->helpContentScrollX = 0;
            this->helpContentScrollY = 0;
        }
        this->activeHelpHotspotIndex = 0;
        this->customHelpTextPointer = NULL;
        if (sectionId == -1) {
            this->closeHelpDialogAndReturnToMenu();
            return;
        }
        this->isTextHelpDialogMode = 0;
        DAT_MenuModalComposition1.activateModalDialog(UI::Enums::MMT_MAP_DESCRIPTION_EDITOR, FALSE);

        int modalX;
        int modalY;
        int modalWidth;
        int modalHeight;
        DAT_MenuModalComposition1.fillWithMenuModalDimensions(&modalX, &modalY, &modalWidth, &modalHeight);

        DAT_00df2964 = 10;
        DAT_00df296c = 10;
        INT_00df2968 = 45;
        INT_00df2970 = 53;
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

        this->currentHelpSectionID = -1;
        this->helpContentScrollOffsetY = 0;
        this->loadAndLayoutHelpContent();
    }

}
}
