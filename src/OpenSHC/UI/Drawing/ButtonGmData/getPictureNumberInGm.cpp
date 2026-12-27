#include "../ButtonGmData.func.hpp"

#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004632C0
        // FUNCTION: STRONGHOLDCRUSADER 0x004630B0
        int ButtonGmData::getPictureNumberInGm(BOOLEnum buttonIsInteracting)
        {
            if (buttonIsInteracting != FALSE) {
                return this->numOfAdditionalIconStates_0x8 + this->pictureInGm_0x4;
            }
            return this->pictureInGm_0x4;
        }

    }
}
}
