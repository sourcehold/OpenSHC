#include "../PencilRenderCore.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004694C0
        // FUNCTION: STRONGHOLDCRUSADER 0x00469290
        void PencilRenderCore::renderScrollArrowButton(int isDownButtonUnk, int blendStrengthUnk)
        {
            int _imageID = 81;
            if (!isDownButtonUnk) {
                _imageID = 85;
            }
            if (DAT_ButtonCurrentlyInteracting) {
                ++_imageID;
            }
            DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3, _imageID,
                DAT_ButtonX, DAT_ButtonY, OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3, _imageID + 2, blendStrengthUnk);
        }

    }
}
}
