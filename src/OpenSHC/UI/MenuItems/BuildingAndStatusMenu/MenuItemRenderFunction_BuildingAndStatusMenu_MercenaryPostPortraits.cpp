#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/UI/Drawing/ButtonGmData.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/Helpers.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Map/Units/EuroRecruitableState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"

#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonUnknownZero.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_CurrentButtonGmDataIndex.hpp"
#include "OpenSHC/Globals/DAT_CurrentButtonPictureInGm.hpp"
#include "OpenSHC/Globals/DAT_DisableMercPostPortraits.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UIButtonDefinedData.hpp"
#include "OpenSHC/Globals/INT_00df3350.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace BuildingAndStatusMenu {

            // FUNCTION: STRONGHOLDCRUSADER 0x00466AB0
            void MenuItemRenderFunction_BuildingAndStatusMenu_MercenaryPostPortraits(int unitType, ...)
            {
                // Outside solitary and single-player skirmish the portraits stay hidden while the no-rush time runs.
                if (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY
                    && DAT_GameSynchronyState.currentGameMode != Game::GM_SKIRMISH_SINGLE_PLAYER
                    && DAT_GameState.mapAndTime.skirmishNoRushTicks != 0) {
                    DAT_ButtonUnknownZero = TRUE;
                    return;
                }
                DAT_ButtonUnknownZero = FALSE;
                // Guarded, not an early return (early return: quick_diff 0.8738 -> 0.8350)
                if (DAT_DisableMercPostPortraits) {
                    DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                    Map::Units::EuroRecruitableState const permission
                        = OpenSHC::UI::MenuItems::BuildingAndStatusMenu::GetUnitRecruitPermission(
                            (Map::Units::UnitType)unitType);
                    if (DAT_ButtonCurrentlyInteracting) {
                        INT_00df3350 = unitType - Map::Units::UT_A_ARCHER;
                    }
                    if (permission == Map::Units::ERS_CAN_RECRUITUnk) {
                        if (DAT_ButtonCurrentlyInteracting) {
                            // The low bound returns on its own (one range test: quick_diff 0.8738 -> 0.7122)
                            if (unitType < Map::Units::UT_A_ARCHER) {
                                DAT_CurrentButtonPictureInGm
                                    = DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex]
                                          .pictureInGm_0x4;
                                DAT_TextureRenderCoreObject.drawBufferChoiceValue
                                    = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                                return;
                            }
                            if (unitType <= Map::Units::UT_A_FIRETHROWER) {
                                // Store through the array (through the pointer: quick_diff 0.8738 -> 0.6400)
                                DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex]
                                    .stateTransitionTimeBaseUnk_0x18 = 0;
                                ButtonGmData* const buttonGmData
                                    = &DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex];
                                DAT_TextureRenderCoreObject.renderGM((DE::SHCDE::eGM)buttonGmData->gmId_0x0,
                                    buttonGmData->getPictureNumberInGm(DAT_ButtonCurrentlyInteracting), DAT_ButtonX,
                                    DAT_ButtonY);
                            }
                        } else {
                            DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex]
                                .stateTransitionTimeBaseUnk_0x18 = 0;
                            ButtonGmData* const buttonGmData
                                = &DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex];
                            DAT_TextureRenderCoreObject.renderGM((DE::SHCDE::eGM)buttonGmData->gmId_0x0,
                                buttonGmData->getPictureNumberInGm(FALSE), DAT_ButtonX, DAT_ButtonY);
                        }
                    } else if (permission == Map::Units::ERS_CAN_NOT_RECRUIT
                        || permission == Map::Units::ERS_UNABLE_MISSING_PEASANTS
                        || permission == Map::Units::ERS_UNABLE_BECAUSE_MAX_ARMY) {
                        // A mercenary the player can't hire now is drawn faded and can't be pressed.
                        ButtonGmData* const buttonGmData
                            = &DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex];
                        DAT_ButtonCurrentlyInteracting = FALSE;
                        DAT_TextureRenderCoreObject.renderGMWithBlending((IO::Graphics::GmID)buttonGmData->gmId_0x0,
                            buttonGmData->getPictureNumberInGm(FALSE) + 7, DAT_ButtonX, DAT_ButtonY, 16);
                    }
                    DAT_CurrentButtonPictureInGm
                        = DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex].pictureInGm_0x4;
                    DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                    return;
                }
                DAT_ButtonCurrentlyInteracting = FALSE;
            }

        }
    }
}
}
