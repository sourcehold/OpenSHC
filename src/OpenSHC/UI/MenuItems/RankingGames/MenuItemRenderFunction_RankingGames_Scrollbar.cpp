#include "../RankingGames.func.hpp"

#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"

#include "OpenSHC/Globals/COL_BLACK.hpp"
#include "OpenSHC/Globals/COL_VERY_SOFT_YELLOW.hpp"
#include "OpenSHC/Globals/DAT_ButtonH.hpp"
#include "OpenSHC/Globals/DAT_ButtonUnknownZero.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D9FA0
        // FUNCTION: STRONGHOLDCRUSADER 0x004D9C10
        void RankingGames::MenuItemRenderFunction_RankingGames_Scrollbar(
            int unused, int thumbYPos, int sliderValue, int thumbHeight, BOOLEnum isDragged)
        {
            DAT_ButtonUnknownZero = FALSE;
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            DAT_PencilRenderCore.drawColorBox(
                DAT_ButtonX, DAT_ButtonY, DAT_ButtonX + 19, DAT_ButtonY + DAT_ButtonH - 1, COL_BLACK.shortValue);
            DAT_PencilRenderCore.drawScrollbar(
                DAT_ButtonX, DAT_ButtonY, DAT_ButtonH, thumbYPos, isDragged, thumbHeight, 0);
            DAT_PencilRenderCore.drawBorderBox(DAT_ButtonX - 1, DAT_ButtonY - 1, DAT_ButtonX + 20,
                DAT_ButtonY + DAT_ButtonH, COL_VERY_SOFT_YELLOW.shortValue);
        }

    }
}
}
