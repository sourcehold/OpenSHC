// disable deprecation warnings for strcpy and strcat
#pragma warning(disable : 4996)

#include "../LoadMap.func.hpp"

#include "OpenSHC/IO/FilePackager.func.hpp"
#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/IO/FileResourceType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/FilePackagerObj.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004931B0
        // FUNCTION: STRONGHOLDCRUSADER 0x00493050
        void LoadMap::ReadSelectedFileHeaderForPreview()
        {
            int const listIndex = DAT_MenuTextInputState.menuLoadGameRelativeSelectionIndex
                + DAT_MenuTextInputState.menuLoadGameRelativeSelectionOffset;
            if (listIndex == -1 || DAT_MenuTextInputState.previewedListIndex == listIndex) {
                return;
            }
            DAT_MenuTextInputState.previewedListIndex = listIndex;
            // The original copies the name and appends the extension inline, so the macros are used here.
            TCHAR fileName[OPENSHC_FILE_NAME_BUFFER_LENGTH]; // the size of the original's buffer
            _tcscpy(fileName,
                DAT_ResourceManager.mapNames_getLoadedMapNameForIndex(
                    DAT_MenuTextInputState.DAT_ArrayOfMapIndices[listIndex]));
            if (DAT_GameCore.currentMenuViewType == UI::Enums::MVT_UNUSED_CREATE_SIEGE) {
                // ".tmp"
                _tcscat(fileName, TEXT(S__TMP_005A75A8));
                DAT_ResourceManager.resolveResourceFileName(IO::FRT_MAPS, fileName);
            } else if (DAT_GameCore.currentMenuViewType != UI::Enums::MVT_CUSTOM_SCENARIOS) {
                // saved games; custom scenarios (.map) come last, as in the original
                if (DAT_GameSynchronyState.currentGameMode == Game::GM_SOLITARY
                    || DAT_GameSynchronyState.currentGameMode == Game::GM_SKIRMISH_SINGLE_PLAYER) {
                    // ".sav"
                    _tcscat(fileName, TEXT(S__SAV_005A75A0));
                } else {
                    // ".msv"
                    _tcscat(fileName, TEXT(S__MSV_005A7498));
                }
                DAT_ResourceManager.resolveResourceFileName(IO::FRT_SAVES, fileName);
            } else {
                // ".map"
                _tcscat(fileName, TEXT(S__MAP_005A2294));
                DAT_ResourceManager.resolveResourceFileName(IO::FRT_MAPS, fileName);
            }
            FilePackagerObj.readMapHeader(TRUE);
        }

    }
}
}
