#include "../LobbyMenu.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Audio/SFX/SoundEffectID.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"

#include "OpenSHC/Globals/DAT_00b960dc.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0042A870
        // FUNCTION: STRONGHOLDCRUSADER 0x0042A840
        void LobbyMenu::MenuItemActionHandler_LobbyMenu_SkirmishTypeAndBalance(int button)
        {
            if (DAT_00b960dc != 0) {
                return;
            }
            // only the host changes the game type and the balance
            if (!DAT_GameSynchronyState.isHost) {
                return;
            }
            // button 4 draws the balance bar and button 20 the game type panel: clicking them changes nothing
            if (button == 4 || button == 20) {
                return;
            }
            // buttons 1 to 3 pick the game type
            if (button >= 1 && button <= 3) {
                DAT_GameSynchronyState.skirmishGameIntensityType = button;
            }
            // the balance buttons start at 10 and set balance 1 from there, 3 (button 12) being even
            if (button >= 10) {
                DAT_GameSynchronyState.skirmishCurrentAdvantageBalance = button - 9;
                // 256 at either end, 255 one step from even, 254 at even
                if (button == 10 || button == 14) {
                    DAT_SFXState.scheduleSFX(OpenSHC::Audio::SFX::SEID_GOLD_PLUS_8K);
                }
                if (button == 11 || button == 13) {
                    DAT_SFXState.scheduleSFX(OpenSHC::Audio::SFX::SEID_GOLD_PLUS_4K);
                }
                if (button == 12) {
                    DAT_SFXState.scheduleSFX(OpenSHC::Audio::SFX::SEID_GOLD_PLUS_2K);
                }
            }
            DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_CHANGE_GAME_INTENSITY_OR_BALANCE);
        }

    }
}
}
