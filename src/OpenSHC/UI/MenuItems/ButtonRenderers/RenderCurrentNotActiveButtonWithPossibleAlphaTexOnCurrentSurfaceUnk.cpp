#include "../ButtonRenderers.func.hpp"

#include "OpenSHC/UI/Drawing/ButtonGmData.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"

#include "OpenSHC/Globals/DAT_ButtonBlendStrength.hpp"
#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonUnknownZero.hpp"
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

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004642E0
        // FUNCTION: STRONGHOLDCRUSADER 0x004640D0
        void ButtonRenderers::RenderCurrentNotActiveButtonWithPossibleAlphaTexOnCurrentSurfaceUnk()
        {
            int stateOffset = 0;
            if (DAT_ButtonUnknownZero) {
                stateOffset = 2;
            }
            ButtonGmData* const buttonGmData = &DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex];
            int imageID = buttonGmData->getPictureNumberInGm(FALSE);
            if (DAT_ButtonCurrentlyInteracting) {
                ++imageID;
            }
            if (DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex].alphaGmId_0xc != 0) {
                if (DAT_ButtonBlendStrength != 32) {
                    DAT_TextureRenderCoreObject.renderGMWithBlending((GmID)buttonGmData->gmId_0x0,
                        imageID + stateOffset, DAT_ButtonX, DAT_ButtonY, DAT_ButtonBlendStrength);
                }
                DAT_CurrentButtonPictureInGm
                    = DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex].pictureInGm_0x4
                    + stateOffset;
                return;
            }
            DAT_TextureRenderCoreObject.renderGM(
                (DE::SHCDE::eGM)buttonGmData->gmId_0x0, imageID + stateOffset, DAT_ButtonX, DAT_ButtonY);
            DAT_CurrentButtonPictureInGm
                = DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex].pictureInGm_0x4 + stateOffset;
        }

    }
}
}
