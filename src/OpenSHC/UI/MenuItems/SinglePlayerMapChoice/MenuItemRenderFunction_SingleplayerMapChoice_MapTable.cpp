#include "../SinglePlayerMapChoice.func.hpp"

#include "OpenSHC/Global.func.hpp"
#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_ButtonBackgroundBlendStrength.hpp"
#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapMissionType.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADER 0x0042D9A0
        void SinglePlayerMapChoice::MenuItemRenderFunction_SingleplayerMapChoice_MapTable(int row)
        {
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            DAT_PencilRenderCore.drawTableCellBackground(
                row == DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected, row, DAT_ButtonBackgroundBlendStrength);
            if (DAT_GameSynchronyState.DAT_MapSelectionScrollOffset + row
                < DAT_GameSynchronyState.DAT_MapSelectionTotalNumber) {
                uint color;
                if (row == DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected) {
                    color = OpenSHC::Rendering::Colors::COL_CCFAFF;
                } else {
                    color = OpenSHC::Rendering::Colors::COL_C2F0EB;
                    if (DAT_ButtonCurrentlyInteracting) {
                        color = OpenSHC::Rendering::Colors::COL_CCFAFF;
                    }
                }
                int nameWidth;
                if (DAT_MapMissionType == 2) {
                    nameWidth = 230;
                } else {
                    nameWidth = 370;
                }
                int textShift;
                if (DAT_MapMissionType != 0) {
                    textShift = 5;
                    if (DAT_MenuTextInputState.arrayOfMapEndInt2[DAT_MenuTextInputState
                                .DAT_ArrayOfMapIndices[DAT_GameSynchronyState.DAT_MapSelectionScrollOffset + row]]
                        == 0) {
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2,
                            727, DAT_ButtonX + 6, DAT_ButtonY + 3, DAT_ButtonBackgroundBlendStrength);
                    } else {
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2,
                            124, DAT_ButtonX + 1, DAT_ButtonY + 4, DAT_ButtonBackgroundBlendStrength);
                    }
                } else {
                    textShift = -16;
                }
                TCHAR* const loadedName = DAT_ResourceManager.mapNames_getLoadedMapNameForIndex(DAT_MenuTextInputState
                        .DAT_ArrayOfMapIndices[DAT_GameSynchronyState.DAT_MapSelectionScrollOffset + row]);
                int descriptionGroup;
                TCHAR* const mapName = OpenSHC::Global::GetStringBasedOnHardcodedMaps(loadedName, &descriptionGroup);
                // the fades go through locals as in the original: inlining them loses the match
                int const nameFade = (DAT_ButtonBackgroundBlendStrength - 32) * 32;
                DAT_TextManagerObject.isSingleLineMode = 1;
                DAT_TextManagerObject.renderMultilineText(
                    mapName, DAT_ButtonX + 24 + textShift, DAT_ButtonY + 3, nameWidth, color, 18, nameFade / 32 + 32);
                // fixme: the original reads the load-game list's scroll offset here, not DAT_MapSelectionScrollOffset
                // the file's DOS time stamp: day, month, two-digit year, hour, minute
                int const fileTime = DAT_ResourceManager.mapFileTimes[DAT_MenuTextInputState
                        .DAT_ArrayOfMapIndices[DAT_MenuTextInputState.menuLoadGameRelativeSelectionOffset + row]];
                // "%02d/%02d/%02d %02d:%02d"
                char dateText[32];
#ifdef OPENSHC_CJK
                // the CJK versions write the year first
                OpenSHC::OS::_sprintf(dateText, S__02D_02D_02D__02D_02D_005A229C, (fileTime >> 25) - 20,
                    (fileTime >> 21) & 15, (fileTime >> 16) & 31, (fileTime >> 11) & 31, (fileTime >> 5) & 63);
#else
                OpenSHC::OS::_sprintf(dateText, S__02D_02D_02D__02D_02D_005A229C, (fileTime >> 16) & 31,
                    (fileTime >> 21) & 15, (fileTime >> 25) - 20, (fileTime >> 11) & 31, (fileTime >> 5) & 63);
#endif
                int const dateFade = (DAT_ButtonBackgroundBlendStrength - 32) * 32;
                DAT_TextManagerObject.renderTextToScreen(dateText, DAT_ButtonX + 308, DAT_ButtonY + 3,
                    OpenSHC::Text::TTA_LEFT, color, 18, FALSE, dateFade / 32 + 32);
            }
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
        }

    }
}
}
