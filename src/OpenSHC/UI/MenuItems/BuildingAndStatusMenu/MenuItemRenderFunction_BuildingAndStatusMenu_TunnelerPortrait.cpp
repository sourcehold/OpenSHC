#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/UI/Drawing/ButtonGmData.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"

#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonUnknownZero.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_CurrentButtonGmDataIndex.hpp"
#include "OpenSHC/Globals/DAT_CurrentButtonPictureInGm.hpp"
#include "OpenSHC/Globals/DAT_EnoughGoldForRequestedUnit.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UIButtonDefinedData.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace BuildingAndStatusMenu {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00466F20
            // FUNCTION: STRONGHOLDCRUSADER 0x00466D10
            void MenuItemRenderFunction_BuildingAndStatusMenu_TunnelerPortrait(int unitType)
            {
                // Outside solitary and single-player skirmish the portrait stays hidden while the no-rush time runs.
                if (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY
                    && DAT_GameSynchronyState.currentGameMode != Game::GM_SKIRMISH_SINGLE_PLAYER
                    && DAT_GameState.mapAndTime.skirmishNoRushTicks != 0) {
                    DAT_ButtonUnknownZero = 1;
                    return;
                }
                DAT_ButtonUnknownZero = 0;
                // Guarded, not an early return: the original keeps the return block at the end (96.0 the other way).
                if (DAT_EnoughGoldForRequestedUnit) {
                    DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                    if (OpenSHC::UI::MenuItems::BuildingAndStatusMenu::CheckGoldResource(
                            (Map::Units::UnitType)unitType)) {
                        ButtonGmData* const buttonGmData
                            = &DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex];
                        DAT_TextureRenderCoreObject.renderGM((DE::SHCDE::eGM)buttonGmData->gmId_0x0,
                            buttonGmData->getPictureNumberInGm(DAT_ButtonCurrentlyInteracting), DAT_ButtonX,
                            DAT_ButtonY);
                    } else {
                        // Without the gold the portrait is drawn faded and can't be pressed.
                        ButtonGmData* const buttonGmData
                            = &DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex];
                        DAT_ButtonCurrentlyInteracting = FALSE;
                        DAT_TextureRenderCoreObject.renderGMWithBlending((IO::Graphics::GmID)buttonGmData->gmId_0x0,
                            buttonGmData->getPictureNumberInGm(FALSE), DAT_ButtonX, DAT_ButtonY, 22);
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
