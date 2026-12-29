#include "../SaveLoadMap.func.hpp"

#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x00493240
        // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x00493240
        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00492DF0
        // FUNCTION: STRONGHOLDCRUSADER 0x00492C90
        void SaveLoadMap::MenuItemRenderFunction_SaveLoadMap_TableContent(int row)
        {
            DAT_PencilRenderCore.drawTableCellBackground(
                row == DAT_MenuTextInputState.menuLoadGameRelativeSelectionIndex, row, 0);
            if (DAT_MenuTextInputState.menuLoadGameRelativeSelectionOffset + row
                >= DAT_MenuTextInputState.fileListEntryCount) {
                return;
            }
            int const mapIndex
                = DAT_MenuTextInputState
                      .DAT_ArrayOfMapIndices[DAT_MenuTextInputState.menuLoadGameRelativeSelectionOffset + row];
            // the file's DOS time stamp: day, month, two-digit year, hour, minute
            // the game reads it here, before the calls below
            int const fileTime = DAT_ResourceManager.mapFileTimes[mapIndex];
            uint color;
            if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY
                && DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER
                && DAT_MenuTextInputState.DAT_ArrayOfMapIndices2[mapIndex - 1] == 0) {
                // outside solitary and skirmish, a file with flag 0 is greyed out (SaveLoadMap_Buttons won't load it)
                color = OpenSHC::Rendering::Colors::COL_7F7F7F;
            } else if (row == DAT_MenuTextInputState.menuLoadGameRelativeSelectionIndex
                || DAT_ButtonCurrentlyInteracting) {
                color = OpenSHC::Rendering::Colors::COL_CCFAFF;
            } else {
                color = OpenSHC::Rendering::Colors::COL_C2F0EB;
            }
            // the game reads the position and the name before it sets field_0x30
            int const textY = DAT_ButtonY + 3;
            int const textX = DAT_ButtonX + 8;
            TCHAR* const mapName = DAT_ResourceManager.mapNames_getLoadedMapNameForIndex(mapIndex);
            DAT_TextManagerObject.isSingleLineMode = 1;
            DAT_TextManagerObject.renderMultilineText(mapName, textX, textY, 195, color, 18, 0);
            char dateText[32];
            // "%02d/%02d/%02d %02d:%02d"
#ifdef OPENSHC_CJK
            // the CJK versions write the year first
            OpenSHC::OS::_sprintf(dateText, s__02d_02d_02d__02d_02d_005a229c, (fileTime >> 25) - 20,
                (fileTime >> 21) & 15, (fileTime >> 16) & 31, (fileTime >> 11) & 31, (fileTime >> 5) & 63);
#else
            OpenSHC::OS::_sprintf(dateText, s__02d_02d_02d__02d_02d_005a229c, (fileTime >> 16) & 31,
                (fileTime >> 21) & 15, (fileTime >> 25) - 20, (fileTime >> 11) & 31, (fileTime >> 5) & 63);
#endif
            DAT_TextManagerObject.renderTextToScreen(
                dateText, DAT_ButtonX + 208, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT, color, 18, FALSE, 0);
        }

    }
}
}
