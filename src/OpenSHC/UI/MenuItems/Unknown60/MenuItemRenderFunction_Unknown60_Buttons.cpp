#include "../Unknown60.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/AlphaAndButtonSurface.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"

#include "OpenSHC/Globals/AlphaAndButtonSurfaceObj.hpp"
#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonW.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        inline static void renderGroupText(OpenSHC::DE::SHCDE::eTextSections section, int index, int x, int y,
            int alignment, unsigned int color, int fontSize, BOOL keepOffsetX, int blendStrength)
        {
            DAT_TextManagerObject.renderTextToScreen(DAT_TextManagerObject.getTextStringInGroupAtOffset(section, index),
                x, y, alignment, color, fontSize, keepOffsetX, blendStrength);
        }

        // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x00424CA0
        // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x00424CA0
        void Unknown60::MenuItemRenderFunction_Unknown60_Buttons(int button)
        {
            // the text of button 8 is in the main options, that of the quit button the "Quit" of the network menus
            OpenSHC::DE::SHCDE::eTextSections section = OpenSHC::DE::SHCDE::TEXT_MAINOPTIONS;
            if (button == -1) {
                section = OpenSHC::DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION;
                button = 3;
            }
            AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
            if (!DAT_ButtonCurrentlyInteracting) {
                renderGroupText(section, button, DAT_ButtonW / 2 + DAT_ButtonX, DAT_ButtonY + 6,
                    OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
                return;
            }
            renderGroupText(section, button, DAT_ButtonW / 2 + DAT_ButtonX, DAT_ButtonY + 6, OpenSHC::Text::TTA_CENTER,
                OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE, 0);
        }

    }
}
}
