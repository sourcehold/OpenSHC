#include "../ButtonRenderers.func.hpp"

#include "OpenSHC/UI/Drawing/ButtonGmData.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"

#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_CurrentButtonGmDataIndex.hpp"
#include "OpenSHC/Globals/DAT_CurrentButtonPictureInGm.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UIButtonDefinedData.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        using IO::Graphics::GmID;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00464580
        // FUNCTION: STRONGHOLDCRUSADER 0x00464370
        void ButtonRenderers::RenderCurrentButtonToScreenMenuWithBlending(int blendStrengthUnk)
        {
            if (blendStrengthUnk == 32) {
                return;
            }
            ButtonGmData* const buttonGmData = &DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex];
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            DAT_TextureRenderCoreObject.renderGMWithBlending((GmID)buttonGmData->gmId_0x0,
                buttonGmData->getPictureNumberInGm(DAT_ButtonCurrentlyInteracting), DAT_ButtonX, DAT_ButtonY,
                blendStrengthUnk);
            DAT_CurrentButtonPictureInGm
                = DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex].pictureInGm_0x4;
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
        }

    }
}
}
