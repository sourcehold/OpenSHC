#include "../TacticalPowerBar.func.hpp"

#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"

#include "OpenSHC/Globals/COL_VERY_SOFT_YELLOW.hpp"
#include "OpenSHC/Globals/DAT_ButtonBlendStrength.hpp"
#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TacticalPowersHelpTextDisplayBool.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DA250
        // FUNCTION: STRONGHOLDCRUSADER 0x004D9EC0
        void TacticalPowerBar::MenuItemRenderFunction_TacticalPowerBar_Main(int slot)
        {
            // y, then x, into locals; the icon calls re-read the globals, as the original does
            int const buttonY = DAT_ButtonY;
            int const buttonX = DAT_ButtonX;
            int const level
                = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].tacticalPowersBarLevel;
            DAT_PencilRenderCore.drawLine(
                buttonX + 20, buttonY + 10, buttonX + 30, buttonY + 10, COL_VERY_SOFT_YELLOW.shortValue);
            // the bar's ten slots show the powers' icons in this order
            int icon = slot;
            switch (slot) {
            case 0:
                icon = 5;
                break;
            case 1:
                icon = 6;
                break;
            case 2:
                icon = 1;
                break;
            case 3:
                icon = 3;
                break;
            case 5:
                icon = 7;
                break;
            case 6:
                icon = 2;
                break;
            case 7:
                icon = 4;
                break;
            case 4:
            case 8:
            case 9:
                icon = 0;
                break;
            }
            if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY
                || DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER
                || DAT_GameState.mapAndTime.skirmishNoRushTicks == 0) {
                // each slot fills over 636 points of the bar
                if (level >= (slot + 1) * 636) {
                    if (!DAT_GameCore.tacticalPowersDisplayFlag) {
                        DAT_TacticalPowersHelpTextDisplayBool = true;
                        DAT_GameCore.tacticalPowersDisplayFlag = 1;
                    }
                    DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3,
                        icon + 289, DAT_ButtonX, DAT_ButtonY, DAT_ButtonBlendStrength);
                    if (DAT_ButtonCurrentlyInteracting) {
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3,
                            297, DAT_ButtonX, DAT_ButtonY, DAT_ButtonBlendStrength);
                    }
                    return;
                }
                DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3,
                    icon + 298, DAT_ButtonX, DAT_ButtonY, DAT_ButtonBlendStrength);
            } else {
                // during the no-rush time of a multiplayer game the icons are dimmed further
                DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3,
                    icon + 298, DAT_ButtonX, DAT_ButtonY, 32 - (32 - DAT_ButtonBlendStrength) / 2);
            }
        }

    }
}
}
