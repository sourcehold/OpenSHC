#include "../SaveLoadMap.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/AlphaAndButtonSurface.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"

#include "OpenSHC/Globals/AlphaAndButtonSurfaceObj.hpp"
#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonW.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00492BF0
        // FUNCTION: STRONGHOLDCRUSADER 0x00492A90
        void SaveLoadMap::MenuItemRenderFunction_SaveLoadMap_Buttons(int button)
        {
            // online, "Load" (2) reads "Launch" (38)
            if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY
                && DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER && button == 2) {
                button = 38;
            }
            // greyed out while no map is selected, and online for a map the handler refuses
            if ((button == 2 || button == 38)
                && ((DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY
                        && DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER
                        && DAT_MenuTextInputState.DAT_ArrayOfMapIndices2
                                [DAT_MenuTextInputState
                                        .DAT_ArrayOfMapIndices[DAT_MenuTextInputState.menuLoadGameRelativeSelectionIndex
                                            + DAT_MenuTextInputState.menuLoadGameRelativeSelectionOffset]
                                    - 1]
                            == 0)
                    || DAT_MenuTextInputState.menuLoadGameRelativeSelectionIndex == -1)) {
                DAT_ButtonCurrentlyInteracting = FALSE;
                AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                // y then x as locals, so the tails merge (in the call: quick_diff 0.9310 -> 0.6762; x first: 0.9195)
                int const textY = DAT_ButtonY + 7;
                int const textX = DAT_ButtonW / 2 + DAT_ButtonX;
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_GAME_OPTIONS, button),
                    textX, textY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_7F7F7F, 18, FALSE, 0);
                return;
            }
            // if/else keeps the arrows last, as the binary has them (early returns: quick_diff 0.9310 -> 0.8046)
            if (button >= 0) {
                // one call per colour, which MSVC merges (one call with a colour local: quick_diff 0.9310 -> 0.6458)
                if (!DAT_ButtonCurrentlyInteracting) {
                    AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                    int const textY = DAT_ButtonY + 7;
                    int const textX = DAT_ButtonW / 2 + DAT_ButtonX;
                    DAT_TextManagerObject.renderTextToScreen(DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                                 OpenSHC::DE::SHCDE::TEXT_GAME_OPTIONS, button),
                        textX, textY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
                } else {
                    AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                    int const textY = DAT_ButtonY + 7;
                    int const textX = DAT_ButtonW / 2 + DAT_ButtonX;
                    DAT_TextManagerObject.renderTextToScreen(DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                                 OpenSHC::DE::SHCDE::TEXT_GAME_OPTIONS, button),
                        textX, textY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE, 0);
                }
            } else if (button == -1) {
                // -1 is the list's up arrow, the other negative buttons its down arrow
                DAT_PencilRenderCore.renderScrollArrowButton(0, 0);
            } else {
                DAT_PencilRenderCore.renderScrollArrowButton(1, 0);
            }
        }

    }
}
}
