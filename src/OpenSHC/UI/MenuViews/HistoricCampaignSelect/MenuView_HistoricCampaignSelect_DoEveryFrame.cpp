#include "../HistoricCampaignSelect.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UnknownGFXIndex.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00425630
        // FUNCTION: STRONGHOLDCRUSADER 0x00425580
        void HistoricCampaignSelect::MenuView_HistoricCampaignSelect_DoEveryFrame()
        {
            DAT_UnknownGFXIndex = DAT_MenuModalComposition1.activeModalDialogID != OpenSHC::UI::Enums::MMT_NONE;
            DAT_TextureRenderCoreObject.drawGfxOnFlaggedSurface(DAT_UnknownGFXIndex,
                (DAT_WindowAndDirectDraw.resolutionX
                    - DAT_TextureRenderCoreObject.loadedGfxArray[DAT_UnknownGFXIndex].width)
                    / 2,
                (DAT_WindowAndDirectDraw.resolutionY
                    - DAT_TextureRenderCoreObject.loadedGfxArray[DAT_UnknownGFXIndex].height)
                    / 2);
        }

    }
}
}
