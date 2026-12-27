#include "../SiegeAttackingForceAndStartGoods.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/Drawing/AlphaAndButtonSurface.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuViews/EditScenario.func.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Map/MapType2.hpp"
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

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004C0E60
        // FUNCTION: STRONGHOLDCRUSADER 0x004C0CF0
        void SiegeAttackingForceAndStartGoods::MenuItemRenderFunction_SiegeAttackingForceAndStartGoods_Main(int button)
        {
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            if (button < 0) {
                // the negative buttons are the rows of the two lists
                int const index = -1 - button;
                if (index < 20) {
                    // a starting good: its amount and icon, on any map but a siege
                    if (DAT_MapPropertiesState.SEC_U3_MapType2_1 == OpenSHC::Map::MT_SIEGE) {
                        return;
                    }
                    AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                    if (!DAT_ButtonCurrentlyInteracting) {
                        DAT_TextManagerObject.renderNumberToScreenWithBlend(
                            DAT_MapPropertiesState
                                .SEC_StartingResources[DAT_MissionAestheticsDefinedData.editorResourceRowTypes[index]],
                            DAT_ButtonX + DAT_ButtonW - 10, DAT_ButtonY + 7, OpenSHC::Text::TTA_RIGHT,
                            OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
                    } else {
                        DAT_TextManagerObject.renderNumberToScreenWithBlend(
                            DAT_MapPropertiesState
                                .SEC_StartingResources[DAT_MissionAestheticsDefinedData.editorResourceRowTypes[index]],
                            DAT_ButtonX + DAT_ButtonW - 10, DAT_ButtonY + 7, OpenSHC::Text::TTA_RIGHT,
                            OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE, 0);
                    }
                    int icon = DAT_MissionAestheticsDefinedData.editorResourceRowTypes[index] * 2 + 141;
                    if (icon == 157) {
                        icon = 155;
                    }
                    DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, icon,
                        DAT_ButtonX + 10,
                        DAT_ButtonY
                            - DAT_GMImageHeaders
                                    .imh[GMFirstPictureIndex[OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2] + icon - 1]
                                    .height
                                / 2
                            + 15);
                } else if (index < 30) {
                    // a unit of the attacking force, on a siege map
                    if (DAT_MapPropertiesState.SEC_U3_MapType2_1 != OpenSHC::Map::MT_SIEGE) {
                        return;
                    }
                    AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                    if (!DAT_ButtonCurrentlyInteracting) {
                        DAT_TextManagerObject.renderNumberToScreenWithBlend(
                            DAT_MapPropertiesState.SEC_SiegeInformation[index - 20], DAT_ButtonX + DAT_ButtonW - 10,
                            DAT_ButtonY + 7, OpenSHC::Text::TTA_RIGHT, OpenSHC::Rendering::Colors::COL_C2F0EB, 18,
                            FALSE, 0);
                    } else {
                        DAT_TextManagerObject.renderNumberToScreenWithBlend(
                            DAT_MapPropertiesState.SEC_SiegeInformation[index - 20], DAT_ButtonX + DAT_ButtonW - 10,
                            DAT_ButtonY + 7, OpenSHC::Text::TTA_RIGHT, OpenSHC::Rendering::Colors::COL_CCFAFF, 18,
                            FALSE, 0);
                    }
                    int imageID = index - 19;
                    if (index == 29) {
                        imageID = index - 18;
                    }
                    DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_ARMY_UNITS, imageID, DAT_ButtonX,
                        DAT_ButtonY
                            - DAT_GMImageHeaders
                                    .imh[GMFirstPictureIndex[OpenSHC::DE::SHCDE::GM_ARMY_UNITS] + imageID - 1]
                                    .height
                                / 2
                            + 15);
                } else if (index == 30) {
                    // "Popularity"
                    AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                    if (!DAT_ButtonCurrentlyInteracting) {
                        DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_SCENARIO, 79,
                            DAT_ButtonX + DAT_ButtonW / 2, DAT_ButtonY + 6, OpenSHC::Text::TTA_CENTER,
                            OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE);
                    } else {
                        DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_SCENARIO, 79,
                            DAT_ButtonX + DAT_ButtonW / 2, DAT_ButtonY + 6, OpenSHC::Text::TTA_CENTER,
                            OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE);
                    }
                } else if (index >= 40 && index < 50) {
                    // a siege engine of the attacking force; row 46 reads tunnelersCount, which follows the engines
                    if (DAT_MapPropertiesState.SEC_U3_MapType2_1 != OpenSHC::Map::MT_SIEGE) {
                        return;
                    }
                    AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                    if (!DAT_ButtonCurrentlyInteracting) {
                        DAT_TextManagerObject.renderNumberToScreenWithBlend(
                            DAT_MapPropertiesState.SEC_Section1067.siegeEngineCounts[index - 40],
                            DAT_ButtonX + DAT_ButtonW - 10, DAT_ButtonY + 8, OpenSHC::Text::TTA_RIGHT,
                            OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
                    } else {
                        DAT_TextManagerObject.renderNumberToScreenWithBlend(
                            DAT_MapPropertiesState.SEC_Section1067.siegeEngineCounts[index - 40],
                            DAT_ButtonX + DAT_ButtonW - 10, DAT_ButtonY + 8, OpenSHC::Text::TTA_RIGHT,
                            OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE, 0);
                    }
                    int imageID = index - 28;
                    if (index == 45) {
                        imageID = 10;
                    }
                    DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_ARMY_UNITS, imageID, DAT_ButtonX,
                        DAT_ButtonY
                            - DAT_GMImageHeaders
                                    .imh[GMFirstPictureIndex[OpenSHC::DE::SHCDE::GM_ARMY_UNITS] + imageID - 1]
                                    .height
                                / 2
                            + 15);
                }
            } else if (button < 1000) {
                OpenSHC::UI::MenuViews::EditScenario::RenderScenarioButtonWithText(button);
            } else if (!DAT_ButtonCurrentlyInteracting) {
                DAT_PencilRenderCore.drawBoxWithRoundedEdges(DAT_ButtonX, DAT_ButtonY, DAT_ButtonX + DAT_ButtonW,
                    DAT_ButtonY + DAT_ButtonH, OpenSHC::UI::Enums::RBERL_SLIGHT);
            } else {
                DAT_PencilRenderCore.drawBoxWithRoundedEdgesAndColor(DAT_ButtonX, DAT_ButtonY,
                    DAT_ButtonX + DAT_ButtonW, DAT_ButtonY + DAT_ButtonH, COL_BLUE.shortValue,
                    OpenSHC::UI::Enums::RBERL_SLIGHT);
            }
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
        }

    }
}
}
