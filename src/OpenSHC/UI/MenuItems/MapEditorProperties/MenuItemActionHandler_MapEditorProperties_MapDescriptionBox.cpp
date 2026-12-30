#include "../MapEditorProperties.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Text/TextEditorState.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/Text/TextArrayIndexType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_TextEditorState.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"
#include "OpenSHC/Globals/INT_00b95f68.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0042EE20
        // FUNCTION: STRONGHOLDCRUSADER 0x0042EDF0
        void MapEditorProperties::MenuItemActionHandler_MapEditorProperties_MapDescriptionBox(int unused)
        {
            if (!DAT_GameCore.U2_mapType_singleOrMulti || !DAT_GameCore.mapLoadedForEditor
                || DAT_MenuTextInputState.currentModalDialog != UI::Enums::MMT_NO_MENU
                || DAT_MenuModalComposition1.activeModalDialogID != UI::Enums::MMT_NONE) {
                return;
            }
            INT_00b95f68 = TRUE;
            if (DAT_GameCore.showTextMessageInsteadOfEdit) {
                return;
            }
            DAT_UserTextHandlerState.resetToTextIndex(Text::TAIT_NINE__FILTER_B);
            // the maximum and the length the editor gets count the characters of the 1000-byte buffer, which is
            // cleared whole
            DAT_TextEditorState.customTextMaxLength = TCHAR_COUNT(sizeof(DAT_GameCore.temporaryTextBufferOfSize1000));
            DAT_TextEditorState.openMapDescriptionEditorDialog(0);
#ifdef UNICODE
            DAT_TextEditorState.setCustomHelpText(DAT_GameCore.temporaryTextBufferOfSize1000, 499);
#else
            DAT_TextEditorState.setCustomHelpText(DAT_GameCore.temporaryTextBufferOfSize1000, 999);
#endif
            OS::_memset(DAT_GameCore.temporaryTextBufferOfSize1000, 0,
                sizeof(DAT_GameCore.temporaryTextBufferOfSize1000));
            DAT_GameCore.descriptionUseStringTable = FALSE;
        }

    }
}
}
