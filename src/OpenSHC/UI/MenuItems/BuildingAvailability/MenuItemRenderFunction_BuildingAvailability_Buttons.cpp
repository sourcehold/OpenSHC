#include "../BuildingAvailability.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/Drawing/AlphaAndButtonSurface.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/MenuViews/EditScenario.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/AlphaAndButtonSurfaceObj.hpp"
#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonUnknownZero.hpp"
#include "OpenSHC/Globals/DAT_ButtonW.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_MissionAestheticsDefinedData.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace BuildingAvailability {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004BB240
            // FUNCTION: STRONGHOLDCRUSADER 0x004BB0D0
            void MenuItemRenderFunction_BuildingAvailability_Buttons(int button)
            {
                // Buttons from 1000 show whether a row is allowed, from 2000 the row's own menu button.
                if (button >= 1000 && button < 2000) {
                    short const available = DAT_MapPropertiesState.buildingAvailability[DAT_MissionAestheticsDefinedData
                            .BuildingAvailabilityStructIndexForNameArray
                                [DAT_MapPropertiesState.DAT_BuildingAvailabilityScrollbarOffset + button - 1000]];
                    // Set in each branch, for the original's neg/sbb (a default overridden: quick_diff 0.9000 ->
                    // 0.8545)
                    int textID;
                    if (available) {
                        textID = 172;
                    } else {
                        textID = 173;
                    }
                    AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                    // One call per colour, which MSVC merges (one call with a colour local: quick_diff 0.9000 ->
                    // 0.7763) The position in each branch (once, before the test: quick_diff 0.9000 -> 0.8909)
                    if (!DAT_ButtonCurrentlyInteracting) {
                        int const textY = DAT_ButtonY + 6;
                        int const textX = DAT_ButtonW / 2 + DAT_ButtonX;
                        DAT_TextManagerObject.renderTextToScreen(
                            DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_SCENARIO, textID), textX,
                            textY, Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 19, FALSE, 0);
                        return;
                    }
                    int const textY = DAT_ButtonY + 6;
                    int const textX = DAT_ButtonW / 2 + DAT_ButtonX;
                    DAT_TextManagerObject.renderTextToScreen(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_SCENARIO, textID), textX,
                        textY, Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 19, FALSE, 0);
                    return;
                }
                if (button >= 2000 && button < 3000) {
                    // Only the weapon workshops and the two barracks have a menu.
                    // Set before the switch, cleared in the cases (in a default: arm: quick_diff 0.9000 -> 0.8869)
                    DAT_ButtonUnknownZero = TRUE;
                    switch (DAT_MissionAestheticsDefinedData
                            .BuildingNameRelatedStructArray[DAT_MissionAestheticsDefinedData
                                    .BuildingAvailabilityStructIndexForNameArray
                                        [DAT_MapPropertiesState.DAT_BuildingAvailabilityScrollbarOffset + button
                                            - 2000]]
                            .field_0x4[0]
                            .identifier1) {
                    case Map::M_MAPPER_FLETCHER:
                    case Map::M_MAPPER_POLETURNER:
                    case Map::M_MAPPER_BLACKSMITH:
                    case Map::M_MAPPER_BARRACKS_EURO:
                    case Map::M_MAPPER_BARRACKS_ARAB:
                        DAT_ButtonUnknownZero = FALSE;
                        AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                        // One call per colour (one call with a colour local: quick_diff 0.9000 -> 0.8018)
                        if (!DAT_ButtonCurrentlyInteracting) {
                            // "!"
                            DAT_TextManagerObject.renderTextToScreen(s___005aa7fc, DAT_ButtonW / 2 + DAT_ButtonX,
                                DAT_ButtonY + 6, Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 19, FALSE,
                                0);
                        } else {
                            // "!"
                            DAT_TextManagerObject.renderTextToScreen(s___005aa7fc, DAT_ButtonW / 2 + DAT_ButtonX,
                                DAT_ButtonY + 6, Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 19, FALSE,
                                0);
                        }
                        return;
                    }
                    return;
                }
                // -2 and -1 are the scroll buttons.
                switch (button) {
                case -2:
                    DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                    DAT_PencilRenderCore.renderScrollArrowButton(1, 0);
                    DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                    return;
                case -1:
                    DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                    DAT_PencilRenderCore.renderScrollArrowButton(0, 0);
                    DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                    return;
                }
                OpenSHC::UI::MenuViews::EditScenario::RenderScenarioButtonWithText(button);
            }

        }
    }
}
}
