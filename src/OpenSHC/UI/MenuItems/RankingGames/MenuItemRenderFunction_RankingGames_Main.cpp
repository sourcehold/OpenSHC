#include "../RankingGames.func.hpp"

#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuItems/ButtonRenderers.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"

#include "OpenSHC/Globals/COL_VERY_SOFT_YELLOW.hpp"
#include "OpenSHC/Globals/DAT_00ed27a0.hpp"
#include "OpenSHC/Globals/DAT_00ed3124.hpp"
#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_CurrentButtonGmDataIndex.hpp"
#include "OpenSHC/Globals/DAT_CurrentButtonPictureInGm.hpp"
#include "OpenSHC/Globals/DAT_MissionDefinedData.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UIButtonDefinedData.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D9D80
        // FUNCTION: STRONGHOLDCRUSADER 0x004D99F0
        void RankingGames::MenuItemRenderFunction_RankingGames_Main(int button)
        {
            // buttons -10 and -11 scroll the list up and down: pictures 85 and 81, the next one when hovered
            if (button == -10 || button == -11) {
                int picture = 81;
                if (button == -10) {
                    picture = 85;
                }
                if (DAT_ButtonCurrentlyInteracting) {
                    ++picture;
                }
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                DAT_TextureRenderCoreObject.renderGM(
                    OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS3, picture, DAT_ButtonX, DAT_ButtonY);
                // a frame from one pixel above and left of the arrow to 20 pixels below and right of it
                DAT_PencilRenderCore.drawBorderBox(DAT_ButtonX - 1, DAT_ButtonY - 1, DAT_ButtonX + 20, DAT_ButtonY + 20,
                    COL_VERY_SOFT_YELLOW.shortValue);
                return;
            }
            // buttons 0 to 7 are the rows, which draw nothing here
            if (button < 8) {
                return;
            }
            // the column headers are 20 to 31; any other button draws its own picture
            if (button >= 20 && button <= 31) {
                // button 20 clears the hovered header, and the hovered one stores itself
                if (button == 20) {
                    DAT_00ed27a0 = 0;
                }
                if (DAT_ButtonCurrentlyInteracting) {
                    DAT_00ed27a0 = button;
                }
                // headers 20 to 29 sort by columns 1 to 10; 30 and 31 toggle DAT_00ed3124 to 1 and 2 and back to 0: the
                // header in use draws the picture two after its own
                if ((button < 30 && button - 19 == DAT_MissionDefinedData.sortColumn)
                    || (button == 30 && DAT_00ed3124 == 1) || (button == 31 && DAT_00ed3124 == 2)) {
                    DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                    int const picture
                        = DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex].pictureInGm_0x4 + 2;
                    DAT_TextureRenderCoreObject.renderGM(
                        (OpenSHC::DE::SHCDE::eGM)DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex]
                            .gmId_0x0,
                        picture, DAT_ButtonX, DAT_ButtonY);
                    DAT_CurrentButtonPictureInGm = picture;
                    DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                    return;
                }
            }
            OpenSHC::UI::MenuItems::ButtonRenderers::
                MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface();
        }

    }
}
}
