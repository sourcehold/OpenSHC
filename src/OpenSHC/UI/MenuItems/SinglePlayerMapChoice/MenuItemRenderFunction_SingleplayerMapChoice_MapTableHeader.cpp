#include "../SinglePlayerMapChoice.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"

#include "OpenSHC/Globals/DAT_ButtonBackgroundBlendStrength.hpp"
#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0042DBE0
        // FUNCTION: STRONGHOLDCRUSADER 0x0042DBB0
        void SinglePlayerMapChoice::MenuItemRenderFunction_SingleplayerMapChoice_MapTableHeader(int column)
        {
            int textIndex = -1;
            switch (column) {
            case 0:
                // "Name"
                textIndex = 27;
                break;
            case 1:
                // "Date"
                textIndex = 28;
                break;
            }
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            DAT_PencilRenderCore.drawTableCellBackground(
                DAT_ButtonCurrentlyInteracting, 1, DAT_ButtonBackgroundBlendStrength);
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            if (textIndex == -1) {
                return;
            }
            // one variable in two steps: as two const locals the compiler folds the * 32 / 32 away
            int blendStrength = (DAT_ButtonBackgroundBlendStrength - 32) * 32;
            blendStrength = blendStrength / 32 + 32;
            // y before x: x first loses the match
            int const textY = DAT_ButtonY + 3;
            int const textX = DAT_ButtonX + 8;
            if (!DAT_ButtonCurrentlyInteracting) {
                DAT_TextManagerObject.renderTextToScreen(DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                             OpenSHC::DE::SHCDE::TEXT_GAME_OPTIONS, textIndex),
                    textX, textY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE,
                    blendStrength);
                return;
            }
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_GAME_OPTIONS, textIndex),
                textX, textY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_FFFFFF, 18, FALSE,
                blendStrength);
        }

    }
}
}
