#include "../ButtonRenderers.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/UI/Drawing/ButtonGmData.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/Audio/SFX/SoundEffectID.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"

#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_CurrentButtonGmDataIndex.hpp"
#include "OpenSHC/Globals/DAT_CurrentButtonPictureInGm.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UIButtonDefinedData.hpp"
#include "OpenSHC/Globals/INT_00df3360.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00464470
        // FUNCTION: STRONGHOLDCRUSADER 0x00464260
        void ButtonRenderers::MenuItemRenderFunction_ChooseRandomNumberOfEnemies_Main(int enemyCount)
        {
            // A newly hovered button plays its own variation of the sound, once.
            if (DAT_ButtonCurrentlyInteracting && enemyCount != INT_00df3360) {
                DAT_SFXState.scheduleSFXVariation(OpenSHC::Audio::SFX::SEID_SHIELD_ROLL, enemyCount);
                INT_00df3360 = enemyCount;
            }
            ButtonGmData* const buttonGmData = &DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex];
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            DAT_TextureRenderCoreObject.renderGM((OpenSHC::DE::SHCDE::eGM)buttonGmData->gmId_0x0,
                buttonGmData->getPictureNumberInGm(DAT_ButtonCurrentlyInteracting), DAT_ButtonX, DAT_ButtonY);
            DAT_CurrentButtonPictureInGm
                = DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex].pictureInGm_0x4;
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
        }

    }
}
}
