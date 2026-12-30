#include "../LobbyMenu.func.hpp"

#include "OpenSHC/Global.func.hpp"
#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/COL_VERY_SOFT_YELLOW.hpp"
#include "OpenSHC/Globals/DAT_00b960f4.hpp"
#include "OpenSHC/Globals/DAT_ButtonBackgroundBlendStrength.hpp"
#include "OpenSHC/Globals/DAT_ButtonH.hpp"
#include "OpenSHC/Globals/DAT_ButtonW.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00428620
        // FUNCTION: STRONGHOLDCRUSADER 0x004285F0
        void LobbyMenu::MenuItemRenderFunction_LobbyMenu_MapDesc(int buttonID)
        {
            if (OpenSHC::UI::MenuItems::LobbyMenu::AModalDialogIsActiveButIsNotQuitting()) {
                return;
            }
            int const x = DAT_ButtonX;
            int const y = DAT_ButtonY;
            // the box, its outline and the scroll bar's column. The edges are declared right, left, top, bottom: in the
            // order bottom, top, left, right, their registers differ from the original's
            {
                int const right = DAT_ButtonW + x + 101;
                int const left = x - 110;
                int const top = y + 3;
                int const bottom = DAT_ButtonH + y + 122;
                // written the long way round, as the original computes them (for the texts it is the strength itself)
                DAT_PencilRenderCore.drawBlendedBlackBox(
                    left, top, right - 20, bottom, (DAT_ButtonBackgroundBlendStrength - 32) * 16 / 32 + 32);
                // the lines only once the menu is fully blended in: the outline, then the column and its two squares
                if (DAT_ButtonBackgroundBlendStrength == 0) {
                    DAT_PencilRenderCore.drawLine(
                        left - 1, top - 1, right + 1, top - 1, COL_VERY_SOFT_YELLOW.shortValue);
                    DAT_PencilRenderCore.drawLine(
                        left - 1, bottom + 1, right + 1, bottom + 1, COL_VERY_SOFT_YELLOW.shortValue);
                    DAT_PencilRenderCore.drawLine(left - 1, top, left - 1, bottom, COL_VERY_SOFT_YELLOW.shortValue);
                    DAT_PencilRenderCore.drawLine(right + 1, top, right + 1, bottom, COL_VERY_SOFT_YELLOW.shortValue);
                    DAT_PencilRenderCore.drawLine(right - 20, top, right - 20, bottom, COL_VERY_SOFT_YELLOW.shortValue);
                    DAT_PencilRenderCore.drawLine(
                        right - 20, top + 20, right, top + 20, COL_VERY_SOFT_YELLOW.shortValue);
                    DAT_PencilRenderCore.drawLine(
                        right - 20, bottom - 20, right, bottom - 20, COL_VERY_SOFT_YELLOW.shortValue);
                }
            }
            if (DAT_GameSynchronyState.DAT_MapSelectionTotalNumber == 0
                || DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected == -1) {
                return;
            }
            DAT_TextureRenderCoreObject.setScreenMenuSurfaceHeightRange(y + 7, DAT_ButtonH + y + 121);
            // the host shows the selected map, a guest the map the host chose. The lookup and the title are written in
            // both arms, and the title's x at each use: written once, or x - 100 in a local, the match is lost
            if (DAT_GameSynchronyState.isHost) {
                // the lookup's second result, which is not used. Declared in each arm: at function scope its address
                // stays live to the end and the last call is no longer a tail jump; with a value it gets a store
                int descriptionGroup;
                // the file name and the title are locals: written into the calls that use them, the match is lost
                TCHAR* const fileName = DAT_ResourceManager.mapNames_getLoadedMapNameForIndex(
                    DAT_MenuTextInputState.DAT_ArrayOfMapIndices[DAT_GameSynchronyState.DAT_MapSelectionScrollOffset
                        + DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected]);
                TCHAR* const title = OpenSHC::Global::GetStringBasedOnHardcodedMaps(fileName, &descriptionGroup);
                DAT_TextManagerObject.renderTextToScreen(title, x - 100, y - DAT_00b960f4 - 8, OpenSHC::Text::TTA_LEFT,
                    OpenSHC::Rendering::Colors::COL_C2F0EB, 19, FALSE,
                    (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32);
            } else {
                int descriptionGroup;
                TCHAR* const title
                    = OpenSHC::Global::GetStringBasedOnHardcodedMaps(DAT_GameSynchronyState.mapName, &descriptionGroup);
                DAT_TextManagerObject.renderTextToScreen(title, x - 100, y - DAT_00b960f4 - 8, OpenSHC::Text::TTA_LEFT,
                    OpenSHC::Rendering::Colors::COL_C2F0EB, 19, FALSE,
                    (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32);
            }
            // "-"
            DAT_TextManagerObject.renderTextToScreen(s___005a2280, x - 94, y - DAT_00b960f4 - 8,
                OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 19, TRUE,
                (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32);
            // "Unbalanced" (412) or "Balanced" (411)
            if (DAT_GameCore.savedMapBalance != 0) {
                DAT_TextManagerObject.renderTextFromTextGroup(OpenSHC::DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 412, x - 88,
                    y - DAT_00b960f4 - 8, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 19, TRUE,
                    (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32);
            } else {
                DAT_TextManagerObject.renderTextFromTextGroup(OpenSHC::DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 411, x - 88,
                    y - DAT_00b960f4 - 8, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 19, TRUE,
                    (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32);
            }
            // the description: the map's own text, or one from the string table
            if (!DAT_GameCore.mapDescUseStringTable) {
#ifdef OPENSHC_LOCALIZED
                // the language versions leave out a description that begins with these three characters; the skip
                // goes to the end's call, which the original shares with the string table's description
                if (DAT_GameCore.mapDescription[0] == 0x3f00 && DAT_GameCore.mapDescription[1] == 0x3f3f
                    && DAT_GameCore.mapDescription[2] == 0x9b3f) {
                    goto done;
                }
                DAT_TextManagerObject.renderMultilineText(DAT_GameCore.mapDescription, x - 100,
                    y - DAT_00b960f4 + 11, DAT_ButtonW + 170, OpenSHC::Rendering::Colors::COL_C2F0EB, 19,
                    (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32);
#else
                DAT_TextManagerObject.renderMultilineText(DAT_GameCore.mapDescription, x - 100, y - DAT_00b960f4 + 11,
                    DAT_ButtonW + 170, OpenSHC::Rendering::Colors::COL_C2F0EB, 19,
                    (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32);
#endif
                DAT_TextureRenderCoreObject.setScreenMenuSurfaceHeightRangeToResolution();
                return;
            }
            if (DAT_GameCore.mapDescUseStringTableIndex != 0) {
                DAT_TextManagerObject.renderMultilineTextFromTextGroup(OpenSHC::DE::SHCDE::TEXT_MAP_NAMES,
                    DAT_GameCore.mapDescUseStringTableIndex, x - 100, y - DAT_00b960f4 + 11, DAT_ButtonW + 170,
                    OpenSHC::Rendering::Colors::COL_C2F0EB, 19,
                    (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32);
            }
#ifdef OPENSHC_LOCALIZED
        done:
#endif
            DAT_TextureRenderCoreObject.setScreenMenuSurfaceHeightRangeToResolution();
        }

    }
}
}
