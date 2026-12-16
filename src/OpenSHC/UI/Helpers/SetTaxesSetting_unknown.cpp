#include "../Helpers.func.hpp"

#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"

namespace OpenSHC {
namespace UI {

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADER 0x00433560
    void Helpers::SetTaxesSetting_unknown(int taxesSettingUnk)
    {
        if (DAT_GameCore.taxesSettingUnk == 0) {
            DAT_GameCore.taxesSettingUnk = taxesSettingUnk;
            DAT_GameCore.scribeAnimationPhase = TRUE;
            DAT_GameCore.taxestimeUnk = timeGetTime();
            DAT_GameCore.scribeAnimationFrame2 = 0;
        }
    }

}
}
