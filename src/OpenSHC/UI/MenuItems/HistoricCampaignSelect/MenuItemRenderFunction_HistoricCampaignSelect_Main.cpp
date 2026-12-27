#include "../HistoricCampaignSelect.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuItems/ButtonRenderers.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"
#include "OpenSHC/Audio/SFX/SoundEffectID.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"

#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_CurrentButtonGmDataIndex.hpp"
#include "OpenSHC/Globals/DAT_CurrentButtonPictureInGm.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UIButtonDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnknownGFXIndex.hpp"
#include "OpenSHC/Globals/INT_00b95abc.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00425680
        // FUNCTION: STRONGHOLDCRUSADER 0x004255D0
        void HistoricCampaignSelect::MenuItemRenderFunction_HistoricCampaignSelect_Main(int button)
        {
            if (DAT_UnknownGFXIndex == 1) {
                return;
            }
            if (button != 5 && !DAT_ButtonCurrentlyInteracting) {
                if (button == INT_00b95abc) {
                    INT_00b95abc = -1;
                }
                if (DAT_TextureRenderCoreObject.unknownSfxAndGmRelatedFlag && button < 5) {
                    DAT_CurrentButtonGmDataIndex = 353;
                }
                OpenSHC::UI::MenuItems::ButtonRenderers::
                    MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface();
            } else {
                if (DAT_TextureRenderCoreObject.unknownSfxAndGmRelatedFlag && button < 5) {
                    DAT_CurrentButtonGmDataIndex = 353;
                }
                OpenSHC::UI::MenuItems::ButtonRenderers::
                    MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface();
                DAT_CurrentButtonPictureInGm
                    = DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex].pictureInGm_0x4;
                if (button >= 5) {
                    return;
                }
                if (INT_00b95abc != button) {
                    DAT_SFXState.scheduleSFX(OpenSHC::Audio::SFX::SEID_SHIELD_ROLLOVER);
                }
                INT_00b95abc = button;
            }
            if (button >= 5) {
                return;
            }
            // the campaign's name, "Heads on Spikes" to "Crusader States"
            // one call per hover state, the two the same, for the match
            if (!DAT_ButtonCurrentlyInteracting) {
                int const textY = DAT_ButtonY + 15;
                int const textX = DAT_ButtonX + 30;
                DAT_TextManagerObject.renderInGameTextWithShadow(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(
                        OpenSHC::DE::SHCDE::TEXT_BUBBLE_HELP_TEXT, button + 309),
                    textX, textY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 0, 16, FALSE, 0);
            } else {
                int const textY = DAT_ButtonY + 15;
                int const textX = DAT_ButtonX + 30;
                DAT_TextManagerObject.renderInGameTextWithShadow(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(
                        OpenSHC::DE::SHCDE::TEXT_BUBBLE_HELP_TEXT, button + 309),
                    textX, textY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 0, 16, FALSE, 0);
            }
            if (!DAT_ButtonCurrentlyInteracting) {
                return;
            }
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_ICONS_FRONT_END, 1,
                DAT_ButtonX - 85, DAT_ButtonY - 28, OpenSHC::IO::Graphics::GID_ICONS_FRONT_END, 2, 0);
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
        }

    }
}
}
