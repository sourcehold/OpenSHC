#include "../InGameMenu.func.hpp"

#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004337A0
        // FUNCTION: STRONGHOLDCRUSADER 0x00433560
        void InGameMenu::StartScribeAnimationSequence(int taxesSettingUnk)
        {
            if (DAT_GameCore.scribeAnimationSequence == 0) {
                DAT_GameCore.scribeAnimationSequence = taxesSettingUnk;
                DAT_GameCore.scribeAnimationPhase = TRUE;
                DAT_GameCore.scribeAnimationStepTime = timeGetTime();
                DAT_GameCore.scribeAnimationFrame2 = 0;
            }
        }

    }
}
}
