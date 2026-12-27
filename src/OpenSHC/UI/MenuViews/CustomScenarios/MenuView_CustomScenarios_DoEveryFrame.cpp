#include "../CustomScenarios.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UnknownGFXIndex.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004260A0
        // FUNCTION: STRONGHOLDCRUSADER 0x00425FF0
        void CustomScenarios::MenuView_CustomScenarios_DoEveryFrame()
        {
            DAT_UnknownGFXIndex = DAT_MenuModalComposition1.activeModalDialogID != OpenSHC::UI::Enums::MMT_NONE;
            DAT_TextureRenderCoreObject.drawGfxOnFlaggedSurface(DAT_UnknownGFXIndex,
                (DAT_WindowAndDirectDraw.resolutionX
                    - DAT_TextureRenderCoreObject.loadedGfxArray[DAT_UnknownGFXIndex].width)
                    / 2,
                (DAT_WindowAndDirectDraw.resolutionY
                    - DAT_TextureRenderCoreObject.loadedGfxArray[DAT_UnknownGFXIndex].height)
                    / 2);
            if (DAT_MenuTextInputState.dialogResult == 1) {
                DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_MAP_EDITOR_PROPERTIES, 0);
            }
            if (DAT_MenuTextInputState.dialogResult == -1) {
                OpenSHC::UI::MenuViews::CustomScenarios::MenuView_CustomScenarios_Prepare();
            }
        }

    }
}
}
