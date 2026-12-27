#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/UI/Drawing/ButtonGmData.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"

#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_CurrentButtonGmDataIndex.hpp"
#include "OpenSHC/Globals/DAT_CurrentButtonPictureInGm.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UIButtonDefinedData.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace BuildingAndStatusMenu {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004654E0
            // FUNCTION: STRONGHOLDCRUSADER 0x004652D0
            void MenuItemRenderFunction_BuildingAndStatusMenu_DrawbridgeOpenClose(int openOrClose)
            {
                // The button shows its second picture while the player's gate click is on this button.
                int pictureOffset = 0;
                if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].gateOpenOrCloseClick
                    == openOrClose) {
                    pictureOffset = 1;
                }
                ButtonGmData* const buttonGmData
                    = &DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex];
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                DAT_TextureRenderCoreObject.renderGM((DE::SHCDE::eGM)buttonGmData->gmId_0x0,
                    buttonGmData->getPictureNumberInGm(DAT_ButtonCurrentlyInteracting) + pictureOffset, DAT_ButtonX,
                    DAT_ButtonY);
                DAT_CurrentButtonPictureInGm
                    = DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex].pictureInGm_0x4
                    + pictureOffset;
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            }

        }
    }
}
}
