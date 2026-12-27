#include "../NewEventCondition.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"

#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_MissionAestheticsDefinedData.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004ABB90
        // FUNCTION: STRONGHOLDCRUSADER 0x004ABA20
        void NewEventCondition::MenuModalRenderFunction_NewEventCondition(int x, int y, int width, int height)
        {
            // "Event Conditions"
            DAT_PencilRenderCore.drawHeaderTextBanner(OpenSHC::DE::SHCDE::TEXT_SCENARIO, 102, x, y, width, height);
            if (DAT_MissionAestheticsDefinedData.EventConditionParamKind[DAT_MapPropertiesState.invasionTroopIndex]
                == 0) {
                return;
            }
            int numInGroup = DAT_MapPropertiesState.invasionTroopIndex + 106;
            if (numInGroup > 125) {
                numInGroup += 64;
            }
            // "Food/Weapons/Goods Acquired" (111, 112, 113, 123) all show 113, "Goods Acquired"
            if (numInGroup == 111 || numInGroup == 112 || numInGroup == 113 || numInGroup == 123) {
                numInGroup = 113;
            }
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_SCENARIO, numInGroup),
                x + 30, y + 463, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 17, FALSE, 0);
        }

    }
}
}
