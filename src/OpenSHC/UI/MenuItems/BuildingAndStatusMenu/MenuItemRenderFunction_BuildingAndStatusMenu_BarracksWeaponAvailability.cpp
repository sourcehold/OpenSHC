#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/ButtonGmData.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_CurrentButtonGmDataIndex.hpp"
#include "OpenSHC/Globals/DAT_CurrentButtonPictureInGm.hpp"
#include "OpenSHC/Globals/DAT_EnoughGoldForRequestedUnit.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UIButtonDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/INT_00df3350.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace BuildingAndStatusMenu {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00464BE0
            // FUNCTION: STRONGHOLDCRUSADER 0x004649D0
            void MenuItemRenderFunction_BuildingAndStatusMenu_BarracksWeaponAvailability(int resourceType)
            {
                // Set when the unit under the mouse needs this item.
                BOOLEnum neededByHoveredUnit = FALSE;
                // fixme: the horses' button (-1) falls through to the item part, which reads euroRecruitable[-11] and
                // currentResources[-1]
                if (resourceType == -1) {
                    if (!DAT_EnoughGoldForRequestedUnit || !DAT_GameState.mapAndTime.euroRecruitableCopy_index_6_c) {
                        DAT_ButtonCurrentlyInteracting = FALSE;
                    } else {
                        DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                        if ((int)INT_00df3350 >= 0) {
                            for (int i = 0;
                                i < countof(DAT_UnitPropertiesDefinedData.EuroUnitResourceCosts[INT_00df3350]); ++i) {
                                if (DAT_UnitPropertiesDefinedData.EuroUnitResourceCosts[INT_00df3350][i] == -1) {
                                    neededByHoveredUnit = TRUE;
                                }
                            }
                        }
                        if (neededByHoveredUnit) {
                            // 287 pictures on: the icon marked as needed by the unit under the mouse.
                            ButtonGmData* const buttonGmData
                                = &DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex];
                            DAT_TextureRenderCoreObject.renderGM((DE::SHCDE::eGM)buttonGmData->gmId_0x0,
                                buttonGmData->getPictureNumberInGm(DAT_ButtonCurrentlyInteracting) + 287, DAT_ButtonX,
                                DAT_ButtonY);
                            short const horses
                                = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                      .availableHorses;
                            if (horses != 0) {
                                DAT_TextManagerObject.renderNumberToScreenWithBlend(
                                    horses, DAT_ButtonX + 8, DAT_ButtonY + 40, Text::TTA_LEFT, 0, 18, FALSE, 0);
                            }
                        } else if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                       .availableHorses
                            != 0) {
                            ButtonGmData* const buttonGmData
                                = &DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex];
                            DAT_TextureRenderCoreObject.renderGM((DE::SHCDE::eGM)buttonGmData->gmId_0x0,
                                buttonGmData->getPictureNumberInGm(DAT_ButtonCurrentlyInteracting), DAT_ButtonX,
                                DAT_ButtonY);
                            DAT_TextManagerObject.renderNumberToScreenWithBlend(
                                DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                    .availableHorses,
                                DAT_ButtonX + 8, DAT_ButtonY + 40, Text::TTA_LEFT, 0, 18, FALSE, 0);
                        } else {
                            // None left: the greyed picture, 9 on, which can't be pressed.
                            ButtonGmData* const buttonGmData
                                = &DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex];
                            DAT_ButtonCurrentlyInteracting = FALSE;
                            DAT_TextureRenderCoreObject.renderGM((DE::SHCDE::eGM)buttonGmData->gmId_0x0,
                                buttonGmData->getPictureNumberInGm(FALSE) + 9, DAT_ButtonX, DAT_ButtonY);
                        }
                        DAT_CurrentButtonPictureInGm
                            = DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex].pictureInGm_0x4;
                        DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                    }
                }
                if (!DAT_EnoughGoldForRequestedUnit || !DAT_GameState.mapAndTime.euroRecruitable[resourceType - 10]) {
                    DAT_ButtonCurrentlyInteracting = FALSE;
                    return;
                }
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                if ((int)INT_00df3350 >= 0) {
                    // The item part tests only the first three cost slots, as the original does.
                    for (int i = 0; i < 3; ++i) {
                        if (DAT_UnitPropertiesDefinedData.EuroUnitResourceCosts[INT_00df3350][i] == resourceType) {
                            neededByHoveredUnit = TRUE;
                        }
                    }
                }
                if (neededByHoveredUnit) {
                    ButtonGmData* const buttonGmData
                        = &DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex];
                    DAT_TextureRenderCoreObject.renderGM((DE::SHCDE::eGM)buttonGmData->gmId_0x0,
                        buttonGmData->getPictureNumberInGm(DAT_ButtonCurrentlyInteracting) + 287, DAT_ButtonX,
                        DAT_ButtonY);
                    int const stock = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                          .currentResources[resourceType];
                    if (stock != 0) {
                        DAT_TextManagerObject.renderNumberToScreenWithBlend(
                            stock, DAT_ButtonX + 8, DAT_ButtonY + 40, Text::TTA_LEFT, 0, 18, FALSE, 0);
                    }
                } else if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                               .currentResources[resourceType]
                    != 0) {
                    ButtonGmData* const buttonGmData
                        = &DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex];
                    DAT_TextureRenderCoreObject.renderGM((DE::SHCDE::eGM)buttonGmData->gmId_0x0,
                        buttonGmData->getPictureNumberInGm(DAT_ButtonCurrentlyInteracting), DAT_ButtonX, DAT_ButtonY);
                    DAT_TextManagerObject.renderNumberToScreenWithBlend(
                        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                            .currentResources[resourceType],
                        DAT_ButtonX + 8, DAT_ButtonY + 40, Text::TTA_LEFT, 0, 18, FALSE, 0);
                } else {
                    // None left: the greyed picture, 9 on, which can't be pressed.
                    ButtonGmData* const buttonGmData
                        = &DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex];
                    DAT_ButtonCurrentlyInteracting = FALSE;
                    DAT_TextureRenderCoreObject.renderGM((DE::SHCDE::eGM)buttonGmData->gmId_0x0,
                        buttonGmData->getPictureNumberInGm(FALSE) + 9, DAT_ButtonX, DAT_ButtonY);
                }
                DAT_CurrentButtonPictureInGm
                    = DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex].pictureInGm_0x4;
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            }

        }
    }
}
}
