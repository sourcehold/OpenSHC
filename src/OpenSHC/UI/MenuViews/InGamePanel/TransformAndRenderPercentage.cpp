#include "../InGamePanel.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Rendering/Enums/RenderTargetInt.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00433E60
        // FUNCTION: STRONGHOLDCRUSADER 0x00433C20
        void InGamePanel::TransformAndRenderPercentage(int xPos, int yPos, int valueUnk, BOOLEnum otherImageFlagUnk)
        {
            OpenSHC::Rendering::Enums::RenderTargetInt const previousDrawBuffer
                = DAT_TextureRenderCoreObject.drawBufferChoiceValue;
            int const displayedValue = (valueUnk * 4) / 100;
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            int imageID;
            if (displayedValue > 0) {
                imageID = 128;
            } else if (displayedValue != 0) {
                imageID = 130;
            } else {
                imageID = 129;
            }
            int yOffset;
            if (!otherImageFlagUnk) {
                imageID += 3;
                yOffset = 1;
            } else {
                yOffset = -4;
            }
            int color;
            if (displayedValue > 0) {
                color = OpenSHC::Rendering::Colors::COL_00FF00;
            } else if (displayedValue != 0) {
                color = OpenSHC::Rendering::Colors::COL_0000FF;
            } else {
                color = OpenSHC::Rendering::Colors::COL_B8EEFB;
            }
            DAT_TextManagerObject.renderPlusSignForNumbers = TRUE;
            DAT_TextManagerObject.renderNumberWithShadow(
                displayedValue, xPos - 2, yPos + 1, OpenSHC::Text::TTA_RIGHT, color, 0, 18, FALSE, 0);
            DAT_TextureRenderCoreObject.renderGM(
                OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, imageID, xPos, yOffset + yPos);
            DAT_TextManagerObject.renderPlusSignForNumbers = FALSE;
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = previousDrawBuffer;
        }

    }
}
}
