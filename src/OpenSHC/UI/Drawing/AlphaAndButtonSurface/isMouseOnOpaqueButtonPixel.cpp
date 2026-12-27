#include "../AlphaAndButtonSurface.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/COL_MAGENTA.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_CurrentButtonGmDataIndex.hpp"
#include "OpenSHC/Globals/DAT_CurrentButtonPictureInGm.hpp"
#include "OpenSHC/Globals/DAT_GMImageHeaders.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UIButtonDefinedData.hpp"
#include "OpenSHC/Globals/GMFirstPictureIndex.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004632E0
        // FUNCTION: STRONGHOLDCRUSADER 0x004630D0
        BOOLEnum AlphaAndButtonSurface::isMouseOnOpaqueButtonPixel()
        {
            ushort* const surface = this->surfacePtr;
            if (DAT_CurrentButtonPictureInGm >= 0) {
                int const imageIndex
                    = GMFirstPictureIndex[DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex]
                              .gmId_0x0]
                    + DAT_CurrentButtonPictureInGm - 1;
                int const width = DAT_GMImageHeaders.imh[imageIndex].width;
                this->currentImageWidth = width;
                DAT_LowLevelMemory.fillMemory_ShortValue(
                    DAT_GMImageHeaders.imh[imageIndex].height * width * sizeof(ushort), COL_MAGENTA.shortValue,
                    surface);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_BUTTON_AND_ALPHA;
                DAT_TextureRenderCoreObject.renderGM(
                    (OpenSHC::DE::SHCDE::eGM)DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex]
                        .gmId_0x0,
                    DAT_CurrentButtonPictureInGm, 0, 0);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                return surface[(DAT_MouseState.screenSpaceY - DAT_ButtonY) * this->currentImageWidth - DAT_ButtonX
                           + DAT_MouseState.screenSpaceX]
                    != (ushort)COL_MAGENTA.shortValue;
            }
            // A negative picture number means the alpha image of the button.
            DAT_CurrentButtonPictureInGm = -DAT_CurrentButtonPictureInGm;
            int const imageIndex
                = GMFirstPictureIndex[DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex]
                          .alphaGmId_0xc]
                + DAT_CurrentButtonPictureInGm - 1;
            int const width = DAT_GMImageHeaders.imh[imageIndex].width;
            this->currentImageWidth = width;
            // this->surfacePtr again, though surface holds it: the original reads the field again for this fill
            // (surface here loses the match)
            DAT_LowLevelMemory.fillMemory_ShortValue(DAT_GMImageHeaders.imh[imageIndex].height * width * sizeof(ushort),
                COL_MAGENTA.shortValue, this->surfacePtr);
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_BUTTON_AND_ALPHA;
            DAT_TextureRenderCoreObject.renderGM(
                (OpenSHC::DE::SHCDE::eGM)DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex]
                    .alphaGmId_0xc,
                DAT_CurrentButtonPictureInGm, 0, 0);
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            POINT const mouseOnButton
                = { DAT_MouseState.screenSpaceX - DAT_ButtonX, DAT_MouseState.screenSpaceY - DAT_ButtonY };
            ushort const pixel = surface[this->currentImageWidth * mouseOnButton.y + mouseOnButton.x];
            char const alpha = pixel & 0x1f;
            if (pixel != (ushort)COL_MAGENTA.shortValue && alpha >= 31) {
                return TRUE;
            }
            return FALSE;
        }

    }
}
}
