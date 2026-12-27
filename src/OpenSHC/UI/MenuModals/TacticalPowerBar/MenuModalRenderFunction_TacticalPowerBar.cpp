#include "../TacticalPowerBar.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"

#include "OpenSHC/Globals/COL_BLACK.hpp"
#include "OpenSHC/Globals/COL_VERY_SOFT_YELLOW.hpp"
#include "OpenSHC/Globals/COL_WHITE.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TacticalPowersHelpTextDisplayBool.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DA140
        // FUNCTION: STRONGHOLDCRUSADER 0x004D9DB0
        void TacticalPowerBar::MenuModalRenderFunction_TacticalPowerBar(int x, int y, int width, int height)
        {
            int barFillHeight
                = (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].tacticalPowersBarLevel
                      * 308)
                / 7000;
            DAT_PencilRenderCore.drawColorBox(x + 40, y - 10, x + 45, y + 302, COL_BLACK.shortValue);
            DAT_PencilRenderCore.drawBorderBox(x + 40, y - 10, x + 45, y + 302, COL_VERY_SOFT_YELLOW.shortValue);
            DAT_PencilRenderCore.drawColorBox(x + 42, y - barFillHeight + 300, x + 43, y + 300, COL_WHITE.shortValue);
            if (DAT_TacticalPowersHelpTextDisplayBool) {
                // "Click on an Icon to use Tactical Powers"
                DAT_TextManagerObject.renderMultilineTextWithShadow(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_EXTREME_DEMO, 7),
                    x - 200, y + 250, 195, OpenSHC::Rendering::Colors::COL_FFFFFF, 0, 18, 0);
                DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 468, x - 27, y + 267);
            }
        }

    }
}
}
