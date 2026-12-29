#include "../BuildingMenus.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"

#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace UI {

    using OpenSHC::Game::Resources::ResourceType;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0043CE70
    // FUNCTION: STRONGHOLDCRUSADER 0x0043CC30
    void BuildingMenus::RenderUnitCurrentActionText(int unitID, int xPos, int yPos)
    {
        ResourceType resource;
        int const actionText = DAT_UnitsState.getUnitStateTextParameterAndResourceType(unitID, &resource);
        if (actionText <= 0) {
            return;
        }
        if (actionText == 10) {
            if (resource > 0) {
                // "Taking"
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_UNIT_ACTIONS, 101),
                    xPos, yPos, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE, 0);
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_GOODS, resource),
                    xPos + 5, yPos, OpenSHC::Text::TTA_LEFT, 0, 18, TRUE, 0);
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_UNIT_ACTIONS, 102),
                    xPos + 10, yPos, OpenSHC::Text::TTA_LEFT, 0, 18, TRUE, 0);
                return;
            }
        } else if (actionText == 6) {
            if (resource > 0) {
#ifdef OPENSHC_CJK
                // the goods, then "Returning with"
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_GOODS, resource), xPos,
                    yPos, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE, 0);
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_UNIT_ACTIONS, 100),
                    xPos + 5, yPos, OpenSHC::Text::TTA_LEFT, 0, 18, TRUE, 0);
#else
                // "Returning with"
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_UNIT_ACTIONS, 100),
                    xPos, yPos, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE, 0);
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_GOODS, resource),
                    xPos + 5, yPos, OpenSHC::Text::TTA_LEFT, 0, 18, TRUE, 0);
#endif
                return;
            }
        } else if (actionText == 9) {
            if (resource > 0) {
#ifdef OPENSHC_CJK
                // the goods, then "Going to get"
                DAT_TextManagerObject.renderTextFromTextGroupNoBlend(
                    OpenSHC::DE::SHCDE::TEXT_GOODS, resource, xPos, yPos, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE);
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_UNIT_ACTIONS, 103),
                    xPos + 5, yPos, OpenSHC::Text::TTA_LEFT, 0, 18, TRUE, 0);
#else
                // "Going to get"
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_UNIT_ACTIONS, 103),
                    xPos, yPos, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE, 0);
                DAT_TextManagerObject.renderTextFromTextGroupNoBlend(
                    OpenSHC::DE::SHCDE::TEXT_GOODS, resource, xPos + 5, yPos, OpenSHC::Text::TTA_LEFT, 0, 18, TRUE);
#endif
                return;
            }
        }
        DAT_TextManagerObject.renderTextToScreen(
            DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_UNIT_ACTIONS, actionText), xPos,
            yPos, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE, 0);
    }

}
}
