#include "../TraderSettings.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/Drawing/AlphaAndButtonSurface.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuViews/EditScenario.func.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/UI/Enums/RoundedBoxEdgeRoundingLevel.hpp"

#include "OpenSHC/Globals/AlphaAndButtonSurfaceObj.hpp"
#include "OpenSHC/Globals/COL_BLUE.hpp"
#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonH.hpp"
#include "OpenSHC/Globals/DAT_ButtonW.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_GMImageHeaders.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_MissionAestheticsDefinedData.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/GMFirstPictureIndex.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004C11E0
        // FUNCTION: STRONGHOLDCRUSADER 0x004C1070
        void TraderSettings::MenuItemRenderFunction_TraderSettings(int button)
        {
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            // below 0 the goods rows, below 1000 the dialog's buttons, 1100 the trader's name, else the goods list
            if (button < 0) {
                int const row = -1 - button;
                DAT_ButtonCurrentlyInteracting
                    = DAT_MapPropertiesState.SEC_Section1065
                          .tradeabilityArray[DAT_MissionAestheticsDefinedData.editorResourceRowTypes[row]]
                    != FALSE;
                AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                int const resource = DAT_MissionAestheticsDefinedData.editorResourceRowTypes[row];
                // Two pictures per good from 141; partial pitch (157) shows the pitch picture (155)
                int icon = resource * 2 + 141;
                if (icon == 157) {
                    icon = 155;
                }
                int const imhIndex = icon + GMFirstPictureIndex[OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2] - 1;
                // y then x for the On/Off text (in the call: quick_diff 0.9570 -> 0.8865; x first: 0.9140)
                if (DAT_MapPropertiesState.SEC_Section1065.tradeabilityArray[resource]) {
                    DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, icon,
                        DAT_ButtonX + 10, DAT_ButtonY - DAT_GMImageHeaders.imh[imhIndex].height / 2 + 15);
                    int const textY = DAT_ButtonY + 7;
                    int const textX = DAT_ButtonW - 10 + DAT_ButtonX;
                    // "On"
                    DAT_TextManagerObject.renderTextToScreen(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_SCENARIO, 172),
                        textX, textY, OpenSHC::Text::TTA_RIGHT, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
                } else {
                    DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, icon,
                        DAT_ButtonX + 10, DAT_ButtonY - DAT_GMImageHeaders.imh[imhIndex].height / 2 + 15, 16);
                    int const textY = DAT_ButtonY + 7;
                    int const textX = DAT_ButtonW - 10 + DAT_ButtonX;
                    // "Off"
                    DAT_TextManagerObject.renderTextToScreen(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_SCENARIO, 173),
                        textX, textY, OpenSHC::Text::TTA_RIGHT, OpenSHC::Rendering::Colors::COL_7CAAAF, 18, FALSE, 0);
                }
            } else if (button < 1000) {
                OpenSHC::UI::MenuViews::EditScenario::RenderScenarioButtonWithText(button);
            } else if (button == 1100) {
                if (!DAT_ButtonCurrentlyInteracting) {
                    DAT_PencilRenderCore.drawBoxWithRoundedEdges(DAT_ButtonX, DAT_ButtonY, DAT_ButtonW + DAT_ButtonX,
                        DAT_ButtonH + DAT_ButtonY, OpenSHC::UI::Enums::RBERL_SLIGHT);
                    // "Trader 1"
                    DAT_TextManagerObject.renderTextFromTextGroupWithShadowNoBlend(
                        OpenSHC::DE::SHCDE::TEXT_TRADER_NAMES, 1, DAT_ButtonW / 2 + DAT_ButtonX, DAT_ButtonY + 7,
                        OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_00A2FF,
                        OpenSHC::Rendering::Colors::COL_003E66, 18, FALSE);
                } else {
                    DAT_PencilRenderCore.drawBoxWithRoundedEdgesAndColor(DAT_ButtonX, DAT_ButtonY,
                        DAT_ButtonW + DAT_ButtonX, DAT_ButtonH + DAT_ButtonY, COL_BLUE.shortValue,
                        OpenSHC::UI::Enums::RBERL_SLIGHT);
                    // "Trader 1"
                    DAT_TextManagerObject.renderTextFromTextGroupWithShadowNoBlend(
                        OpenSHC::DE::SHCDE::TEXT_TRADER_NAMES, 1, DAT_ButtonW / 2 + DAT_ButtonX, DAT_ButtonY + 7,
                        OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_FFFFFF,
                        OpenSHC::Rendering::Colors::COL_000000, 18, FALSE);
                }
            } else if (!DAT_ButtonCurrentlyInteracting) {
                DAT_PencilRenderCore.drawBoxWithRoundedEdges(DAT_ButtonX, DAT_ButtonY, DAT_ButtonW + DAT_ButtonX,
                    DAT_ButtonH + DAT_ButtonY, OpenSHC::UI::Enums::RBERL_SLIGHT);
            } else {
                DAT_PencilRenderCore.drawBoxWithRoundedEdgesAndColor(DAT_ButtonX, DAT_ButtonY,
                    DAT_ButtonW + DAT_ButtonX, DAT_ButtonH + DAT_ButtonY, COL_BLUE.shortValue,
                    OpenSHC::UI::Enums::RBERL_SLIGHT);
            }
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
        }

    }
}
}
