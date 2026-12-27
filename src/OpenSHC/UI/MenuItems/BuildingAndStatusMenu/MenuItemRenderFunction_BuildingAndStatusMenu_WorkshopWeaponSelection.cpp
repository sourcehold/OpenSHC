#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/UI/Drawing/ButtonGmData.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"

#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonUnknownZero.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_CurrentButtonGmDataIndex.hpp"
#include "OpenSHC/Globals/DAT_CurrentButtonPictureInGm.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UIButtonDefinedData.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace BuildingAndStatusMenu {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00465320
            // FUNCTION: STRONGHOLDCRUSADER 0x00465110
            void MenuItemRenderFunction_BuildingAndStatusMenu_WorkshopWeaponSelection(ResourceType weapon)
            {
                // Declared here: the original zeroes it on entry, before the producible checks.
                int pictureOffset = 0;
                // A weapon the map doesn't let the player make gets no button.
                // One arm per weapon: a single combined condition goes on testing the other weapons and loses the
                // match.
                if (weapon == Game::Resources::RT_CROSSBOW) {
                    if (!DAT_GameCore.xbowProducible_logic) {
                        DAT_ButtonUnknownZero = 1;
                        return;
                    }
                } else if (weapon == Game::Resources::RT_PIKE) {
                    if (!DAT_GameCore.pikeProducible_logic) {
                        DAT_ButtonUnknownZero = 1;
                        return;
                    }
                } else if (weapon == Game::Resources::RT_SWORD) {
                    if (!DAT_GameCore.swordProducible_logic) {
                        DAT_ButtonUnknownZero = 1;
                        return;
                    }
                } else if (weapon == Game::Resources::RT_BOW) {
                    if (!DAT_GameCore.bowProducible_logic) {
                        DAT_ButtonUnknownZero = 1;
                        return;
                    }
                } else if (weapon == Game::Resources::RT_SPEAR) {
                    if (!DAT_GameCore.spearProducible_logic) {
                        DAT_ButtonUnknownZero = 1;
                        return;
                    }
                } else if (weapon == Game::Resources::RT_MACE) {
                    if (!DAT_GameCore.maceProducible_logic) {
                        DAT_ButtonUnknownZero = 1;
                        return;
                    }
                }
                DAT_ButtonUnknownZero = 0;
                // The weapon the workshop makes now shows its pressed picture.
                if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].workshopSelectedWeapon
                    == weapon) {
                    pictureOffset = 1;
                }
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                ButtonGmData* const buttonGmData
                    = &DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex];
                DAT_TextureRenderCoreObject.renderGM((DE::SHCDE::eGM)buttonGmData->gmId_0x0,
                    buttonGmData->getPictureNumberInGm(DAT_ButtonCurrentlyInteracting) + pictureOffset, DAT_ButtonX,
                    DAT_ButtonY);
                DAT_CurrentButtonPictureInGm
                    = DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex].pictureInGm_0x4
                    + pictureOffset;
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            }

        }
    }
}
}
