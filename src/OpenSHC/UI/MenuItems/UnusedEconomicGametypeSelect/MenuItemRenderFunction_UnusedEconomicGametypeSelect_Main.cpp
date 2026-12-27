#include "../UnusedEconomicGametypeSelect.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuItems/ButtonRenderers.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"
#include "OpenSHC/Audio/SFX/SoundEffectID.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"

#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_CurrentButtonGmDataIndex.hpp"
#include "OpenSHC/Globals/DAT_CurrentButtonPictureInGm.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UIButtonDefinedData.hpp"
#include "OpenSHC/Globals/INT_00b95abc.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00425B80
        // FUNCTION: STRONGHOLDCRUSADER 0x00425AD0
        void UnusedEconomicGametypeSelect::MenuItemRenderFunction_UnusedEconomicGametypeSelect_Main(int button)
        {
            if (button != 5 && !DAT_ButtonCurrentlyInteracting) {
                // not hovered: the button's 16-frame animation, one frame every 100 ms; & 63 holds frame 0 for the
                // rest of a 6.4 s cycle
                if (button == INT_00b95abc) {
                    // the hover ended, so the next hover plays the sound again
                    INT_00b95abc = -1;
                }
                int const buttonIndex = DAT_CurrentButtonGmDataIndex;
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                int frame
                    = ((timeGetTime() - DAT_UIButtonDefinedData.ButtonGmDataArray[buttonIndex].animationStartTime_0x18)
                          / 100)
                    & 63;
                if (frame >= 16) {
                    frame = 0;
                }
                DAT_TextureRenderCoreObject.renderGM(
                    (OpenSHC::DE::SHCDE::eGM)DAT_UIButtonDefinedData.ButtonGmDataArray[buttonIndex].gmId_0x0,
                    DAT_UIButtonDefinedData.ButtonGmDataArray[buttonIndex].pictureInGm_0x4 + frame, DAT_ButtonX,
                    DAT_ButtonY);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                DAT_CurrentButtonPictureInGm
                    = DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex].pictureInGm_0x4;
                return;
            }
            // hovered, and button 5 always: the still picture, 1, 2 and 4 shifted; 1 to 4 play a sound when the hover
            // starts
            switch (button) {
            case 1:
                DAT_ButtonX += 1;
                DAT_ButtonY -= 1;
                break;
            case 2:
                DAT_ButtonX -= 1;
                break;
            case 3:
                // written out: an empty case leaves the binary's jump table (quick_diff 0.9444 -> 0.8163)
                DAT_ButtonX += 0;
                break;
            case 4:
                DAT_ButtonY += 2;
                break;
            }
            OpenSHC::UI::MenuItems::ButtonRenderers::
                MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface();
            DAT_CurrentButtonPictureInGm
                = DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex].pictureInGm_0x4;
            if (button < 5) {
                if (INT_00b95abc != button) {
                    DAT_SFXState.scheduleSFX(OpenSHC::Audio::SFX::SEID_SHIELD_ROLLOVER);
                }
                INT_00b95abc = button;
            }
        }

    }
}
}
